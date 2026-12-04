#!/usr/bin/env python3
"""
pstest.py - full tester for the 42 push_swap project (subject v1.2) + checker bonus.

Needs only Python 3. It has its own stack simulator, so push_swap is verified
without depending on any checker. README.md is NOT checked.

Examples
    python3 pstest.py                          # test the repo in the current dir
    python3 pstest.py ~/Desktop/push_swap4 --runs 25
    python3 pstest.py . --official ./checker_linux --norm
    python3 pstest.py . --skip-build --only errors,bench
    python3 pstest.py . --no-valgrind

Sections (use --only a,b,c):
    build errors sorted small strategies bench perf checker valgrind
"""
import argparse
import itertools
import os
import random
import re
import shutil
import subprocess
import sys
import time
from collections import deque

INT_MIN, INT_MAX = -(2 ** 31), 2 ** 31 - 1
OPS = ["sa", "sb", "ss", "pa", "pb", "ra", "rb", "rr", "rra", "rrb", "rrr"]
STRATS = [  # (flags, name, regex for the complexity class printed by --bench)
    (["--simple"], "simple", r"n\s*\^?\s*2|n²|n2"),
    (["--medium"], "medium", r"√|sqrt"),
    (["--complex"], "complex", r"log"),
    (["--adaptive"], "adaptive", r"."),
    ([], "default", r"."),
]
TIERS = {100: (2000, 1500, 700), 500: (12000, 8000, 5500)}
COLOR = sys.stdout.isatty()


def col(code, s):
    return "\033[%sm%s\033[0m" % (code, s) if COLOR else s


# ----------------------------------------------------------------- reporting
class Report:
    def __init__(self):
        self.passed = self.failed = self.warned = 0
        self.failures = []

    def section(self, title):
        print("\n=== %s ===" % title)

    def ok(self, msg):
        self.passed += 1
        print("%s %s" % (col(32, "[PASS]"), msg))

    def bad(self, msg, detail=""):
        self.failed += 1
        self.failures.append(msg)
        print("%s %s" % (col(31, "[FAIL]"), msg))
        if detail:
            for line in str(detail).splitlines()[:12]:
                print("       " + line)

    def warn(self, msg, detail=""):
        self.warned += 1
        print("%s %s" % (col(33, "[WARN]"), msg))
        if detail:
            for line in str(detail).splitlines()[:6]:
                print("       " + line)

    def info(self, msg):
        print("%s %s" % (col(36, "[INFO]"), msg))

    def check(self, cond, msg, detail=""):
        if cond:
            self.ok(msg)
        else:
            self.bad(msg, detail)
        return cond


class Batch:
    """Many small cases -> one PASS/FAIL line with a few examples."""

    def __init__(self, rep, title):
        self.rep, self.title, self.n, self.fails = rep, title, 0, []

    def add(self, good, detail=""):
        self.n += 1
        if not good:
            self.fails.append(detail)

    def done(self):
        if self.fails:
            self.rep.bad("%s: %d/%d failed" % (self.title, len(self.fails), self.n),
                         "\n".join(self.fails[:3]))
        else:
            self.rep.ok("%s (%d cases)" % (self.title, self.n))
        return not self.fails


# ------------------------------------------------------------------- helpers
def run(cmd, stdin=None, cwd=None, timeout=30):
    """Returns (rc, stdout, stderr). rc None = timeout / cannot execute."""
    try:
        p = subprocess.run(cmd, input=stdin, capture_output=True, text=True,
                           encoding="utf-8", errors="replace", cwd=cwd,
                           timeout=timeout)
        return p.returncode, p.stdout, p.stderr
    except subprocess.TimeoutExpired:
        return None, "", "TIMEOUT after %ss" % timeout
    except OSError as e:
        return None, "", "cannot execute: %s" % e


def fmt(args, width=70):
    s = " ".join(repr(a) if (a == "" or " " in a) else a for a in args)
    return s if len(s) <= width else s[:width] + "..."


def simulate(nums, ops):
    a, b = deque(nums), deque()
    for op in ops:
        if op in ("sa", "ss") and len(a) > 1:
            a[0], a[1] = a[1], a[0]
        if op in ("sb", "ss") and len(b) > 1:
            b[0], b[1] = b[1], b[0]
        if op == "pa" and b:
            a.appendleft(b.popleft())
        if op == "pb" and a:
            b.appendleft(a.popleft())
        if op in ("ra", "rr") and a:
            a.rotate(-1)
        if op in ("rb", "rr") and b:
            b.rotate(-1)
        if op in ("rra", "rrr") and a:
            a.rotate(1)
        if op in ("rrb", "rrr") and b:
            b.rotate(1)
    return a, b


def expected_verdict(nums, ops):
    a, b = simulate(nums, ops)
    return "OK" if (not b and list(a) == sorted(a)) else "KO"


def disorder(nums):
    n, mistakes, total = len(nums), 0, 0
    for i in range(n):
        for j in range(i + 1, n):
            total += 1
            if nums[i] > nums[j]:
                mistakes += 1
    return mistakes / total if total else 0.0


def parse_ops(out):
    if out == "":
        return [], None
    if not out.endswith("\n"):
        return None, "stdout does not end with a newline"
    lines = out[:-1].split("\n")
    for ln in lines:
        if ln not in OPS:
            return None, "invalid line in stdout: %r" % ln
    return lines, None


def rand_nums(n, lo=-100000, hi=100000):
    return random.sample(range(lo, hi), n)


ERROR_CASES = [
    ["abc"], ["1", "1"], ["1", "2", "1"], ["3", "2", "3"], ["0", "one", "2", "3"],
    ["2147483648"], ["-2147483649"], ["99999999999999999999"], ["-99999999999999999999"],
    [""], ["1", ""], ["+"], ["-"], ["1a"], ["12abc"], ["--"], ["1", "--", "2"],
    ["0", "-0"], ["+5", "5"], ["1.5"], ["0x10"], ["--bad-flag", "1", "2"],
    ["--simple", "3", "2", "3"], ["--adaptive", "0", "one", "2", "3"],
    ["--bench", "1", "1"], ["--complex", "2147483648"],
]


class Ctx:
    pass


def ps_run(ctx, args, stdin=None):
    return run([ctx.ps] + list(args), stdin=stdin, timeout=ctx.timeout)


def solve(ctx, num_args, flags=()):
    """Run push_swap, simulate, verify. Returns (ok, n_ops, detail, stdout, stderr)."""
    nums = [int(x) for x in num_args]
    rc, out, err = ps_run(ctx, list(flags) + [str(x) for x in num_args])
    if rc is None:
        return False, None, err, out, err
    if rc < 0:
        return False, None, "crashed (signal %d)" % -rc, out, err
    ops, e = parse_ops(out)
    if e:
        return False, None, e, out, err
    a, b = simulate(nums, ops)
    if b or list(a) != sorted(nums):
        return False, len(ops), "result not sorted (b size %d)" % len(b), out, err
    if "--bench" not in flags and err != "":
        return False, len(ops), "unexpected stderr: %r" % err[:60], out, err
    return True, len(ops), "", out, err


# --------------------------------------------------------------------- build
COMPILE_RE = re.compile(r"(^|\s)(cc|gcc|clang)\s")


def sec_build(ctx):
    r, d = ctx.r, ctx.repo
    r.section("1. Build, Makefile (and Norm)")
    if ctx.skip_build:
        r.info("--skip-build: using existing binaries")
    elif not shutil.which("make"):
        r.bad("make is not installed")
    else:
        run(["make", "fclean"], cwd=d, timeout=120)
        rc, out, err = run(["make", "-n"], cwd=d, timeout=60)
        txt = out + err
        r.check(all(f in txt for f in ("-Wall", "-Wextra", "-Werror")),
                "compiles with -Wall -Wextra -Werror")
        r.check(bool(COMPILE_RE.search(txt)), "compiler is cc")
        rc, out, err = run(["make"], cwd=d, timeout=300)
        r.check(rc == 0, "'make' succeeds", (out + err)[-600:])
        if "warning:" in out + err:
            r.warn("compiler printed warnings")
        rc, out, err = run(["make"], cwd=d, timeout=120)
        if r.check(rc == 0, "second 'make' succeeds"):
            r.check(not COMPILE_RE.search(out + err),
                    "Makefile does not relink on second 'make'", (out + err)[-300:])
        for rule in ("all", "clean", "fclean", "re"):
            rc, _, e = run(["make", "-n", rule], cwd=d, timeout=60)
            r.check(rc == 0, "Makefile has rule '%s'" % rule, e[-200:])
        run(["make", "fclean"], cwd=d, timeout=120)
        rc, out, err = run(["make"], cwd=d, timeout=300)
        r.check(rc == 0, "'make' works again after fclean")
        if ctx.want("checker") or ctx.want("valgrind"):
            rc, out, err = run(["make", "bonus"], cwd=d, timeout=300)
            r.check(rc == 0, "'make bonus' succeeds", (out + err)[-600:])
            rc, out, err = run(["make", "bonus"], cwd=d, timeout=120)
            if rc == 0:
                r.check(not COMPILE_RE.search(out + err),
                        "'make bonus' does not relink on second run", (out + err)[-300:])
    r.check(os.access(ctx.ps, os.X_OK), "binary ./push_swap exists")
    ctx.has_checker = os.access(ctx.checker, os.X_OK)
    if not ctx.has_checker:
        r.info("no ./checker binary found: checker tests will be skipped")
    if ctx.norm:
        if shutil.which("norminette"):
            rc, out, err = run(["norminette"], cwd=d, timeout=120)
            bad = [l for l in out.splitlines() if "Error" in l]
            r.check(rc == 0 and not bad, "norminette passes (mandatory + bonus files)",
                    "\n".join(bad[:8]))
        else:
            r.warn("norminette not found, Norm not checked")


# ------------------------------------------------------------------- errors
def sec_errors(ctx):
    r = ctx.r
    r.section("2. push_swap: arguments and error management")
    rc, out, err = ps_run(ctx, [])
    r.check(rc == 0 and out == "" and err == "",
            "no arguments: prints nothing and gives the prompt back",
            "rc=%r out=%r err=%r" % (rc, out, err))
    b = Batch(r, "invalid input -> exactly 'Error\\n' on stderr, nothing on stdout")
    for args in ERROR_CASES:
        rc, out, err = ps_run(ctx, args)
        b.add(rc is not None and rc >= 0 and err == "Error\n" and out == "",
              "%s -> rc=%r stdout=%r stderr=%r" % (fmt(args), rc, out[:30], err[:30]))
    b.done()
    for fl in (["--bench"], ["--simple"], ["--adaptive"]):
        rc, out, err = ps_run(ctx, fl)
        r.check(rc is not None and rc >= 0 and out == "",
                "flag only %s: no crash, no operations" % fl[0], "rc=%r out=%r" % (rc, out[:40]))
    b = Batch(r, "valid edge inputs are sorted correctly")
    for args in ([str(INT_MAX), str(INT_MIN)], [str(INT_MIN), "0", str(INT_MAX)],
                 [str(INT_MAX), "0", str(INT_MIN)], ["+5", "3", "-2"], ["-0", "5", "-5"],
                 ["2", "1"], ["1"]):
        ok, n, det, _, _ = solve(ctx, args)
        b.add(ok, "%s -> %s" % (fmt(args), det))
    b.done()
    ok, n, det, out, err = solve(ctx, ["3", "2", "1"])
    rc, out, err = ps_run(ctx, ["3 2 1"])
    if err == "Error\n":
        r.warn("single quoted argument \"3 2 1\" is rejected (allowed, but many testers use it)")
    else:
        ops, e = parse_ops(out)
        good = e is None and expected_verdict([3, 2, 1], ops) == "OK"
        r.check(good, "single quoted argument \"3 2 1\" is split and sorted", str(e))


# ------------------------------------------------------------------- sorted
def sec_sorted(ctx):
    r = ctx.r
    r.section("3. Already sorted input -> 0 operations")
    b = Batch(r, "sorted lists print nothing (every strategy flag)")
    lists = [[42], [1, 2], [1, 2, 3], [1, 2, 3, 4, 5], [-10, -5, 0, 7],
             sorted(rand_nums(100)), sorted(rand_nums(500))]
    for flags, name, _ in STRATS:
        for nums in lists:
            ok, n, det, out, _ = solve(ctx, [str(x) for x in nums], flags)
            b.add(ok and out == "", "%s n=%d -> %d ops %s" % (name, len(nums), n or -1, det))
    b.done()


# -------------------------------------------------------------------- small
def sec_small(ctx):
    r = ctx.r
    r.section("4. Every permutation of 2..6 numbers, every strategy")
    for flags, name, _ in STRATS:
        b = Batch(r, "%s: all permutations of 2,3,4,5,6 numbers" % name)
        worst = {}
        for n in (2, 3, 4, 5, 6):
            base = [10, -3, 7, 0, 99, -50][:n]
            for perm in itertools.permutations(base):
                ok, cnt, det, _, _ = solve(ctx, [str(x) for x in perm], flags)
                b.add(ok, "%s -> %s" % (list(perm), det))
                if ok:
                    worst[n] = max(worst.get(n, 0), cnt)
        b.done()
        r.info("%s worst-case ops: %s" % (name, ", ".join("%d nums: %d" % (k, v) for k, v in sorted(worst.items()))))


# --------------------------------------------------------------- strategies
def sec_strategies(ctx):
    r = ctx.r
    r.section("5. Strategy selectors on many sizes (verified by simulation)")
    sizes = [7, 8, 10, 13, 20, 33, 50, 64, 100, 103, 150]
    for flags, name, _ in STRATS:
        b = Batch(r, "%s: random inputs" % name)
        for n in sizes:
            for _ in range(max(1, ctx.runs // 5)):
                nums = rand_nums(n)
                ok, cnt, det, _, _ = solve(ctx, [str(x) for x in nums], flags)
                b.add(ok, "n=%d %s" % (n, det))
        big = 500 if name != "simple" else 300
        ok, cnt, det, _, _ = solve(ctx, [str(x) for x in rand_nums(big)], flags)
        b.add(ok, "n=%d %s" % (big, det))
        n = 100
        for label, nums in (("reversed", list(range(n, 0, -1))),
                            ("almost sorted", None),
                            ("with INT_MIN/INT_MAX", None)):
            if label == "almost sorted":
                nums = list(range(n))
                for _ in range(4):
                    i = random.randrange(n - 1)
                    nums[i], nums[i + 1] = nums[i + 1], nums[i]
            if label.startswith("with"):
                nums = rand_nums(n - 2) + [INT_MIN, INT_MAX]
                random.shuffle(nums)
            ok, cnt, det, _, _ = solve(ctx, [str(x) for x in nums], flags)
            b.add(ok, "%s: %s" % (label, det))
        b.done()
    b = Batch(r, "flag combined with --bench, in both orders")
    for flags, name, _ in STRATS[:4]:
        for order in (flags + ["--bench"], ["--bench"] + flags):
            ok, cnt, det, _, _ = solve(ctx, [str(x) for x in rand_nums(30)], order)
            b.add(ok, "%s: %s" % (" ".join(order), det))
    b.done()


# -------------------------------------------------------------------- bench
def parse_bench(err):
    d = {}
    m = re.search(r"disorder\D*?(\d+(?:\.\d+)?)\s*%", err, re.I)
    d["disorder"] = float(m.group(1)) if m else None
    m = re.search(r"strategy\s*:\s*(.+)", err, re.I)
    d["strategy"] = m.group(1).strip() if m else None
    m = re.search(r"total_ops\D*(\d+)", err, re.I)
    d["total"] = int(m.group(1)) if m else None
    d["ops"] = {}
    for op in OPS:
        m = re.search(r"(?<![a-z])%s\s*:\s*(\d+)" % op, err)
        d["ops"][op] = int(m.group(1)) if m else None
    return d


def make_with_disorder(n, lo, hi, tries=500):
    for _ in range(tries):
        base = sorted(rand_nums(n, -1000, 1000))
        frac = random.random()
        idx = [i for i in range(n) if random.random() < frac]
        vals = [base[i] for i in idx]
        random.shuffle(vals)
        for i, v in zip(idx, vals):
            base[i] = v
        if lo <= disorder(base) < hi:
            return base
    return None


def sec_bench(ctx):
    r = ctx.r
    r.section("6. --bench mode")
    nums = rand_nums(60)
    args = [str(x) for x in nums]
    rc, out, err = ps_run(ctx, args)
    r.check(err == "", "no benchmark output without the flag")
    plain_out = out
    for flags, name, cls_re in STRATS:
        rc, out, err = ps_run(ctx, ["--bench"] + flags + args)
        d = parse_bench(err)
        ops, e = parse_ops(out)
        label = "--bench %s" % " ".join(flags)
        if rc is None or rc < 0 or e:
            r.bad("%s: crash/invalid output" % label, e or err)
            continue
        if not flags or flags == ["--adaptive"]:
            r.check(out == plain_out, "%s: stdout identical to run without --bench" % label)
        r.check(all(l.startswith("[bench]") for l in err.splitlines() if l.strip()),
                "%s: every stderr line starts with [bench]" % label, err[:200])
        r.check(d["disorder"] is not None and abs(d["disorder"] - disorder(nums) * 100) <= 0.011,
                "%s: disorder is correct (%.2f%% expected)" % (label, disorder(nums) * 100),
                "got %r" % d["disorder"])
        if d["disorder"] is not None:
            r.check(re.search(r"\d+\.\d{2}\s*%", err) is not None, "%s: disorder printed with two decimals" % label)
        want = "adaptive" if name == "default" else name
        r.check(d["strategy"] is not None and want in d["strategy"].lower(),
                "%s: strategy name shows '%s'" % (label, want), "got %r" % d["strategy"])
        if name != "default" and name != "adaptive":
            r.check(d["strategy"] is not None and re.search(cls_re, d["strategy"]) is not None,
                    "%s: complexity class shown on the strategy line" % label, "got %r" % d["strategy"])
        r.check(d["total"] == len(ops), "%s: total_ops == operations on stdout (%d)" % (label, len(ops)),
                "bench says %r" % d["total"])
        counted = {op: ops.count(op) for op in OPS}
        r.check(d["ops"] == counted, "%s: per-operation counters are exact" % label,
                "bench %s\nreal  %s" % (d["ops"], counted))
    rc, out, err = ps_run(ctx, ["--bench", "1", "2", "3"])
    d = parse_bench(err)
    r.check(out == "" and d["total"] == 0 and d["disorder"] == 0.0,
            "--bench on sorted input: 0 ops, disorder 0.00%", "out=%r bench=%s" % (out, d))
    # adaptive regime selection
    r.info("adaptive regimes (disorder <0.2 -> O(n^2), <0.5 -> O(n*sqrt n), else O(n log n))")
    for lo, hi, rx, nm in ((0.0, 0.2, r"n\s*\^?\s*2|n²|n2", "low"),
                           (0.2, 0.5, r"√|sqrt", "medium"), (0.5, 1.0001, r"log", "high")):
        sample = make_with_disorder(100, lo, hi) or (list(range(100, 0, -1)) if nm == "high" else None)
        if not sample:
            r.warn("could not generate a %s-disorder sample" % nm)
            continue
        rc, out, err = ps_run(ctx, ["--bench"] + [str(x) for x in sample])
        d = parse_bench(err)
        ops, e = parse_ops(out)
        good = e is None and expected_verdict(sample, ops) == "OK"
        r.check(good, "adaptive sorts a %s-disorder input (%.1f%%)" % (nm, disorder(sample) * 100), str(e))
        txt = d["strategy"] or ""
        if re.search(rx, txt, re.I):
            r.ok("adaptive reports the %s regime complexity: %r" % (nm, txt))
        else:
            r.warn("adaptive on %s disorder reports %r (expected a class matching /%s/)" % (nm, txt, rx))


# --------------------------------------------------------------------- perf
def tier(n, v):
    p, g, e = TIERS[n]
    return "excellent" if v < e else "good" if v < g else "pass" if v < p else "BELOW PASS"


def sec_perf(ctx):
    r = ctx.r
    r.section("7. Performance (limits from the subject, %d runs per size)" % ctx.runs)
    for n in (100, 500):
        p, g, e = TIERS[n]
        r.info("n=%d : pass < %d, good < %d, excellent < %d" % (n, p, g, e))
        for flags, name, _ in STRATS:
            runs = ctx.runs if name != "simple" else min(ctx.runs, 5)
            counts, bad = [], None
            for _ in range(runs):
                ok, cnt, det, _, _ = solve(ctx, [str(x) for x in rand_nums(n)], flags)
                if not ok:
                    bad = det
                    break
                counts.append(cnt)
            if bad:
                r.bad("n=%d %s: wrong result" % (n, name), bad)
                continue
            avg, worst = sum(counts) / len(counts), max(counts)
            line = "n=%d %-8s avg %7.0f  max %6d  min %6d  -> worst case: %s" % (
                n, name, avg, worst, min(counts), tier(n, worst))
            if name in ("default", "adaptive"):
                r.check(worst < p, line)
                if worst >= e:
                    r.info("   (average tier: %s, worst-case tier: %s)" % (tier(n, avg), tier(n, worst)))
            elif name in ("medium", "complex"):
                r.info(line)
            else:
                r.info(line + "   [simple is O(n^2): not expected to meet the targets]")


# ------------------------------------------------------------------ checker
def verdict(rc, out, err):
    if rc is None or rc < 0:
        return "CRASH/TIMEOUT rc=%r %s" % (rc, err[:60])
    if out == "" and err == "Error\n":
        return "Error"
    if err == "" and out in ("OK\n", "KO\n"):
        return out.strip()
    return "?? rc=%r out=%r err=%r" % (rc, out[:40], err[:40])


def chk(ctx, args, stdin, exe=None):
    return verdict(*run([exe or ctx.checker] + list(args), stdin=stdin, timeout=ctx.timeout))


def chk_split(ctx, args, data):
    """Feed the checker in tiny pieces (simulates short pipe reads)."""
    try:
        p = subprocess.Popen([ctx.checker] + list(args), stdin=subprocess.PIPE,
                             stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        raw, i = data.encode(), 0
        try:
            while i < len(raw):
                k = random.randint(1, 5)
                p.stdin.write(raw[i:i + k])
                p.stdin.flush()
                i += k
                time.sleep(0.0004)
            p.stdin.close()
        except BrokenPipeError:
            pass
        out = p.stdout.read().decode(errors="replace")
        err = p.stderr.read().decode(errors="replace")
        p.wait(timeout=ctx.timeout)
        return verdict(p.returncode, out, err)
    except Exception as e:  # noqa
        return "harness error: %s" % e


def sec_checker(ctx):
    r = ctx.r
    r.section("8. checker (bonus)")
    if not ctx.has_checker:
        r.warn("skipped: ./checker not found (run 'make bonus' first)")
        return
    rc, out, err = run([ctx.checker], stdin="", timeout=ctx.timeout)
    r.check(rc == 0 and out == "" and err == "", "no arguments: displays nothing", "rc=%r out=%r err=%r" % (rc, out, err))
    cases = [
        (["3", "2", "1", "0"], "rra\npb\nsa\nrra\npa\n", "OK"),
        (["3", "2", "1", "0"], "sa\nrra\npb\n", "KO"),
        (["3", "2", "one", "0"], "", "Error"),
        (["", "1"], "", "Error"),
        (["1", "2", "3"], "", "OK"),
        (["3", "2", "1"], "", "KO"),
        (["1", "2", "3"], "pb\n", "KO"),
        (["1", "2", "3"], "pb\npa\n", "OK"),
        (["2", "1", "3"], "sa\n", "OK"),
        (["1"], "", "OK"),
        (["3 2 1"], "sa\nrra\n", "OK"),
    ]
    b = Batch(r, "subject examples and basic verdicts")
    for args, stdin, want in cases:
        got = chk(ctx, args, stdin)
        b.add(got == want, "%s <- %r: expected %s, got %s" % (fmt(args), stdin, want, got))
    b.done()
    b = Batch(r, "invalid arguments -> Error (stderr only)")
    for args in ERROR_CASES + [["", "1"], ["3", "2", "one", "0"]]:
        got = chk(ctx, args, "")
        b.add(got == "Error", "%s -> %s" % (fmt(args), got))
    b.done()
    b = Batch(r, "invalid instructions -> Error, even if the stack would end sorted")
    for bad in ("xx\n", "SA\n", "sa \n", " sa\n", "rrx\n", "pab\n", "sasb\n", "ra rb\n", "r\n", "rrrr\n", "sa\nxx\npb\n", "pa\nidhd\npb\nra\n"):
        got = chk(ctx, ["1", "2", "3"], bad)
        b.add(got == "Error", "stdin %r -> %s" % (bad, got))
    b.done()
    for label, data in (("last instruction without trailing newline", "sa\nsa"), ("empty line in the middle", "sa\n\nsa\n")):
        got = chk(ctx, ["1", "2", "3"], data)
        if got == "Error":
            r.ok("%s -> Error" % label)
        else:
            r.warn("%s -> %s (subject says each instruction is followed by \\n; Error is the expected answer)" % (label, got))
    b = Batch(r, "random operation sequences vs. the reference simulator (all 11 ops, empty-stack cases)")
    for _ in range(300):
        n = random.choice([2, 3, 3, 4, 5])
        nums = random.sample(range(-20, 20), n)
        seq = [random.choice(OPS) for _ in range(random.randint(0, 8))]
        want = expected_verdict(nums, seq)
        got = chk(ctx, [str(x) for x in nums], "".join(o + "\n" for o in seq))
        b.add(got == want, "%s ops=%s expected %s got %s" % (nums, seq, want, got))
    b.done()
    if os.access(ctx.ps, os.X_OK):
        b = Batch(r, "push_swap output (all strategies) is accepted: OK")
        for flags, name, _ in STRATS:
            for n in (2, 5, 20, 100, 500 if name != "simple" else 200):
                nums = rand_nums(n)
                rc, out, err = ps_run(ctx, flags + [str(x) for x in nums])
                got = chk(ctx, [str(x) for x in nums], out)
                b.add(got == "OK", "%s n=%d -> %s" % (name, n, got))
        b.done()
        b = Batch(r, "corrupted push_swap output gives the verdict the simulator expects")
        for _ in range(60):
            n = random.choice([3, 5, 10, 30])
            nums = rand_nums(n)
            rc, out, err = ps_run(ctx, [str(x) for x in nums])
            ops = out.split("\n")[:-1]
            if ops:
                k = random.randrange(len(ops))
                mut = random.choice(["drop", "dup", "extra"])
                if mut == "drop":
                    ops.pop(k)
                elif mut == "dup":
                    ops.insert(k, ops[k])
                else:
                    ops.append(random.choice(OPS))
            want = expected_verdict(nums, ops)
            got = chk(ctx, [str(x) for x in nums], "".join(o + "\n" for o in ops))
            b.add(got == want, "n=%d mut=%s expected %s got %s" % (n, mut if ops else "-", want, got))
        b.done()
        b = Batch(r, "input arriving in tiny pieces (short pipe reads) -> same verdict")
        for _ in range(8):
            nums = rand_nums(random.choice([5, 30, 100]))
            rc, out, err = ps_run(ctx, [str(x) for x in nums])
            b.add(chk_split(ctx, [str(x) for x in nums], out) == "OK", "n=%d" % len(nums))
        b.add(chk_split(ctx, ["2", "1", "3"], "pa\nidhd\npb\n") == "Error", "error in the middle")
        b.done()
        nums = rand_nums(100)
        rc, out, err = ps_run(ctx, [str(x) for x in nums])
        cmd = "%s %s | %s %s" % (ctx.ps, " ".join(map(str, nums)), ctx.checker, " ".join(map(str, nums)))
        p = subprocess.run(cmd, shell=True, capture_output=True, text=True, timeout=ctx.timeout)
        r.check(p.stdout == "OK\n" and p.stderr == "", "real shell pipe: push_swap | checker prints OK", repr((p.stdout, p.stderr)))
    if ctx.official:
        b = Batch(r, "same verdict as the official checker (%s)" % ctx.official)
        for _ in range(150):
            n = random.choice([2, 3, 4, 5])
            nums = random.sample(range(-20, 20), n)
            seq = [random.choice(OPS) for _ in range(random.randint(0, 8))]
            st = "".join(o + "\n" for o in seq)
            args = [str(x) for x in nums]
            b.add(chk(ctx, args, st) == chk(ctx, args, st, exe=ctx.official), "%s %s" % (nums, seq))
        for args in ERROR_CASES:
            if args and args[0].startswith("--"):
                continue
            b.add(chk(ctx, args, "") == chk(ctx, args, "", exe=ctx.official), fmt(args))
        b.done()


# ----------------------------------------------------------------- valgrind
def sec_valgrind(ctx):
    r = ctx.r
    r.section("9. Memory (valgrind: leaks, invalid access, still reachable)")
    if not shutil.which("valgrind"):
        r.warn("valgrind not installed, skipped")
        return
    vg = ["valgrind", "--leak-check=full", "--show-leak-kinds=all",
          "--errors-for-leak-kinds=all", "--error-exitcode=42", "-q"]

    def vrun(label, cmd, stdin=None):
        rc, out, err = run(vg + cmd, stdin=stdin, timeout=180)
        r.check(rc is not None and rc != 42, label, "\n".join(err.splitlines()[:14]))

    ps = ctx.ps
    inputs = [["3", "2", "1"], [str(x) for x in rand_nums(5)], [str(x) for x in rand_nums(100)],
              ["1", "2", "3"], ["42"]]
    for args in inputs:
        for flags in ([], ["--simple"], ["--medium"], ["--complex"], ["--bench"]):
            vrun("push_swap %s n=%d" % (" ".join(flags) or "(default)", len(args)), [ps] + flags + args)
    for args in ([], ["abc"], ["1", "1"], ["2147483648"], [""], ["--bench"], ["--simple", "3", "2", "3"], ["--oops", "1"]):
        vrun("push_swap error/edge: %s" % fmt(args), [ps] + args)
    if ctx.has_checker:
        nums = rand_nums(50)
        sol = ps_run(ctx, [str(x) for x in nums])[1]
        cases = [(["3", "2", "1"], "rra\nsa\n"), ([str(x) for x in nums], sol),
                 (["2", "1", "3"], "pa\nidhd\npb\nra\n"), (["2", "1", "3"], "xx\npa\npb\n"),
                 (["1", "2", "3"], ""), (["3", "2", "1"], "pb\n"), (["1", "1"], ""), (["abc"], ""),
                 ([""], ""), (["1", "2", "3"], "sa")]
        for args, stdin in cases:
            vrun("checker %s stdin=%r" % (fmt(args, 30), stdin[:25]), [ctx.checker] + args, stdin)
    else:
        r.warn("checker not built: its memory test was skipped")


# --------------------------------------------------------------------- main
SECTIONS = [("build", sec_build), ("errors", sec_errors), ("sorted", sec_sorted),
            ("small", sec_small), ("strategies", sec_strategies), ("bench", sec_bench),
            ("perf", sec_perf), ("checker", sec_checker), ("valgrind", sec_valgrind)]


def main():
    ap = argparse.ArgumentParser(description="push_swap full tester")
    ap.add_argument("repo", nargs="?", default=".", help="repository directory (default .)")
    ap.add_argument("--runs", type=int, default=20, help="random runs per size (default 20)")
    ap.add_argument("--seed", type=int, default=None)
    ap.add_argument("--timeout", type=int, default=30, help="seconds per command")
    ap.add_argument("--official", default=None, help="official checker to compare against")
    ap.add_argument("--only", default=None, help="comma list: " + ",".join(n for n, _ in SECTIONS))
    ap.add_argument("--skip-build", action="store_true", help="do not run make; use existing binaries")
    ap.add_argument("--norm", action="store_true", help="also run norminette")
    ap.add_argument("--no-valgrind", action="store_true")
    a = ap.parse_args()

    seed = a.seed if a.seed is not None else random.randrange(10 ** 6)
    random.seed(seed)
    ctx = Ctx()
    ctx.repo = os.path.abspath(a.repo)
    ctx.ps = os.path.join(ctx.repo, "push_swap")
    ctx.checker = os.path.join(ctx.repo, "checker")
    ctx.official = os.path.abspath(a.official) if a.official else None
    ctx.runs, ctx.timeout, ctx.norm, ctx.skip_build = max(1, a.runs), a.timeout, a.norm, a.skip_build
    ctx.r = Report()
    ctx.has_checker = os.access(ctx.checker, os.X_OK)
    chosen = set(a.only.split(",")) if a.only else {n for n, _ in SECTIONS}
    if a.no_valgrind:
        chosen.discard("valgrind")
    unknown = chosen - {n for n, _ in SECTIONS}
    if unknown:
        sys.exit("unknown section(s): %s" % ", ".join(sorted(unknown)))
    ctx.want = lambda name: name in chosen
    print("Testing %s   (seed %d, %d runs)" % (ctx.repo, seed, ctx.runs))
    if ctx.official and not os.access(ctx.official, os.X_OK):
        print("official checker %s is not executable (chmod +x it)" % ctx.official)
        ctx.official = None
    for name, fn in SECTIONS:
        if name not in chosen:
            continue
        if name != "build" and not os.access(ctx.ps, os.X_OK):
            ctx.r.section(name)
            ctx.r.bad("./push_swap not found: cannot run this section")
            continue
        try:
            fn(ctx)
        except KeyboardInterrupt:
            print("\ninterrupted")
            break
    r = ctx.r
    print("\n" + "=" * 50)
    print("%s  %s  %s   (seed %d: rerun with --seed %d to reproduce)" % (
        col(32, "%d passed" % r.passed), col(31, "%d failed" % r.failed),
        col(33, "%d warnings" % r.warned), seed, seed))
    for f in r.failures:
        print("  - " + f)
    sys.exit(1 if r.failed else 0)


if __name__ == "__main__":
    main()

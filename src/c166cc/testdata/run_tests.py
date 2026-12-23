#!/usr/bin/env python3
r"""Run the c166cc compiler checks listed in testdata/checks.txt.

Each non-comment line of the case list has four tab-separated fields:

    diff  INPUT  EXPECTED  OPTIONS
    diag  INPUT  TEXT      OPTIONS

"diff" compiles INPUT with ./c166cc and compares the (filtered) output with
EXPECTED using diff -u.  "diag" compiles INPUT and requires TEXT to appear in
its combined stdout and stderr (an expected diagnostic).

OPTIONS is a comma-separated list.  The first two items are the output filter
and the stderr handling; the rest are optional overrides.

Filters (applied to the compiler output before the comparison):
    err    grep -E '^\||^err [^ ]' | grep -v '^|;' | sed 's/^[| ]*//'   (default)
    bar    grep '^|' | grep -v '^|;' | sed 's/^[| ]*//'
    error  grep -E '^\||^err [^ ]|ERROR' | grep -v '^|;' | sed 's/^[| ]*//'
    tab    grep -E '^\||^err [^ ]|^TAB|ERROR' | grep -v '^|;' | sed 's/^[| ]*//'
    swtab  grep -E '^|; SWTAB|^err [^ ]' | sed 's/^[| ]*//'
    sgt    grep -E 'cc_SGT|cc_SLT' | sed 's/^[| ]*//'
    uc     grep 'cc_UC' | sed 's/^[| ]*//'
    bit    grep -E 'jnb|jb |jmpa' | sed 's/^[| ]*//'
    raw    no filter

Stderr handling:
    merge  stderr is merged into stdout (2>&1)   (default)
    drop   stderr is discarded (2>/dev/null)
    keep   stderr is left alone (not compared)

Overrides:
    flags=F        compiler flags before INPUT (default: --units; flags=none)
    sw=VERSION     SW_VERSION value (default: 430069)
    env=K=V[,K=V]  extra environment variables
    ignore_exit    ignore the compiler's exit status

Defaults: SW_VERSION=430069 ./c166cc --units INPUT 2>&1, filter "err".

Every case is run; failures are reported with the command and the diff, and
the exit status is non-zero if any case failed.  -v also lists passing cases.
"""
import os
import shlex
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)          # src/c166cc
CASES = os.path.join(HERE, "checks.txt")
COMPILER = "./c166cc"

SED = "sed 's/^[| ]*//'"
FILTERS = {
    "err": ["grep -E '^\\||^err [^ ]'", "grep -v '^|;'", SED],
    "bar": ["grep '^|'", "grep -v '^|;'", SED],
    "error": ["grep -E '^\\||^err [^ ]|ERROR'", "grep -v '^|;'", SED],
    "tab": ["grep -E '^\\||^err [^ ]|^TAB|ERROR'", "grep -v '^|;'", SED],
    "swtab": ["grep -E '^\\|; SWTAB|^err [^ ]'", SED],
    "sgt": ["grep -E 'cc_SGT|cc_SLT'", SED],
    "uc": ["grep 'cc_UC'", SED],
    "bit": ["grep -E 'jnb|jb |jmpa'", SED],
    "raw": [],
}
STDERR = {"merge": "2>&1", "drop": "2>/dev/null", "keep": ""}


class Case:
    def __init__(self, lineno, line):
        fields = line.split("\t")
        if len(fields) != 4:
            raise ValueError(f"{CASES}:{lineno}: expected 4 tab-separated fields")
        self.lineno = lineno
        self.kind, self.input, self.target, opts = (f.strip() for f in fields)
        if self.kind not in ("diff", "diag"):
            raise ValueError(f"{CASES}:{lineno}: unknown kind {self.kind!r}")
        opts = [o for o in opts.split(",") if o]
        self.filter = opts[0] if opts else "err"
        self.stderr = opts[1] if len(opts) > 1 else "merge"
        if self.filter not in FILTERS or self.stderr not in STDERR:
            raise ValueError(f"{CASES}:{lineno}: bad filter/stderr in {opts!r}")
        self.flags = ["--units"]
        self.sw = "430069"
        self.env = {}
        self.ignore_exit = False
        rest = opts[2:]
        while rest:
            o = rest.pop(0)
            if o.startswith("flags="):
                v = o[len("flags="):]
                self.flags = [] if v == "none" else v.split()
            elif o.startswith("sw="):
                self.sw = o[len("sw="):]
            elif o.startswith("env="):
                items = [o[len("env="):]]
                # env=K=V,K=V : further comma items that look like K=V belong here
                while rest and "=" in rest[0]:
                    items.append(rest.pop(0))
                for it in items:
                    k, v = it.split("=", 1)
                    self.env[k] = v
            elif o == "ignore_exit":
                self.ignore_exit = True
            else:
                raise ValueError(f"{CASES}:{lineno}: unknown option {o!r}")

    def command(self):
        """Shell command equivalent to the original Makefile recipe line."""
        env = [f"{k}={v}" for k, v in self.env.items()] + [f"SW_VERSION={self.sw}"]
        argv = [COMPILER] + self.flags + [shlex.quote(self.input)]
        if self.kind == "diag":
            head = " ".join(env + argv + ["2>&1"])
            return f"{head} | grep -q {shlex.quote(self.target)}"
        redir = STDERR[self.stderr]
        head = " ".join(env + argv + ([redir] if redir else []))
        if self.ignore_exit:
            head = f"({head} || true)"
        tail = ["diff -u " + shlex.quote(self.target) + " -"]
        return " | ".join([head] + FILTERS[self.filter] + tail)

    def label(self):
        extra = "".join(f" {k}={v}" for k, v in self.env.items())
        if self.sw != "430069":
            extra += f" SW_VERSION={self.sw}"
        if self.kind == "diag":
            return f"diag {self.input}{extra}"
        return f"{self.target}{extra}"


def load_cases():
    cases = []
    with open(CASES, encoding="utf-8") as f:
        for lineno, line in enumerate(f, 1):
            line = line.rstrip("\n")
            if not line.strip() or line.lstrip().startswith("#"):
                continue
            cases.append(Case(lineno, line))
    return cases


def main():
    verbose = "-v" in sys.argv[1:]
    try:
        cases = load_cases()
    except (OSError, ValueError) as e:
        print(f"c166cc check: {e}", file=sys.stderr)
        return 2
    if not os.path.exists(os.path.join(ROOT, "c166cc")):
        print("c166cc check: ./c166cc not built", file=sys.stderr)
        return 2
    failed = []
    for c in cases:
        cmd = c.command()
        p = subprocess.run(cmd, shell=True, cwd=ROOT, executable="/bin/sh",
                           stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        out = p.stdout.decode("utf-8", "replace")
        if c.kind == "diag":
            ok = p.returncode == 0
            if not ok:
                out = f"diagnostic not reported: {c.target!r}\n"
        else:
            ok = p.returncode == 0 and out == ""
        if ok:
            if verbose:
                print(f"PASS {c.label()}")
        else:
            failed.append(c)
            print(f"FAIL {c.label()} (checks.txt:{c.lineno})")
            print(f"  $ {cmd}")
            for l in out.rstrip("\n").split("\n"):
                print(f"  {l}")
    n = len(cases)
    if failed:
        print(f"c166cc check: {n - len(failed)}/{n} passed, {len(failed)} FAILED")
        return 1
    print(f"c166cc check: {n}/{n} passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())

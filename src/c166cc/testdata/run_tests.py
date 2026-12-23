#!/usr/bin/env python3
r"""Run the c166cc compiler checks listed in testdata/checks.txt.

Each non-comment line of the case list has four tab-separated fields:

    diff  INPUT  EXPECTED  OPTIONS
    diag  INPUT  TEXT      OPTIONS

"diff" compiles INPUT with ./c166cc and compares the (filtered) output with
EXPECTED.  "diag" compiles INPUT and requires TEXT to appear in its combined
stdout and stderr (an expected diagnostic).

OPTIONS is a comma-separated list.  The first two items are the output filter
and the stderr handling; the rest are optional overrides.

Filters (applied to the compiler output before the comparison):
    err    lines matching ^\||^err [^ ], excluding ^\|;, strip leading [| ]
    bar    lines matching ^\|, excluding ^\|;, strip leading [| ]
    error  lines matching ^\||^err [^ ]|ERROR, excluding ^\|;, strip leading [| ]
    tab    lines matching ^\||^err [^ ]|^TAB|ERROR, excluding ^\|;, strip leading [| ]
    swtab  lines matching ^\|; SWTAB|^err [^ ], strip leading [| ]
    sgt    lines matching cc_SGT|cc_SLT, strip leading [| ]
    uc     lines matching cc_UC, strip leading [| ]
    bit    lines matching jnb|jb |jmpa, strip leading [| ]
    raw    no filter

Stderr handling:
    merge  stderr is merged into stdout (2>&1)   (default)
    drop   stderr is discarded (2>/dev/null)
    keep   stderr is left alone (not compared)

Overrides:
    flags=F        compiler flags before INPUT (default: --units; flags=none)
    sw=VERSION     SW_VERSION value (default: 430069)
    env=K=V[,K=V]  extra environment variables
    ignore_exit    ignore a non-zero (non-crash) compiler exit status

Every case is run; compiler crashes/signals and unexpected non-zero exit
statuses fail the test.  -v also lists passing cases.
"""
import difflib
import os
import re
import shlex
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)          # src/c166cc
CASES = os.path.join(HERE, "checks.txt")
COMPILER = os.path.join(ROOT, "c166cc")


def apply_filter(kind, text):
    if kind == "raw":
        return text
    lines = text.splitlines()
    out = []
    for ln in lines:
        if kind == "err":
            if not re.search(r"^\||^err [^ ]", ln) or ln.startswith("|;"):
                continue
        elif kind == "bar":
            if not ln.startswith("|") or ln.startswith("|;"):
                continue
        elif kind == "error":
            if not re.search(r"^\||^err [^ ]|ERROR", ln) or ln.startswith("|;"):
                continue
        elif kind == "tab":
            if not re.search(r"^\||^err [^ ]|^TAB|ERROR", ln) or ln.startswith("|;"):
                continue
        elif kind == "swtab":
            if not re.search(r"^\|; SWTAB|^err [^ ]", ln):
                continue
        elif kind == "sgt":
            if not re.search(r"cc_SGT|cc_SLT", ln):
                continue
        elif kind == "uc":
            if "cc_UC" not in ln:
                continue
        elif kind == "bit":
            if not re.search(r"jnb|jb |jmpa", ln):
                continue
        out.append(ln.lstrip("| "))
    return ("\n".join(out) + "\n") if out else ""


FILTERS = {"err", "bar", "error", "tab", "swtab", "sgt", "uc", "bit", "raw"}
STDERR = {"merge", "drop", "keep"}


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

    def argv(self):
        return [COMPILER] + self.flags + [self.input]

    def command(self):
        env = [f"{k}={shlex.quote(v)}" for k, v in self.env.items()] + [f"SW_VERSION={shlex.quote(self.sw)}"]
        argv = ["./c166cc"] + self.flags + [shlex.quote(self.input)]
        return " ".join(env + argv)

    def label(self):
        extra = "".join(f" {k}={v}" for k, v in self.env.items())
        if self.sw != "430069":
            extra += f" SW_VERSION={self.sw}"
        if self.kind == "diag":
            return f"diag {self.input}{extra}"
        return f"{self.target}{extra}"

    def run(self):
        env = os.environ.copy()
        env["SW_VERSION"] = self.sw
        env.update(self.env)
        if self.kind == "diag" or self.stderr == "merge":
            stderr_mode = subprocess.STDOUT
        elif self.stderr == "drop":
            stderr_mode = subprocess.DEVNULL
        else:
            stderr_mode = subprocess.PIPE
        p = subprocess.run(self.argv(), cwd=ROOT, env=env,
                           stdout=subprocess.PIPE, stderr=stderr_mode)
        rc = p.returncode
        out = p.stdout.decode("utf-8", "replace")
        err = p.stderr.decode("utf-8", "replace") if p.stderr is not None else ""
        if rc < 0 or rc >= 128:
            sig = -rc if rc < 0 else rc - 128
            return False, f"compiler crashed with signal {sig} (exit {rc})\n{out}{err}"
        if self.kind == "diag":
            if self.target not in out:
                return False, f"diagnostic not reported: {self.target!r} (exit {rc})\n{out}"
            return True, ""
        expected_path = os.path.join(ROOT, self.target)
        expected = open(expected_path, encoding="utf-8").read()
        got = apply_filter(self.filter, out)
        expects_err = bool(re.search(r"(^err [^ ]|ERROR)", expected, re.M))
        if not self.ignore_exit:
            if expects_err:
                if rc not in (0, 1):
                    return False, f"unexpected compiler exit code {rc} (expected 0 or 1)\n{err}"
            else:
                if rc != 0:
                    return False, f"compiler exited {rc} (expected 0)\n{err}{out[-400:]}"
        if got != expected:
            diff = "".join(difflib.unified_diff(
                expected.splitlines(keepends=True),
                got.splitlines(keepends=True),
                fromfile=self.target,
                tofile="<actual>",
            ))
            return False, diff
        return True, ""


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
    if not os.path.exists(COMPILER):
        print("c166cc check: ./c166cc not built", file=sys.stderr)
        return 2
    failed = []
    for c in cases:
        ok, detail = c.run()
        if ok:
            if verbose:
                print(f"PASS {c.label()}")
        else:
            failed.append(c)
            print(f"FAIL {c.label()} (checks.txt:{c.lineno})")
            print(f"  $ {c.command()}")
            for l in detail.rstrip("\n").split("\n"):
                print(f"  {l}")
    n = len(cases)
    if failed:
        print(f"c166cc check: {n - len(failed)}/{n} passed, {len(failed)} FAILED")
        return 1
    print(f"c166cc check: {n}/{n} passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())

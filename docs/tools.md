# Tooling and CI

Build, extraction, linking, and verification scripts are in `tools/`. Run the
commands below from the repository root. For the `make` targets, see
[MS42 commands](ms42.md#ms42-commands) and [MS43 commands](ms43.md#ms43-commands).

## MS42 tools

| Script | Purpose |
|---|---|
| `tools/ms42_extract_asm.py` | Extract assembly using `link/ms42_asm_carve/` |
| `tools/ms42_match.py` | Compile and compare MS42 functions with local stock dumps |
| `tools/ms42_ci_stubs.py` | Generate ROM-free MS42 assembly stubs |

## MS43 tools

| Script | Purpose |
|---|---|
| `tools/ms43_extract_tables.py` | Extract constant tables and identification strings using `link/tables_manifest.json` |
| `tools/ms43_extract_asm.py` | Extract assembly using `link/asm_carve/` |
| `tools/ms43_build.py` | Build the code and zero-calibration images |
| `tools/harness.py` | Compare per-function digests with `link/hashes.json`, optionally comparing against a stock dump |
| `tools/ms43_link.py` | Perform a relocatable link and check the result |
| `tools/ms43_carve.py` | Generate and check local linker data |
| `tools/ms43cal.py` | Handle calibration layout and checksums |
| `tools/ms43_merge_cal.py` | Merge a donor calibration into a zero-calibration image |
| `tools/ms43_mapchk.py` | Check the MS43 430037 address maps for conflicting targets |
| `tools/ms43_declchk.py` | Check for inconsistent function return types across declarations |
| `tools/ms43_ci_stubs.py` | Generate ROM-free MS43 tables and assembly stubs |
| `tools/ms43_ci_check.py` | Check MS43 C function digests and source-only image hashes without a stock dump |

## Cleanup

| Command | What it does |
|---|---|
| `make clean` | Remove the compiler binaries, MS43 built images, and MS43 linker outputs and caches |
| `make distclean` | Also remove locally extracted MS42 and MS43 assembly, MS43 generated tables, and MS43 linker data |

Neither command removes stock dumps from `roms/`.

## Continuous integration

GitHub Actions ([.github/workflows/ci.yml](../.github/workflows/ci.yml)) checks
out the repository with its submodules and runs:

```bash
make -C src/c166cc check
python3 tools/ms43_mapchk.py
python3 tools/ms43_declchk.py
make ci-stubs

for v in 430037 430055 430056 430064 430066 430069 430070; do
  python3 tools/ms43_ci_check.py --version "$v" || break
done
```

Run the stub generator only in a separate checkout without `roms/`: both stub
generators refuse to run when they detect stock dumps, unless passed `--force`.
`make ci-stubs` generates the ROM-free stubs for both families. CI then checks
the MS43 digests. It does not run the MS42 matcher, which needs local stock dumps.

To verify MS42 or MS43 locally with stock dumps, follow the
[MS42](ms42.md#ms42-setup) or [MS43](ms43.md#ms43-setup) guide.

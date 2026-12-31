# openms4x

Matching C decompilation of Siemens MS43 engine-control firmware for the C167CR.
It supports **MS430037**, **MS430055**, **MS430056**, **MS430064**, **MS430066**, **MS430069**, and **MS430070**.

The C sources in `src/ms43/` and `src/ms43/boot/` are written so the included
C166 compiler (`src/c166cc`) produces bytes that match the stock firmware.

**This repository contains no stock firmware.** It has no binaries, calibration
maps, data tables, identification strings or stock C166 assembly. To build, you
provide your own legally obtained 512 KB stock dump. The version's extraction target (for example, `make ms430069-extract`) then
extracts the tables, ident strings and assembly from it locally.

## Status

The boot sector (`0x00000-0x0FFFF`, excluding the per-ECU area) and the whole
program area (`0x10000-0x6FFFF`) are built from source:

| Version | Functions matching stock |
|---|---|
| MS430037 | 1,358 / 1,358 |
| MS430055 | 1,378 / 1,378 |
| MS430056 | 1,380 / 1,380 |
| MS430064 | 1,384 / 1,384 |
| MS430066 | 1,418 / 1,418 |
| MS430069 | 1,420 / 1,420 |
| MS430070 | 1,382 / 1,382 |

Reference hashes are in `link/hashes.json` (hashes only).

## Flash layout

Layout as documented on [ms4x.net](https://www.ms4x.net/index.php?title=Siemens_MS43#Memory_Layout):

| Range | Part | Sources | Linker script |
|---|---|---|---|
| `0x00000-0x0FFFF` | Boot loader and identification | `src/ms43/boot` (+ local `boot/asm/`) | `link/boot.ld` |
| `0x10000-0x6FFFF` | Program | `src/ms43` (+ local `asm/`) | `link/ms430037.ld`, `link/ms430055.ld`, `link/ms430056.ld`, `link/ms430064.ld`, `link/ms430066.ld`, `link/ms430069.ld`, `link/ms430070.ld` |
| `0x70000-0x7FFFF` | Calibration | Layout and checksums only (`cal/layout/`) | `tools/ms43cal.py` |

The boot sources build all seven versions; only three loader routines differ
(`#if SW_VERSION`). The per-ECU area `0x03C40-0x03FD9` is reserved in
`link/boot.ld`, is never stored in the repository, and is left erased (`0xFF`)
by the default build.

## Setup

Requirements: a C compiler (`gcc` or `clang`), `make`, Python 3.

```bash
git clone https://github.com/libcg/openms4x.git
cd openms4x
git submodule update --init
```

Put your own 512 KB stock dump(s) in the gitignored `roms/` directory:

- `roms/MS430037.bin` for `make ms430037`
- `roms/MS430055.bin` for `make ms430055`
- `roms/MS430056.bin` for `make ms430056`
- `roms/MS430064.bin` for `make ms430064`
- `roms/MS430066.bin` for `make ms430066`
- `roms/MS430069.bin` for `make ms430069`
- `roms/MS430070.bin` for `make ms430070`

`make ms430069-extract` (or any version's `-extract` target) runs `tools/ms43_extract_tables.py` and
`tools/ms43_extract_asm.py`, which extract the constant tables, ident strings
and assembly-only routines into the gitignored `src/ms43/generated/`,
`src/ms43/asm/` and `src/ms43/boot/asm/`. `make` runs it automatically.

## Commands

| Command | What it does |
|---|---|
| `make` | Run every MS43 version (same as `make ms43`) |
| `make ms430037 ... make ms430070` | Build that MS43 version and byte-check it when its stock dump is present; without it, build and check with ROM-free stubs |
| `make ms43` | Run every MS43 version in parallel, oldest first in the target list |
| `make ms430037-extract` / `make ms43-extract` | Extract local tables, ident strings and assembly for one MS43 version / every MS43 version |
| `make ms430037-build` | Build `images/ms43_<ver>_{code,zerocal}.bin` for one MS43 version without the byte check |
| `make ms430037-check` | Byte-check one MS43 version against its stock dump |
| `make check` / `make ms43-check` | Byte-check every MS43 version against its stock dump |
| `make ci-stubs` / `make ms43-ci-stubs` | Generate ROM-free MS43 stubs in a separate checkout without stock dumps |
| `make ms43-link` | Relocatable link, hash check and relocatability tests |
| `make ms43-link-test` | Link-script, relocatability and address-map tests |
| `make ms43-test` | Calibration tests with synthetic data |
| `make ms43-merge DONOR=file.bin` | Merge a calibration (512 KB or 64 KB dump) into the build |
| `make ms43-carve` | Regenerate local `src/ms43/data/` from `roms/` |
| `make ms43-carve-check` | Check the local `src/ms43/data/` files and link all versions |
| `make clean` | Remove build outputs |
| `make distclean` | Also remove locally extracted files and `src/ms43/data/` |
| `make -C src/c166cc check` | Compiler test suite |

The link, calibration and carve tools (`ms43-link`, `ms43-link-test`, `ms43-carve`, `ms43-carve-check`, `ms43-merge`, `ms43-test`) use the version selected by `SW_VERSION` (default `430069`), for example `make SW_VERSION=430037 ms43-link`.

To read stock dumps from another directory, pass `IMAGES=/path/to/dir` to `make`.

`make ms43` prepares the shared local files once, then checks the versions together with `make -j`. `JOBS` sets that job count and defaults to the number of processors. A single `make ms430069` runs the build and the byte check at the same time.

`make` compiles each source file with its own `c166cc` process and combines the results. It runs jobs in parallel by default, up to the number of processors, and `make -jN` sets a different limit. Each file's output is kept under `link/obj/<SW_VERSION>/` and rebuilt only when that file, a header it includes, the address bindings, the per-file flags, the environment or the compiler changed, so a rerun with no changes compiles nothing.

Plain `make` runs every MS43 version. Use `make ms430037` through `make ms430070` to build and check a specific version, or its `-build` target to build without the byte check.

### Reference SHA-256 hashes

`make ms430069-build` (and each version's `-build` target) builds the source-only image (`MS43_DATA=0`, leaving per-ECU and `src/ms43/data/` regions erased as `0xFF`) and checks `images/ms43_<ver>_zerocal.bin` against `source_zerocal`.
`make ms43-link` includes local `src/ms43/data/` when present and checks against `stock_zerocal` (which leaves both per-ECU `0x03C40-0x03FD9` erased as `0xFF` and calibration `0x70000-0x7EFFF` zeroed, so it contains no per-vehicle bytes and matches any stock dump of that version).

| Version | Local dump | `source_zerocal` (`make ms<ver>-build`) | `stock_zerocal` (`make ms43-link` with local data) |
|---|---|---|---|
| MS430037 | `roms/MS430037.bin` | `170a9025f3d5a582e4860dcb926b3740b798d32d163b216b6caaabcc66be456d` | `fc2ad79233819aea99309ec9e6d5d4fac7d9f3bd76ac54e82ff0bfc1ceed7d89` |
| MS430055 | `roms/MS430055.bin` | `11b9fc0bd3a8acfe751eb4b8bb8cc7e0b86aa8c5daaf4eb033ee25738cd14a6a` | `a90474fe1c539911f1c6a03b6c7f8cbf3ebfa979432537a530116880946c044c` |
| MS430056 | `roms/MS430056.bin` | `a12a59556ba3949abebef20f82b14d07d02abdbc93fe82c6ba812c364257e947` | `3da983ae4a61d013fd5be86e2c98bf2af661c8f6a798a2f8e2145cd5b894e486` |
| MS430064 | `roms/MS430064.bin` | `424450d4b1fb274d4a3d98f4a03f78c7f2138dc7a6c0f1793fc006b4bdd51682` | `e6f7603cd30c6dd5ebfc587884bc54db024e7607d1689771f03e16f87211bf4b` |
| MS430066 | `roms/MS430066.bin` | `dd9f0dcab1c25a77a6c321420f0929a18f0860c81dd281c305456af9a9a2ee83` | `4ed95cd66370bde2099e0461fc051b3d6fb40e18d8cbde7d4bb63f481c3f117d` |
| MS430069 | `roms/MS430069.bin` | `a94b9b23e98a5605ac44554e1bd11f3ab33d0222c0b98845598ca64e3b08a53d` | `7eeb206d36af4df3f39e01787996f9bb4bca23dfe2609a693831ab7f475fb495` |
| MS430070 | `roms/MS430070.bin` | `452df3d5a799ccdff2dc6b6d8271f9e5802764d80a45d0079f7ab3e1b416d5e7` | `8494ef8048a0ad4f0e0f1dffd9e1d226299209033dff5d0410c160df01c33542` |

## Not included

- Stock firmware (`roms/`, `*.bin`) and build outputs (`images/`, `link/out/`).
- Locally extracted tables and ident strings (`src/ms43/generated/`), stock
  assembly (`src/ms43/asm/`, `src/ms43/boot/asm/`) and data files (`src/ms43/data/`).
- Per-ECU identification and immobilizer data (`0x03C40-0x03FD9`).
- Calibration definition files (`*.xdf`, logger XMLs), disassembly listings and
  third-party toolchains or documentation.

## Repository layout

| Path | Contents |
|---|---|
| `src/ms43/boot/` | Boot sector C sources; `boot/asm/` is extracted locally |
| `src/ms43/*.c`, `*.h` | Program sources by subsystem, and shared headers |
| `src/c166cc/` | Matching C166 compiler |
| `link/` | Linker scripts, extraction manifest (`tables_manifest.json`), hashes, 430037/430055/430056/430064/430066/430070 address maps |
| `link/asm_carve/` | Structural manifests (addresses, labels, symbolic operands only) for `make ms43-extract` |
| `link/carve/` | Layout lists for `make ms43-carve` |
| `tools/` | Extractors, image builder, linker, calibration merger, verification harness |
| `cal/layout/` | Calibration layout and checksum rules |
| `roms/` | Your local stock dumps (gitignored) |
| `docs/` | [Firmware architecture](docs/architecture.md), [compiler rules](docs/compiler-rules.md) |

Named functions and globals carry their 430069 address in a comment, e.g.
`void maf_diag(void) /* 430069: 0x3B518 */`. For `SW_VERSION=430037`, `SW_VERSION=430055`, `SW_VERSION=430056`, `SW_VERSION=430064`, `SW_VERSION=430066` and `SW_VERSION=430070`,
`c166cc` maps these addresses using the maps in `link/`.

## Third-party components

- **Assembler:** the linker uses `tools/c166.py` from the
  [therudywolf/MS4X](https://github.com/therudywolf/MS4X) submodule at
  `third-party/therudywolf-MS4X` (Apache-2.0, credit rudywolf). Documentation in
  that submodule is licensed CC BY-SA 4.0.
- **Names:** calibration and RAM symbol names follow public MS43 community
  naming conventions. No definition files or third-party descriptions are included.

## Disclaimer

This is an independent project. It is **not affiliated with, endorsed by or
sponsored by** BMW AG, Siemens AG, Continental AG or VDO. All trademarks, part
numbers and product names belong to their respective owners.

**Safety, emissions and warranty:** ECU firmware controls fuel delivery, ignition
timing, throttle and emissions systems. Flashing modified or experimental
firmware can cause engine or property damage and safety hazards, void the
manufacturer warranty, and violate emissions or road-legality laws. The software
is provided **"as is", without warranty of any kind**, express or implied. Use it
at your own risk and only in compliance with applicable laws.

## License

Apache License, Version 2.0; see [LICENSE](LICENSE) and [NOTICE](NOTICE). The
submodule `third-party/therudywolf-MS4X` is a separate project and keeps its own
licenses.

# openms4x

Matching C decompilation of Siemens **MS42** and **MS43** engine-control
firmware for the Infineon C167CR. The included [c166cc compiler](docs/c166cc.md)
builds the sources to reproduce the bytes of the stock firmware.

**This repository contains no stock firmware.** It does not include firmware
binaries, calibration maps, data tables, identification strings, or stock
assembly. Provide your own legally obtained 512 KB stock dumps; the extractors
generate the required local files on your machine.

## Supported versions

### MS42

| Version | Stock image | Command |
|---|---|---|
| 011025 | `roms/MS42011025.bin` | `make ms42011025` |
| 0110AB | `roms/MS420110AB.bin` | `make ms420110ab` |
| 0110AD | `roms/MS420110AD.bin` | `make ms420110ad` |
| 0110C6 | `roms/MS420110C6.bin` | `make ms420110c6` |

### MS43

| Version | Stock image | Command |
|---|---|---|
| 430037 | `roms/MS430037.bin` | `make ms430037` |
| 430055 | `roms/MS430055.bin` | `make ms430055` |
| 430056 | `roms/MS430056.bin` | `make ms430056` |
| 430064 | `roms/MS430064.bin` | `make ms430064` |
| 430066 | `roms/MS430066.bin` | `make ms430066` |
| 430069 | `roms/MS430069.bin` | `make ms430069` |
| 430070 | `roms/MS430070.bin` | `make ms430070` |

## Quick start

Requirements: Git, a C compiler (`gcc` or `clang`), `make`, and Python 3.

```bash
git clone --recurse-submodules https://github.com/libcg/openms4x.git
cd openms4x
```

Place your stock dumps in `roms/` as listed above.

```bash
# One MS42 version: extract and byte-check it
make ms42011025

# All MS42 versions
make ms42

# One MS43 version: build and byte-check it when its stock dump is present
make ms430037

# MS43: build and verify all seven versions, in parallel
make ms43

# Both families: run every MS42 and MS43 version
make

# Both families: byte-check every version
make check

# Compiler tests (no firmware required)
make -C src/c166cc check
```

`make` compiles each source file with its own `c166cc` process and combines the results. It runs jobs in parallel by default, up to the number of processors, and `make -jN` sets a different limit. Each file's output is kept under `link/obj/<SW_VERSION>/` and rebuilt only when that file, a header it includes, the address bindings, the per-file flags, the environment or the compiler changed, so a rerun with no changes compiles nothing.
## Documentation

- [MS42 firmware](docs/ms42.md): setup, MS42 commands, flash layout, and matching results
- [MS43 firmware](docs/ms43.md): setup, MS43 commands, flash layout, and matching results
  - [MS43 architecture](docs/architecture.md)
  - [MS43 symbol names](docs/symbol-names.md)
- [c166cc compiler](docs/c166cc.md): compiler profiles, options, and tests
  - [c166cc code-generation rules](docs/compiler-rules.md)
- [Tooling and CI](docs/tools.md): scripts, cleanup commands, and CI checks

## Third-party components

- **Assembler:** assembly extraction and linking use
  [therudywolf/MS4X](https://github.com/therudywolf/MS4X) by rudywolf, included as
  the `third-party/therudywolf-MS4X` submodule. Its code is licensed under
  Apache-2.0 and its documentation under CC BY-SA 4.0.
- **Names:** calibration and RAM symbol names follow public MS42/MS43 community
  naming conventions. No definition files or third-party descriptions are included.

## Disclaimer

This independent project is not affiliated with, endorsed by, or sponsored by
BMW AG, Siemens AG, Continental AG, or VDO. All trademarks, part numbers, and
product names belong to their respective owners.

**Safety, emissions, and warranty:** ECU firmware controls fuel delivery,
ignition timing, throttle, and emissions systems. Flashing modified or
experimental firmware can cause engine or property damage and safety hazards,
void the manufacturer warranty, and violate emissions or road-legality laws.
The software is provided **"as is", without warranty of any kind**, express or
implied. Use it at your own risk and only in compliance with applicable laws.

## License

[Apache License, Version 2.0](LICENSE); see also [NOTICE](NOTICE).

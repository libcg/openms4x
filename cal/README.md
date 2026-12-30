# Calibration tooling

The calibration tools wrap the source-built code region in a zero-calibration
image and merge a user-supplied calibration into it. They use only the Python 3
standard library and do not read a stock dump. Run them from the repository root.

## Commands

| Command | What it does |
|---|---|
| `make ms430069-build` | Build the images and check their hashes (430069) |
| `make ms43-merge DONOR=dump.bin` | Write `images/ms43_430069_merged.bin` = zero-cal image + calibration of DONOR |
| `make ms43-test` | Run `tools/test_cal.py` (synthetic donors, checksums, refusals, all versions) |
| `make ms430037-build` | Build the images and check their hashes (430037) |
| `make SW_VERSION=430037 ms43-merge DONOR=dump.bin` | Merge a calibration into 430037 |

The merge and test commands use `SW_VERSION` (default `430069`).

Add `MERGE_FLAGS=--fix-checksums` to fix donor checksums while merging.
Underlying tools: `tools/ms43_build.py`, `tools/ms43_merge_cal.py`
(`--check-only`, `--fix-checksums`, `--copy-tail`, `--force`, `--strict`),
library `tools/ms43cal.py`.

A complete local link that includes `src/ms43/data/` matches the published
`stock_zerocal` hash in `link/hashes.json`.

## Image layout

| Region | Range | In the build |
|---|---|---|
| Code | `0x00000-0x6FFFF` | Boot, program and trailer `0x6FDE0-0x6FFFF` (range tables, ident strings, marker `90 48 24 42`) |
| Calibration | `0x70000-0x7EFFF` (60 KiB) | Zeroed in the zero-cal image |
| Tail sector | `0x7F000-0x7FFFF` | Not calibration: `0xFF` plus marker `42 24 48 90` at `0x7FFF0`, kept as built |

Why the calibration is `0x70000-0x7EFFF`:

- Across stock 430069 images, only `0x70000-0x7EE09` differs.
- The firmware routine `cal_flash_write` (`0x63104`, `src/ms43/flash.c`) copies
  exactly `0x70000-0x7EFFF`.
- The calibration header names CRC ranges ending at `0x7EE17`.
- A 64 KB calibration read covers flash `0x70000-0x7FFFF`.

The ident strings (`0x6FFB2-0x6FFF3`) and range tables (`0x6FDAE-0x6FE1F`) are
part of the code region.

## Checksums

Implemented in `ms43cal.py`.

- **Calibration CRC16** at `0x73FE0` (u16 LE): CRC-16/ARC (polynomial `0xA001`,
  reflected), seeded with the u16 at `0x7000C` (`0x3936` for 430069,
  `0x3733` for 430037). Ranges come from the header (count at `0x73FE2`,
  `{u32 start, u32 end}` pairs at `0x73FE4`): `0x70000-0x72FFF` and
  `0x74000-0x7EE17` (430037: to `0x7E0CB`).
- **Monitor sum** at `0x72FFC` (u32 LE): `0xA5A5A5A5` plus the sum of u16 LE
  words over the two ranges in the code table at `0x6FDCE`:
  `0x712C6-0x71316` and `0x7EB94-0x7EE16` (430037: `0x711A0-0x711E2`,
  `0x7DE48-0x7E0CA`). Skipped when calibration byte `0x70E07 == 0xA5`.
  The monitor sum lies inside the CRC range, so fix it before the CRC.

Some stock calibrations carry a stale CRC16. The merge tool warns about this and
only fixes it with `--fix-checksums`.

## Merging a donor calibration

- Donor size `524288`: full dump. Size `65536`: calibration read of
  `0x70000-0x7FFFF`. Any other size is refused.
- Only `0x70000-0x7EFFF` is taken from the donor; the code region stays as built.
  For a full donor, a warning counts the code bytes that differ.
- The version ident (6 ASCII digits) at `0x70008` and `0x70042` must agree and
  match `SW_VERSION`, otherwise the donor is refused. `--force` overrides this
  with a warning.
- Marker or checksum problems are warnings; donor bytes change only with
  `--fix-checksums`.
- The tail sector `0x7F000-0x7FFFF` is copied only with `--copy-tail`.

## Per-version layout

`cal/layout/layout_<SW_VERSION>.json` holds all addresses and ranges.
`layout_430037.json` uses the same rules with different range ends and seed.

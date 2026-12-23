# Linking the MS43 code area

`make link` links the code area `0x00000-0x6FFFF` from source objects in the
order given by a linker script, checks the published SHA-256 in
`link/hashes.json`, and runs the relocatability tests. It does not read a stock
image.

- Boot sector `0x00000-0x0FFFF`: `src/ms43/boot` (C and `asm/*.asm`), always complete.
- Program: compiled C and assembly from `src/ms43/`; program data comes from
  the local data sources in `src/ms43/data/` (not in the repository).
- `SW_VERSION=430037` links 430037 (`link/ms430037.ld`, output under `link/out/430037/`).

## Commands

```
make link          # link + published-hash check + relocatability tests
make link-test     # same checks via tools/test_link.py, plus link-script tests
make carve         # regenerate local src/ms43/data/**/seg*.ds from roms/
make carve-check   # check the local data sources and link both versions
```

Direct calls: `python3 tools/ms43_link.py {link|verify|all|selftest} [--no-images]`
and `python3 tools/ms43_link.py boot --out FILE` (boot sector only).

Outputs (build output, not in the repository): `link/out/ms430069_code.bin`
(0x70000 bytes), a zero-cal 512 KB image under `link/out/images/`,
`link/reports/REPORT.md` and `link/reports/coverage.tsv|json`.
Use `make merge DONOR=` to produce a 512 KB image with a calibration.

## Linker scripts

Statement reference: `tools/ms43_ld.py`.

| File | Contents |
|---|---|
| `link/ms43.ld` | Shared: `memory flash 0x00000 0x70000`, `fill 0xFF`, `segment 0x10000` (no object crosses a 64 KB segment), pins and ROM check fixups |
| `link/ms430069.ld`, `link/ms430037.ld` | `include ms43.ld`, ROM check range symbols, link order |
| `link/boot.ld` | Boot sector, included first by both version scripts |

The link order is a list of names:

```
seg1.ds .. f_1171A          # objects of data source seg1.ds up to and including f_1171A
hw_init.c f_11896 asc0_init # compiled functions of hw_init.c, in this order
jumptables f_14324 f_19A86  # switch jump tables of these functions
align 0x10000               # pad with the fill byte to the next 64 KB boundary
```

- Functions use their source name where they have one. The `430069: 0x...`
  comment on the definition binds the name to its address symbol (`c166cc --binds`).
- The script lists no addresses or sizes. Sizes, labels and jump tables come
  from the compiled and assembled sources, data objects from the `.ds` files.
  An object's address is the sum of the sizes before it, plus `align` padding
  and the segment rule.
- `pin .vectors start` puts the vector table at `0x00000`. `pin .trailer end`
  makes the trailer end at the top of the code area (`0x6FFB2-0x6FFF3` are read
  directly by flash tools).
- A data object inside a compiled function is replaced by it, and its labels
  resolve into the function. A compiled routine nested in another is an alias.
- A data object that holds several contiguous functions is replaced by one line
  listing them all in address order, e.g.
  `ignition.c iga_ch3_delay_step f_5DA6A`. Split over two lines, it is refused
  (`overlaps compiled function(s)`).
- The linker refuses a script that leaves an object unplaced, places one twice
  or names an unknown one. A compiled or assembled function is placed only by
  its own line, not by a data object of the same name.
- `align` statements reproduce the erased-flash gaps of the original: program
  segments starting on a 64 KB boundary, and `0x4000` for the DPP1 page at
  `0x6C000`.

## Boot sector (`link/boot.ld`)

`section boot 0x00000 0x10000` and `section program 0x10000 0x70000` split the
code area as the flash does.

- `FILE.asm .. OBJECT` places objects of `src/ms43/boot/asm/FILE.asm`. This is
  the data-source language plus `.include`, `.equ`, `.bit`, `#if SW_VERSION`,
  expressions, `.be24`, `run=` (code that runs from RAM) and `@size:` /
  `@xsum:` words that the linker fills after placement.
- `org ADDR` pads with erased flash up to the next fixed start: boot code
  `0x00400`, ROM check table `0x03C24`, loader module `0x08000`, its routine
  table `0x0BDF8`, and its sum and start request at `0x0BFF8`.
- `reserve ecu_ident 922` is the per-ECU area `0x03C40-0x03FD9`. It is never
  built from source and is left erased. With local data present, `ecu_ident`
  from `src/ms43/data/boot_ecu.ds` fills it.
- The boot sector is laid out from its sources before linking, so it is placed
  the same with or without local data. Each compiled boot function's bind
  address and each boot object's `; 430069: 0x...` comment must match its
  laid-out address.
- Boot code refers to the program only through `.equ` names in `boot.inc`
  (program header `0x6ED00`, redirect table `0x6EE00`, `romchk_prog`).
  Boot address symbols in the program data sources resolve to the boot object
  that holds the address.
- `boot_crc` and `loader_sum` (32-bit word sum of `0x08000-0x0BFF7`) are
  always recomputed.
- The report and `make` print boot coverage: bytes built from source /
  (64 KB - erased - reserved).

## Objects and relocations

- A function is taken from source when it compiles or assembles to the expected
  size. Objects without source stay `0xFF`. The default link never copies stock bytes.
- Cross references are relocations (symbol + addend), re-encoded at the new
  address: `calls/jmps seg:off`, `callr/calla`, DPP1-window operands (page
  checked), `EXTP #page` groups (one page per group, checked) and jump-table words.
- `c166cc --units` adds `ANN` records for jump-table base immediates and
  `&object` immediates; `tools/ccunits.py` attaches them. The linker turns them
  into relocations. They do not change the emitted bytes (`C166CC_ANN=0` disables them).
  Call targets, flash data operands and DPP loads are recognized from the text.
- The compiler emits numbers based on 430069 addresses (`f_XXXXX` and the
  `/* 430069: 0x... */` comments). The linker maps them back to objects. These
  are identities, not placements.

## ROM checks

The range tables at the start of the trailer (`romchk_*_ranges`) use layout
symbols (`symbol __prg0_end end f_1FFF0 -1`). Three check values are
recomputed over the linked image:

| Value | Check | Stored in |
|---|---|---|
| `boot_crc` | CRC-16/ARC over the boot range | `romchk_boot` |
| `prog_crc` | CRC-16/ARC over the six program ranges | `romchk_prog` |
| `mon_sum` | `0xA5A5A5A5` + u16 word sum over two ranges | `.trailer` |

The test oracle recomputes them independently. Calibration checksums are
handled separately by `tools/ms43cal.py`.

## 430037 addresses

With `SW_VERSION=430037`, `c166cc` maps 430069 identities to 430037 addresses.

- `link/v37-derived.json`: code map derived from the two link layouts (objects
  with the same name in both versions, their nested aliases, and global labels
  in boot assembly). Regenerated by `tools/ms43_v37map.py`.
- `link/v37-addrs.json`: everything the link cannot derive: RAM and SFR layout,
  bit names, jump-table and address immediates, calibration, 430037-only
  functions (`native_code`), and code in data blocks without a 430069 name.
  Unchanged addresses are omitted.
- A 430037 target may have several 430069 keys only where `shared` in
  `link/v37-addrs.json` lists it with evidence (430037 keeps one object where
  430069 has two). `tools/ms43_mapchk.py`, run by `make link-test`, checks this.

Hardware SFRs, vectors and fixed RAM stay as address symbols (`i_`, `x_`, `v_`).

## Data sources

`src/ms43/data/seg1.ds`-`seg6.ds` (one per 64 KB segment; `data/430037/` for
430037) hold the program objects that are not compiled or assembly functions:
constant tables, strings, pointer tables, ident and trailer, fill, and code
objects not reached by the function walker. They are local and not in the repository.

- Format (`tools/ms43_ds.py`): `.obj NAME code|data CLASS legacy=0x...`,
  `.db .dw .dd .dp .far .ascii .asciz .fill`, labels and instructions.
  Addresses are symbolic (`@sym+k`, `calls @f_x`, `.dw @sym`, ...).
- A data object is used only if its `.ds` file is present. Without it, those
  regions stay `0xFF`.
- `boot_ecu.ds` holds the per-ECU boot area `ecu_ident` (`0x03C40-0x03FD9`, local stock comparison only; not generated by `make carve` and not needed for `make`).
- `make carve` runs `tools/ms43_carve.py`, which regenerates `seg1.ds`-`seg6.ds`
  (both versions) from the local dumps in `roms/` and the tracked layout lists
  `link/carve/<version>/segN.carve`. A list holds object headers, labels,
  directive kinds and counts, and symbolic operands, never byte values,
  instructions or strings.
- `make carve-check` regenerates into a temporary directory, requires the result
  to match the local files, and links both versions from it (`stock_zerocal` YES).
  `boot_ecu.ds` is not covered.

## Tests (`make link-test`)

- Padding before a function, in boot and program areas, before loader services
  and RAM routines (routine table and module sum follow), and before each kind
  of data object.
- Padding at five places across all segments, and inside the DPP1 window.
- Two neighbouring functions swapped in the link order.
- Negative controls: relocations off, fixups off, a dropped relocation, a
  jump-table word 2 bytes off, numeric immediates or DPP loads.
- ROM check values follow the layout; overflow detection; DPP page violations refused.
- A function left out, placed twice or unknown is refused.

The oracle decodes the source build and the linked image instruction by
instruction and checks every address operand against the source-build target
mapped through the object table. It does not read a stock image.

## Not relocated

Listed with counts in the report:

- Operands that are absolute hardware or RAM addresses (e.g. `calls 0x00:0xF980`).
- Address-like immediates that the compiler does not mark (candidates only).
- Boot identity DPP loads and RAM DPP pages.
- Undetected jump tables inside data-source code.
- DPP pages that are not 16 KB-aligned object starts.

## Files

Kept: `ms43.ld`, `ms430069.ld`, `ms430037.ld`, `boot.ld`, this README; locally
also `src/ms43/data/`. Rebuildable: `snap/`, `cache/`, `out/`, `reports/`.

# src/ms43/boot: boot sector 0x00000-0x0FFFF

The first 64 KB of the flash ([ms4x.net, Memory Layout](https://www.ms4x.net/index.php?title=Siemens_MS43#Memory_Layout))
holds the vectors, the boot services called by the program, the DS2 programming
code, the boot identification and the serial loader module at `0x08000`.
`link/boot.ld` sets the order. The sector is the same in 430069 and 430037
except for parts of the loader module (`#if SW_VERSION`).

The C units are compiled by c166cc with the boot sector options from `boot.h`
(see "Boot sector code generation" in [docs/compiler-rules.md](../../../docs/compiler-rules.md)).

| Unit | Contents |
|---|---|
| `ds2_boot.c` | DS2 boot services: identification, security access, memory read, programming, status, part numbers, dispatcher |
| `flash_rw.c` | Flash write/erase entry points, ROM check step, copying the flash routines to RAM |
| `boot_main.c` | Boot loop, timer T1 setup, identification copies and compatibility check, end markers |
| `flash_job.c` | Programming job: erase, page buffer writes, open/close/finish, identification block |
| `boot_start.c` | After reset: start the program or run the boot loop |
| `serial.c` | ASC0 receive/transmit of DS2 telegrams, baud rate, reply helpers, session timer |
| `loader_isr.c` | Loader timer T6 interrupt and three software-reset trap handlers |
| `loader_ssc.c` | Loader services for RAM blocks: SFR bit access, SSC setup, transfers |
| `boot_tables.c` | Typed C data (`c166cc --cdata`): `boot_services`, baud rates, flash sectors, ROM check table, identification, loader routine table and module sum |
| `loader_blocks.c` | Routines the loader copies to RAM (`0xE000`) and runs by number; compiled for that run address (`link/boot.ld` `run=0xE000`) |
| `boot.c`, `boot_rx.c`, `boot_checksum.c` | Serial loader module C code (`0x08040-0x083E7`) |
| `asm/*.asm` | Assembly-only boot code (below), extracted locally by `make ms43-extract` |

## Assembly

Five `asm/*.asm` files (2,332 bytes) hold code that cannot be expressed in C.
Every boot routine and table that can be written in C is in C.

| Object(s) | Address | Why assembly |
|---|---|---|
| `.vectors` | `0x00000` | Vector table of fixed `jmps` instructions |
| `flash_write_ram`, `flash_erase_ram` (flash.asm) | `0x01C04-0x01EAF` | Saves registers with `push`/`pop`, uses R1, polls flash DQ7 with `bcmp`; compiled code does none of this |
| `adc_supply_sample` | `0x02004` | Saves r5 with `push`/`pop` |
| `boot_reset` (reset.asm) | `0x02D06` | Reset entry: sets up the CPU and tests registers and RAM before a stack exists |
| `jump_far`, `read_far_long` (reset.asm) | `0x03040`, `0x03046` | Helpers outside the C calling convention |
| `boot_trap` (reset.asm) | `0x03054` | Trap stubs that run without a stack and end in `srst` |
| `loader_header`, `loader_services` (loader.asm) | `0x08000` | Module header and service jump table at fixed offsets |
| `loader_entry` (loader.asm) | `0x080F2` | Loader startup before any C can run |

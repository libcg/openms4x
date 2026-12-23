/* boot_tables.c - boot sector: the far entry points the program calls the boot code through and the constant
 * tables of the boot services (baud rates, flash sectors).  Typed C data; the linker relocates the addresses
 * (docs/compiler-rules.md, "Initialised data"). */
#include "ms43.h"
#include "boot.h"
#include "../generated/boot_tables_data.h"

/* ---- far entry points of the boot sector (0x00200): 36 far words, the program calls through them */
typedef void (*boot_entry)(void);
struct boot_service_table {
    boot_entry entry[16];               /* boot loop, ROM check step, flash erase and write, DS2 services */
    const far_uint8 *prog_count;        /* ECU identification: programming counters */
    uint32 unused_17[2];
    uint8 *poll_hook;                   /* the RAM hook the flash routines call while they wait (near address) */
    uint16 poll_hook_seg;
    const far_uint8 *prog_history;      /* ECU identification: programming history */
    uint32 unused_21[15];
};

extern _far void boot_main(void);
extern _far void romchk_step(void);
extern _far void flash_erase(void);
extern _far void flash_write(void);
extern _far void ds2_request_done(void);
extern _far void boot_service_none(void);
extern _far void ds2_svc_ident(void);
extern _far void ds2_svc_boot_ident(void);
extern _far void ds2_svc_read_memory(void);
extern _far void ds2_svc_program(void);
extern _far void ds2_svc_security(void);
extern _far void ds2_svc_flash_status(void);
extern _far void ds2_svc_part_numbers(void);
extern _far void ds2_svc_baud_rate(void);
extern uint8 ram_poll_hook[];

#define IDENT_PROG_HISTORY  0x294       /* offsets in ecu_ident */
#define IDENT_PROG_COUNT    0x2E8
#define UNUSED32            0xFFFFFFFFL

const struct boot_service_table boot_services = {   /* 430069: 0x00200; name inferred */
    {
        (boot_entry)boot_main,              /*  0  boot loop */
        (boot_entry)romchk_step,            /*  1 */
        (boot_entry)flash_erase,            /*  2 */
        (boot_entry)flash_write,            /*  3 */
        (boot_entry)ds2_request_done,       /*  4 */
        (boot_entry)boot_service_none,      /*  5  unused: returns */
        (boot_entry)ds2_svc_ident,          /*  6 */
        (boot_entry)ds2_svc_boot_ident,     /*  7 */
        (boot_entry)ds2_svc_read_memory,    /*  8 */
        (boot_entry)ds2_svc_program,        /*  9 */
        (boot_entry)ds2_svc_security,       /* 10 */
        (boot_entry)ds2_svc_flash_status,   /* 11 */
        (boot_entry)ds2_svc_part_numbers,   /* 12 */
        (boot_entry)ds2_svc_baud_rate,      /* 13 */
        (boot_entry)boot_service_none,      /* 14  unused: returns */
        (boot_entry)boot_service_none,      /* 15  unused: returns */
    },
    &ecu_ident + IDENT_PROG_COUNT,          /* 16 */
    { UNUSED32, UNUSED32 },                 /* 17, 18 */
    ram_poll_hook, 0,                       /* 19 */
    &ecu_ident + IDENT_PROG_HISTORY,        /* 20 */
    { UNUSED32, UNUSED32, UNUSED32, UNUSED32, UNUSED32, UNUSED32, UNUSED32, UNUSED32,
      UNUSED32, UNUSED32, UNUSED32, UNUSED32, UNUSED32, UNUSED32, UNUSED32 },
};

/* ---- baud rates of service 0x91 and the S0BG reload of each */
#define CPU_HZ          24000000L
#define BE24(b)         (uint8)((b) >> 16), (uint8)((b) >> 8), (uint8)(b)
#define S0BG_OF(b)      (uint8)(CPU_HZ / 32 / (b) - 1)

const far_uint8 boot_baud_rates[7 * 3] = {  /* 430069: 0x00290; 24-bit, high byte first; 0xFFFFFF ends the list */
    BE24(9600), BE24(19200), BE24(38400), BE24(50000), BE24(100000), BE24(125000), BE24(0xFFFFFFL),
};
const far_uint8 boot_baud_reload[7] = {     /* 430069: 0x002A5; 0xFF ends the list */
    S0BG_OF(9600), S0BG_OF(19200), S0BG_OF(38400), S0BG_OF(50000), S0BG_OF(100000), S0BG_OF(125000), 0xFF,
};

/* ---- the 64 KB flash sectors in erase order: program sectors through the 0x80000 mirror, then calibration */
#define FLASH_MIRROR    0x80000L
#define CAL_START       0x70000L
const far_uint32 boot_flash_sectors[7] = {  /* 430069: 0x002AC; name inferred */
    FLASH_MIRROR + 0x50000L, FLASH_MIRROR + 0x60000L, FLASH_MIRROR + 0x10000L, FLASH_MIRROR + 0x20000L,
    FLASH_MIRROR + 0x30000L, FLASH_MIRROR + 0x40000L, CAL_START,
};

/* ---- boot ROM check table and identification at the top of sector 0 (0x03C24..0x03FFF);
 * the 922-byte per-ECU area (0x03C40..0x03FD9) sits between boot_ident and boot_part_number
 * via `reserve ecu_ident 922` in link/boot.ld and is never built from this source. */
extern const uint8 __boot_start[], __boot_end[];
const struct romchk romchk_boot = {                         /* 430069: 0x03C24; CRC filled in by fixup boot_crc */
    0, 1, 0,
};
const struct romchk_range romchk_boot_range[1] = {          /* 430069: 0x03C28 */
    { (uint32)__boot_start, (uint32)__boot_end },
};

struct boot_ident_block {
    uint8 hw_code[2];                                       /* boot hardware code */
    uint8 variant;                                          /* boot variant (service 0x53) */
    uint8 revision;                                         /* boot revision (service 0x53) */
    uint8 sw_ref[12];                                       /* boot software reference */
};
const struct boot_ident_block boot_ident = {                /* 430069: 0x03C30; service 0x0D reports these bytes (name inferred) */
    GEN_boot_ident
};

struct boot_str12 { uint8 s[12]; };
const struct boot_str12 boot_part_number = {                /* 430069: 0x03FDA; boot sector part number (name inferred) */
    GEN_boot_part_number
};
const far_uint16 romchk_seed_boot = 0x2D2D;                 /* 430069: 0x03FE6; "--" seed of the boot ROM check */
const struct boot_str24 boot_sw_number = {                  /* 430069: 0x03FE8; boot software number, triplicated (name inferred) */
    GEN_boot_sw_number
};

/* ---- the loader routine table (0x0BDF8): boot_run_blocks looks up the requested routine here and copies its
 * RAM image (the routine and what follows it up to the next routine, link/boot.ld) to LOADER_RAM.  Entry 0 is
 * not used (the search starts at entry 1); a routine number of 0 ends the table.  Routines 62 and 67 run the
 * images of 61 and 66.  The length and word XOR sum of each image are filled in by the linker (_size, _xsum). */
struct blkent {                         /* as boot.c declares it (name inferred) */
    uint8 id;                           /* routine number (the request's ldr_rx[2]) */
    uint8 blk;                          /* block number: 0, each routine is one block */
    uint8 *src;                         /* where the RAM image is stored */
    uint16 len;                         /* image length in bytes */
    uint16 sum;                         /* XOR of the image words */
};
void ldr_asc0_baud_calc(void), ldr_part_number_read(void), ldr_cc13_pin_toggle(void), ldr_p36_pulse_adc_meas(void), ldr_pwm3_duty_set(void), ldr_pin_pulse_drive(void), ldr_dump_list_validate(void), ldr_cc13_pin_seq_play(void), ldr_adc_mux_read(void),
     ldr_adc_chan_read(void), ldr_pin_list_read(void), ldr_port_bytes_read(void), ldr_mem_wordsum_verify(void),
     ldr_mem_crc16_calc(void), ldr_ram_and_ssc_test(void), ldr_ssc_cc13_framed_toggle(void), ldr_ssc_wire_exchange(void), ldr_four_pin_pulse_ssc(void), ldr_capcom_pulse_meas(void),
     ldr_ssc_cmd4_exec(void), ldr_ssc_cmd1_exec(void), ldr_ssc_cmd2_exec(void), ldr_ssc_cmd3_exec(void),
     ldr_ssc_mem_read(void), ldr_can_msg_ram_test(void), ldr_can_loopback_test(void), ldr_ssc_full_mem_test(void),
     ldr_ssc_words_write(void), ldr_ssc_words_read(void), ldr_ssc_words_fill(void), ldr_mem_words_write(void),
     ldr_mem_words_read(void), ldr_flash_sector_erase(void), ldr_flash_ram_server(void), ldr_loader_ram_write(void), ldr_loader_ram_exec(void), ldr_flash_program(void),
     ldr_mem_mode_read(void), ldr_ports_and_ssc_init(void);
#if SW_VERSION == 430069
void ldr_p74_pulse_word_rx(void);
#endif

const struct blkent loader_block_table[] = {   /* 430069: 0x0BDF8 */
    { 0xFF, 0xFF, (uint8 *)0xFFFF, 0xFFFF, 0xFFFF },
    {   1, 0, (uint8 *)ldr_asc0_baud_calc, _size(ldr_asc0_baud_calc), _xsum(ldr_asc0_baud_calc) },
    {   2, 0, (uint8 *)ldr_part_number_read, _size(ldr_part_number_read), _xsum(ldr_part_number_read) },
    {   6, 0, (uint8 *)ldr_cc13_pin_toggle, _size(ldr_cc13_pin_toggle), _xsum(ldr_cc13_pin_toggle) },
    {  10, 0, (uint8 *)ldr_p36_pulse_adc_meas, _size(ldr_p36_pulse_adc_meas), _xsum(ldr_p36_pulse_adc_meas) },
    {  23, 0, (uint8 *)ldr_pwm3_duty_set, _size(ldr_pwm3_duty_set), _xsum(ldr_pwm3_duty_set) },
    {  32, 0, (uint8 *)ldr_pin_pulse_drive, _size(ldr_pin_pulse_drive), _xsum(ldr_pin_pulse_drive) },
    {  35, 0, (uint8 *)ldr_dump_list_validate, _size(ldr_dump_list_validate), _xsum(ldr_dump_list_validate) },
    {  36, 0, (uint8 *)ldr_cc13_pin_seq_play, _size(ldr_cc13_pin_seq_play), _xsum(ldr_cc13_pin_seq_play) },
#if SW_VERSION == 430069
    {  60, 0, (uint8 *)ldr_p74_pulse_word_rx, _size(ldr_p74_pulse_word_rx), _xsum(ldr_p74_pulse_word_rx) },
#endif
    {  61, 0, (uint8 *)ldr_adc_mux_read, _size(ldr_adc_mux_read), _xsum(ldr_adc_mux_read) },
    {  62, 0, (uint8 *)ldr_adc_mux_read, _size(ldr_adc_mux_read), _xsum(ldr_adc_mux_read) },
    {  66, 0, (uint8 *)ldr_adc_chan_read, _size(ldr_adc_chan_read), _xsum(ldr_adc_chan_read) },
    {  67, 0, (uint8 *)ldr_adc_chan_read, _size(ldr_adc_chan_read), _xsum(ldr_adc_chan_read) },
    {  68, 0, (uint8 *)ldr_pin_list_read, _size(ldr_pin_list_read), _xsum(ldr_pin_list_read) },
    {  70, 0, (uint8 *)ldr_port_bytes_read, _size(ldr_port_bytes_read), _xsum(ldr_port_bytes_read) },
    {  74, 0, (uint8 *)ldr_mem_wordsum_verify, _size(ldr_mem_wordsum_verify), _xsum(ldr_mem_wordsum_verify) },
    {  75, 0, (uint8 *)ldr_mem_crc16_calc, _size(ldr_mem_crc16_calc), _xsum(ldr_mem_crc16_calc) },
    {  76, 0, (uint8 *)ldr_ram_and_ssc_test, _size(ldr_ram_and_ssc_test), _xsum(ldr_ram_and_ssc_test) },
    {  77, 0, (uint8 *)ldr_ssc_cc13_framed_toggle, _size(ldr_ssc_cc13_framed_toggle), _xsum(ldr_ssc_cc13_framed_toggle) },
    {  78, 0, (uint8 *)ldr_ssc_wire_exchange, _size(ldr_ssc_wire_exchange), _xsum(ldr_ssc_wire_exchange) },
    {  79, 0, (uint8 *)ldr_four_pin_pulse_ssc, _size(ldr_four_pin_pulse_ssc), _xsum(ldr_four_pin_pulse_ssc) },
    {  83, 0, (uint8 *)ldr_capcom_pulse_meas, _size(ldr_capcom_pulse_meas), _xsum(ldr_capcom_pulse_meas) },
    {  90, 0, (uint8 *)ldr_ssc_cmd4_exec, _size(ldr_ssc_cmd4_exec), _xsum(ldr_ssc_cmd4_exec) },
    {  91, 0, (uint8 *)ldr_ssc_cmd1_exec, _size(ldr_ssc_cmd1_exec), _xsum(ldr_ssc_cmd1_exec) },
    {  92, 0, (uint8 *)ldr_ssc_cmd2_exec, _size(ldr_ssc_cmd2_exec), _xsum(ldr_ssc_cmd2_exec) },
    {  93, 0, (uint8 *)ldr_ssc_cmd3_exec, _size(ldr_ssc_cmd3_exec), _xsum(ldr_ssc_cmd3_exec) },
    {  94, 0, (uint8 *)ldr_ssc_mem_read, _size(ldr_ssc_mem_read), _xsum(ldr_ssc_mem_read) },
    {  98, 0, (uint8 *)ldr_can_msg_ram_test, _size(ldr_can_msg_ram_test), _xsum(ldr_can_msg_ram_test) },
    {  99, 0, (uint8 *)ldr_can_loopback_test, _size(ldr_can_loopback_test), _xsum(ldr_can_loopback_test) },
    { 102, 0, (uint8 *)ldr_ssc_full_mem_test, _size(ldr_ssc_full_mem_test), _xsum(ldr_ssc_full_mem_test) },
    { 104, 0, (uint8 *)ldr_ssc_words_write, _size(ldr_ssc_words_write), _xsum(ldr_ssc_words_write) },
    { 105, 0, (uint8 *)ldr_ssc_words_read, _size(ldr_ssc_words_read), _xsum(ldr_ssc_words_read) },
    { 106, 0, (uint8 *)ldr_ssc_words_fill, _size(ldr_ssc_words_fill), _xsum(ldr_ssc_words_fill) },
    { 112, 0, (uint8 *)ldr_mem_words_write, _size(ldr_mem_words_write), _xsum(ldr_mem_words_write) },
    { 113, 0, (uint8 *)ldr_mem_words_read, _size(ldr_mem_words_read), _xsum(ldr_mem_words_read) },
    { 115, 0, (uint8 *)ldr_flash_sector_erase, _size(ldr_flash_sector_erase), _xsum(ldr_flash_sector_erase) },
    { 117, 0, (uint8 *)ldr_flash_ram_server, _size(ldr_flash_ram_server), _xsum(ldr_flash_ram_server) },
    { 120, 0, (uint8 *)ldr_loader_ram_write, _size(ldr_loader_ram_write), _xsum(ldr_loader_ram_write) },
    { 121, 0, (uint8 *)ldr_loader_ram_exec, _size(ldr_loader_ram_exec), _xsum(ldr_loader_ram_exec) },
    { 122, 0, (uint8 *)ldr_flash_program, _size(ldr_flash_program), _xsum(ldr_flash_program) },
    { 123, 0, (uint8 *)ldr_mem_mode_read, _size(ldr_mem_mode_read), _xsum(ldr_mem_mode_read) },
    { 127, 0, (uint8 *)ldr_ports_and_ssc_init, _size(ldr_ports_and_ssc_init), _xsum(ldr_ports_and_ssc_init) },
};
const uint8 loader_block_table_end = 0;              /* 430069: 0x0BF50; the routine number 0 that ends the table */

/* ---- module sum and start request at the end of the loader module's 16 KB page (0x0BFF8..0x0BFFF) */
const far_uint32 loader_sum = 0;                     /* 430069: 0x0BFF8; word sum filled in by fixup loader_sum (name inferred) */
const far_uint16 loader_request[2] = {               /* 430069: 0x0BFFC; LOADER_TAG_1, LOADER_TAG_2 start the loader (name inferred) */
    0, 0,
};

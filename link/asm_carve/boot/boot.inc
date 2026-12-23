; boot.inc - names shared by the boot sector sources (src/ms43/boot/asm/*.asm)

; ---- hardware and flash layout
.equ CPU_HZ, 24000000            ; CPU clock (the S0BG reload values follow from it)
.equ FLASH_START, 0x00000        ; flash at segment 0 (the boot sector)
.equ FLASH_MIRROR, 0x80000       ; the same flash seen through the upper mirror (program code runs there)
.equ CAL_START, 0x70000          ; calibration sector

; ---- the program sector, as the boot code sees it (fixed addresses the program provides)
.equ PROG_HDR, 0x6ED00           ; program header: RAM test words, entry and identification pointers
.equ PROG_RAMTEST_1, 0x6ED00     ; RAM test pattern words supplied by the program
.equ PROG_RAMTEST_2, 0x6ED02
.equ PROG_RAMTEST_3, 0x6ED04
.equ PROG_ENTRY, 0x6ED06         ; far pointer: program start address
.equ PROG_IDENT, 0x6ED46         ; far pointer: program identification
.equ CAL_IDENT, 0x6ED5E          ; far pointer: calibration identification
.equ CAL_IDENT_HI, 0x6ED60
.equ PROG_VECTORS, 0x6EE00       ; the program's copy of the vector table: boot vectors jump to the same offset there
.equ PROG_ROMCHK, 0x6FDE0        ; the program's ROM check table (romchk_prog)
.equ PROG_TAIL, 0x6FFB0          ; identification block at the top of the program sector
.equ PROG_DATA_PAGE, 0x6C000     ; the program's DPP1 data page

; ---- ECU identification (ecu_ident, a reserved area of link/boot.ld): offsets of the fields the boot code reads
.equ IDENT_PROG_HISTORY, 0x294   ; programming history records
.equ IDENT_PROG_COUNT, 0x2E8     ; programming counters
.equ IDENT_REPORT_WORD, 0x31C    ; four bytes ds2_reply_word reports (name inferred)
.equ IDENT_ACCESS_CODE, 0x320    ; four bytes service 0x90 accepts as the key (name inferred)
.equ IDENT_SERIAL, 0x34C         ; eight bytes service 0x00 reports after the identification (name inferred)
.equ IDENT_KEY_BASE, 0x350       ; four bytes added to the seed of service 0x90 (name inferred)
.equ IDENT_INFO_A, 0x358         ; two bytes reported by service 0x00 and mixed into the key (name inferred)
.equ IDENT_INFO_B, 0x35C         ; two bytes reported by service 0x00 and mixed into the key (name inferred)

; ---- serial loader module
.equ LOADER_TAG_1, 0xA55A        ; module tag at the start of the module and in its start request
.equ LOADER_TAG_2, 0xC956
.equ LOADER_REQUEST, 0x3FFC      ; offset of the start request (loader_request) in the module's 16 KB page
.equ LOADER_RAM, 0xE000          ; the loader routines run here (copied by boot_run_blocks)

; ---- RAM
.equ LDR_RX_BUF, 0xF600       ; loader: request telegram (length byte first)
.equ diag_session_timer, 0xF632 ; session timeout counter (main-loop ticks / 200)
.equ diag_session, 0xF6B0     ; diagnostic session state: 1 started, 2 running, 4 timed out
.equ diag_mode, 0xF6B1        ; diagnostic mode (0x20 = programming unlocked)
.equ DS2_RX, 0xF6CD           ; received request telegram: address byte
.equ DS2_RX_LEN, 0xF6CE       ; received request: telegram length
.equ DS2_RX_CMD, 0xF6CF       ; received request: service code
.equ DS2_RX_DATA, 0xF6D0      ; received request: first data byte
.equ LDR_TX_BUF, 0xF700       ; loader: reply telegram (length byte first)
.equ LDR_STATUS, 0xF702       ; loader: reply status (0xA0 accepted, 0xB0-0xB6 errors)
.equ DS2_TX, 0xF74D           ; reply telegram: address byte
.equ DS2_TX_LEN, 0xF74E       ; reply telegram: length
.equ DS2_TX_STATUS, 0xF74F    ; reply telegram: status (DS2_ACK ...)
.equ DS2_TX_DATA, 0xF750      ; reply telegram: first data byte
.equ ds2_cmd, 0xF7CD          ; service code of the request being handled
.equ ldr_hook, 0xF800         ; loader: routine boot_run_blocks calls before the next routine
.equ ldr_cc13_hook, 0xF802    ; loader: routine boot_cc13_isr calls
.equ ldr_baud_reload, 0xF804  ; loader: S0BG reload of the selected baud rate
.equ flash_status, 0xF8F4     ; flash job status flags (service 0x0A)
.equ ds2_rx_timer, 0xF902     ; inter-byte timer of the request
.equ RAM_FB3E, 0xFB3E           ; RAM word the service table publishes

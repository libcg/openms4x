/* ds2_boot.c - boot sector: DS2 diagnostic services (identification, security access, memory read,
 * flash programming) and their dispatcher */
#include "ms43.h"
#include "boot.h"


extern _far void asc0_reset(void);              /* 430069: 0x01304 */
extern _far void ds2_reply_zero(void);          /* 430069: 0x01384 */
extern _far void ds2_reply_word(void);          /* 430069: 0x01398 */
extern _far void diag_session_start(void);      /* 430069: 0x013D8 */
extern _far void ds2_svc_baud_rate(void);       /* 430069: 0x01250 */
_far void ds2_svc_ident(void); /* 430069: 0x006C8 */
_far void ds2_svc_boot_ident(void); /* 430069: 0x0086A */
_far void ds2_svc_read_memory(void); /* 430069: 0x0095C */
_far void ds2_svc_program(void); /* 430069: 0x00A88 */
_far void ds2_svc_flash_status(void); /* 430069: 0x00EA8 */
_far void ds2_svc_part_numbers(void); /* 430069: 0x00F3A */

/* ASC0: 9600 baud, 8 data bits, receiver on; the TxD pin P3.10 is a push-pull output */
_far void boot_asc0_init(void) /* 430069: 0x00400; name inferred */
{
    S0BG = 0x004D;
    S0CON = 0x80F7;
    S0TIC = 0x0039;
    S0TIC = 0x0017;
    S0TIC = 0x000E;
    P3_TXD0 = 1;
    ODP3_TXD0 = 0;
    DP3_TXD0 = 1;
    asc0_reset();
    ds2_link_flag4 = 0;
}

_far void boot_reply_rejected(void) /* 430069: 0x00424; name inferred */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_REJECTED;
}

_far void boot_reply_param_err(void) /* 430069: 0x00434; name inferred */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_PARAM_ERR;
}

_far void boot_reply_nak(void) /* 430069: 0x00444; name inferred */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_NAK;
}

_far void boot_reply_ack(void) /* 430069: 0x00450; name inferred */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_ACK;
}

_far void boot_reply_busy(void) /* 430069: 0x00460; name inferred */
{
    DS2_REPLY.len = DS2_LEN(0);
    DS2_REPLY.status = DS2_BUSY;
}

/* service 0x90: security access.  "BMW" plus a seed position answers with the identification
 * telegram (the seed); the key is four reply bytes from that position plus ecu_key_base and the
 * ecu_info bytes.  0xFC is the access-code variant.  Two failures lock the service. */
_far void ds2_svc_security(void) /* 430069: 0x00470; name inferred */
{
    uint8 *p;
    uint8 i;
    if (sec_failures < SECURITY_TRIES) {
    switch (diag_mode) {
    case DIAG_MODE_DEFAULT:
        if (ds2_request.data[0] == 'B' && ds2_request.data[1] == 'M' && ds2_request.data[2] == 'W') {
            diag_mode = DIAG_MODE_SEED;
            sec_seed_pos = ds2_request.data[3];
            ds2_svc_ident();
            ds2_reply_due = 1;
            ds2_svc_pending = 1;
            ds2_reply_delay = 5;
        } else if (ds2_request.data[0] == 0xFC) {
            diag_mode = DIAG_MODE_CODE;
            ds2_reply_word();
            ds2_reply_due = 1;
            ds2_svc_pending = 1;
            ds2_reply_delay = 5;
        } else {
            diag_session_start();
            boot_reply_rejected();
        }
        break;
    case DIAG_MODE_SEED:
        if (ds2_request.status == 0x90) {
            sec_seed_pos = sec_seed_pos % DS2_REPLY.len;
            p = ds2_reply_buf + sec_seed_pos;
            for (i = 0; i < 4; i++) {
                sec_key[i] = *p;
                p++;
                if (p >= &ds2_reply_buf[DS2_REPLY.len])
                    p = ds2_reply_buf;
            }
            sec_key[0] += ecu_info_b[0] + ecu_key_base[0];
            sec_key[1] += ecu_info_b[1] + ecu_key_base[1];
            sec_key[2] += ecu_info_a[0] + ecu_key_base[2];
            sec_key[3] += ecu_info_a[1] + ecu_key_base[3];
            if (ds2_request.data[0] == sec_key[0] && ds2_request.data[1] == sec_key[1] &&
                ds2_request.data[2] == sec_key[2] && ds2_request.data[3] == sec_key[3]) {
                diag_mode = DIAG_MODE_KEY_OK;
                ds2_reply_zero();
            } else {
                sec_failures++;
                diag_session_start();
                boot_reply_param_err();
            }
        } else {
            diag_session_start();
            boot_reply_rejected();
        }
        ds2_reply_due = 1;
        ds2_svc_pending = 0;
        ds2_reply_delay = 1;
        break;
    case DIAG_MODE_CODE:
        if (ds2_request.status == 0x90) {
            if (ds2_request.data[0] == ecu_access_code[0] && ds2_request.data[1] == ecu_access_code[1] &&
                ds2_request.data[2] == ecu_access_code[2] && ds2_request.data[3] == ecu_access_code[3]) {
                diag_mode = DIAG_MODE_CODE_OK;
                ds2_reply_zero();
            } else {
                sec_failures++;
                diag_session_start();
                boot_reply_param_err();
            }
        } else {
            diag_session_start();
            boot_reply_rejected();
        }
        ds2_reply_due = 1;
        ds2_svc_pending = 0;
        ds2_reply_delay = 1;
        break;
    case DIAG_MODE_KEY_OK:
        if (ds2_request.data[0] == 'B' && ds2_request.data[1] == 'M' && ds2_request.data[2] == 'W') {
            ds2_reply_zero();
        } else {
            diag_session_start();
            boot_reply_rejected();
        }
        break;
    case DIAG_MODE_CODE_OK:
        if (ds2_request.data[0] == 0xFC) {
            ds2_reply_zero();
        } else {
            diag_session_start();
            boot_reply_rejected();
        }
        break;
    }
    } else {
        boot_reply_rejected();
    }
}

/* run the handler of the service in ds2_cmd */
_far void ds2_dispatch(void) /* 430069: 0x01060; name inferred */
{
    switch (ds2_cmd) {
    case 0x07:
        ds2_svc_program();
        break;
    case 0x06:
        ds2_svc_read_memory();
        break;
    case 0x00:
        ds2_svc_ident();
        break;
    case 0x0A:
        ds2_svc_flash_status();
        break;
    case 0x0D:
        ds2_svc_boot_ident();
        break;
    case 0x53:
        if (ds2_request.data[0] == 0xF0 || ds2_request.data[0] == 0xFC)
            ds2_svc_part_numbers();
        else
            boot_reply_param_err();
        break;
    case 0x90:
        if (diag_session == SESSION_TIMED_OUT) {
            if (ds2_rx_done && ds2_rx_timer >= 0x1E) {
                ds2_svc_security();
            } else {
                ds2_reply_due = 0;
                ds2_svc_pending = 1;
                ds2_reply_delay = 5;
            }
        } else {
            boot_reply_busy();
        }
        break;
    case 0x91:
        ds2_svc_baud_rate();
        break;
    default:
        boot_reply_nak();
        break;
    }
}

extern _far void ds2_reply_addr24(uint32 addr, uint8 offset); /* 430069: 0x0132E */

/* service 0x00: ECU identification.  The part number, hardware index and program identification
 * come from the program header when the program is valid, else from the fixed identification. */
_far void ds2_svc_ident(void) /* 430069: 0x006C8; name inferred */
{
    uint8 i;
    uint8 prog_valid;
    const huge_uint8 *src;

    if (boot_prog_marker_state() == 1)
        prog_valid = 0xFF;
    else
        prog_valid = 0;
    DS2_REPLY.addr = DS2_ADDR_ECU;
    DS2_REPLY.len = DS2_LEN(42);
    DS2_REPLY.status = DS2_ACK;
    for (i = 0; i < 42; i++)
        DS2_REPLY.data[i] = 0xFF;

    if (prog_valid != 0 && (uint32)prog_header.part_number != PROG_NONE)
        src = prog_header.part_number;
    else
        src = ident_block_address() + 12;
    for (i = 0; i < 7; i++)
        DS2_REPLY.data[i] = src[(uint32)i];

    if (prog_valid != 0 && (uint32)prog_header.hw_index != PROG_NONE) {
        DS2_REPLY.data[7] = prog_header.hw_index[0];
        DS2_REPLY.data[8] = prog_header.hw_index[1];
    }
    DS2_REPLY.data[9] = boot_sw_ref[0];
    DS2_REPLY.data[10] = boot_sw_ref[1];
    DS2_REPLY.data[15] = ecu_info_b[0];
    DS2_REPLY.data[16] = ecu_info_b[1];
    DS2_REPLY.data[17] = ecu_info_a[0];
    DS2_REPLY.data[18] = ecu_info_a[1];
    for (i = 0; i < 10; i++)
        DS2_REPLY.data[i + 19] = boot_sw_ref[i + 2];

    if (prog_valid != 0 && (uint32)prog_header.ident != PROG_NONE)
        src = prog_header.ident + 8;
    else
        src = ident_block_address() + 8;
    for (i = 0; i < 4; i++)
        DS2_REPLY.data[i + 29] = src[(uint32)i];
    DS2_REPLY.data[33] = 0;
    for (i = 0; i < 8; i++)
        DS2_REPLY.data[i + 34] = ecu_serial[i];
}

/* service 0x0D: the 24-bit addresses of the boot, program and calibration identification records */
_far void ds2_svc_boot_ident(void) /* 430069: 0x0086A; name inferred */
{
    uint8 i;

    DS2_REPLY.len = DS2_LEN(72);
    DS2_REPLY.status = DS2_ACK;
    for (i = 0; i < 72; i++)
        DS2_REPLY.data[i] = 0xFF;
    ds2_reply_addr24((uint32)&boot_variant, 0);
    ds2_reply_addr24((uint32)ident_block_address(), 48);
    ds2_reply_addr24((uint32)&boot_hw_code[0], 51);
    ds2_reply_addr24((uint32)&boot_sw_number, 54);
    if (boot_prog_marker_state() == 1) {
        if ((uint32)prog_header.ident != PROG_NONE)
            ds2_reply_addr24((uint32)prog_header.ident, 57);
        else
            ds2_reply_addr24(PROG_TAIL_IDENT_ADDR, 57);
    } else {
        ds2_reply_addr24(PROG_TAIL_IDENT_ADDR, 57);
    }
    ds2_reply_addr24((uint32)&ecu_ident, 60);
    ds2_reply_addr24((uint32)&boot_hw_code[1], 63);
    ds2_reply_addr24((uint32)ecu_info_a, 66);
    ds2_reply_addr24((uint32)boot_baud_rates, 69);
}

/* service 0x0A: which areas still fail their checksum; busy while a check is pending */
_far void ds2_svc_flash_status(void) /* 430069: 0x00EA8; name inferred */
{
    if (flash_job_area == 0) {
        if ((flash_status & (FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_DONE)) == 0)
            flash_status |= FLASH_ST_CAL_REQUEST;
        if ((flash_status & (FLASH_ST_PROG_RUNNING | FLASH_ST_PROG_DONE)) == 0)
            flash_status |= FLASH_ST_PROG_REQUEST;
        if ((flash_status & (FLASH_ST_BOOT_RUNNING | FLASH_ST_BOOT_DONE)) == 0)
            flash_status |= FLASH_ST_BOOT_REQUEST;
        if ((flash_status & FLASH_ST_BUSY) != 0) {
            boot_reply_busy();
        } else {
            DS2_REPLY.len = DS2_LEN(1);
            DS2_REPLY.status = DS2_ACK;
            DS2_REPLY.data[0] = 0;
            if ((flash_status & FLASH_ST_BOOT_OK) == 0)
                DS2_REPLY.data[0] |= 1;
            if ((flash_status & FLASH_ST_PROG_OK) == 0)
                DS2_REPLY.data[0] |= 2;
            if ((flash_status & FLASH_ST_CAL_OK) == 0)
                DS2_REPLY.data[0] |= 4;
        }
    } else {
        boot_reply_rejected();
    }
}

/* service 0x06: read up to 123 bytes of memory from a 24-bit address below 0xF0000.  The bytes are
 * read through data page 0, which follows the address across page boundaries; the ECU identification
 * keys (0x3F00-0x3F63) and the external pages read back as 0xFF. */
#define READ_MEMORY_MAX     124         /* the count must be below this */
#define READ_MEMORY_END     0x000EFFFFL /* highest address that can be read */
#define READ_LAST_PAGE      0x3B        /* reading stops at the end of page 0x3B (0xEFFFF) */
#define READ_HIDDEN_START   0x3F00      /* page 0 offsets that read back as 0xFF */
#define READ_HIDDEN_END     0x3F63

_far void ds2_svc_read_memory(void) /* 430069: 0x0095C; name inferred */
{
    uint8 *dst;
    const uint8 *src;
    uint16 saved_dpp0;
    uint8 left;

    if (ds2_request.data[0] == 0) {
        BYTE(reply_addr, 0) = ds2_request.data[3];
        BYTE(reply_addr, 1) = ds2_request.data[2];
        BYTE(reply_addr, 2) = ds2_request.data[1];
        BYTE(reply_addr, 3) = 0;
        if (reply_addr <= READ_MEMORY_END && ds2_request.data[4] > 0 && (int)ds2_request.data[4] < READ_MEMORY_MAX) {
            saved_dpp0 = DPP0;
            DPP0 = ((uint16)ds2_request.data[1] << 2) | ((ds2_request.data[2] & 0xC0) >> 6);
            dst = DS2_REPLY.data;
            src = (const uint8 *)((uint16)reply_addr & PAGE_OFFSET_MASK);
            for (left = ds2_request.data[4]; left > 0; left--) {
                if ((DPP0 == 0 && (uint16)src >= READ_HIDDEN_START && (uint16)src <= READ_HIDDEN_END) ||
                    (DPP0 >= 0x04 && DPP0 <= 0x0F) || (DPP0 >= 0x11 && DPP0 <= 0x13) ||
                    (DPP0 >= 0x20 && DPP0 <= 0x23)) {
                    *dst++ = 0xFF;
                    src++;
                } else {
                    *dst++ = *src++;
                }
                if ((uint16)src > PAGE_OFFSET_MASK) {
                    src = 0;
                    if (DPP0 == READ_LAST_PAGE) {
                        left--;
                        break;
                    }
                    DPP0 += 1;
                }
            }
            DPP0 = saved_dpp0;
            DS2_REPLY.len = ds2_request.data[4] + DS2_LEN(0) - left;
            DS2_REPLY.status = DS2_ACK;
        } else {
            boot_reply_param_err();
        }
    } else {
        boot_reply_param_err();
    }
}

extern _far uint8 checksum_region(void);        /* 430069: 0x0203E */

/* service 0x53: part numbers.  Sub-function 0x00 reports the boot sector numbers, 0xF0 (after the
 * access code) the program and calibration numbers, 0xFC (after the access code) checks the flash and
 * restarts the ECU. */
_far void ds2_svc_part_numbers(void) /* 430069: 0x00F3A; name inferred */
{
    switch (ds2_request.data[0]) {
    case 0x00:
        ds2_reply_addr24((uint32)&ecu_number_a, 3);
        ds2_reply_addr24((uint32)&ecu_number_b, 9);
        ds2_reply_addr24((uint32)&ecu_number_c, 15);
        ds2_reply_addr24((uint32)ecu_info_b, 21);
        ds2_reply_addr24((uint32)ecu_info_a, 24);
        ds2_reply_addr24((uint32)&boot_sw_ref[2], 27);
        ds2_reply_addr24((uint32)ecu_serial, 36);
        DS2_REPLY.data[45] = boot_variant;
        DS2_REPLY.data[46] = boot_revision;
        break;
    case 0xF0:
        if (diag_mode == DIAG_MODE_CODE_OK) {
            DS2_REPLY.len = DS2_LEN(6);
            DS2_REPLY.status = DS2_ACK;
            if (boot_prog_marker_state() == 1) {
                ds2_reply_addr24((uint32)(prog_header.ident - PROG_IDENT_NUMBERS), 0);
                ds2_reply_addr24((uint32)(prog_header.cal_ident + CAL_IDENT_NUMBERS), 3);
            } else {
                ds2_reply_addr24(PROG_TAIL_NUMBERS_ADDR, 0);
                ds2_reply_addr24(CAL_NUMBERS_ADDR, 3);
            }
        } else {
            boot_reply_rejected();
        }
        break;
    case 0xFC:
        if (diag_mode == DIAG_MODE_CODE_OK) {
            checksum_region();
            _srst();
        } else {
            boot_reply_rejected();
        }
        break;
    default:
        boot_reply_param_err();
        break;
    }
}


/* service 0x07: programming.  After the key (diag_mode KEY_OK) sub-function 0x06 erases and writes,
 * 0x02 writes the boot identification or continues a write, 0x0F ends the job and checks the areas.
 * After the access code only sub-function 0x00 is accepted: it writes a RAM window. */
_far void ds2_svc_program(void) /* 430069: 0x00A88; name inferred */
{
    uint16 n;
    uint8 *dst;
    const uint8 *src;

    BYTE(job_addr, 0) = ds2_request.data[3];
    BYTE(job_addr, 1) = ds2_request.data[2];
    BYTE(job_addr, 2) = ds2_request.data[1];
    BYTE(job_addr, 3) = 0;
    prog_result = PROG_OK;
    DS2_REPLY.status = DS2_ACK;
    job_len = ds2_request.data[4];
    if (diag_mode == DIAG_MODE_KEY_OK || diag_mode == DIAG_MODE_CODE_OK) {
        if ((int)ds2_request.data[4] < PROG_BLOCK_MAX) {
            if (diag_mode == DIAG_MODE_KEY_OK) {
                switch (ds2_request.data[0]) {
                case 0x06:
                    if (flash_job_area == 0) {
                        flash_request_check(job_addr, job_len);
                        if (flash_region & REGION_PROG)
                            n = flash_area_erase(1);
                        else if (flash_region & REGION_CAL)
                            n = flash_area_erase(0);
                        else
                            DS2_REPLY.status = DS2_PARAM_ERR;
                        flash_job_open();
                        if (n == 0) {
                            prog_result = PROG_FAILED;
                            n = ds2_request.data[4];
                        } else {
                            n = flash_job_write(&ds2_request.data[5], ds2_request.data[4]);
                            if (n == 1) {
                                prog_result = PROG_OK;
                                n = flash_left;
                            } else if (n == 2) {
                                prog_result = PROG_FAILED;
                                n = flash_left;
                            } else {
                                DS2_REPLY.status = DS2_PARAM_ERR;
                            }
                        }
                    } else {
                        DS2_REPLY.status = DS2_REJECTED;
                    }
                    break;
                case 0x02:
                    if (flash_job_area == 0) {
                        flash_request_check(job_addr, job_len);
                        if (flash_region & REGION_BOOT_IDENT) {
                            flash_key[0] = FLASH_KEY_0;
                            flash_key[1] = FLASH_KEY_1;
                            flash_key[2] = FLASH_KEY_2;
                            flash_key[3] = FLASH_KEY_3;
                            flash_job_start(&ds2_request.data[5], job_addr, ds2_request.data[4]);
                            if (flash_ok)
                                prog_result = PROG_OK;
                            else
                                prog_result = PROG_FAILED;
                            n = flash_left;
                        } else {
                            DS2_REPLY.status = DS2_PARAM_ERR;
                        }
                    } else {
                        n = flash_job_write(&ds2_request.data[5], ds2_request.data[4]);
                        if (n == 1) {
                            prog_result = PROG_OK;
                            n = flash_left;
                        } else if (n == 2) {
                            prog_result = PROG_FAILED;
                            n = flash_left;
                        } else {
                            DS2_REPLY.status = DS2_PARAM_ERR;
                        }
                    }
                    break;
                case 0x0F:
                    flash_job_write(&ds2_request.data[5], ds2_request.data[4]);
                    if (flash_job_area == 0) {
                        flash_request_check(job_addr, job_len);
                    } else {
                        flash_job_close();
                        if (flash_region & REGION_CAL)
                            flash_status |= FLASH_ST_CAL_REQUEST;
                        else
                            flash_status |= FLASH_ST_PROG_REQUEST;
                    }
                    n = flash_job_finish();
                    if (0x0001 & n)
                        prog_result = PROG_CAL_CHECK_BAD;
                    else if (0x0002 & n)
                        prog_result = PROG_PROG_CHECK_BAD;
                    else if (0x0008 & n)
                        prog_result = PROG_COMPAT_BAD;
                    else if (0x0004 & n)
                        prog_result = PROG_CAL_MARK_BAD;
                    else if (0x0010 & n)
                        prog_result = PROG_PROG_MARK_BAD;
                    else if (0x0020 & n)
                        prog_result = PROG_OK;
                    else
                        prog_result = PROG_FAILED;
                    if (flash_status & (FLASH_ST_CAL_RUNNING | FLASH_ST_CAL_REQUEST |
                                        FLASH_ST_PROG_RUNNING | FLASH_ST_PROG_REQUEST)) {
                        DS2_REPLY.status = DS2_BUSY;
                    } else {
                        DS2_REPLY.status = DS2_ACK;
                        if ((flash_region & REGION_PROG) && !(flash_status & FLASH_ST_PROG_OK))
                            prog_result = PROG_PROG_CRC_BAD;
                        else if ((flash_region & REGION_CAL) && !(flash_status & FLASH_ST_CAL_OK))
                            prog_result = PROG_CAL_CRC_BAD;
                    }
                    n = ds2_request.data[4];
                    break;
                default:
                    DS2_REPLY.status = DS2_PARAM_ERR;
                    break;
                }
            } else if (ds2_request.data[0] == 0 && ds2_request.data[4] > 0 && (uint32)ram_exec <= job_addr &&
                       (ds2_request.data[4] + job_addr <= (uint32)ram_exec_word_end ||
                        ds2_request.data[4] + job_addr <= (uint32)ram_exec_end ||
                        ds2_request.data[4] + job_addr <= (uint32)ram_exec_word_end ||
                        ds2_request.data[4] + job_addr <= (uint32)ram_exec_limit)) {
                dst = (uint8 *)(uint16)job_addr;
                src = &ds2_request.data[5];
                for (n = 0; n < ds2_request.data[4]; n++) {
                    *dst = *src;
                    job_addr++;
                    if (*dst != *src) {
                        prog_result = PROG_FAILED;
                        break;
                    }
                    dst++;
                    src++;
                    prog_result = PROG_OK;
                }
            } else {
                DS2_REPLY.status = DS2_PARAM_ERR;
            }
        } else {
            DS2_REPLY.status = DS2_PARAM_ERR;
        }
    } else {
        DS2_REPLY.status = DS2_REJECTED;
    }

    if (DS2_REPLY.status != DS2_PARAM_ERR) {
        if (DS2_REPLY.status != DS2_REJECTED) {
            DS2_REPLY.len = DS2_LEN(6);
            DS2_REPLY.data[0] = ds2_request.data[0];
            DS2_REPLY.data[1] = BYTE(job_addr, 2);
            DS2_REPLY.data[2] = BYTE(job_addr, 1);
            DS2_REPLY.data[3] = BYTE(job_addr, 0);
            DS2_REPLY.data[4] = (uint8)n;
            DS2_REPLY.data[5] = prog_result;
            if (DS2_REPLY.status == DS2_BUSY)
                boot_reply_busy();
        } else {
            boot_reply_rejected();
        }
    } else {
        boot_reply_param_err();
    }
}

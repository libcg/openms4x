/* Monitoring controller (watchdog / SPI Q&A) protocol state machine. */
#include "ms43.h"

extern bit b_FD7E_8, b_FD7E_10, b_FD7E_11, b_FD7E_12, b_FD7E_13, b_FD7E_14, b_FD7E_15;
extern bit b_FD80_0, b_FD80_1, b_FD80_2, b_FD80_3, b_FD80_4, b_FD80_6;
extern bit b_FD82_8, b_FD84_6, b_FDDA_6, b_FDE8_4, b_FDFE_9;

typedef union {
    uint16 w;
    struct { uint8 lo, hi; } b;
} u16_bytes_t;

extern uint8 x_E00B, x_E00C, x_E00D, x_E00E, x_E00F, x_E010, x_E011, x_E012, x_E013, x_E014;
extern uint8 x_E015, x_E016, x_E017, x_E018, x_E019;
extern uint8 x_E01A, x_E01B, x_E01C, x_E01D, x_E01E, x_E01F, x_E020;
extern uint8 x_E021, x_E022, x_E023, x_E024, x_E025, x_E026, mon_l2_wdg_state, x_E028;
extern uint8 x_E7E9, sw_reset_cnt, x_E7EE;
extern uint16 x_E68A;
extern u16_bytes_t x_E68C, x_E68E;
extern uint16 x_F8DC, x_F8F4, x_F8F6;
extern uint8 i_FBD1, i_FBD2, i_FBD3, i_FBD4;
extern volatile uint8 i_FC27, i_FC28, i_FC29, i_FC2A, i_FC2B, i_FC2C, i_FC2D, i_FC2E, i_FC2F;
extern volatile uint8 i_FC30, i_FC31, i_FC32, i_FC33, i_FC34, i_FC35, i_FC36, i_FC37, i_FC38;
extern uint8 task_q_hi_rd, task_q_hi_wr, task_q_hi_buf[32];
extern volatile sint16 i_FDD2;
extern uint16 i_FDDC;
extern const uint16 c_6E4D2[];

extern void hw_ssc_spi_init(void);
extern void ram_mirror_u8_store(uint8 *a, uint8 *b, uint8 v);
extern void f_61192(uint16 code);
extern uint8 xor_checksum_8(volatile uint8 *p);
extern void sfr_cc7_irq_enable(void);
extern void mon_cnt_bump_or_reset(uint8 *p, uint16 inc, uint8 lim, uint8 code);
extern void dec_u8_ptr_floor0(uint8 *p);
extern uint8 mon_find_code_idx(uint16 a);
extern uint16 f_6128A(uint16 a);
extern uint16 f_61412(uint16 a);
extern uint16 f_61502(uint16 a);
extern uint16 f_616B6(uint16 a);

#define ENQ_HI(code) { \
    task_q_hi_buf[task_q_hi_wr] = (code); \
    task_q_hi_wr = (task_q_hi_wr + 1) & 0x1F; \
    if (task_q_hi_wr == task_q_hi_rd) { \
        b_FD84_6 = 1; \
        task_q_hi_rd = (task_q_hi_rd + 1) & 0x1F; \
    } \
}

#pragma c166cc bytekeep on
/* Level-2 safety watchdog and SPI monitor question/answer step. */
void mon_l2_watchdog_step(void) /* 430069: 0x609D2 */
{
    uint8 q, chg;
#pragma c166cc noxrnp
#pragma c166cc novolb

    if (mon_l2_wdg_state != 0) {
        if (x_E014 <= 1 && !b_FDE8_4) {
            dec_u8_ptr_floor0(&x_E015);
            x_E014 = 0;
            if (xor_checksum_8(&i_FC27) == i_FC2F) {
                switch (i_FC27) {
                case 0x12:
                    if (mon_l2_wdg_state == 0x12) {
                        x_E021 = i_FC28;
                        x_E022 = i_FC29;
                        x_E023 = i_FC2A;
                        x_E024 = i_FC2B;
                        if (x_E022 == 0x32) {
                            x_E00E = i_FC2C;
                            x_E00F = i_FC2D;
                            if (x_E00F > 1 && x_E00E != 0)
                                b_FD7E_14 = 1;
                            if ((uint8)b_FDDA_6 == 1 || !b_FD82_8)
                                f_61192(4);
                            b_FD7E_12 = 0;
                            i_FC30 = 0xCF;
                            i_FC31 = 0;
                            i_FC32 = 0;
                            i_FC33 = 0;
                            i_FC34 = (uint8)i_FDD2;
                            i_FC35 = (uint8)(i_FDD2 >> 8);
                            i_FC36 = 0;
                            i_FC37 = 0;
                            mon_l2_wdg_state = 0xCF;
                        } else {
                            f_61192(5);
                        }
                    } else if (mon_l2_wdg_state == 0xAD) {
                        mon_cnt_bump_or_reset(&x_E016, 3, 12, 3);
                    } else if (mon_l2_wdg_state != 0x3B) {
                        f_61192(3);
                    }
                    break;

                case 0xCF:
                    if (mon_l2_wdg_state == 0xCF || mon_l2_wdg_state == 0x3B) {
                        i_FBD1 = i_FC2B;
                        i_FBD2 = i_FC2C;
                        i_FBD3 = i_FC2D;
                        i_FBD4 = i_FC2E;
                        b_FD80_0 = 1;
                        x_E010 = i_FC2B;
                        x_E011 = (uint8)~x_E010;
                        x_E012 = x_E013;
                        x_E68E.w = c_6E4D2[0];
                        x_E68E.w = f_6128A(x_E68E.w);
                        i_FC31 = x_E68E.b.hi;
                        i_FC32 = x_E68E.b.lo;
                        x_E01E = 1;
                        q = i_FC29;
                        x_E68E.b.lo = q;
                        x_E68E.b.hi = q;
                        i_FDDC = x_E68E.w;
                        i_FC33 = q;
                        x_E01F = q;
                        i_FC34 = (uint8)i_FDD2;
                        i_FC35 = (uint8)(i_FDD2 >> 8);
                        i_FC36 = x_E00B;
                        x_E00B = 0;
                        i_FC37 = x_E00C;
                        mon_l2_wdg_state = 0xAD;
                        i_FC30 = 0xAD;
                    } else if (mon_l2_wdg_state == 0xAD) {
                        mon_cnt_bump_or_reset(&x_E016, 3, 12, 3);
                    } else {
                        f_61192(3);
                    }
                    break;

                case 0xAD:
                    if (sw_reset_cnt <= 7) {
                        dec_u8_ptr_floor0(&x_E016);
                        if (mon_l2_wdg_state == 0xAD || mon_l2_wdg_state == 0x3B) {
                            i_FBD1 = i_FC2B;
                            i_FBD2 = i_FC2C;
                            i_FBD3 = i_FC2D;
                            i_FBD4 = i_FC2E;
                            x_E010 = i_FC2B;
                            x_E011 = (uint8)~x_E010;
                            x_E012 = x_E013;
                            if (b_FD7E_10) {
                                if (i_FC28 & 0x80)
                                    b_FD7E_14 = 1;
                                else {
                                    b_FD7E_10 = 0;
                                    b_FD82_8 = 0;
                                }
                            }
                            q = i_FC28 & 0x3F;
                            if (q < 0x28) {
                                x_E01B = 3 & q;
                                x_E01A = q >> 2;
                                x_E68E.w = c_6E4D2[x_E01A];
#pragma c166cc swsort
                                switch (x_E01B) {
                                case 2: x_E68C.w = f_61502(x_E68E.w); break;
                                case 3: x_E68C.w = f_616B6(x_E68E.w); break;
                                case 0: x_E68C.w = f_6128A(x_E68E.w); break;
                                case 1: x_E68C.w = f_61412(x_E68E.w);
                                }
#pragma c166cc swsort off
                            }
                            if (x_E01B == 2 && i_FC2A == 0) {
                                x_E00D = x_E01A;
                                ENQ_HI(0x22);
                            }
                            if (x_E01B == 3) {
                                x_E68C.w -= x_E00D;
                                x_E68C.w += mon_find_code_idx(x_E68A);
                                if (i_FC2A != 0)
                                    ENQ_HI(0x22);
                            }
                            if (x_E01C == 0x1E) {
                                if (i_FC2A != x_E01D) {
                                    dec_u8_ptr_floor0(&x_E017);
                                    x_E01C = 0;
                                } else {
                                    mon_cnt_bump_or_reset(&x_E017, 3, 12, 6);
                                    x_E01C--;
                                }
                            } else {
                                x_E01C++;
                            }
                            if ((uint16)x_E01C == 0x1D) {
                                if (i_FC2A == 0)
                                    x_E68C.w = c_6E4D2[x_E01A];
                                x_E01D = i_FC2A;
                            }
                            if (i_FC2A == 0) {
                                if (q == x_E01E)
                                    dec_u8_ptr_floor0(&x_E018);
                                else
                                    mon_cnt_bump_or_reset(&x_E018, 3, 12, 6);
                            }
                            if (q == 0x27)
                                x_E01E = 0;
                            else
                                x_E01E = 1 + q;
                            if (b_FD80_2 || b_FD7E_8)
                                x_E68C.w = c_6E4D2[x_E01A];
                            i_FC31 = x_E68C.b.hi;
                            i_FC32 = x_E68C.b.lo;
                            q = i_FC29;
                            x_E68E.w = i_FDDC;
                            i_FC33 = x_E68E.b.lo;
                            chg = x_E68E.b.hi ^ q;
                            x_E68E.b.lo &= (uint8)~chg;
                            x_E68E.b.lo |= chg & q;
                            x_E68E.b.hi = q;
                            i_FDDC = x_E68E.w;
                            if (x_E020 == 7) {
                                if (((q & 0x3E) ^ (x_E01F & 0x3E)) == 0x3E)
                                    dec_u8_ptr_floor0(&x_E019);
                                else
                                    mon_cnt_bump_or_reset(&x_E019, 3, 12, 7);
                                x_E01F = q;
                                x_E020 = 0;
                            } else {
                                x_E020++;
                            }
                            i_FC34 = (uint8)i_FDD2;
                            i_FC35 = (uint8)(i_FDD2 >> 8);
                            i_FC36 = x_E00B;
                            x_E00B = 0;
                            i_FC37 = x_E00C;
                            i_FC30 = 0xAD;
                        } else {
                            f_61192(3);
                        }
                    } else {
                        mon_l2_wdg_state = 0x3B;
                    }
                    break;

                case 0x3B:
                    b_FD80_4 = 0;
                    b_FD7E_11 = 1;
                    b_FD7E_13 = 1;
                    x_E00E = i_FC28;
                    x_E00F = i_FC29;
                    if (x_E028 != 0)
                        x_E028--;
                    i_FBD1 = i_FC2B;
                    i_FBD2 = i_FC2C;
                    i_FBD3 = i_FC2D;
                    i_FBD4 = i_FC2E;
                    b_FD80_0 = 1;
                    x_E010 = i_FC2B;
                    x_E011 = (uint8)~x_E010;
                    x_E012 = x_E013;
                    mon_l2_wdg_state = 0x3B;
                    break;

                default:
                    if (mon_l2_wdg_state == 0xAD)
                        mon_cnt_bump_or_reset(&x_E016, 3, 12, 3);
                    else if (mon_l2_wdg_state != 0x3B)
                        f_61192(3);
                }

                if (sw_reset_cnt != 0 && sw_reset_cnt <= 7) {
                    if (x_E025 == 0xFF) {
                        if ((x_F8F4 & 0x0020) && (x_F8F4 & 1) && (x_F8F4 & 0x0400)) {
                            x_E025 = 0;
                            ram_mirror_u8_store(&sw_reset_cnt, &x_E7EE, --sw_reset_cnt);
                        }
                    } else {
                        x_E025++;
                    }
                }
            } else {
                if (mon_l2_wdg_state == 0xAD)
                    mon_cnt_bump_or_reset(&x_E016, 3, 12, 2);
                else if (mon_l2_wdg_state != 0x3B)
                    f_61192(2);
            }
        } else {
            if (b_FD80_3)
                hw_ssc_spi_init();
            if (mon_l2_wdg_state == 0xAD)
                mon_cnt_bump_or_reset(&x_E015, 3, 12, 1);
            else if (mon_l2_wdg_state != 0x3B)
                f_61192(1);
        }
    } else {
        i_FC30 = 0x12;
        i_FC31 = 0x32;
        i_FC32 = 0;
        i_FC33 = 0;
        i_FC34 = 0;
        i_FC35 = 0;
        i_FC36 = x_E7E9;
        i_FC37 = sw_reset_cnt;
        mon_l2_wdg_state = 0x12;
    }

    if (mon_l2_wdg_state == 0x3B) {
        b_FD7E_12 = 0;
        i_FC30 = 0x3B;
        i_FC31 = x_E7E9;
        i_FC32 = sw_reset_cnt;
        if (x_E028 != 0xFF)
            x_E028++;
        if (b_FD80_6) {
            i_FC34 = 15;
            i_FC35 = 0;
            i_FC36 = 0;
            i_FC37 = 0;
        } else {
            i_FC34 = (uint8)i_FDD2;
            i_FC35 = (uint8)(i_FDD2 >> 8);
            i_FC36 = x_E00B;
            x_E00B = 0;
            i_FC37 = x_E00C;
        }
    }

    if ((x_F8DC & 0x001E) || (x_F8F6 & 0x001E))
        f_61192(11);
    if (b_FD7E_15)
        f_61192(10);
    if (b_FD80_1 || !b_FDFE_9)
        f_61192(9);

    if (sw_reset_cnt > 1) {
        if (sw_reset_cnt <= 7) {
            if (x_E026 < 0x33) {
                x_E026++;
                b_FD7E_14 = 1;
            } else if (!b_FD7E_10) {
                b_FD7E_14 = 0;
            }
        } else {
            b_FD7E_13 = 1;
        }
    } else if (!b_FD7E_10) {
        b_FD7E_14 = 0;
    }

    i_FC38 = xor_checksum_8(&i_FC30);
    sfr_cc7_irq_enable();
#pragma c166cc novolb off
#pragma c166cc noxrnp off
}

#pragma c166cc bytekeep off

uint8 xor_checksum_8(volatile uint8 *p) /* 430069: 0x611F4; name inferred */
{
	uint8 c;
	uint8 i;

	i = 0;
	c = *p;
	while (i != 7) {
		p++;
		c ^= *p;
		i++;
	}
	return c;
}

/* mon_cnt_bump_or_reset: bump the byte counter *p by inc while it is below lim; once it reaches lim, report code. */
extern void sw_reset_counted(uint8 v);
void mon_cnt_bump_or_reset(uint8 *p, uint16 inc, uint8 lim, uint8 code) /* 430069: 0x6121E; name inferred */
{
	if (*p < lim)
		*p += inc;
	if (*p >= lim)
		sw_reset_counted(code);
}

/* mon_find_code_idx (037 f37_5628A): index (0..9) of a in the table fc_70EB2, 0xFF when absent */
extern const uint16 fc_70EB2[10];
uint8 mon_find_code_idx(uint16 a) /* 430069: 0x61264; name inferred */
{
    uint16 i;
    for (i = 0; i < 10; i++)
        if (a == fc_70EB2[i])
            return i;
    return 0xFF;
}

/* cyl_snapshot.c - Per-cylinder snapshot copy and table-driven byte copy (f_3FE16). */
#include "ms42.h"

extern bit b_FD58_6, b_FD58_7, b_FD58_8, b_FD58_9, b_FD58_10, b_FD58_11;
extern bit b_FD6E_0, b_FD6E_1, b_FD6E_2, b_FD6E_3, b_FD6E_4, b_FD6E_5, b_FD6E_6;

extern uint8  v_C428;
extern uint8  v_C464, v_C465, v_C466, v_C467, v_C468, v_C469;
extern uint8  v_C484, v_C485;
extern uint16 w_E09A;
extern uint16 w_E2F6, w_E2F8, w_E2FA, w_E2FC, w_E2FE, w_E300;
extern uint16 w_E30E, w_E310, w_E312, w_E314, w_E316, w_E318;
extern uint16 w_E320, w_E322;
extern uint8  v_E561, v_E562, v_E563, v_E564, v_E565, v_E566;
extern uint16 w_FA7E, w_FA80, w_FA82, w_FA84, w_FA86, w_FA88;

void f_3FE16(uint16 *p) /* 0110C6: 0x3FE16 */
{
    uint16 n, addr, dst;

    switch (v_C428) {
    case 0:
        v_C485 = v_E561;
        w_E09A = w_FA7E;
        v_C484 = v_C464;
        w_E322 = w_E2F6;
        w_E320 = w_E30E;
        b_FD6E_0 = b_FD58_6;
        b_FD6E_1 = b_FD58_6;
        break;
    case 1:
        v_C485 = v_E562;
        w_E09A = w_FA80;
        v_C484 = v_C465;
        w_E322 = w_E2F8;
        w_E320 = w_E310;
        b_FD6E_0 = b_FD58_7;
        b_FD6E_2 = b_FD58_7;
        break;
    case 2:
        v_C485 = v_E563;
        w_E09A = w_FA82;
        v_C484 = v_C466;
        w_E322 = w_E2FA;
        w_E320 = w_E312;
        b_FD6E_0 = b_FD58_8;
        b_FD6E_3 = b_FD58_8;
        break;
    case 3:
        v_C485 = v_E564;
        w_E09A = w_FA84;
        v_C484 = v_C467;
        w_E322 = w_E2FC;
        w_E320 = w_E314;
        b_FD6E_0 = b_FD58_9;
        b_FD6E_4 = b_FD58_9;
        break;
    case 4:
        v_C485 = v_E565;
        w_E09A = w_FA86;
        v_C484 = v_C468;
        w_E322 = w_E2FE;
        w_E320 = w_E316;
        b_FD6E_0 = b_FD58_10;
        b_FD6E_5 = b_FD58_10;
        break;
    case 5:
        v_C485 = v_E566;
        w_E09A = w_FA88;
        v_C484 = v_C469;
        w_E322 = w_E300;
        w_E320 = w_E318;
        b_FD6E_0 = b_FD58_11;
        b_FD6E_6 = b_FD58_11;
        break;
    }
    n = *p++;
    while (n > 0) { addr = *p++; dst = _pof(addr); *(uint8 *)dst = *(uint8 *)addr; n--; }
}

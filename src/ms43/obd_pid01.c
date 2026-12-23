/* obd_pid01.c - OBD-II services: mode dispatch, PID replies, DTC counts (continued).
   Its own translation unit because it declares c_6D08E with a different type than obd.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "faults.h"
#include "fltrep.h"
#include "fmemrec.h"
#include "globals.h"
#include "obd.h"
#include "protos.h"

struct t22p { uint8 b0; uint8 b1; uint16 *p2; uint8 pad[18]; };

struct s12b { uint8 a; uint8 b; uint8 pad[10]; };

/* byte D: the monitor is not complete while any of its n fault numbers in tab is still set in v_41122 */
#define MON_INCOMPLETE(tab, n, bit) \
    for (i = 0; i < n; i++) \
        if (v_41122[tab[i] >> 4] & (1 << (uint8)(tab[i] & 0x0F))) { \
            obd_tx_d3 |= bit; \
            i = n; \
        }

extern const struct t22p c_6D08E[];
extern const uint8 c_6C206[], c_6C208[], c_6C20E[], c_6C212[], c_6C21B[], c_6C21E, c_6C21F, c_6C220, c_6C221, c_6C222;
extern const uint8 c_conf_dmtl;
extern struct s12b v_411E4[0xA2];
extern uint16 v_40502[OBD_EXTRA_MAX];

/* obd_pid01_monitor_status: OBD mode 1 PID 01 (monitor status) reply bytes obd_tx_d0-obd_tx_d3 */
void obd_pid01_monitor_status(void) /* 430069: 0x14C58 */
{
    uint8 n;
    uint8 i;
    uint8 m;
    i = m = n = 0;
    for (; i < fmem_active_cnt; i++) {
        if ((uint8)(c_6D08E[fmem_active_ids[i]].b1 & FDEF_OBD) && (uint8)(v_411E4[fmem_active_ids[i]].a & FMON_ST_STORED)) {
            n++;
            if (*c_6D08E[fmem_active_ids[i]].p2 & OBD_DTC_MIL)
                m |= v_411E4[fmem_active_ids[i]].a;
        }
    }
    obd_dtc_count();
    for (i = 0; i < OBD_EXTRA_MAX; i++)
        if (v_40502[i] != 0)
            n++;
    if ((uint8)(m & FMON_ST_MIL) || b_FD2A_5 || b_FD1C_9)
        obd_tx_d0 = MON_A_MIL | n;
    else
        obd_tx_d0 = n;
    obd_tx_d1 = MON_B_CONTINUOUS;
    obd_tx_d2 = MON_C_ALL;
#if SW_VERSION == 430069
    if (c_conf_dmtl == 0)
        obd_tx_d2 &= ~MON_C_EVAP;
    if (!sa_diag_ee_ready && !b_FD1C_8)
        obd_tx_d2 &= ~MON_C_SEC_AIR;
#endif
    obd_tx_d3 = 0;
    MON_INCOMPLETE(c_6C206, c_6C21E, MON_C_CAT);
    MON_INCOMPLETE(c_6C208, c_6C21F, MON_C_O2);
    MON_INCOMPLETE(c_6C20E, c_6C220, MON_C_O2_HEATER);
    MON_INCOMPLETE(c_6C21B, c_6C222, MON_C_EVAP);
    MON_INCOMPLETE(c_6C212, c_6C221, MON_C_SEC_AIR);
    obd_tx_len = OBD_LEN_MONITOR;
}

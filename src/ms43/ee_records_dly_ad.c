/* ee_records_dly_ad.c - checksummed EEPROM records: load and store of the adaptation and counter records (continued).
   Its own translation unit because it calls mulfrac_s16 through a different prototype than ee_records.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "bankst.h"
#include "eeslot.h"
#include "globals.h"
#include "protos.h"

/* one bank's adaptation step: add_s16_sat towards d (scaled by mulfrac_s16 unless c_crlc_dly_ad is all ones), then the limit */
#define ADAPT_STEP(v, d) \
    { \
        if (c_crlc_dly_ad == U16_MAX) \
            v = add_s16_sat(v, d); \
        else \
            v = add_s16_sat(v, mulfrac_s16(d, c_crlc_dly_ad)); \
        if (v <= c_t_dly_ad_max) \
        { \
            if (v < c_t_dly_ad_min) \
                v = c_t_dly_ad_min; \
        } \
        else \
            v = c_t_dly_ad_max; \
    }

extern const sint16 c_t_dly_ad_max, c_t_dly_ad_min;
extern const uint16 c_crlc_dly_ad; /* 430069: 0x700EE */
extern sint16 v_s16_40CBE, v_s16_40CC0, v_s16_40E2C, v_s16_40E2E;
extern uint16 i_F9C0[24];

extern uint8 ee_write_block(uint16 a, uint16 b, uint16 c);
extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 mulfrac_s16(sint16 a, uint16 b);

void ee_store_dly_ad(void) /* 430069: 0x5B62E; name inferred */
{
    struct ee_rec_v40d60 *p;
    if (vanos_bank_a_state != 3 && !b_FDC2_15 && !b_FDC2_13 && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 &&
        !flt_misfire_cyl5 && !flt_misfire_cyl6 && !flt_sa_flow_diag)
    {
        if (!b_FDB4_5 && !flt_o2_up_b1_diag)
            ADAPT_STEP(v_s16_40CBE, v_s16_40CC0)
        if (!b_FDB4_7 && !flt_o2_up_b2_diag)
            ADAPT_STEP(v_s16_40E2C, v_s16_40E2E)
    }
    p = (struct ee_rec_v40d60 *)i_F9C0;
    p->v40cbe = v_s16_40CBE;
    p->v40d60 = v_40D60;
    p->m40cc8[0] = BANK_B(0).m_40CC8;
    p->v40e2c = v_s16_40E2C;
    p->v40ece = v_40ECE;
    p->m40cc8[1] = BANK_B(1).m_40CC8;
    EE_STORE_CHK(EE_REC_V40D60, 14, p);
}

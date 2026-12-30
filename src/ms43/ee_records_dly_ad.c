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
extern sint16 v_s16_40CC0, v_s16_40E2E;
extern uint16 i_F9C0[24];

extern sint16 add_s16_sat(sint16 a, sint16 b);
extern sint16 mulfrac_s16(sint16 a, uint16 b);

void ee_store_dly_ad(void) /* 430069: 0x5B62E; name inferred */
{
    struct ee_rec_v40d60 *p;
    if (vanos_bank_a_state != 3 && !b_FDC2_15 && !b_FDC2_13 && !flt_misfire_cyl1 && !flt_misfire_cyl2 && !flt_misfire_cyl3 && !flt_misfire_cyl4 &&
        !flt_misfire_cyl5 && !flt_misfire_cyl6 && !flt_sa_flow_diag)
    {
        if (!b_FDB4_5 && !flt_o2_up_b1_diag)
            ADAPT_STEP(t_dly_ad_1_s16, t_dly_ad_mmv_1_s16)
        if (!b_FDB4_7 && !flt_o2_up_b2_diag)
            ADAPT_STEP(t_dly_ad_2_s16, t_dly_ad_mmv_2_s16)
    }
    p = (struct ee_rec_v40d60 *)ee_record_scratch;
    p->v40cbe = t_dly_ad_1_s16;
    p->v40d60 = cat_diag_1;
    p->fac_cat_dly_bank[0] = BANK_B(0).fac_cat_dly;
    p->v40e2c = t_dly_ad_2_s16;
    p->v40ece = cat_diag_2;
    p->fac_cat_dly_bank[1] = BANK_B(1).fac_cat_dly;
    EE_STORE_CHK(EE_REC_V40D60, 14, p);
}

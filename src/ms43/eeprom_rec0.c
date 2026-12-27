/* eeprom_rec0.c - Microwire EEPROM driver: command routines and block read/write (continued).
   Its own translation unit because it calls ee_read_block through a different prototype than eeprom.c; the compiler binds one declaration
   per file and the other form gives different code (docs/compiler-rules.md, "Translation-unit boundaries"). */
#include "ms43.h"
#include "c167.h"
#include "eeslot.h"
#include "faults.h"
#include "fltrep.h"
#include "globals.h"
#include "protos.h"
#include "sess.h"

extern uint16 fac_gr_mmv_av; /* 430069: 0x40830 */
extern uint16 i_F9C0[4];

extern uint8 ee_read_block(uint16 a, uint16 b, uint16 c);

/* Read and validate EEPROM record 0 into eng_run_time_ee. */
void ee_load_engine_run_time(void) /* 430069: 0x58FB2 */
{
    uint16 *p;
    p = ee_record_scratch;
    if (ee_read_block(0, 6, 1) == 1 && ee_u16_seq_check(p, 1) == 1)
        eng_run_time_ee = *p;
    else
        eng_run_time_ee = 0;
}

/* Store eng_run_time_ee into EEPROM record 0. */
void ee_store_engine_run_time(void) /* 430069: 0x58FE0 */
{
    uint16 *p;
    p = ee_record_scratch;
    p[0] = eng_run_time_ee;
    p[1] = eng_run_time_ee + 1;
    p[2] = eng_run_time_ee + 2;
    ee_write_block(EE_REC_V40824, 6, 1);
}

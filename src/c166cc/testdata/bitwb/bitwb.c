/* BITWB (scoped pragma, 069 f_37FD8 0x383DA, 0x38418): '#pragma c166cc bitwb' compiles
   byteregvar = bit (R6/R7) as movb rlN,#0; bmov rN.0, bit; 'bitwb off' restores scratch-copy.
   f_10100 repeats the shape without the pragma. Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned char bit;
extern bit b_FDB4_2, b_FDB2_14;
extern uint16 v_40C6A;

void f_37FD8(uint16 *p)
{
    uint8 had_flt;
#pragma c166cc bitwb
    if (p == &v_40C6A)
        had_flt = b_FDB2_14;
    else
        had_flt = b_FDB4_2;
#pragma c166cc bitwb off
    if (had_flt == 0)
        *p = 0;
}

void f_10100(uint16 *p)
{
    uint8 had_flt;
    if (p == &v_40C6A)
        had_flt = b_FDB2_14;
    else
        had_flt = b_FDB4_2;
    if (had_flt == 0)
        *p = 0;
}

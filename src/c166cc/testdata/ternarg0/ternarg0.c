/* TERNARG0: a ternary passed as a whole call argument (casts aside) loads its constant arms as immediates.
   Shape of f_170A4 0x17630 (430037 f37_16C0A 0x16E54).  Off: 0 comes from ZEROS.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned long uint32;
extern uint16 x_E13A;
extern uint8 v_40121;
extern bit b_FDC2_10, b_FD1C_3, b_FDC0_7, b_FD1C_2;
extern void f_50E00(uint32 p, uint16 v);
extern void f_50E10(uint32 p, uint8 v);
void f_10000(void)
{
    f_50E00(0x1D16D4, (b_FDC2_10 || !b_FD1C_3) ? 0 : x_E13A);
    f_50E10(0x1D083A, (uint8)((b_FDC0_7 || !b_FD1C_2) ? 0 : v_40121));
}

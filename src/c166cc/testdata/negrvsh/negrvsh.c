/* NEGRVSH: -(m << k) with m a word in memory, assigned to a word register variable, is computed and negated in the
   register variable (stock 069 f_5640E 0x56F9E: mov r9, [0x00E4]; shl r9, #6; neg r9).
   Off: computed in a scratch register and copied. Checked by make check. */
typedef unsigned short uint16;
typedef signed short sint16;
extern sint16 f_51480(sint16 a);
extern const uint16 c_700E4;
extern sint16 x_arr_E236[];

void f_5640E(void)
{
    sint16 a;
    a = f_51480(0);
    if (a < -(sint16)(c_700E4 << 6))
        a = -(c_700E4 << 6);
    x_arr_E236[1] = f_51480(a);
}

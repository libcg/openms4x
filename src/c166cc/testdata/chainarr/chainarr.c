/* CHAINARR (support fix): 'm = a[i] = e' with a[i] an array element stores m from the register a[i] was stored from
   (stock 069 f_5640E 0x56CDE: mov r5, r7; shl r5, #1; mov [r5+#0xE228], r4; mov [0xE234], r4).
   Off: c166cc reports "chained assignment produced no register". Checked by make check. */
typedef unsigned short uint16;
typedef signed short sint16;
extern sint16 f_51480(sint16 a, sint16 b);
extern sint16 x_arr_E228[], x_E234, x_E266;
extern unsigned char v_40088;

void f_5640E(void)
{
    uint16 d;
    d = v_40088;
    x_E234 = x_arr_E228[d] = f_51480(x_E234, x_E266);
}

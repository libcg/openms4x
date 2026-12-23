/* FARADD, FARHUGER, FRWORD: far-pointer offset addition without addc, direct far->huge cast of a
   register far pointer into a wanted call-arg pair, and scoped pragma frword for frame word locals.
   Checked on and off by `make check`. */
typedef unsigned int uint16;
typedef unsigned char far_uint8;
typedef unsigned int huge_uint16;
extern void f_3FAD8(huge_uint16 *dst, uint16 *src, uint16 n);
extern uint16 f_4A3DA(void);
extern far_uint8 * fv_0E45A;
extern uint16 x_E44A;

#pragma c166cc frword on
void f_49D1A(void)
{
    uint16 idx;
    far_uint8 *p;
    p = fv_0E45A;
    idx = 0x003C;
    f_3FAD8((huge_uint16 *)p, &idx, 2);
    f_3FAD8((huge_uint16 *)(p + 0x03F2), &idx, 2);
    if ((idx = f_4A3DA()) == 8)
        idx = 0;
    x_E44A = idx;
}
#pragma c166cc frword off

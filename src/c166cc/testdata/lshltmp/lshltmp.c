/* LSHLTMP: a long shift left by 2-15 built in an argument pair carries through the first free scratch register
   (stock 0x11322, 0x1038A, 0x1ECF6, 0x350A4, 0x3B026, 0x3CAC4); a result in R4/R5 still uses R2 (0x09314) */
typedef unsigned short uint16;
typedef unsigned long uint32;
typedef unsigned char uint8;
extern uint16 x_E0BA, x_E0BC, x_E0BE;
extern uint8 i_FB5A, i_FB5D;
extern const uint16 c_709B0;
uint16 f_51838(uint16 a, uint16 b);
extern uint16 x_E09E, x_E05C, x_E0A0;
extern uint32 v_40100;
extern uint16 f_51480(uint32 a, uint16 b);
void f_10000(void)
{
    x_E0A0 = f_51480((uint32)x_E09E << 13, x_E05C);
}
void f_10100(void)
{
    v_40100 = (uint32)x_E09E << 13;
}
void f_10200(void)
{
    /* x_E0BC was just stored from R4, which stays protected, so the carry scratch takes R5
       (stock 069 0x1050A / 0x1054A; with protect=0 the scratch took R4) */
    x_E0BA = f_51838(c_709B0, (uint16)i_FB5A << 8);
    x_E0BC = f_51838(c_709B0, (uint16)i_FB5D << 8) > x_E0BA ? f_51838(c_709B0, (uint16)i_FB5D << 8) : x_E0BA;
    x_E0BE = f_51480((uint32)x_E0BA << 13, x_E05C) < c_709B0 ? f_51480((uint32)x_E0BA << 13, x_E05C) : c_709B0;
}

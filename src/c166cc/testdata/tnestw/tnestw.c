/* TNESTW: the false arm of a nested ternary is built in the true arm register.
   Shape of f_30FC8 0x312DE. Off: a fresh register. Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 v_401F0, v_401EF, v_400D6;
extern uint16 v_4086E, x_E63A;
extern const uint16 c_706D4;
extern const uint8 c_70BAD;
void f_10000(void)
{
    uint16 t;
    t = (v_401F0 != 0) ? ((uint16)v_400D6 << 8) + x_E63A
        : (v_401EF != 0) ? c_706D4 : 0;
    v_4086E = t;
}

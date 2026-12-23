/* CMPCALLRV: a call whose one argument is a word register variable, compared with a word in memory, loads the word
   into a register (stock 069 f_5640E 0x56ECC and f_1BE7E 0x1C516: mov r12, r9; calls 0x0A:0xFFEE;
   mov r5, [0x067E]; cmp r4, r5). Off: cmp r4, [0x067E]. Checked by make check. */
typedef unsigned short uint16;
typedef signed short sint16;
extern uint16 f_2FFEE(sint16 x);
extern sint16 f_51480(uint16 a);
extern const uint16 c_7067E;
extern uint16 x_E1F2;
extern unsigned char b_FD2A_9;

void f_5640E(void)
{
    sint16 a;
    a = f_51480(x_E1F2);
    if (f_2FFEE(a) < c_7067E)
        x_E1F2 = 0;
    x_E1F2 = a;
}

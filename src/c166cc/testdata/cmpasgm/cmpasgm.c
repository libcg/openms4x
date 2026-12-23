/* CMPASGM: '(m = v) op K', m a word in memory and v a word register variable: m is stored from v, then v is copied
   into a scratch register for the compare (stock 069 f_5640E 0x57132: mov [0xE268], r8; mov r4, r8;
   cmp r4, #0x0064). Off: cmp r8, #0x0064. Checked by make check. */
typedef unsigned short uint16;
extern uint16 f_51480(void);
extern uint16 x_E268, x_E26E;

void f_5640E(void)
{
    uint16 b;
    b = f_51480();
    if ((x_E268 = b) >= 100)
        x_E26E++;
    x_E26E = b;
}

/* BYTE8SR (one-family rule, 069 f_5BD0C): comparing a byte register variable in r8..r11
   against a struct-pointer byte member evaluates the member first into rl4, then copies
   r8..r11 into r5 (movb rl4, [r9+#disp]; mov r5, r8; cmpb rl5, rl4). */
typedef unsigned char uint8;
typedef unsigned short uint16;
struct rec { uint8 a; uint8 b; uint8 c; };
extern uint8 v_40000, v_40001;

uint8 f_10000(struct rec *p)
{
    uint8 s = v_40000;
    uint8 r = 0;
    uint8 x = p->a;
    if (s == 0 && x < p->b)
        r = 1;
    v_40001 = x;
    return r;
}

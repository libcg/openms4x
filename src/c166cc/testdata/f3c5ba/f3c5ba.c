/* f_3C5BA rules: WIDARG8, LSXSCR and the scoped pragmas kcmpall, reloadpref, ifreload, kcmpany.
   The bodies are cut down from f_3C5BA (069 0x3C5BA, 037 twin f37_3E7BE). */
typedef unsigned char uint8; typedef signed char sint8;
typedef unsigned int uint16;
typedef int sint16;
typedef long sint32; typedef unsigned long uint32;
extern uint16 v_40F32, x_E32C, v_40F24, v_40F30, v_40F4C;
extern uint16 f_51184(uint32 pp), f_51200(uint16 a, uint16 b), f_51210(uint16 a, uint16 b);
extern sint16 f_51220(sint16 a, uint16 b);
extern sint32 f_51230(sint32 a);
uint16 g_40F9A;
extern sint8 s_40F33;

/* WIDARG8: mapv in R9 (no byte half); stock copies it to r4 and extends into r13 */
void f_01000(void)
{
    uint16 mapv;
    mapv = f_51184(0x001D3B4C);
    v_40F30 = f_51200(f_51184(0x001D3BAC) << 8, (uint16)(uint8)mapv << 7);
    g_40F9A = mapv;
}

/* LSXSCR: a byte widened to a word and passed as a 32-bit argument is extended into a scratch
   register first (movbz r4, [0x8415]; mov r5, r4; ashr r5, #15; mov r12, r4; mov r13, r5) */
extern uint8 v_40415;
extern sint32 f_51240(sint32 a);
sint32 f_01100(void)
{
    return f_51240((sint32)(sint16)v_40415 << 12);
}

/* ARGSPILLW (wrong-code fix): a byte call result spilled across a later argument's call and passed for a word
   parameter is widened before the push (`movbz r4, rl4; mov [-r0], r4`; stock 069 f_59348 0x5935C). Off: the raw
   word is pushed, so the parameter's high byte is whatever the callee left in rh4. Checked by `make check`. */
typedef unsigned char uint8; typedef signed char sint8; typedef unsigned int uint16; typedef int sint16;
extern uint8 f_50E22(uint16 a), f_50760(uint16 a);
extern sint8 f_50780(uint16 a);
extern uint8 f_51A16(uint16 a, uint16 b), f_51A40(uint16 a, sint16 b);
extern uint8 v_40100;
extern uint16 v_40102;

void f_59348(void) { v_40100 = f_51A16(f_50E22(v_40102), f_50760(v_40102)); }
void f_59380(void) { v_40100 = f_51A40(f_50E22(v_40102), f_50780(v_40102)); }

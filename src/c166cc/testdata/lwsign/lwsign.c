/* LWSIGN (wrong-code fix): a word-to-word cast that changes the sign, widened as a long operand, keeps the cast:
   (sint16)(u - 0x8000) is sign-extended (`mov r3, r2; ashr r3, #15`), (uint16)(s - 5) zero-extended. Checked by
   `make check` (on and off). */
typedef unsigned int uint16;
typedef int sint16;
typedef long sint32;
extern uint16 v_40100, v_40102;
extern sint16 v_s16_40104;
extern sint32 x_s32_E37C;

void f_10000(void)
{
	x_s32_E37C = (sint32)(sint16)(v_40100 - 0x8000) + (sint16)(v_40102 - 0x8000);
}

void f_10100(void)
{
	x_s32_E37C = (sint32)(sint16)v_40100 + (uint16)(v_s16_40104 - 5);
}

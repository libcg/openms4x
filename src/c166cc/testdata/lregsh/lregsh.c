/* LREGSH (wrong-code fix), LHOMEFB (support fix), LCMPZSK. Checked by `make check` (on, and each off).
   LREGSH: `t >>= 7` on a long register variable shifts both words (`mov r4, hi; shr lo, #7; shr hi, #7; shl r4, #9;
   or lo, r4`), not only the low word; `<<=` and a signed `>>=` are `t = t op k`.
   LHOMEFB: the long parameter a, left without a saved register pair (t and r took them), stays homed on the stack
   instead of failing.  LCMPZSK: `a <= 0x842` false-jumps `cmp r13, #0; jmpr cc_NE, skip; cmp r12, #0x842;
   skip: jmpr cc_UGT` (off: the NE goes straight to the target). Shape of f_1904A. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef unsigned long uint32;
typedef long sint32;
extern uint32 f_51628(uint32 a, uint16 b);
extern void f_51000(uint16 x);

uint16 f_10000(uint32 a, uint8 b)
{
	uint16 r;
	uint32 t;
	if (a <= 0x0842) {
		r = (uint16)(f_51628(a, b) >> 7);
	} else {
		t = f_51628(a - 0x0842, b);
		t >>= 7;
		t += 0x0842;
		if (t > 0xFFFF)
			r = 0xFFFF;
		else
			r = t;
	}
	return r;
}

uint32 f_10100(uint32 a)
{
	uint32 t;
	sint32 s;
	t = f_51628(a, 3);
	t <<= 3;
	s = (sint32)f_51628(a, 5);
	s >>= 2;
	f_51000(1);
	return t + (uint32)s;
}

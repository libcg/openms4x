/* MULARG byte-in-mem * 3 into r12 (069 f_30560 0x30DC2, 037 f37_33A7E 0x341CC) and kcmpany with CMPZD2 + r8 target
   (069 f_30560 0x309CC, 0x30F38). Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
typedef short sint16;
extern uint8 v_40432, v_401E9;
extern sint16 v_408BA;
extern const uint16 c_706E6;
extern sint16 f_51584(sint16 x, sint16 lo, sint16 hi);

void f_30560(void)
{
	uint16 w9;
	sint16 s8;
	#pragma c166cc kcmpany
	w9 = f_51584((((uint16)v_40432 * 3) >> 2) - 0x30, -0x30, 0x7F);
	if (v_408BA != 0) {
		if (v_408BA > 0) {
			s8 = v_408BA - (c_706E6 << v_401E9);
			if (s8 > 0) v_408BA = s8;
			else v_408BA = 0;
		} else {
			s8 = (c_706E6 << v_401E9) + v_408BA;
			if (s8 < 0) v_408BA = s8;
			else v_408BA = 0;
		}
	}
	v_408BA = w9;
}

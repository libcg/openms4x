/* SWSRC_EXACT: a switch with shared labels and a default branch keeps compares
   in pure source order (f_1FB76: 0,5,4,0x14,0x24). Without default, SWSHRGRP applies. */
extern unsigned char v_401E2, v_40001;
void f_10000(void)
{
	switch (v_401E2) {
	case 0: v_40001 = 1; break;
	case 5: v_40001 = 2; break;
	case 4:
	case 0x14:
	case 0x24: v_40001 = 3; break;
	case 6: v_40001 = 4; break;
	default: v_40001 = 5; break;
	}
}
void f_10100(void)
{
	switch (v_401E2) {
	case 0: v_40001 = 1; break;
	case 5: v_40001 = 2; break;
	case 4:
	case 0x14:
	case 0x24: v_40001 = 3; break;
	case 6: v_40001 = 4; break;
	}
}

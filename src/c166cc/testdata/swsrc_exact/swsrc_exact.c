/* SWSRC_EXACT (support): pragma keeps switch compares in pure source order
   including shared labels (f_1FB76: 0,5,4,0x14,0x24). Checked by make check. */
extern unsigned char v_401E2, v_40001;
#pragma c166cc swsrc_exact on
void f_10000(void)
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
#pragma c166cc swsrc_exact off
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

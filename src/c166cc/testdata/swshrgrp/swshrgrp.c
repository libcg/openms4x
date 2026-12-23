/* SWSHRGRP: with shared case labels, the label groups are compared in ascending order of their lowest value and the
   values inside one group in source order. Stock: 069 f_2E418 (group {2,1} then 0x5A, 0xA5: `cmpb #2; cmpb #1`) and
   twin f37_32306; f_1BE7E / f37_1B3F2 ({4,2}: #4 then #2); f_2EF40 / f37_32CF0 ({0xFEFE,0xECEC}); matched f_3AFA6
   (`case 7: case 9: ... case 6:` -> 6, 7, 9) is unchanged. Off: every case ascending (#1, #2 / #2, #4). */
extern unsigned char v_401E2, v_40001, v_400F7;
extern void f_10000(void), f_10010(void), f_10020(void);
void f_2E418(void)
{
	switch (v_401E2) {
	case 2:
	case 1:
		v_40001 = 1;
		break;
	case 0x5A:
		v_40001 = 2;
		break;
	case 0xA5:
		v_40001 = 3;
		break;
	}
}
void f_3AFA6(void)
{
	switch (v_400F7) {
	case 7:
	case 9:
		f_10010();
		f_10020();
		break;
	case 6:
		f_10000();
		f_10010();
		f_10020();
		break;
	}
}
void f_1BE7E(void)
{
	switch (v_401E2) {
	case 4:
	case 2:
		v_40001 = 1;
		break;
	}
}

/* LONGBR UC / list: '#pragma c166cc longbr EQ,UC' ... 'longbr off' keeps the EQ/NE and cc_UC jmpr
   branches in the region as jmpa even when the short form fits (f_32C92 fault-clear if/else, 069
   0x34456/0x34462 and 0x346A4/0x346B0, 037 twins). A bare longbr and 'longbr EQ' still skip cc_UC. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint16 v_40208, v_40210;
extern uint8 v_40100;
void f_10000(void) {
#pragma c166cc longbr EQ,UC
	if ((v_40208 & 0x20) == 0) {
		v_40210 &= ~0x20;
	} else {
		v_40100 = 0;
	}
#pragma c166cc longbr off
	if ((v_40208 & 0x20) == 0) {
		v_40210 &= ~0x20;
	} else {
		v_40100 = 1;
	}
}

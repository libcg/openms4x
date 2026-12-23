/* IDXCOPY: '#pragma c166cc idxcopy' before an indexed byte store v[..][i] whose index was just
   decremented ('--i'): stock (f_32C92 fill loop) loads the value, decrements, copies the index
   'mov r5, rN' and stores through r5. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 v_40928[256], v_40A96[256], v_40970, v_40ADE;
void f_10000(void) {
	uint16 i;
	i = 0x100;
	do {
		--i;
#pragma c166cc idxcopy
		v_40928[i] = v_40970;
		v_40A96[i] = v_40ADE;
	} while (i != 0);
}

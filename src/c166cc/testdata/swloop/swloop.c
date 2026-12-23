/* SWLOOP: inside '#pragma c166cc swloop off' ... 'swloop on' liveness does not treat a switch body
   as a loop, so a stored value (f_32C92: v_40C0C from lerp_u16) is released and the following
   subtraction reuses its register. Outside the region the stored value stays protected. */
#pragma c166cc liveness on
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 v_4020D, v_40973, v_40C0D;
extern uint16 v_40958, v_40AC6;
extern const uint8 c_70B09, c_70B37;
extern uint16 v_40C0C, v_40C0A;
uint16 f_20200(uint16 a, uint16 b, uint16 c);
void f_10000(void) {
	switch (v_4020D) {
	case 0:
#pragma c166cc swloop off
		v_40C0C = f_20200(v_40C0C, (uint16)v_40973 << 8, (uint16)c_70B37 << 8);
		v_40958 = c_70B09 - (uint16)v_40C0D;
#pragma c166cc swloop on
		v_40C0A = f_20200(v_40C0A, (uint16)v_40973 << 8, (uint16)c_70B37 << 8);
		v_40AC6 = c_70B09 - (uint16)v_40C0D;
		break;
	case 1:
		v_40958 = 1;
		break;
	}
}

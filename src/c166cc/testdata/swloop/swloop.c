/* A word stored straight from a call result (f_32C92: v_40C0C / v_40C0A from lerp_u16)
   releases its register when the next load reads an overlapping byte of the same word
   (v_40C0D / v_40C0B). */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 v_4020D, v_40973, v_40C0B, v_40C0D;
extern uint16 v_40958, v_40AC6;
extern const uint8 c_70B09, c_70B37;
extern uint16 v_40C0C, v_40C0A;
uint16 f_20200(uint16 a, uint16 b, uint16 c);
void f_10000(void) {
	switch (v_4020D) {
	case 0:
		v_40C0C = f_20200(v_40C0C, (uint16)v_40973 << 8, (uint16)c_70B37 << 8);
		v_40958 = c_70B09 - (uint16)v_40C0D;
		v_40C0A = f_20200(v_40C0A, (uint16)v_40973 << 8, (uint16)c_70B37 << 8);
		v_40AC6 = c_70B09 - (uint16)v_40C0B;
		break;
	case 1:
		v_40958 = 1;
		break;
	}
}

/* R1 MDLINDST: an MDL read-back stays protected until a store through a pointer register (or a label or a
   call), not only until the end of the next statement (the shape of f_36E88 069 0x37760 / 0x37400).
   Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef int bit;

struct row { uint8 *a, *b; const uint8 *c; uint8 pad[48]; };
extern const struct row c_6CB1C[];
extern uint8 y_40402;
extern bit b_FD3E_3, b_FD3E_4;

void f_10000(void)
{
	*c_6CB1C[y_40402].a = 0;
	*c_6CB1C[y_40402].b = 0;
	if (*c_6CB1C[y_40402].c == 5) {
		b_FD3E_4 = 0;
		*c_6CB1C[y_40402].a = *c_6CB1C[y_40402].c;
	}
}

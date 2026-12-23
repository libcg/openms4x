/* LPRODRUN: a run of long product statements (stock 069 f_328BE 0x329A4): the long call result stored just before
   keeps R4:R5, so the first product goes to R2:R3 (mulu r2, r1); its MDL read-back is dropped because the next
   statement is another product; the second product reuses the constant factor still in R1.
   Off: the first product takes R4, reads MDL back, and the constant is loaded again.  Checked by make check. */
typedef unsigned char uint8;
typedef long sint32;
typedef unsigned long uint32;
extern sint32 f_510EC(sint32 a, sint32 b);
extern sint32 v_408FC, x_E378, x_E37C;
extern const uint8 c_70B12, c_70B11;
extern int v_40900;

void f_328BE(void)
{
	v_408FC = f_510EC(v_408FC, v_40900);
	x_E378 = (uint32)c_70B12 * 1800;
	x_E37C = (uint32)c_70B11 * 1800;
}

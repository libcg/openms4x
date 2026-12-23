/* VOLREADB: `(void)v;` of a volatile byte in memory is a load into a free scratch byte register (the word case,
   VOLREAD, reads into ONES); stock 069 f_53A3A 0x53B00 `movb rl4, [0x80B3]`, the value then unused. Off: an
   error, as before. Checked by `make check`. */
typedef unsigned char uint8;
extern volatile uint8 v_400B3, v_400B4;
extern bit b_FD80_1;

void f_53A3A(void)
{
	(void)v_400B3;
	if ((uint8)~v_400B4 != v_400B3)
		b_FD80_1 = 1;
}

/* MBRFIRST: a byte memory variable compared, as a word, with a computed right side (no call) computes the right
   side first, then extends the byte, and the compare is signed (stock 069 f_5E538 0x5E578, 0x2E572, 0x5297C,
   0x2C7E0). Off: the byte is read first and the compare is unsigned. Checked by `make check`. */
typedef unsigned char uint8;
extern uint8 v_40152, v_401E3, v_4007F, v_40001;
extern const uint8 c_70A80;
void f_40000(void)
{
	if (v_40152 < (c_70A80 >> 1) + 1)
		v_40001 = 1;
}
void f_40020(void)
{
	if (v_4007F > v_401E3 + 2)
		v_40001 = 2;
}

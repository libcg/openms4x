/* TRAPI: _trap(n) emits the software interrupt `trap #n` (stock: 069 f_6184E, five `trap #0x68; trap #0x69` pairs,
   and its 037 twin f37_56BEE; f_441EC #0x67, f_5E538 / f_63918 #0x60). The register cache is kept across it:
   at 0x61B32 rl4 still holds the tested i_FC4D, so the store of 5 uses rl5. Off: _trap is an ordinary call
   (unbound name). */
extern unsigned char i_F900;   /* 430069: 0xF900 */
extern unsigned char i_FC4D;   /* 430069: 0xFC4D */
extern void f_49A78(void), f_5EED2(void);
void f_61B50(void)
{
	f_49A78();
	if (i_FC4D) {
		_trap(0x68);
		_trap(0x69);
		i_F900 = 5;
	} else {
		f_5EED2();
		i_F900 = 0;
	}
}

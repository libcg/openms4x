/* KCMPLDI: KCMPLD also keeps an internal-RAM byte (0xF600-0xFDFF) that was loaded and compared with an immediate:
   i_FB59 compared with 0 and 0x30, then c_70A73 loaded into rl3 and i_FB65 into rl2 (f_543F4 069 0x54D66).
   Off: i_FB65 loaded into rl5. */
extern unsigned char i_FB58, i_FB59, i_FB63, i_FB65;
extern const unsigned char c_70A73;
void f_10000(void) {
	i_FB63 = i_FB58;
	if (i_FB59 > 0 && i_FB59 < 0x30) {
		i_FB65 += c_70A73;
		if (i_FB65 < c_70A73)
			i_FB65 = 0xFF;
	}
}

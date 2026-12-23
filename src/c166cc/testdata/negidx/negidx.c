/* NEGIDX: -(word array element) and -(pointer->word member) as a call argument are read straight into the
   argument register (f_29A00 `mov r13, [r4+#0x8800]; neg r13`, f37_3FC58 `mov r13, [r6+#0x0106]; neg r13`) */
struct s106 { unsigned pad[0x83]; unsigned w; };
extern unsigned v_40800[], v_40300;
extern unsigned char v_40088;
extern struct s106 *v_40302;
extern unsigned f_51308(unsigned a, unsigned b);
void f_10000(void) {
	v_40300 = f_51308(v_40300, -v_40800[v_40088]);
	v_40300 = f_51308(v_40300, -v_40302->w);
}

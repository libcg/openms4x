/* BCALLRF (wrong-code fix): a byte compare whose right side is a call and whose left side is an indirect byte
   (a member through a register pointer) makes the call first, then reads the byte into another register:
   calls; movb rl5, [r9+#0x00BE]; cmpb rl5, rl4.  Before, the byte was read into rl4 first and lost to the call
   (cmpb rl4, rl4).  Shape of f_3BF6A 0x3C29A.  Off: the old order.  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned int uint16;
struct s { uint8 pad[0xBE]; uint8 a; uint8 pad2[0x25]; uint8 b; };
extern struct s v_s_40C6A[2];
extern uint8 f_518F6(uint16 a, uint16 b);
extern const uint8 c_70B8E;
extern bit b_FD42_12, b_FDAE_1;
extern uint8 x_E000;
void f_401C0(void)
{
	struct s *p;
	if (b_FD42_12)
		p = v_s_40C6A + 1;
	else
		p = v_s_40C6A;
	if (p->a < f_518F6(p->b, c_70B8E))
		b_FDAE_1 = 1;
	x_E000 = p->a;
}

/* the same for a byte frame local (R3.6) on the left: calls; movb rl5, [r0]; cmpb rl5, rl4 (f_11A1A 0x11C1C) */
extern uint8 f_51174(uint8 a, uint8 b);
extern uint8 x_E002, x_E004;
void f_401D0(void)
{
	auto uint8 m;
	m = x_E002;
	if (m <= f_51174(x_E004, c_70B8E))
		m = f_51174(x_E004, c_70B8E);
	x_E000 = m;
}

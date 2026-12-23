/* LCALLSAVE (wrong-code fix): a 32-bit operation whose left value sits in caller-saved registers and whose
   right side contains a call pushes the left pair (low word, then high word) before the right side and pops
   it after (high word, then low word).  Before, the call clobbered the left value, so the operation used the
   right result (or whatever the call left) as its left operand.  Covers *, /, + - & | ^, the low word of a
   long truth value (now tested in both words by LTRUE), and a long compare whose two sides both contain calls.  A left value
   in the callee-saved r6-r9 is left alone.  Off: the old code.  Checked by make check. */
typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned int uint16;
typedef unsigned long uint32;

extern uint32 f_5F09A(void);
extern uint16 f_5022A(void);
extern uint16 f_50060(uint32 p);
extern uint16 f_51480(uint32 a, uint16 b);
extern uint32 xl_E378;
extern uint32 xl_E37C;
extern uint16 v_4070C;
extern uint8 v_40175;

/* the f_543F4 draft shape: the product written as one expression */
void f_10000(void)
{
	xl_E378 = f_5F09A() * f_51480((uint32)f_50060(0x001E22C4) * (uint16)((sint8)v_40175 + 0x0400), 0x0400) + v_4070C;
}

void f_10100(void)
{
	uint32 d;
	d = f_5F09A();
	xl_E378 = d * f_51480((uint32)f_50060(0x001E22C4) * (uint16)((sint8)v_40175 + 0x0400), 0x0400) + v_4070C;
}

void f_10200(void) { xl_E378 = f_5F09A() * f_5022A(); }
void f_10300(void) { xl_E378 = f_5F09A() + f_5022A(); }
void f_10400(void) { xl_E378 = f_5022A() + f_5F09A(); }
void f_10500(void) { xl_E378 = f_5F09A() - f_5022A(); }
void f_10600(void) { xl_E378 = f_5F09A() & f_5022A(); }
void f_10700(void) { xl_E378 = xl_E37C * f_5022A(); }
uint32 f_10800(uint32 a) { return a * f_5022A(); }
void f_10900(void) { xl_E378 = xl_E37C / f_5F09A(); }
void f_10A00(void) { if (f_5022A() < f_5F09A()) v_4070C = 1; }
uint16 f_10B00(void) { return (uint16)(f_5022A() + f_5F09A()); }
void f_10C00(void) { if (f_5022A() + f_5F09A()) v_4070C = 1; }

/* already right before: the local is kept in r8:r9 */
void f_10D00(void)
{
	uint32 d;
	d = f_5F09A();
	xl_E378 = d + f_5022A();
}

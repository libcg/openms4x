/* R10.21d SXIND: a signed word read through a pointer, widened to a long argument, is loaded into the scratch
   pair, sign-extended there and moved (the shape of f_5CD9E 069 0x5CECA and its 430037 twin:
   `mov r4,[r7+#0x4E]; mov r5,r4; ashr r5,#15; mov r12,r4; mov r13,r5`). Checked by `make check`. */
typedef unsigned int uint16;
typedef int sint16;
typedef long sint32;

struct rec { uint16 a; sint16 b; sint16 c; uint16 d; };
extern sint16 f_51AFE(sint32 x);

void f_10000(struct rec *p)
{
	p->d = f_51AFE((sint32)p->b + (sint32)(p->c >> 2));
	p->d = f_51AFE((sint32)(sint16)p->a + (sint32)(p->c >> 2));
}

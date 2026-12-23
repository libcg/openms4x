/* A member of a member of an indexed global structure element (`r[0].y.b.hi`) is its own object: two members
   of the same union type (x and y) must not share one address. Checked by `make check`. */
typedef unsigned char uint8;
typedef unsigned int uint16;
union w16b { uint16 w; struct { uint8 lo, hi; } b; };
struct rec { uint16 a; union w16b x; uint8 c; union w16b y; };
extern struct rec r_40C6A[2];
extern uint8 x_E300, x_E301, x_E302;

void f_10000(void)
{
	x_E300 = r_40C6A[0].x.b.hi;
	x_E301 = r_40C6A[0].y.b.hi;
	x_E302 = r_40C6A[1].y.b.hi;
}

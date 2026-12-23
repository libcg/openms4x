/* CDDP: the address of a link-script layout symbol in a 32-bit integer member is a .dp (24-bit physical address
   as a 32-bit word, the ROM-check range tables of the trailer). Off -> refused (no address suffix). */
typedef unsigned long uint32;
typedef unsigned short uint16;
extern const unsigned char __mon0_start[], __mon0_end[];
struct range { uint32 a; uint32 b; };
const struct range tab_6FDBE[1] = {   /* 430069: 0x6FDBE */
	{ (uint32)__mon0_start, (uint32)__mon0_end }
};

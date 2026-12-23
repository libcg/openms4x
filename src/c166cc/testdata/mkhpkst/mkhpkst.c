/* MKHPKST: storing a word RHS in r4 through *(huge_uint16 *)_mkhp(K, seg) (K > 15, seg word reg) loads K into r5,
   copies r4->r10, moves r5->r4 and seg->r5, and stores [r4], r10 under exts r5, #1.
   Off: builds the _mkhp pair directly in r10:r11. Checked by `make check`. */
typedef unsigned short uint16;
typedef unsigned short huge_uint16;
void f(uint16 seg, uint16 *p) /* 430069: 0x0B774 */
{
    *(huge_uint16 *)_mkhp(0xA0F2, seg) = *p;
}

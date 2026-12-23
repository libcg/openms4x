/* B8RCAST: a byte operation whose right operand is a word register variable without a byte half (R8-R15) copies it to a scratch first (`mov r5, r9; subb rl4, rl5`, stock 069 f_34C8C 0x350DA). Off -> the compiler stops ("no byte form of r9").
   Checked by make check. */
typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned short uint16;
typedef short sint16;
typedef unsigned long uint32;
union w16b { uint16 w; struct { uint8 lo, hi; } b; };
struct rec {
    uint32 m_40928, m_4092C, m_40930;
    uint16 m_4093C;
    union w16b m_40952;
    sint16 m_40960;
    uint8 m_40974, m_40975;
    uint8 m_40976[256];
};
extern uint16 i_FDAE;
extern uint16 div_u32_u16_sat(uint32 a, uint16 b);
extern uint16 div_frac_u16_sat(uint16 a, uint16 b);
extern uint16 f_2FFEE(sint16 a);
extern uint8 v_4007F;

void f_34C8C(struct rec *p, uint16 k, uint16 *f)
{
    uint16 t, u;
    i_FDAE = *f;
    t = f_2FFEE(k);
    u = p->m_40976[(uint8)(p->m_40975 - (uint8)t)];
    p->m_4093C = t + u;
    *f = i_FDAE;
}

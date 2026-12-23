/* NEGRV: `t = -p->m` with t a word register variable (R8-R15) loads the member straight into t and negates it there (stock 069 f_34C8C `t = -p->m_40960`: mov r9, [r7+#..]; neg r9). Off -> load into a scratch and copy.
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
    t = -p->m_40960;
    u = f_2FFEE(t);
    p->m_4093C = t + u;
    *f = i_FDAE;
}

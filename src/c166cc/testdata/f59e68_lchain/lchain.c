typedef unsigned int uint16;
typedef int sint16;
typedef long sint32;

struct bk {
    uint16 pad[39];
    uint16 m_40CB8;
    sint32 m_40CBA;
    sint16 m_40CBE;
};

void f_59E68(struct bk *p)
{
    p->m_40CB8 = p->m_40CBA = p->m_40CBE = 0;
}

typedef unsigned char uint8;
typedef unsigned short uint16;

struct s {
    uint8 pad[0x2A];
    uint16 w2A;
    uint16 w2C;
    uint8 b2E;
};

extern struct s *p_E50E;

void f_10000(void)
{
    p_E50E->b2E = 0;
    p_E50E->w2A = p_E50E->w2C = 0;
}

typedef unsigned char uint8;

struct s {
    uint8 pad[0xC5];
    uint8 bC5;
};

extern struct s *p25_C93E;
extern uint8 v25_E049;
extern uint8 v25_CA3F;
extern const uint8 c25_48397;

void f25_37488(void)
{
    struct s *p = p25_C93E;
    if (v25_E049 > c25_48397) {
        if (v25_CA3F == 0)
            v25_CA3F = p->bC5;
    }
}

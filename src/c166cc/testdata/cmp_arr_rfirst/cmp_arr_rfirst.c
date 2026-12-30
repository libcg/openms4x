typedef unsigned char uint8;
typedef unsigned short uint16;

struct elem {
    uint8 f0, f1, f2, f3, f4, f5;
};

extern struct elem s25_D500[];
extern uint8 v25_D4E3;
extern uint8 v25_D4FE;

void f25_367A2(uint8 j)
{
    if ((v25_D4E3 & 0x30) == (s25_D500[j].f4 & 0x30))
        v25_D4FE = 1;
}

typedef unsigned int uint16;
extern uint16 i_FDAC;
extern bit b_FDAC_1, b_FDAC_2, b_FDAC_3, b_FDAC_4, b_FDAC_5;
extern void f_5844A(void);

#pragma c166cc swtab 6D07E
void f_5D12C(void)
{
    if (b_FDAC_4) {
        switch (i_FDAC & 0x000F) {
        case 0:
        case 1:
            b_FDAC_1 = 1;
            break;
        case 2:
        case 3:
            b_FDAC_2 = 1;
            break;
        case 6:
        case 7:
            b_FDAC_3 = 1;
            break;
        }
    } else if (b_FDAC_5) {
        b_FDAC_1 = 0;
    }
    f_5844A();
}
#pragma c166cc swtab off

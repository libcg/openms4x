/* Scoped pragma swdefjmp (C166CC_SWDEFJMP): switch default jump threaded through an else-skip jump to a return label keeps jmpr/jmpa instead of collapsing to rets (069 f_38F34 0x3921E, 037 f37_3BB5A 0x3BE10). */
typedef unsigned char uint8;
extern uint8 v_403DB, v_40D0F;
extern bit b_FD3C_10;

void f_38F34(void)
{
    if (b_FD3C_10) {
#pragma c166cc swdefjmp
        switch (v_403DB) {
        case 0:
            v_40D0F = 1;
            break;
        case 1:
            v_40D0F = 2;
            break;
        }
#pragma c166cc swdefjmp off
    } else {
        v_40D0F = 0;
    }
}

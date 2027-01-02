/* pred_leaves.c - MS42 bit-returning condition predicates. */
#include "ms42.h"
#include "globals.h"

extern uint8 v_F73B;
extern uint8 v_C42E, v_C442;
extern const uint8 c_48165;
extern bit b_FD3C_2, b_FD3C_3;
extern uint16 w_FA5C;
extern const uint16 c_48454;
extern bit b_FD02_14;
extern uint16 w_CF58, w_CF5A, w_CF56;

bit f_124A8(void) /* 0110C6: 0x124A8 */
{
    return v_F73B == 0 || v_F73B == 5;
}

bit f_124BE(void) /* 0110C6: 0x124BE */
{
    return v_C42E < c_48165;
}

bit f_124D0(void) /* 0110C6: 0x124D0 */
{
    return v_C42E < c_48165 && v_C442 == 0;
}

bit f_124E8(void) /* 0110C6: 0x124E8 */
{
    return (v_F73B == 0 || v_F73B == 5 || b_FD3C_2) && v_C42E < c_48165;
}

bit f_1250E(void) /* 0110C6: 0x1250E */
{
    return (v_F73B == 0 || v_F73B == 5 || b_FD3C_2 || b_FD3C_3) && v_C42E < c_48165;
}

bit f_12538(void) /* 0110C6: 0x12538 */
{
    return b_FD3C_2 && v_C42E < c_48165;
}

bit f_1254E(void) /* 0110C6: 0x1254E */
{
    return (b_FD3C_2 || b_FD3C_3) && v_C42E < c_48165;
}

bit f_1256A(void) /* 0110C6: 0x1256A */
{
    return (b_FD3C_2 || b_FD3C_3) && v_C42E < c_48165 && v_C442 == 0;
}

bit f_1258C(void) /* 0110C6: 0x1258C */
{
    return (v_F73B == 0 || v_F73B == 5) && v_C442 == 0 && w_FA5C < c_48454 && !b_FD02_14;
}

bit f_125B8(void) /* 0110C6: 0x125B8 */
{
#if SW_GEN >= 0x0110AB
    if (v_C42E < c_48165 && w_CF58 > 0) {
#else
    if ((v_F73B == 0 || v_F73B == 5) && w_CF58 > 0) {
#endif
        w_CF58 = w_CF58 - 1;
        return 1;
    }
    w_CF58 = 0;
    return 0;
}

bit f_125DC(void) /* 0110C6: 0x125DC */
{
    if ((v_F73B == 0 || v_F73B == 5) && v_C442 == 0 && w_CF5A > 0) {
        w_CF5A = w_CF5A - 1;
        return 1;
    }
    w_CF5A = 0;
    return 0;
}

bit f_1269C(void) /* 0110C6: 0x1269C */
{
#if SW_GEN >= 0x0110AB
    if (v_C42E < c_48165 && w_CF56 > 0) {
#else
    if (b_FD3C_2 && v_C42E < c_48165 && w_CF56 > 0) {
#endif
        w_CF56 = w_CF56 - 1;
        return 1;
    }
    w_CF56 = 0;
    return 0;
}

extern uint8 v_C372;

bit f_12606(void) /* 0110C6: 0x12606 */
{
    return (b_FD3C_2 || b_FD3C_3) && v_C42E < c_48165 && v_C442 == 0 && !b_FD02_14 &&
           (v_C372 == 0 || v_C372 == 6 || v_C372 == 8);
}

#if SW_GEN >= 0x0110AB
extern bit b_FD0C_11, b_FD0E_0, b_FD0E_2, b_FD0E_6;
extern volatile uint8 v_C1C0, v_C1C9;
bit f_12644(void) /* 0110C6: 0x12644 */
{
    return (b_FD3C_2 || b_FD3C_3) && v_C42E < c_48165 &&
           !((b_FD0C_11 || b_FD0E_0) && v_C1C0 != 3 && v_C1C0 != 4 && v_C1C0 != 5) &&
           !((b_FD0E_2 || b_FD0E_6) && v_C1C9 != 4 && v_C1C9 != 5);
}
#else
extern bit b25_FD04_6, b25_FD06_1, b25_FD18_9, b25_FD18_10, b25_FD2E_2, b25_FD2E_3;
extern uint8 v25_E044, v25_E049;
extern const uint8 c25_4816E, c25_48171;
bit f_12644(void) /* 0110C6: 0x12644 */
{
    return (b25_FD2E_2 || b25_FD2E_3) && v25_E044 < c25_48171 &&
           v25_E049 >= c25_4816E && b25_FD04_6 &&
           (b25_FD06_1 || !(b25_FD18_9 || b25_FD18_10));
}
#endif

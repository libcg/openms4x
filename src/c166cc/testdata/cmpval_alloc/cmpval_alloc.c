/* Allocate CMPVAL result register after evaluating condition. */
#include "../../../ms43/ms43.h"
extern uint16 w_F800, w_F802;
uint16 test_cmpval_alloc(void) /* 430069: 0x10000 */
{
    return (w_F800 > w_F802) + 1;
}

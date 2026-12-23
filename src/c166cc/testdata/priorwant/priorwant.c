/* PRIORWANT: _prior(x) passed as a call argument (want r12..r15) emits prior r12, r4 directly. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint16 v_41AEC;
extern uint8 f_46C5A(uint8 ch);

#pragma c166cc liveness on
void f_46D88(void)
{
    if (v_41AEC != 0 && f_46C5A(_prior(v_41AEC)) != 0)
        v_41AEC &= ~(0x8000u >> _prior(v_41AEC));
}

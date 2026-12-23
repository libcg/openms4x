/* STCMPB: a byte store clears flags so a following zero test emits cmpb.
   Shape of f_30FC8 0x3118A. Off: the load's flags are reused. Checked by make check. */
typedef unsigned char uint8;
extern uint8 v_401EF;
extern const uint8 c_70B43;
void f_10000(void)
{
    if ((v_401EF = c_70B43) == 0)
        v_401EF = 1;
}

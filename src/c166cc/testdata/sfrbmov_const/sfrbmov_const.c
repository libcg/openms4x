typedef unsigned char uint8;
extern volatile uint8 v_FF1C;
extern volatile uint8 v_FF1E;
extern volatile uint8 v_FE60;
extern uint8 v_E000, v_E001, v_E002;

void f_10000(void)
{
    v_E002 = v_FE60;
    v_E000 = v_FF1C;
    v_E001 = v_FF1E;
}

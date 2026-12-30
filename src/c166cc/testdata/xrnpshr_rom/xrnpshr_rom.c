typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 v_E000, v_E001;
extern const uint16 c_70400;

void f_10000(void)
{
    v_E000 = c_70400 >> 8;
    v_E001 = c_70400;
}

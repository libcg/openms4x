/* CALLSTKEEP (scoped pragma, f_10000 and its 037 twin): after a byte call result is stored to memory
   (calls; movb [0x8119], rl4), CALLST leaves the result register without a store descriptor, so the
   next byte load takes it. Under '#pragma c166cc callstkeep' the stored result keeps its descriptor
   and the next byte load takes the other scratch register, as stock does at 069 0x10030
   (movb rl5, [0x8119]; cmpb rl5, #0xFF). f_10100 repeats the shape without the pragma. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint8 v_40119, v_4011A, v_404D7;
extern uint16 v_404D6;
extern const uint16 c_709BC;
extern bit b_FD1E_11;
uint8 f_51174(uint8 a, uint8 b);
uint16 f_51184(uint16 a, uint16 b);
void f_10000(void)
{
#pragma c166cc callstkeep
    v_404D6 = f_51184(v_404D6, c_709BC);
    v_40119 = f_51174(v_40119, v_404D7);
    v_4011A = f_51174(v_4011A, v_404D7);
    v_404D7 = 0;
    if (v_40119 >= 0xFF && v_4011A >= 0xFF) b_FD1E_11 = 0;
#pragma c166cc callstkeep off
}
void f_10100(void)
{
    v_404D6 = f_51184(v_404D6, c_709BC);
    v_40119 = f_51174(v_40119, v_404D7);
    v_4011A = f_51174(v_4011A, v_404D7);
    v_404D7 = 0;
    if (v_40119 >= 0xFF && v_4011A >= 0xFF) b_FD1E_11 = 0;
}

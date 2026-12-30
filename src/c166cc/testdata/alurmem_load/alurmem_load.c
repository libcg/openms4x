typedef unsigned int uint16;
extern uint16 w_C9DC, w_C9DE;

void f_10000(void)
{
    if (w_C9DC != 1) {
        w_C9DE = (w_C9DE | w_C9DC) << 1;
    }
}

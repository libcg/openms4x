typedef unsigned char uint8;
typedef unsigned short uint16;
typedef unsigned long uint32;
extern uint8 v_41B88, v_41B89, v_41B8A, v_41B8B;
extern uint16 v_41B90;
extern uint32 v_41AE4;
void f_10000(void)
{
    uint8 b[4];
    b[3] = v_41B8B;
    b[2] = v_41B8A;
    b[1] = v_41B89;
    b[0] = v_41B88;
    v_41AE4 = *(uint32 *)b;
}
void f_10001(void)
{
    uint8 a[2];
    uint8 b[4];
    a[0] = v_41B88;
    a[1] = v_41B89;
    b[3] = v_41B8B;
    b[2] = v_41B8A;
    b[1] = a[1];
    b[0] = a[0];
    v_41AE4 = *(uint32 *)b;
    v_41B90 = *(uint16 *)a;
}

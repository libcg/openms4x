/* R3.7e BYTELEAF (scoped #pragma c166cc byteleaf): in a leaf function, a byte local that finds
   r6/r7 taken uses the next free parameter register r12..r15 as a word register instead of
   saving r8/r9 (ds2_read_fault_memory, 069 0x1FD16 / 037 0x24DB8). Checked by make check. */
typedef unsigned char uint8;
extern uint8 v_40000, v_40001, v_40002, v_40003;

#pragma c166cc byteleaf on
void f_10000(void)
{
    uint8 a, b, c;
    a = v_40000;
    b = v_40001;
    c = v_40002;
    v_40003 = a + b + c;
}
#pragma c166cc byteleaf off

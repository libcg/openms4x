/* RHSCALLMW (wrong-code fix): in a word read-modify-write through memory whose right side is a call returning a byte
   (RHSCALLM), the byte is zero/sign-extended before it is added (stock 069 f_5640E 0x5716A: calls 0x0D:0x029A;
   movbz r4, rl4; ...; add r2, r4). Off: the word was added from the unextended register. Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint16 x_arr_E284[];
extern uint8 f_5029A(void);
extern uint16 x_E270;

void f_5640E(void)
{
    x_arr_E284[x_E270] += f_5029A();
}

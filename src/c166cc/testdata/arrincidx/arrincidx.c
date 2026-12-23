/* ARRINCIDX: a byte element of a memory array stepped with a variable index builds its pointer index first
   (stock 069 f_5640E 0x56754: movbz r4, [0x8088]; mov r5, #0x818C; add r5, r4; movb rl4, [r5]; subb rl4, #1; movb [r5], rl4; twin 037 f37_2A082 0x2A34A).
   Off: the base is loaded first. Checked by make check. */
typedef unsigned char uint8;
extern uint8 v_u8_arr_4018C[], v_40088;

void f_5640E(void)
{
    v_u8_arr_4018C[v_40088]--;
}

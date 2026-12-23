/* WARRBASE: a word element of a memory array indexed by a variable in memory is stepped (++, --, +=, ...) through a
   pointer built base first (stock 069 f_5640E 0x5717E: mov r4, #0xE290; movbz r5, [0x8089]; shl r5, #1;
   add r4, r5; mov r5, [r4]; add r5, #1; mov [r4], r5). Off: the index is built first. Checked by make check. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint16 x_arr_E290[], x_arr_E284[];
extern uint8 v_40089, f_5029A(void);
extern uint16 x_E270;

void f_5640E(void)
{
    x_arr_E284[v_40089] += f_5029A();
    x_arr_E290[v_40089]++;
    x_arr_E290[x_E270]++;    /* word index: not covered, same code on and off */
}

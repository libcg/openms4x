/* HUGEGPINC: '*p++ = v' through a huge byte pointer held in memory reads the whole pointer, steps both words in
   memory with sub/subc ONES and stores through EXTS.  Off: only the low word was read and stepped, and the store
   went to the near address (wrong code).  Checked by make check. */
typedef unsigned char uint8;
typedef unsigned char huge_uint8;
extern huge_uint8 *v_41AE4;
extern uint8 v_41B86;

void f_10000(void)
{
	*v_41AE4++ = v_41B86;
}

void f_10001(uint8 x)
{
	*v_41AE4++ = x;
}

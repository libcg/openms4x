/* LHUGE (wrong-code fix): a long stored through a _huge pointer is under one `exts rS, #2`.
   Off: `exts rS, #1` covers only the low word. Checked by `make check`. */
typedef unsigned int uint16; typedef unsigned long uint32;
typedef unsigned long huge_uint32;
void f_40100(huge_uint32 *p, uint32 v)
{
	*p = v;
}
void f_40200(huge_uint32 *p)
{
	*p = 5;
}

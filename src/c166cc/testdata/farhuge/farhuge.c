/* FARHUGE (wrong-code fix): a _far pointer (page:offset) cast to a _huge pointer (24-bit linear) is converted,
   lo | hi << 14 and hi >> 2, in a fresh pair and moved into the argument pair (stock 069 f_4A344 0x4A374).
   Off: the page:offset pair is passed unchanged as a linear address. Checked by `make check`. */
typedef unsigned int uint16;
typedef unsigned int far_uint16;
typedef unsigned int huge_uint16;
extern const far_uint16 * fv_0E45A;
extern void f_3FAD8(huge_uint16 *dst, uint16 *src, uint16 n);
void f_4A344(uint16 *src)
{
    f_3FAD8((huge_uint16 *)fv_0E45A, src, 2);
}

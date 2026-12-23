/* One-family rule INLANDTOP (C166CC_INLANDTOP): inlined bit function returning an && chain uses top=1 in g_R (matching s_return) so a negated final bit emits jnb ..., L; jmpr cc_UC, F (069 f_59842 0x5995E, 037 f37_4049C 0x405B8). */
extern bit b_FDAE_0, b_FDAE_2, b_FDAE_3, b_FDAE_14;

inline bit lam_b3_ok(void) { return b_FDAE_0 && !b_FDAE_2 && !b_FDAE_14; }

void f_59842(void)
{
    b_FDAE_3 = lam_b3_ok();
}

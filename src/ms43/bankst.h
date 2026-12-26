/* bankst.h - the two-instance (per-bank) RAM records.
 * Two RAM blocks hold the same variables twice; copy 1 sits STRIDE bytes above copy 0.  The same
 * calibration maps feed both copies and the code updates both alike, so each block is one record per
 * bank: BANK_A(k) / BANK_B(k), k = 0 or 1.  Members are named after their copy-0 430069 address
 * (m_40C70 = v_40C70 in bank 0, v_40DDE in bank 1); their meaning is not known yet.  430037 has the
 * same members at shifted offsets (block B is 0x10 shorter).  Only members whose two copies are used
 * are listed; the rest is padding. */
#ifndef BANKST_H
#define BANKST_H

#if SW_VERSION == 430069
#include "ver/430069/layout.h"
#elif SW_VERSION == 430066
#include "ver/430066/layout.h"
#elif SW_VERSION == 430064
#include "ver/430064/layout.h"
#elif SW_VERSION == 430056
#include "ver/430056/layout.h"
#elif SW_VERSION == 430055
#include "ver/430055/layout.h"
#elif SW_VERSION == 430070
#include "ver/430070/layout.h"
#elif SW_VERSION == 430037
#include "ver/430037/layout.h"
#else
#error "Unsupported SW_VERSION"
#endif

/* union w16b (a word whose bytes are also read on their own) is in ms43.h */
union w32w { uint32 l; sint32 s; struct { uint16 lo, hi; } w; };

#define BANK_A_STRIDE       0x16E                /* block A, both versions */

#if SW_GEN >= 430056
struct bank_a {
    uint16  m_40950;
    uint8 pad0[0x4];
    uint16  m_40956;
    uint8 pad1[0x2];
    uint16  m_4095A;
    uint16  m_4095C;
    uint16  m_4095E;
    uint8 pad2[0xB];
    uint8   m_4096B;
    uint8   m_4096C;
    uint8 pad3[0x2];
    uint8   m_4096F;
    uint8   m_40970;
    uint8 pad4[0x1];
    uint8   m_40972;
    uint8   m_40973;
    uint8   m_40974;
    uint8 pad5[0x103];
    uint8   m_40A78;
    uint8   m_40A79;
    uint8 pad6[0x1];
    uint8   m_40A7B;
    uint8   m_40A7C;
    uint8   m_40A7D;
    uint8   m_40A7E;
    uint8   m_40A7F;
    uint8   m_40A80;
    uint8   m_40A81;
    uint8   m_40A82;
    uint8   m_40A83;
    uint8   m_40A84;
    uint8 pad7[0xC];
    uint8   m_40A91;
    uint8   m_40A92;
    uint8 pad8[0x2];
    uint8   m_40A95;
    uint8 pad9[0x20];
    uint16  m_40AB6;
    uint16  m_40AB8;
    uint8 pad10[0x4];
};
#else
struct bank_a {
    uint16  m_40950;
    uint8 pad0[0x4];
    uint16  m_40956;
    uint8 pad1[0x2];
    uint16  m_4095A;
    uint16  m_4095C;
    uint16  m_4095E;
    uint8 pad2[0xB];
    uint8   m_4096B;
    uint8   m_4096C;
    uint8 pad3[0x2];
    uint8   m_4096F;
    uint8   m_40970;
    uint8 pad4[0x1];
    uint8   m_40972;
    uint8   m_40973;
    uint8   m_40974;
    uint8 pad5[0x103];
    uint8   m_40A78;
    uint8   m_40A79;
    uint8 pad6[0x1];
    uint8   m_40A7B;
    uint8   m_40A7C;
    uint8   m_40A7D;
    uint8   m_40A7E;
    uint8   m_40A7F;
    uint8   m_40A80;
    uint8   m_40A81;
    uint8   m_40A82;
    uint8   m_40A83;
    uint8   m_40A84;
    uint8 pad7[0xC];
    uint8   m_40A91;
    uint8   m_40A92;
    uint8 pad8[0x2];
    uint8   m_40A95;
    uint8 pad9[0x20];
    uint16  m_40AB6;
    uint16  m_40AB8;
    uint8 pad10[0x4];
};
#endif
extern struct bank_a bka_40950[2];
#define BANK_A(k)           (bka_40950[k])

struct bkb_w0 { uint16 b0:1, b1:1, lo:6, b8:1, b9:1, hi:6; };   /* word 0 of a block-B bank */
#if SW_GEN >= 430066
struct bank_b {
    struct bkb_w0 m_40C6A;   /* bit 8 is read on its own */
    uint8 pad0[0x2];
    uint16  m_40C6E;
    uint16  m_40C70;
    union w16b m_40C72;   /* b.hi: byte 40C73 */
    uint16  m_40C74;
    uint16  m_40C76;
    uint16  m_40C78;
    uint16  m_40C7A;
    uint8 pad2[0x1];
    uint8   m_40C7D;
    uint16  m_40C7E;
    uint16  m_40C80;
    union w16b m_40C82;   /* b.hi: byte 40C83 */
    uint16  m_40C84;
    uint16  m_40C86;
    uint16  m_40C88;
    uint16  m_40C8A;
    uint8 pad4[0x4];
    union w16b m_40C90;   /* b.hi: byte 40C91 */
    union w16b m_40C92;   /* b.hi: byte 40C93 */
    uint16  m_40C94;
    uint16  m_40C96;
    uint16  m_40C98;
    union w32w m_40C9A;
    uint16  m_40C9E;
    uint16  m_40CA0;
    uint8 pad7[0x4];
    uint16  m_40CA6;
    uint16  m_40CA8;
    uint8 pad8[0x2];
    uint16  m_40CAC;
    uint16  m_40CAE;
    uint16  m_40CB0;
    uint16  m_40CB2;
    uint16  m_40CB4;
    uint16  m_40CB6;
    uint16  m_40CB8;
    union w32w m_40CBA;
    sint16  m_40CBE;   /* 430069 offset 0x54 */
    uint16 m_40CC0;
    uint16  m_40CC2;
    uint16  m_40CC4;
    uint16  m_40CC6;
    uint16  m_40CC8;
    union w32w m_40CCA;
    uint16  m_40CCE;
    uint16  m_40CD0;
    uint8 pad13[0x2];
    uint16  m_40CD4;
    uint16  m_40CD6;
    uint16  m_40CD8;
    uint16  m_40CDA;
    sint16  m_40CDC;
    sint16  m_40CDE[8];
    uint16  m_40CEE;
    uint16  m_40CF0;
    uint16  m_40CF2;
    sint16  m_40CF4;
    sint16  m_40CF6[8];
    uint16  m_40D06;
    uint16  m_40D08;
    uint8   m_40D0A;
    uint8   m_40D0B;
    uint8   m_40D0C;
    uint8   m_40D0D;
    uint8   m_40D0E;
    uint8   m_40D0F;
    uint8   m_40D10;
    uint8   m_40D11;
    uint8   m_40D12;
    uint8 pad16b[0x3];
    uint8   m_40D16;
    uint8   m_40D17;
    uint8   m_40D18;
    uint8   m_40D19;
    uint8 pad17b[0x1];
    uint8   m_40D1B;
    uint8   m_40D1C;
    uint8   m_40D1D;
    uint8   ti_ad_fac_fac;
    uint8   ti_ad_add_fac;
    uint8 pad18[0x1];
    uint8   m_40D21;
    uint8 pad19[0x1];
    uint8   m_40D23;
    uint8   m_40D24;
    uint8   m_40D25;
    uint8   m_40D26;
    uint8   m_40D27;
    uint8   m_40D28;
    uint8 pad20[0x1];
    union w16b m_40D2A;
    uint8 pad21[0x1];
    uint8   m_40D2D;
    uint8   m_40D2E;
    uint8   m_40D2F;
    uint8 pad23a[0x2];
    uint8   m_40D32;
    uint8 pad23b[0x1];
    uint16  m_40D34;
    uint16  m_40D36;
    uint8   m_40D38;
    uint8   m_40D39;
    uint8   m_40D3A;
    uint8   m_40D3B;   /* 430069 offset 0xD1 */
    uint8   m_40D3C;
    uint8   m_40D3D;
    uint16  m_40D3E;
    uint16  m_40D40;
    uint16  m_40D42;
    uint16  m_40D44;
    sint16  m_40D46;
    uint16  m_40D48;
    uint16  m_40D4A;
    uint8   m_40D4C;
    uint8   m_40D4D;
    uint8   m_40D4E;
    uint8   m_40D4F;
    uint8   m_40D50;
    uint8   m_40D51;
    uint8   m_40D52;
    uint8 pad28[0x1];
    uint16  m_40D54;
    uint16  m_40D56;
    uint16  m_40D58;
    uint16  m_40D5A;
    uint16  m_40D5C;
    uint16  m_40D5E;
    uint16  m_40D60;
    uint8   m_40D62;   /* 430069 offset 0xF8 */
    uint8 pad29[0x1];
    uint16  m_40D64;
    uint16  m_40D66;
    uint32  m_40D68;
    uint8   m_40D6C;
    uint8 pad31[0x1];
    uint8   m_40D6E;
    uint8   m_40D6F;
    uint8   m_40D70;
    uint8 pad32[0x13];
    uint16  m_40D84;
    uint16  m_40D86;
    uint16  m_40D88;
    uint16  m_40D8A;
    uint16  m_40D8C;
    uint16  m_40D8E;
    uint16  m_40D90;   /* 430069 offset 0x126 */
    uint16  m_40D92;
    uint16  m_40D94;
    uint16  m_40D96;
    uint16  m_40D98;
    uint16  m_40D9A;
    uint16  m_40D9C;
    uint16  m_40D9E;
    uint16  m_40DA0;
    uint16  m_40DA2;
    uint16  m_40DA4;
    uint16  m_40DA6;
    uint16  m_40DA8;
    uint16  m_40DAA;
    uint8 pad35[0x2];
    uint16  m_40DAE;
    uint8   m_40DB0;
    uint8   m_40DB1;   /* 430069 offset 0x147 */
    uint8   m_40DB2;
    uint8   m_40DB3;
    uint8   m_40DB4;
    uint8   m_40DB5;
    uint8   m_40DB6;
    uint8   m_40DB7;
    uint16  m_40DB8;
    uint16  m_40DBA;
    uint16  m_40DBC;
    uint16  m_40DBE;
    uint16  m_40DC0;   /* 430069 offset 0x156 */
    uint16  m_40DC2;   /* 430069 offset 0x158 */
    uint8 pad36b[0x4];
    union w16b m_40DC8;   /* b.hi: byte 40DC9 */
    union w16b m_40DCA;   /* b.hi: byte 40DCB */
    uint16  m_40DCC;
    uint16  m_40DCE;
    uint8 pad38[0x8];
};
#elif SW_GEN >= 430064
struct bank_b {
    struct bkb_w0 m_40C6A;   /* bit 8 is read on its own */
    uint8 pad0[0x2];
    uint16  m_40C6E;
    uint16  m_40C70;
    union w16b m_40C72;   /* b.hi: byte 40C73 */
    uint16  m_40C74;
    uint16  m_40C76;
    uint16  m_40C78;
    uint16  m_40C7A;
    uint8 pad2[0x1];
    uint8   m_40C7D;
    uint16  m_40C7E;
    uint16  m_40C80;
    union w16b m_40C82;   /* b.hi: byte 40C83 */
    uint16  m_40C84;
    uint16  m_40C86;
    uint16  m_40C88;
    uint16  m_40C8A;
    uint8 pad4[0x4];
    union w16b m_40C90;   /* b.hi: byte 40C91 */
    union w16b m_40C92;   /* b.hi: byte 40C93 */
    uint16  m_40C94;
    uint16  m_40C96;
    uint16  m_40C98;
    union w32w m_40C9A;
    uint16  m_40C9E;
    uint16  m_40CA0;
    uint8 pad7[0x4];
    uint16  m_40CA6;
    uint16  m_40CA8;
    uint8 pad8[0x2];
    uint16  m_40CAC;
    uint16  m_40CAE;
    uint16  m_40CB0;
    uint16  m_40CB2;
    uint16  m_40CB4;
    uint16  m_40CB6;
    uint16  m_40CB8;
    union w32w m_40CBA;
    sint16  m_40CBE;   /* 430069 offset 0x54 */
    uint16 m_40CC0;
    uint16  m_40CC2;
    uint16  m_40CC4;
    uint16  m_40CC6;
    uint16  m_40CC8;
    union w32w m_40CCA;
    uint16  m_40CCE;
    uint16  m_40CD0;
    uint8 pad13[0x2];
    uint16  m_40CD4;
    uint16  m_40CD6;
    uint16  m_40CD8;
    uint16  m_40CDA;
    sint16  m_40CDC;
    sint16  m_40CDE[8];
    uint16  m_40CEE;
    uint16  m_40CF0;
    uint16  m_40CF2;
    sint16  m_40CF4;
    sint16  m_40CF6[8];
    uint16  m_40D06;
    uint16  m_40D08;
    uint8   m_40D0A;
    uint8   m_40D0B;
    uint8   m_40D0C;
    uint8   m_40D0D;
    uint8   m_40D0E;
    uint8   m_40D0F;
    uint8   m_40D10;
    uint8   m_40D11;
    uint8   m_40D12;
    uint8 pad16b[0x2];
    uint8   m_40D16;
    uint8   m_40D17;
    uint8   m_40D18;
    uint8   m_40D19;
    uint8 pad17b[0x1];
    uint8   m_40D1B;
    uint8   m_40D1C;
    uint8   m_40D1D;
    uint8   ti_ad_fac_fac;
    uint8   ti_ad_add_fac;
    uint8 pad18[0x1];
    uint8   m_40D21;
    uint8 pad19[0x1];
    uint8   m_40D23;
    uint8   m_40D24;
    uint8   m_40D25;
    uint8   m_40D26;
    uint8   m_40D27;
    uint8   m_40D28;
    union w16b m_40D2A;
    uint8 pad21[0x1];
    uint8   m_40D2D;
    uint8   m_40D2E;
    uint8   m_40D2F;
    uint8 pad23a[0x2];
    uint8   m_40D32;
    uint8 pad23b[0x1];
    uint16  m_40D34;
    uint16  m_40D36;
    uint8   m_40D38;
    uint8   m_40D39;
    uint8   m_40D3A;
    uint8   m_40D3B;   /* 430069 offset 0xD1 */
    uint8   m_40D3C;
    uint8   m_40D3D;
    uint16  m_40D3E;
    uint16  m_40D40;
    uint16  m_40D42;
    uint16  m_40D44;
    sint16  m_40D46;
    uint16  m_40D48;
    uint16  m_40D4A;
    uint8   m_40D4C;
    uint8   m_40D4D;
    uint8   m_40D4E;
    uint8   m_40D4F;
    uint8   m_40D50;
    uint8   m_40D51;
    uint8   m_40D52;
    uint8 pad28[0x1];
    uint16  m_40D54;
    uint16  m_40D56;
    uint16  m_40D58;
    uint16  m_40D5A;
    uint16  m_40D5C;
    uint16  m_40D5E;
    uint16  m_40D60;
    uint8   m_40D62;   /* 430069 offset 0xF8 */
    uint8 pad29[0x1];
    uint16  m_40D64;
    uint16  m_40D66;
    uint32  m_40D68;
    uint8   m_40D6C;
    uint8 pad31[0x1];
    uint8   m_40D6E;
    uint8   m_40D6F;
    uint8   m_40D70;
    uint8 pad32[0x13];
    uint16  m_40D84;
    uint16  m_40D86;
    uint16  m_40D88;
    uint16  m_40D8A;
    uint16  m_40D8C;
    uint16  m_40D8E;
    uint16  m_40D90;   /* 430069 offset 0x126 */
    uint16  m_40D92;
    uint16  m_40D94;
    uint16  m_40D96;
    uint16  m_40D98;
    uint16  m_40D9A;
    uint16  m_40D9C;
    uint16  m_40D9E;
    uint16  m_40DA0;
    uint16  m_40DA2;
    uint16  m_40DA4;
    uint16  m_40DA6;
    uint16  m_40DA8;
    uint16  m_40DAA;
    uint8 pad35[0x2];
    uint16  m_40DAE;
    uint8   m_40DB0;
    uint8   m_40DB1;   /* 430069 offset 0x147 */
    uint8   m_40DB2;
    uint8   m_40DB3;
    uint8   m_40DB4;
    uint8   m_40DB5;
    uint8   m_40DB6;
    uint8   m_40DB7;
    uint16  m_40DB8;
    uint16  m_40DBA;
    uint16  m_40DBC;
    uint16  m_40DBE;
    uint16  m_40DC0;   /* 430069 offset 0x156 */
    uint16  m_40DC2;   /* 430069 offset 0x158 */
    uint8 pad36b[0x4];
    union w16b m_40DC8;   /* b.hi: byte 40DC9 */
    union w16b m_40DCA;   /* b.hi: byte 40DCB */
    uint16  m_40DCC;
    uint16  m_40DCE;
    uint8 pad38[0x8];
};
#else
struct bank_b {
    struct bkb_w0 m_40C6A;   /* bit 8 is read on its own */
    uint8 pad0[0x2];
    uint16  m_40C6E;
    uint16  m_40C70;
    union w16b m_40C72;   /* b.hi: byte 40C73 */
    uint16  m_40C74;
    uint16  m_40C76;
    uint16  m_40C78;
    uint16  m_40C7A;
    uint8 pad2[0x1];
    uint8   m_40C7D;
    uint16  m_40C7E;
    uint16  m_40C80;
    union w16b m_40C82;   /* b.hi: byte 40C83 */
    uint16  m_40C84;
    uint16  m_40C86;
    uint16  m_40C88;
    uint16  m_40C8A;
    uint8 pad4[0x4];
    union w16b m_40C90;   /* b.hi: byte 40C91 */
    union w16b m_40C92;   /* b.hi: byte 40C93 */
    uint16  m_40C94;
    uint16  m_40C96;
    uint16  m_40C98;
    union w32w m_40C9A;
    uint16  m_40C9E;
    uint16  m_40CA0;
    uint8 pad7[0x4];
    uint16  m_40CA6;
    uint16  m_40CA8;
    uint8 pad8[0x2];
    uint16  m_40CB0;   /* 430069 offset 0x46 */
    uint16  m_40CB2;
    uint16  m_40CB4;   /* 430069 offset 0x4A */
    uint16  m_40CB6;   /* 430069 offset 0x4C */
    uint16  m_40CB8;
    union w32w m_40CBA;
    sint16  m_40CBE;   /* 430069 offset 0x54 */
    uint16 m_40CC0;
    uint16  m_40CC2;   /* 430069 offset 0x58 */
    uint16  m_40CC4;
    uint16  m_40CC6;   /* 430069 offset 0x5C */
    uint16  m_40CC8;   /* 430069 offset 0x5E */
    union w32w m_40CCA;
    uint16  m_40CCE;   /* 430069 offset 0x64 */
    uint16  m_40CD0;   /* 430069 offset 0x66 */
    uint8 pad13[0x2];
    uint16  m_40CD4;   /* 430069 offset 0x6A */
    uint16  m_40CD6;   /* 430069 offset 0x6C */
    uint16  m_40CD8;   /* 430069 offset 0x6E */
    uint16  m_40CDA;   /* 430069 offset 0x70 */
    sint16  m_40CDC;   /* 430069 offset 0x72 */
    sint16  m_40CDE[8];
    uint16  m_40CEE;   /* 430069 offset 0x84 */
    uint16  m_40CF0;   /* 430069 offset 0x86 */
    uint16  m_40CF2;   /* 430069 offset 0x88 */
    sint16  m_40CF4;   /* 430069 offset 0x8A */
    sint16  m_40CF6[8];
    uint16  m_40D06;   /* 430069 offset 0x9C */
    uint16  m_40D08;   /* 430069 offset 0x9E */
    uint8   m_40D0A;   /* 430069 offset 0xA0 */
    uint8   m_40D0B;   /* 430069 offset 0xA1 */
    uint8   m_40D0C;   /* 430069 offset 0xA2 */
    uint8   m_40D0D;   /* 430069 offset 0xA3 */
    uint8   m_40D0E;   /* 430069 offset 0xA4 */
    uint8   m_40D0F;   /* 430069 offset 0xA5 */
    uint8   m_40D10;
    uint8   m_40D11;
    uint8   m_40D12;   /* 430069 offset 0xA8 */
    uint8 pad16b[0x2];
    uint8   m_40D16;   /* 430069 offset 0xAC */
    uint8   m_40D17;
    uint8   m_40D18;
    uint8   m_40D19;   /* 430069 offset 0xAF */
    uint8 pad17b[0x1];
    uint8   m_40D1B;   /* 430069 offset 0xB1 */
    uint8   m_40D1C;   /* 430069 offset 0xB2 */
    uint8   m_40D1D;   /* 430069 offset 0xB3 */
    uint8   ti_ad_fac_fac;   /* 430069 offset 0xB4 */
    uint8   ti_ad_add_fac;   /* 430069 offset 0xB5 */
    uint8 pad18[0x1];
    uint8   m_40D21;   /* 430069 offset 0xB7 */
    uint8 pad19[0x1];
    uint8   m_40D23;   /* 430069 offset 0xB9 */
    uint8   m_40D24;   /* 430069 offset 0xBA */
    uint8   m_40D25;   /* 430069 offset 0xBB */
    uint8   m_40D26;   /* 430069 offset 0xBC */
    uint8   m_40D27;   /* 430069 offset 0xBD */
    uint8   m_40D28;   /* 430069 offset 0xBE */
    union w16b m_40D2A;   /* 430069 offset 0xC0 */
    uint8 pad20[0x1];
    uint8   m_40D2D;   /* 430069 offset 0xC3 */
    uint8   m_40D2E;   /* 430069 offset 0xC4 */
    uint8   m_40D2F;   /* 430069 offset 0xC5 */
    uint8 pad22a[0x2];
    uint8   m_40D32;
    uint8 pad22b[0x1];
    uint16  m_40D34;   /* 430069 offset 0xCA */
    uint16  m_40D36;   /* 430069 offset 0xCC */
    uint8   m_40D38;   /* 430069 offset 0xCE */
    uint8   m_40D39;
    uint8   m_40D3A;   /* 430069 offset 0xD0 */
    uint8   m_40D3B;   /* 430069 offset 0xD1 */
    uint8   m_40D3C;   /* 430069 offset 0xD2 */
    uint8   m_40D3D;   /* 430069 offset 0xD3 */
    uint16  m_40D3E;   /* 430069 offset 0xD4 */
    uint16  m_40D40;   /* 430069 offset 0xD6 */
    uint16  m_40D42;   /* 430069 offset 0xD8 */
    uint16  m_40D44;   /* 430069 offset 0xDA */
    sint16  m_40D46;   /* 430069 offset 0xDC */
    uint16  m_40D48;   /* 430069 offset 0xDE */
    uint16  m_40D4A;   /* 430069 offset 0xE0 */
    uint8   m_40D4C;   /* 430069 offset 0xE2 */
    uint8   m_40D4D;   /* 430069 offset 0xE3 */
    uint8   m_40D4E;   /* 430069 offset 0xE4 */
    uint8   m_40D4F;   /* 430069 offset 0xE5 */
    uint8   m_40D50;   /* 430069 offset 0xE6 */
    uint8   m_40D51;   /* 430069 offset 0xE7 */
    uint8   m_40D52;   /* 430069 offset 0xE8 */
    uint8 pad27[0x1];
    uint16  m_40D54;   /* 430069 offset 0xEA */
    uint16  m_40D56;   /* 430069 offset 0xEC */
    uint16  m_40D58;   /* 430069 offset 0xEE */
    uint16  m_40D5A;   /* 430069 offset 0xF0 */
    uint16  m_40D5C;   /* 430069 offset 0xF2 */
    uint16  m_40D5E;   /* 430069 offset 0xF4 */
    uint16  m_40D60;   /* 430069 offset 0xF6 */
    uint8   m_40D62;   /* 430069 offset 0xF8 */
    uint8 pad28[0x1];
    uint16  m_40D64;   /* 430069 offset 0xFA */
    uint16  m_40D66;   /* 430069 offset 0xFC */
    uint32  m_40D68;   /* 430069 offset 0xFE */
    uint8   m_40D6C;   /* 430069 offset 0x102 */
    uint8 pad30[0x1];
    uint8   m_40D6E;   /* 430069 offset 0x104 */
    uint8   m_40D6F;   /* 430069 offset 0x105 */
    uint8   m_40D70;   /* 430069 offset 0x106 */
    uint8 pad31[0x13];
    uint16  m_40D84;   /* 430069 offset 0x11A */
    uint16  m_40D86;   /* 430069 offset 0x11C */
    uint16  m_40D88;   /* 430069 offset 0x11E */
    uint16  m_40D8A;   /* 430069 offset 0x120 */
    uint16  m_40D8C;   /* 430069 offset 0x122 */
    uint16  m_40D8E;   /* 430069 offset 0x124 */
    uint16  m_40D90;   /* 430069 offset 0x126 */
    uint16  m_40D92;   /* 430069 offset 0x128 */
    uint16  m_40D94;   /* 430069 offset 0x12A */
    uint16  m_40D96;   /* 430069 offset 0x12C */
    uint16  m_40D98;   /* 430069 offset 0x12E */
    uint16  m_40D9A;   /* 430069 offset 0x130 */
    uint16  m_40D9C;   /* 430069 offset 0x132 */
    uint16  m_40D9E;   /* 430069 offset 0x134 */
    uint16  m_40DA0;   /* 430069 offset 0x136 */
    uint16  m_40DA2;   /* 430069 offset 0x138 */
    uint16  m_40DA4;   /* 430069 offset 0x13A */
    uint16  m_40DA6;
    uint16  m_40DA8;   /* 430069 offset 0x13E */
    uint16  m_40DAA;
    uint8 pad34[0x2];
    uint16  m_40DAE;
    uint8   m_40DB2;   /* 430069 offset 0x148 */
    uint8   m_40DB3;   /* 430069 offset 0x149 */
    uint8   m_40DB4;   /* 430069 offset 0x14A */
    uint8   m_40DB5;   /* 430069 offset 0x14B */
    uint16  m_40DB8;   /* 430069 offset 0x14E */
    uint16  m_40DBA;   /* 430069 offset 0x150 */
    uint16  m_40DBC;   /* 430069 offset 0x152 */
    uint16  m_40DBE;   /* 430069 offset 0x154 */
    union w16b m_40DC8;   /* b.hi: byte 40DC9 */   /* 430069 offset 0x15F */
    union w16b m_40DCA;   /* b.hi: byte 40DCB */
    uint8   m_40DB6;   /* 430069 offset 0x14C */
    uint8   m_40DB7;   /* 430069 offset 0x14D */
    uint16  m_40DCC;   /* 430069 offset 0x162 */
    uint16  m_40DCE;   /* 430069 offset 0x164 */
    uint8 pad37[0x8];
};
#endif
extern struct bank_b bkb_40C6A[2];
#define BANK_B(k)           (bkb_40C6A[k])

#endif

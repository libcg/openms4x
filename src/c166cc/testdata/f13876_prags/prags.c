/* Scoped pragmas CMPROMXB, PDCMPPRE, MEMMMSI (069 f_13876, 037 f37_136E8). */
typedef unsigned char uint8;
typedef unsigned int uint16;
typedef struct { const uint16 *p0; const uint16 *p2; const uint8 *p4; const uint16 *p6; const uint16 *p8; const uint16 *pA; const uint16 *pC; } T;
extern const T c_6C172[];
extern const uint8 c_70BCC, c_70BF7;
extern uint8 x_E33B, v_4007F, v_40091;
extern uint16 x_E12E, x_E3F4;
extern bit b_FD10_12;

#pragma c166cc liveness on
void f_13876(void) {
#pragma c166cc cmpromxb
    b_FD10_12 = (x_E33B >= c_70BCC || v_4007F >= c_70BF7);
#pragma c166cc cmpromxb off
#pragma c166cc pdcmppre
    if (++x_E12E < *c_6C172[v_40091].p2) {
#pragma c166cc pdcmppre off
        v_4007F = x_E33B;
    }
#pragma c166cc memmmsi
    x_E3F4 = *c_6C172[v_40091].p8;
#pragma c166cc memmmsi off
}
#pragma c166cc liveness off

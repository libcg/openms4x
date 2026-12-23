/* WIDPROT scoped pragma (069 f_1B3FC 0x1BB1C, 037 f37_1A9C8 0x1B0BE):
 * byte-to-word widening avoids scratch registers holding a loaded word variable. */
typedef unsigned char uint8;
typedef unsigned int uint16;
extern uint16 v_406CC;
extern const uint16 c_70A26;
extern uint8 v_400B6;
extern uint8 v_400C2;
extern void f_1BE7E(void);

void f_1B3FC(void) {
    uint8 vmax;
    vmax = v_400B6;
    if (vmax > 10)
        vmax = 10;
    f_1BE7E();
#pragma c166cc widprot
    if (v_406CC >= c_70A26 && ((uint16)vmax << 7) >= v_406CC) {
#pragma c166cc widprot off
        v_400C2 = vmax;
    }
}

/* RVSTORE (scoped pragma, 069 f_1BE7E 0x1C6A4, 037 f37_1B3F2 0x1BC18): '#pragma c166cc rvstore'
   copies a word register variable into a scratch register before storing it to memory; 'rvstore off'
   restores the direct store. f_10100 repeats the shape without the pragma. Checked by make check. */
typedef unsigned short uint16;
typedef short sint16;
extern sint16 v_406C4;
extern uint16 f_51380(uint16 a, uint16 b, uint16 c);

void f_1BE7E(uint16 a, uint16 b, uint16 c)
{
    uint16 tmp = f_51380(a, b, c);
    if (tmp > 0x7FFF) {
        v_406C4 = 0x7FFF;
    } else {
#pragma c166cc rvstore
        v_406C4 = (sint16)tmp;
#pragma c166cc rvstore off
    }
}

void f_10100(uint16 a, uint16 b, uint16 c)
{
    uint16 tmp = f_51380(a, b, c);
    if (tmp > 0x7FFF)
        v_406C4 = 0x7FFF;
    else
        v_406C4 = (sint16)tmp;
}

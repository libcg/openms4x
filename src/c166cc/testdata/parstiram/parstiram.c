/* PARSTIRAM: byte store of a parameter to IRAM (0xF600..0xFE00) leaves "ld" in cache so a following constant load takes r5. */
typedef unsigned char uint8;
typedef unsigned short uint16;
extern uint8 i_FBEE, i_FBED;

void f_5F6EC(uint16 n)
{
    i_FBEE = (uint8)n;
    i_FBED = 1;
}

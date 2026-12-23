/* sfr_leaves.c - small peripheral-register setup leaves, both software
 * versions. The CAPCOM and timer registers are the same hardware addresses
 * in both; where a leaf also touches scratch RAM those bytes are remapped
 * per version by the shared data table. */
#include "ms43.h"
#include "c167.h"

extern volatile uint16 CC28IC_F178;   /* CAPCOM2 CC28 interrupt control (ESFR) */
extern volatile uint16 CC30IC_F18C;   /* CAPCOM2 CC30 interrupt control (ESFR) */
extern volatile uint16 T8IC_F17C;     /* GPT2 T8 interrupt control (ESFR) */
extern uint16 CCM7_FF28;              /* CAPCOM2 mode register 7 */
extern volatile uint16 T01CON_FF50;   /* GPT1 T0/T1 control */
extern volatile uint16 T78CON_FF20;   /* CAPCOM2 T7/T8 control */
extern volatile uint16 T1IC_FF9E;     /* GPT1 T1 interrupt control */
extern volatile uint16 T1_FE52;       /* GPT1 timer T1 */
extern volatile uint16 T8_F052;       /* GPT2 timer T8 (ESFR) */
extern uint8 i_FBEF, i_FBF0;

/* Disable CC28 interrupt and clear CCM7 channel-0 mode. */
void sfr_cc28_disable(void) /* 430069: 0x5E266 */
{
    _bfld(CC28IC_F178, 0x00FF, 0x0000);   /* CC28IC low byte := 0 */
    _bfld(CCM7_FF28, 0x000F, 0x0000);     /* CCM7 channel-0 mode nibble := 0 */
}

/* Disable CC30 interrupt, clear CCM7 channel-3 mode, and zero i_FBEF/i_FBF0. */
void sfr_cc30_disable(void) /* 430069: 0x5F70A */
{
    _bfld(CC30IC_F18C, 0x00FF, 0x0000);   /* CC30IC low byte := 0 */
    _bfld(CCM7_FF28, 0x0F00, 0x0000);     /* CCM7 channel-3 mode nibble := 0 */
    i_FBF0 = 0;
    i_FBEF = 0;
}

/* Stop timers T1 and T8 and disable their interrupts. */
void sfr_t1_t8_disable(void) /* 430069: 0x5F7E2 */
{
    _bfld(T01CON_FF50, 0x4F00, 0x0000);   /* T01CON high byte bits 0x4F := 0 */
    _bfld(T78CON_FF20, 0x4F00, 0x0000);   /* T78CON high byte bits 0x4F := 0 */
    _bfld(T1IC_FF9E, 0x00FF, 0x0000);     /* T1IC low byte := 0 */
    _bfld(T8IC_F17C, 0x00FF, 0x0000);     /* T8IC low byte := 0 (ESFR) */
}

/* Reset and start timers T1 and T8 with interrupt priorities 0x74/0x75. */
void sfr_t1_t8_start(void) /* 430069: 0x5F7BC */
{
    _bfld(T01CON_FF50, 0x4F00, 0x0000);   /* clear T01CON mode bits 0x4F */
    _bfld(T78CON_FF20, 0x4F00, 0x0000);   /* clear T78CON mode bits 0x4F */
    T1_FE52 = 0x0000;                     /* reload T1 = 0 */
    T8_F052 = 0x0000;                     /* reload T8 = 0 (ESFR) */
    T1IC_FF9E = 0x0074;                   /* T1 interrupt control */
    T8IC_F17C = 0x0075;                   /* T8 interrupt control (ESFR) */
    _bfld(T01CON_FF50, 0x4F00, 0x4400);   /* set T01CON mode bits to 0x44 */
    _bfld(T78CON_FF20, 0x4F00, 0x4400);   /* set T78CON mode bits to 0x44 */
}

extern volatile uint16 CC7IC_F186;    /* XP0IC / CC7IC (ESFR): bit 7 = interrupt enable */
extern volatile uint16 CC26IC_F174;   /* CAPCOM2 CC26 interrupt control (ESFR) */
extern volatile uint16 CC22IC_F16C;   /* CAPCOM2 CC22 interrupt control (ESFR) */
extern volatile uint16 CCM5_FF24;     /* CAPCOM2 mode register 5 */
extern uint16 CCM4_FF22, CCM6_FF26;   /* CAPCOM mode registers 4 and 6 */
extern bit b_FDE8_4, b_FDE8_12, b_FD70_4, b_FD24_10, e_F164_6, P8_FFD4_2, ODP8_F1D6_6, DP8_FFD6_6;
extern uint8 v_40121;

/* Enable CC7 capture/compare interrupt and update b_FDE8 flags. */
void sfr_cc7_irq_enable(void) /* 430069: 0x61212, 430037: 0x56238 */
{
    b_FDE8_4 = 0;
    b_FDE8_12 = 1;
    _bfld(CC7IC_F186, 0x0080, 0x0080);    /* interrupt enable */
}

extern bit e_F1D2_6, DP7_FFD2_6;
extern uint8 i_FBEE, i_FBED;
extern volatile uint16 CC30IC_F18C, CCM7_FF28;

/* sfr_cc30_p76_arm (037 f37_54CAA): configure P7.6 input, arm i_FBEE/i_FBED, enable CC30IC and CCM7 ch2 */
void sfr_cc30_p76_arm(uint16 n) /* 430069: 0x5F6EC */
{
    e_F1D2_6 = 0;
    DP7_FFD2_6 = 0;
    i_FBEE = (uint8)n;
    i_FBED = 1;
    _bfld(CC30IC_F18C, 0x00FF, 0x006B);
    _bfld(CCM7_FF28, 0x0F00, 0x0A00);
}

extern uint8 i_FB94;
extern volatile uint16 CC26_FE74, T7_F050;

/* Arm CC26 compare from T7 and set b_FD70_4. */
void sfr_cc26_t7_arm(void) /* 430069: 0x5F71E, 430037: 0x54CDC */
{
    i_FB94 = 0x3F;
    b_FD70_4 = 1;
#pragma c166cc sfrmvesfr
    CC26_FE74 = T7_F050;
#pragma c166cc sfrmvesfr off
    _bfld(CCM6_FF26, CCM_CH2, 0x0600);
    _bfld(CC26IC_F174, 0x00FF, 0x00D0);
}

/* Disable CC26 interrupt and CCM6 channel-2 mode, clear b_FD70_4. */
void sfr_cc26_disable(void) /* 430069: 0x5F738, 430037: 0x54CF6 */
{
    _bfld(CC26IC_F174, 0x00FF, 0x0000);   /* CC26IC low byte := 0 */
    _bfld(CCM6_FF26, CCM_CH2, 0);         /* CC26 mode off */
    b_FD70_4 = 0;
}

/* Disable CC18 mode/interrupt, drive P8.2 high, and clear b_FD24_10. */
void sfr_cc18_p82_disable(void) /* 430069: 0x1F444, 430037: 0x1FC74 */
{
    _bfld(CCM4_FF22, CCM_CH2, 0);         /* CC18 mode off */
    e_F164_6 = 0;                         /* CC18IC interrupt enable */
    P8_FFD4_2 = 1;
    b_FD24_10 = 0;
    v_40121 = 0;
}

/* Configure P8.6 push-pull input and CCM5 channel-2 capture mode. */
void sfr_cc22_p86_init(void) /* 430069: 0x5F934, 430037: 0x558CC */
{
    ODP8_F1D6_6 = 0;                      /* P8.6 push-pull */
    DP8_FFD6_6 = 0;                       /* P8.6 input */
    _bfld(CCM5_FF24, CCM_CH2, 0x0200);    /* CC22 mode 2 */
    _bfld(CC22IC_F16C, 0x00FF, 0x004D);   /* CC22IC := ILVL 3, GLVL 1, enabled */
}

extern volatile uint16 SSCRIC_FF74, SSCEIC_FF76;   /* SSC receive / error interrupt control */
extern volatile uint16 CC28IC_F178;                /* see above; also the CC28 interrupt of sfr_cc28_p74_reset */
extern volatile uint16 x_E636, x_E634;
extern bit DP7_FFD2_4, P7_FFD0_4, b_FD7E_4, b_FD7E_5, b_FD7E_6, b_FD7E_7;
extern uint8 i_FBEB, i_FBEC;

/* Initialize SSC masks x_E634/x_E636 and enable SSCRIC/SSCEIC interrupts. */
void sfr_ssc_irq_init(void) /* 430069: 0x5F56C, 430037: 0x54B2A */
{
    x_E636 = 0x07FF;
    x_E634 = 0xF800;
    _bfld(SSCRIC_FF74, 0x00FF, 0x0069);   /* SSC receive interrupt: ILVL 10, GLVL 1, enabled */
    _bfld(SSCEIC_FF76, 0x00FF, 0x0068);   /* SSC error interrupt: ILVL 10, GLVL 0, enabled */
    _bfld(CC7IC_F186, 0x00FF, 0x006A);    /* ILVL 10, GLVL 2, enabled */
}

/* Disable CC28 interrupt, set P7.4 input, and clear b_FD7E_4/5. */
void sfr_cc28_p74_reset(void) /* 430069: 0x5E240, 430037: 0x53800 */
{
    _bfld(CC28IC_F178, 0x00FF, 0x0000);   /* CC28 interrupt off */
    DP7_FFD2_4 = 0;                       /* P7.4 input */
    b_FD7E_5 = 0;
    b_FD7E_4 = 0;
    i_FBEB = 0;
    i_FBEC = 0;
    b_FD7E_6 = P7_FFD0_4;                 /* current P7.4 level */
    b_FD7E_7 = 0;
    _bfld(CCM7_FF28, CCM_CH0, 0x000B);    /* CC28 mode 0xB */
    _bfld(CC28IC_F178, 0x00FF, 0x007C);   /* CC28 interrupt: ILVL 15, GLVL 0, enabled */
}

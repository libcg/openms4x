typedef unsigned char uint8;
typedef unsigned long uint32;

extern uint32 v_40DAC;
extern uint32 v_40F1A;
extern uint8 v_40F50;

void t_truth(void) { if (v_40DAC) return; if (v_40F1A) return; v_40F50 = 0; }
void t_false(void) { if (!v_40DAC) v_40F50 = 0; }
void t_eq0(void) { if (v_40DAC == 0) v_40F50 = 0; }
void t_ne0(void) { if (v_40DAC != 0) v_40F50 = 0; }

/* diag_timers.c - MS42 diagnostic timer floors. */
#include "ms42.h"

#define MIN2(x) if ((x) <= 2) (x) = 2;

extern uint8 v_D352, v_D353, v_D357, v_D356, v_D34B, v_D34D, v_D348, v_D34E, v_D34A;
extern uint8 v_D34C, v_D349, v_D34F, v_D355, v_D351, v_D354, v_D350, v_D35C, v_D359;
extern uint8 v_D361, v_D35B, v_D35E, v_D362, v_D35F, v_D360, v_D35D;

/* Raise diagnostic timers that are below 2 up to 2 (counterpart of MS43 diag_timers_floor_2). */
void diag_timers_floor_2(void) /* 0110C6: 0x1A3AA */
{
    MIN2(v_D352)
    MIN2(v_D353)
    MIN2(v_D357)
    MIN2(v_D356)
    MIN2(v_D34B)
    MIN2(v_D34D)
    MIN2(v_D348)
    MIN2(v_D34E)
    MIN2(v_D34A)
    MIN2(v_D34C)
    MIN2(v_D349)
    MIN2(v_D34F)
    MIN2(v_D355)
    MIN2(v_D351)
    MIN2(v_D354)
    MIN2(v_D350)
    MIN2(v_D35C)
    MIN2(v_D359)
    MIN2(v_D361)
    MIN2(v_D35B)
    MIN2(v_D35E)
    MIN2(v_D362)
    MIN2(v_D35F)
    MIN2(v_D360)
    MIN2(v_D35D)
}

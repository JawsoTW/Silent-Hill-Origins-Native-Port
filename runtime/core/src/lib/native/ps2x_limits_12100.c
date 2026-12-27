/* port 12100: no PS2 size limits left in the native pieces (see ps2x_limits_12100.h and core/PS2_LIMITS.md) */
#include "ps2x_limits_12100.h"
#include <stdio.h>
#include <stdlib.h>

int g_ps2xLimits12100 = 1;

void ps2xLimitsInit12100(void)
{
    static int s_done = 0;
    if (s_done)
        return;
    s_done = 1;
    const char *off = getenv("PS2X_12100_OFF");
    g_ps2xLimits12100 = (off && off[0] == '1') ? 0 : 1;
    if (g_ps2xLimits12100)
        fprintf(stderr, "[mem] port 12100: no PS2 size limits in the native pieces (runtime heap gets the old game "
                        "heap range, copies / reads / addresses use the whole window)\n");
    else
        fprintf(stderr, "[mem] port 12100: off (PS2X_12100_OFF=1): the old PS2 sizes\n");
}

void ps2xLimitsHeapLine12100(uint32_t base, uint32_t end)
{
    fprintf(stderr, "[mem] port 12100: the runtime heap also gets guest 0x%X-0x%X (%u KB, the game heap's old range "
                    "in PS2 RAM)\n",
            base, end, end > base ? (end - base) / 1024u : 0u);
}

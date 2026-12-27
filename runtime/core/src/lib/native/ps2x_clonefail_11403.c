/* port 11403: see ps2x_clonefail_11403.h */
#include "ps2x_clonefail_11403.h"
#include <stdio.h>
#include <stdlib.h>

int ps2xCloneFail11403On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_11403_OFF");
        on = !(e && e[0] && e[0] != '0');
    }
    return on;
}

void ps2xCloneDescribe11403(const uint8_t *rdram, Ps2xLd32Fn11403 ld32, uint32_t clump, char *out, size_t outSize)
{
    size_t n = 0;
    int k = 0;
    if (outSize == 0)
        return;
    out[0] = 0;
    if (clump == 0)
    {
        snprintf(out, outSize, "clump 0");
        return;
    }
    n += (size_t)snprintf(out, outSize, "frame +4 0x%X, atomics:", ld32(rdram, clump + 4u));
    {
        const uint32_t head = clump + 8u; /* an atomic's link is at atomic +0x40 (RpClumpForAllAtomics) */
        uint32_t link = ld32(rdram, head);
        while (link != head && link != 0u && k < 16 && n < outSize)
        {
            const uint32_t atomic = link - 0x40u;
            n += (size_t)snprintf(out + n, outSize - n, " 0x%X(frame 0x%X geometry 0x%X)", atomic, ld32(rdram, atomic + 4u),
                                  ld32(rdram, atomic + 0x18u));
            link = ld32(rdram, link);
            ++k;
        }
        if (n < outSize && link != head)
            snprintf(out + n, outSize - n, " ... (list goes on / broken at 0x%X)", link);
        else if (n < outSize && k == 0)
            snprintf(out + n, outSize - n, " none");
    }
}

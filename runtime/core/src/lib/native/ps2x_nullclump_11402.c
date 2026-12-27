/* port 11402: see ps2x_nullclump_11402.h */
#include "ps2x_nullclump_11402.h"
#include <stdlib.h>

int ps2xNullClump11402On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_11402_OFF");
        on = !(e && e[0] && e[0] != '0');
    }
    return on;
}

void ps2xGuestName11402(const uint8_t *str, size_t room, char *out, size_t outSize)
{
    size_t n = 0;
    if (outSize == 0)
        return;
    if (str)
        for (size_t i = 0; i < room && n + 1 < outSize; ++i)
        {
            const uint8_t c = str[i];
            if (c == 0)
                break;
            out[n++] = (c >= 32 && c <= 126) ? (char)c : '?';
        }
    if (n == 0 && outSize > 1)
        out[n++] = '-';
    out[n] = 0;
}

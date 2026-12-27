/* port 13900: see ps2x_gl46_13900.h */
#include "ps2x_gl46_13900.h"
#include <stdio.h>
#include <stdlib.h>

static const int kVersions13900[][2] = {{4, 6}, {4, 5}, {4, 3}, {4, 1}, {3, 3}};
static int g_major13900, g_minor13900;

static int off13900(void)
{
    const char *e = getenv("PS2X_13900_OFF");
    return e && e[0] && e[0] != '0';
}

int ps2xGl13900Versions(int out[][2], int max)
{
    int n = 0;
    if (max <= 0)
        return 0;
    if (off13900())
    {
        out[0][0] = 3, out[0][1] = 3;
        fprintf(stderr, "[window] port 13900: OpenGL 3.3 asked, as before (PS2X_13900_OFF=1)\n");
        return 1;
    }
    for (size_t i = 0; i < sizeof kVersions13900 / sizeof kVersions13900[0] && n < max; ++i, ++n)
        out[n][0] = kVersions13900[i][0], out[n][1] = kVersions13900[i][1];
    return n;
}

void ps2xGl13900Got(int major, int minor)
{
    g_major13900 = major;
    g_minor13900 = minor;
}
int ps2xGl13900Major(void) { return g_major13900; }
int ps2xGl13900Minor(void) { return g_minor13900; }

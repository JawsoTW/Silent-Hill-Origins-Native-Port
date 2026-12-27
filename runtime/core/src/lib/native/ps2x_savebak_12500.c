/* port 12500: SAVE BACKUPS (see ps2x_savebak_12500.h). Plain C: the setting; the copying is in ps2x_save_files.cpp,
   with the rest of the save files. */
#include "ps2x_savebak_12500.h"

#include <stdio.h>
#include <stdlib.h>

static volatile int s_bak12500 = 0;
static const int kKeep12500[kSaveBak12500Count] = {0, 3, 5, 10};
static const char *const kIni12500[kSaveBak12500Count] = {"0", "3", "5", "10"};
static const char *const kMenu12500[kSaveBak12500Count] = {"OFF", "3", "5", "10"};

int ps2xSaveBak12500Available(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_12500_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[saves] port 12500: SAVE BACKUPS %s\n",
                v ? "available (PC SETTINGS > Game > Saves; PS2X_12500_OFF=1: never)" : "never kept (PS2X_12500_OFF=1)");
    }
    return v;
}

static int clamp12500(int v) { return v < 0 || v >= kSaveBak12500Count ? 0 : v; }

int ps2xSaveBak12500Level(void) { return s_bak12500; }
void ps2xSaveBak12500SetLevel(int level) { s_bak12500 = clamp12500(level); }
int ps2xSaveBak12500Parse(const char *t)
{
    int n;
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    n = atoi(t); /* "off" reads as 0 */
    if (n <= 0)
        return 0;
    if (n <= 3)
        return 1;
    if (n <= 7)
        return 2;
    return 3;
}
const char *ps2xSaveBak12500IniName(int level) { return kIni12500[clamp12500(level)]; }
const char *ps2xSaveBak12500MenuName(int level) { return kMenu12500[clamp12500(level)]; }
int ps2xSaveBak12500Keep(void) { return ps2xSaveBak12500Available() ? kKeep12500[clamp12500(s_bak12500)] : 0; }

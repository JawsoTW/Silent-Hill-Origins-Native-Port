/* port 13100: NEW GAME PLUS (see ps2x_ngplus_13100.h). Plain C. */
#include "ps2x_ngplus_13100.h"
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static atomic_int g_enabled = 1; /* port 13105: the line is UNLOCKABLES now, ON by default */
static const char kMagic[8] = {'S', 'H', '0', 'N', 'G', 'P', '1', 0};

int ps2xNgp13100Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_13100_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

int ps2xNgp13100Enabled(void) { return ps2xNgp13100Available() && atomic_load(&g_enabled); }
void ps2xNgp13100SetEnabled(int on) { atomic_store(&g_enabled, on ? 1 : 0); }

int ps2xNgp13100Keeps(int list) { return list == 0 || list == 2 || list == 3 || list == 4; }
int ps2xNgp13100OneOfAKind(int list) { return list == 0 || list == 3 || list == 4; }

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}
static uint32_t get32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

int ps2xNgp13100Write(const char *path, const uint8_t *entries, const uint8_t *lists, int n)
{
    FILE *f;
    uint8_t head[12];
    int i, ok = 1;
    if (!path || n < 0 || n > NGP13100_MAX)
        return 0;
    f = fopen(path, "wb");
    if (!f)
        return 0;
    memcpy(head, kMagic, 8);
    put32(head + 8, (uint32_t)n);
    ok = fwrite(head, 1, sizeof head, f) == sizeof head;
    for (i = 0; ok && i < n; ++i)
    {
        uint8_t rec[4] = {lists[i], 0, 0, 0};
        ok = fwrite(rec, 1, 4, f) == 4 && fwrite(entries + (size_t)i * NGP13100_ENTRY, 1, NGP13100_ENTRY, f) == NGP13100_ENTRY;
    }
    if (fclose(f) != 0)
        ok = 0;
    return ok;
}

int ps2xNgp13100Read(const char *path, uint8_t *entries, uint8_t *lists, int max)
{
    FILE *f;
    uint8_t head[12];
    uint32_t n, i;
    int got = 0;
    if (!path || max <= 0)
        return -1;
    f = fopen(path, "rb");
    if (!f)
        return -1;
    if (fread(head, 1, sizeof head, f) != sizeof head || memcmp(head, kMagic, 8) != 0)
    {
        fclose(f);
        return -1;
    }
    n = get32(head + 8);
    for (i = 0; i < n && got < max; ++i)
    {
        uint8_t rec[4];
        if (fread(rec, 1, 4, f) != 4 || fread(entries + (size_t)got * NGP13100_ENTRY, 1, NGP13100_ENTRY, f) != NGP13100_ENTRY)
            break;
        if (rec[0] > 5u)
            continue;
        lists[got++] = rec[0];
    }
    fclose(f);
    return got;
}

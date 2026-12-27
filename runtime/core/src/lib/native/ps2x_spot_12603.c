/* port 12603: a bug spot (ps2x_spot_12603.h). Plain C. */
#include "ps2x_spot_12603.h"

#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static atomic_flag g_lock12603 = ATOMIC_FLAG_INIT;
static char g_save12603[1024], g_load12603[1024];
static Ps2xSpot12603 g_last12603;

static void lock12603(void)
{
    while (atomic_flag_test_and_set_explicit(&g_lock12603, memory_order_acquire))
        ;
}
static void unlock12603(void) { atomic_flag_clear_explicit(&g_lock12603, memory_order_release); }

char *ps2xSpotFormat12603(const Ps2xSpot12603 *s, char *out, int max)
{
    snprintf(out, (size_t)max,
             "spot room=%s pos %.4f %.4f %.4f right %.5f %.5f %.5f up %.5f %.5f %.5f at %.5f %.5f %.5f health %.2f",
             s->room[0] ? s->room : "-", s->m[3][0], s->m[3][1], s->m[3][2], s->m[0][0], s->m[0][1], s->m[0][2], s->m[1][0],
             s->m[1][1], s->m[1][2], s->m[2][0], s->m[2][1], s->m[2][2], s->health);
    return out;
}

int ps2xSpotParse12603(const char *text, Ps2xSpot12603 *s)
{
    const char *p = text;
    memset(s, 0, sizeof *s);
    while (p && *p)
    {
        const char *line = p;
        const char *nl = strchr(p, '\n');
        while (*line == ' ' || *line == '\t')
            ++line;
        if (strncmp(line, "spot room=", 10) == 0)
        {
            char room[48] = {0};
            float v[13];
            if (sscanf(line + 10, "%47s pos %f %f %f right %f %f %f up %f %f %f at %f %f %f health %f", room, &v[0], &v[1], &v[2], &v[3],
                       &v[4], &v[5], &v[6], &v[7], &v[8], &v[9], &v[10], &v[11], &v[12]) == 14)
            {
                snprintf(s->room, sizeof s->room, "%s", strcmp(room, "-") == 0 ? "" : room);
                for (int i = 0; i < 3; ++i)
                {
                    s->m[3][i] = v[i];
                    s->m[0][i] = v[3 + i];
                    s->m[1][i] = v[6 + i];
                    s->m[2][i] = v[9 + i];
                }
                s->health = v[12];
                s->valid = 1;
                return 1;
            }
        }
        p = nl ? nl + 1 : NULL;
    }
    return 0;
}

int ps2xSpotWrite12603(const char *path, const Ps2xSpot12603 *s)
{
    char line[512];
    FILE *f = fopen(path, "w");
    if (!f)
        return 0;
    fprintf(f, "%s\n", ps2xSpotFormat12603(s, line, sizeof line));
    fprintf(f, "# port 12603: a bug spot (the room, then Travis's position, facing and health). A test script's\n"
               "# \"loadspot <this file>\" step puts him back here once the test is in that room.\n");
    fclose(f);
    return 1;
}

int ps2xSpotRead12603(const char *path, Ps2xSpot12603 *s)
{
    char buf[8192];
    size_t n;
    FILE *f = fopen(path, "r");
    memset(s, 0, sizeof *s);
    if (!f)
        return 0;
    n = fread(buf, 1, sizeof buf - 1, f); /* (the spot line is at the top of a spot file and of a recorder file) */
    fclose(f);
    buf[n] = 0;
    return ps2xSpotParse12603(buf, s);
}

void ps2xSpotAskSave12603(const char *path)
{
    lock12603();
    snprintf(g_save12603, sizeof g_save12603, "%s", path ? path : "");
    unlock12603();
}

void ps2xSpotAskLoad12603(const char *path)
{
    lock12603();
    snprintf(g_load12603, sizeof g_load12603, "%s", path ? path : "");
    unlock12603();
}

static int take12603(char *slot, char *path, int max)
{
    int got = 0;
    lock12603();
    if (slot[0])
    {
        snprintf(path, (size_t)max, "%s", slot);
        slot[0] = 0;
        got = 1;
    }
    unlock12603();
    return got;
}

int ps2xSpotTakeSave12603(char *path, int max) { return take12603(g_save12603, path, max); }
int ps2xSpotTakeLoad12603(char *path, int max) { return take12603(g_load12603, path, max); }

void ps2xSpotSetLast12603(const Ps2xSpot12603 *s)
{
    lock12603();
    g_last12603 = *s;
    unlock12603();
}

int ps2xSpotGetLast12603(Ps2xSpot12603 *s)
{
    lock12603();
    *s = g_last12603;
    unlock12603();
    return s->valid;
}

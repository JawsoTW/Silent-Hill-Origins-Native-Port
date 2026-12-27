/* port 13000: SAVE LIST BUTTON PLACES (see ps2x_save_hint_13000.h). Plain C. */
#include "ps2x_save_hint_13000.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

/* [0] confirm, [1] edit, [2] confirm_keys, [3] edit_keys */
static const char *const kKeys[4] = {"save_hint_confirm", "save_hint_edit", "save_hint_confirm_keys", "save_hint_edit_keys"};
static int s_set[4];
static float s_x[4], s_y[4];
static time_t s_mtime = (time_t)-1;
static long long s_size = -1;
static unsigned s_calls;

int sh13000On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_13000_OFF");
        on = (e && e[0] == '1') ? 0 : 1;
    }
    return on;
}

/* "x,y" or "x y" (spaces allowed); 1 = both numbers read */
static int parsePlace(const char *v, float *x, float *y)
{
    char *end = NULL;
    const double a = strtod(v, &end);
    if (end == v)
        return 0;
    while (*end == ' ' || *end == '\t' || *end == ',')
        ++end;
    const char *v2 = end;
    const double b = strtod(v2, &end);
    if (end == v2)
        return 0;
    *x = (float)a;
    *y = (float)b;
    return 1;
}

void sh13000Load(const char *iniPath)
{
    if (!sh13000On() || !iniPath)
        return;
    /* the file's date is looked at every 30th frame the list is up (about twice a second) */
    if (s_calls++ % 30u != 0u)
        return;
    struct stat st;
    if (stat(iniPath, &st) != 0)
    {
        memset(s_set, 0, sizeof s_set);
        s_mtime = (time_t)-1;
        s_size = -1;
        return;
    }
    if (st.st_mtime == s_mtime && (long long)st.st_size == s_size)
        return;
    s_mtime = st.st_mtime;
    s_size = (long long)st.st_size;
    memset(s_set, 0, sizeof s_set);
    FILE *f = fopen(iniPath, "rb");
    if (!f)
        return;
    char line[512];
    while (fgets(line, sizeof line, f))
    {
        char *p = line;
        while (*p == ' ' || *p == '\t')
            ++p;
        for (int k = 0; k < 4; ++k)
        {
            const size_t n = strlen(kKeys[k]);
            if (strncmp(p, kKeys[k], n) != 0)
                continue;
            char *q = p + n;
            while (*q == ' ' || *q == '\t')
                ++q;
            if (*q != '=')
                continue; /* (save_hint_confirm_keys is not save_hint_confirm) */
            ++q;
            char *hash = strchr(q, '#');
            if (hash)
                *hash = '\0';
            s_set[k] = parsePlace(q, &s_x[k], &s_y[k]);
        }
    }
    fclose(f);
    fprintf(stderr, "[save list] port 13000: button places read: confirm %s%.0f,%.0f edit %s%.0f,%.0f (keyboard: confirm %s%.0f,%.0f edit %s%.0f,%.0f; '-' = the game's place)\n",
            s_set[0] ? "" : "-", s_x[0], s_y[0], s_set[1] ? "" : "-", s_x[1], s_y[1], s_set[2] ? "" : "-", s_x[2], s_y[2],
            s_set[3] ? "" : "-", s_x[3], s_y[3]);
}

int sh13000Place(int which, int keyboard, float *x, float *y)
{
    if (!sh13000On() || which < 0 || which > 1)
        return 0;
    int k = which;
    if (keyboard && s_set[2 + which])
        k = 2 + which;
    if (!s_set[k])
        return 0;
    *x = s_x[k];
    *y = s_y[k];
    return 1;
}

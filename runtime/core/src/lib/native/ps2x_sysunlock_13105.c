/* port 13105: the system save for accolades and unlockables (see ps2x_sysunlock_13105.h). Plain C. */
#include "ps2x_sysunlock_13105.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ps2xSys13105Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_13105_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

int ps2xSys13105Load(const char *path, Ps2xSys13105 *s)
{
    char line[128];
    FILE *f;
    if (s == NULL)
        return 0;
    memset(s, 0, sizeof *s);
    f = path != NULL ? fopen(path, "r") : NULL;
    if (f == NULL)
        return 0;
    while (fgets(line, sizeof line, f) != NULL)
    {
        char kind[16];
        int a = 0, b = 0;
        const int n = sscanf(line, "%15s %d %d", kind, &a, &b);
        if (n == 2 && strcmp(kind, "cleared") == 0)
            s->cleared = a > 0 ? a : 0;
        else if (n == 2 && strcmp(kind, "extreme") == 0) /* port 13113 */
            s->extreme = a < 0 ? 0 : a > 10 ? 10 : a;
        else if (n == 3 && strcmp(kind, "acc") == 0 && a >= 0 && a < SYS13105_ACC)
            s->acc[a] = b;
        else if (n == 3 && strcmp(kind, "unl") == 0 && a >= 0 && a < SYS13105_UNL)
            s->unl[a] = b;
    }
    fclose(f);
    return 1;
}

int ps2xSys13105Save(const char *path, const Ps2xSys13105 *s)
{
    FILE *f;
    int i;
    if (s == NULL || path == NULL || (f = fopen(path, "w")) == NULL)
        return 0;
    fprintf(f, "# Silent Hill Origins system save (port 13105): accolades and unlockables earned in any save\n");
    fprintf(f, "cleared %d\n", s->cleared);
    if (s->extreme > 0) /* port 13113 */
        fprintf(f, "extreme %d\n", s->extreme);
    for (i = 0; i < SYS13105_ACC; ++i)
        if (s->acc[i] != 0)
            fprintf(f, "acc %d %d\n", i, s->acc[i]);
    for (i = 0; i < SYS13105_UNL; ++i)
        if (s->unl[i] != 0)
            fprintf(f, "unl %d %d\n", i, s->unl[i]);
    fclose(f);
    return 1;
}

int ps2xSys13105Note(Ps2xSys13105 *s, int table, int index, int value)
{
    int *v;
    if (s == NULL || index < 0)
        return 0;
    if (table == 0 && index < SYS13105_ACC)
        v = &s->acc[index];
    else if (table == 1 && index < SYS13105_UNL)
        v = &s->unl[index];
    else
        return 0;
    if (value <= *v)
        return 0;
    *v = value;
    return 1;
}

int ps2xSys13105Count(const Ps2xSys13105 *s, int table)
{
    int i, n = 0;
    const int count = table == 0 ? SYS13105_ACC : SYS13105_UNL;
    const int *v = table == 0 ? s->acc : s->unl;
    for (i = 0; i < count; ++i)
        n += v[i] != 0;
    return n;
}

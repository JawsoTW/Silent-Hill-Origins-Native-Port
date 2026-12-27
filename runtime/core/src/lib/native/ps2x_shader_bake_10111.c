/* port 10111: see the header */
#include "ps2x_shader_bake_10111.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int ps2xBake10111On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_10111_OFF");
        on = (e && *e == '1') ? 0 : 1;
    }
    return on;
}

char *ps2xShaderBake10111(const char *src, const Ps2xBake10111 *list, int n, int *count)
{
    size_t len, cap;
    char *out;
    int k, found = 0;
    if (count)
        *count = 0;
    if (!src)
        return NULL;
    len = strlen(src);
    cap = len + 1 + (size_t)(n > 0 ? n : 0) * 48; /* each replacement grows by at most "const ... = -1.23456789e+38" */
    out = (char *)malloc(cap);
    if (!out)
        return NULL;
    memcpy(out, src, len + 1);
    for (k = 0; k < n; ++k)
    {
        char decl[160], repl[200];
        char *at;
        size_t dl, rl;
        if (!list[k].name || strlen(list[k].name) > 100)
            continue;
        snprintf(decl, sizeof decl, "uniform %s %s;", list[k].isFloat ? "float" : "int", list[k].name);
        if (list[k].isFloat)
            snprintf(repl, sizeof repl, "const float %s = %.9e;", list[k].name, (double)list[k].f);
        else
            snprintf(repl, sizeof repl, "const int %s = %d;", list[k].name, list[k].i);
        {
            char *q; /* (a decimal comma under some locales: GLSL wants a point) */
            for (q = repl; *q; ++q)
                if (*q == ',')
                    *q = '.';
        }
        dl = strlen(decl);
        rl = strlen(repl);
        at = out;
        while ((at = strstr(at, decl)) != NULL)
        {
            /* a whole declaration only: the start of a line (after spaces) */
            const char *b = at;
            while (b > out && (b[-1] == ' ' || b[-1] == '\t'))
                --b;
            if (b > out && b[-1] != '\n')
            {
                at += dl;
                continue;
            }
            if (len - dl + rl + 1 > cap)
            {
                free(out);
                return NULL;
            }
            memmove(at + rl, at + dl, len - (size_t)(at - out) - dl + 1);
            memcpy(at, repl, rl);
            len = len - dl + rl;
            at += rl;
            ++found;
        }
    }
    if (count)
        *count = found;
    return out;
}

/* port 12416: see ps2x_texnames_12416.h */
#include "ps2x_texnames_12416.h"

#include <stdlib.h>
#include <string.h>

int ps2xTexNames12416On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_12416_OFF");
        s_on = !(e && e[0] == '1');
    }
    return s_on;
}

/* the name as bindName made it: lower case (A-Z only, as std::tolower in the "C" locale), at most 32 letters */
static void lowerName(char out[33], const char *in)
{
    int i = 0;
    for (; i < 32 && in[i]; ++i)
    {
        const unsigned char c = (unsigned char)in[i];
        out[i] = (char)(c >= 'A' && c <= 'Z' ? c + ('a' - 'A') : c);
    }
    out[i] = '\0';
}

void ps2xTexNamesClear12416(TexNameTable12416 *t)
{
    t->count = 0;
    t->sorted = 0;
}

int ps2xTexNamesOffer12416(TexNameTable12416 *t, const char *name, uint64_t serial, void *texture)
{
    if (t->count == t->room)
    {
        const size_t room = t->room ? t->room * 2u : 1024u;
        TexNameEntry12416 *grown = (TexNameEntry12416 *)realloc(t->entries, room * sizeof *grown);
        if (!grown)
            return 0;
        t->entries = grown;
        t->room = room;
    }
    TexNameEntry12416 *e = &t->entries[t->count];
    lowerName(e->name, name);
    e->serial = serial;
    e->texture = texture;
    e->order = (uint32_t)t->count;
    ++t->count;
    t->sorted = 0;
    return 1;
}

/* by name; then the kept one first: highest serial, then earliest offer */
static int byNameThenKept(const void *pa, const void *pb)
{
    const TexNameEntry12416 *a = (const TexNameEntry12416 *)pa, *b = (const TexNameEntry12416 *)pb;
    const int c = strcmp(a->name, b->name);
    if (c)
        return c;
    if (a->serial != b->serial)
        return a->serial > b->serial ? -1 : 1;
    return a->order < b->order ? -1 : a->order > b->order ? 1 : 0;
}

void ps2xTexNamesFinish12416(TexNameTable12416 *t)
{
    if (t->count > 1u)
        qsort(t->entries, t->count, sizeof *t->entries, byNameThenKept);
    size_t kept = 0;
    for (size_t i = 0; i < t->count; ++i)
        if (kept == 0 || strcmp(t->entries[kept - 1u].name, t->entries[i].name) != 0)
            t->entries[kept++] = t->entries[i];
    t->count = kept;
    t->sorted = 1;
}

void *ps2xTexNamesFind12416(const TexNameTable12416 *t, const char *name)
{
    char key[33];
    lowerName(key, name);
    size_t lo = 0, hi = t->count;
    while (lo < hi)
    {
        const size_t mid = lo + (hi - lo) / 2u;
        const int c = strcmp(t->entries[mid].name, key);
        if (c == 0)
            return t->entries[mid].texture;
        if (c < 0)
            lo = mid + 1u;
        else
            hi = mid;
    }
    return NULL;
}

/* port 9903: the game's C library and small string helpers, in plain C. See sho_c_9903.h.
 * Each one gives the same answer as the hand-written C++ it replaces (decomp\src, same address). */
#include "sho_c_9903.h"

#include <stdlib.h>
#include <string.h>

int shoPlainC9903On(void)
{
    static int s_on = -1; /* (a race here only means two threads both read the setting: same answer) */
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_9903_OFF");
        s_on = (e && e[0] && e[0] != '0') ? 0 : 1;
    }
    return s_on;
}

/* 0x3124F4 memset(dst, c, n): n bytes of c from dst; returns dst */
uint32_t shoMemset9903(const ShoGuest *g, uint32_t dst, uint32_t c, uint32_t n)
{
    uint8_t *p = shoRam9903(g, dst, n);
    uint32_t i;
    if (p)
        memset(p, (int)(uint8_t)c, n);
    else
        for (i = 0; i < n; ++i)
            shoSt8_9903(g, dst + i, (uint8_t)c);
    return dst;
}

/* 0x1D7F70 MemCopy(dst, src, n): copies n bytes. The game copies words when dst, src and n are all multiples of 4,
 * else bytes, always from the first byte up: for overlapping blocks that order matters, so it is kept. */
void shoMemCopy9903(const ShoGuest *g, uint32_t dst, uint32_t src, uint32_t n)
{
    uint8_t *d = shoRam9903(g, dst, n);
    const uint8_t *s = shoRam9903(g, src, n);
    uint32_t i;
    if (d && s && (d + n <= s || s + n <= d))
    {
        memcpy(d, s, n); /* (no overlap: any order gives the same bytes) */
        return;
    }
    if ((dst & 3u) + (src & 3u) + (n & 3u) != 0u)
    {
        for (i = 0; i < n; ++i)
            shoSt8_9903(g, dst + i, shoLd8_9903(g, src + i));
        return;
    }
    /* words, lowest first, each read then written (the PS2 code goes 16 bytes a turn, word by word) */
    for (i = 0; i < n; i += 4u)
    {
        uint32_t w;
        const uint8_t *ps = shoRam9903(g, src + i, 4u);
        uint8_t *pd;
        if (ps)
            memcpy(&w, ps, 4u);
        else
            w = ps2xGuestLoad9903(g, src + i, 4u);
        pd = shoRam9903(g, dst + i, 4u);
        if (pd)
            memcpy(pd, &w, 4u);
        else
            ps2xGuestStore9903(g, dst + i, w, 4u);
    }
}

/* 0x312AE0 strlen(s) */
uint32_t shoStrlen9903(const ShoGuest *g, uint32_t s)
{
    uint32_t n = 0;
    while (shoLd8_9903(g, s + n) != 0u)
        ++n;
    return n;
}

/* 0x31287C strcmp(a, b): 0 when equal, else the first differing bytes' difference (as unsigned bytes) */
uint32_t shoStrcmp9903(const ShoGuest *g, uint32_t a, uint32_t b)
{
    while (shoLd8_9903(g, a) != 0u && shoLd8_9903(g, a) == shoLd8_9903(g, b))
    {
        ++a;
        ++b;
    }
    return (uint32_t)shoLd8_9903(g, a) - (uint32_t)shoLd8_9903(g, b);
}

/* 0x3126DC strchr(s, c): the address of the first c (c = 0: the ending 0), or 0 */
uint32_t shoStrchr9903(const ShoGuest *g, uint32_t s, uint32_t c)
{
    for (;; ++s)
    {
        const uint8_t ch = shoLd8_9903(g, s);
        if (ch == (uint8_t)c)
            return s;
        if (ch == 0u)
            return 0u;
    }
}

/* 0x312FA8 strncpy(dst, src, n): at most n bytes, the rest of the n filled with 0; returns dst */
uint32_t shoStrncpy9903(const ShoGuest *g, uint32_t dst, uint32_t src, uint32_t n)
{
    uint32_t i = 0;
    for (; i < n; ++i)
    {
        const uint8_t c = shoLd8_9903(g, src + i);
        shoSt8_9903(g, dst + i, c);
        if (c == 0u)
            break;
    }
    for (; i < n; ++i)
        shoSt8_9903(g, dst + i, 0u);
    return dst;
}

/* 0x197160 StrEqual(a, b): 1 when the same, else 0 */
uint32_t shoStrEqual9903(const ShoGuest *g, uint32_t a, uint32_t b)
{
    while (shoLd8_9903(g, a) != 0u || shoLd8_9903(g, b) != 0u)
    {
        if (shoLd8_9903(g, a) != shoLd8_9903(g, b))
            return 0u;
        ++a;
        ++b;
    }
    return 1u;
}

/* 0x1971A0 StrEqualNoCase(a, b): as StrEqual with bit 0x20 of each character dropped (a space also matches a
 * string's end, as in the game) */
uint32_t shoStrEqualNoCase9903(const ShoGuest *g, uint32_t a, uint32_t b)
{
    while (shoLd8_9903(g, a) != 0u || shoLd8_9903(g, b) != 0u)
    {
        if ((shoLd8_9903(g, a) & 0xDFu) != (shoLd8_9903(g, b) & 0xDFu))
            return 0u;
        ++a;
        ++b;
    }
    return 1u;
}

/* 0x197100 IdHash(name, maxLength): the game's case-blind name hash */
uint32_t shoIdHash9903(const ShoGuest *g, uint32_t name, uint32_t maxLength)
{
    uint32_t h = 0;
    for (; maxLength != 0u; --maxLength, ++name)
    {
        const uint8_t c = shoLd8_9903(g, name);
        int32_t folded;
        if (c == 0u)
            break;
        folded = (int32_t)(int8_t)(c & 0xDFu); /* a signed char, as the game's compiler had it */
        h = (h * 7u) ^ (uint32_t)folded ^ (h >> 29);
    }
    return h;
}

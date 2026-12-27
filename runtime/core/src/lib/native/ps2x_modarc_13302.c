/* port 13302: single files inside the disc's archives from mods (see ps2x_modarc_13302.h). Plain C. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L /* fseeko */
#endif
#if !defined(_WIN32) && !defined(_FILE_OFFSET_BITS)
#define _FILE_OFFSET_BITS 64
#endif
#include "ps2x_modarc_13302.h"
#include "ps2x_mods_13300.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOCK13302 65535u

typedef struct Member13302
{
    uint32_t entry;
    uint64_t at, stored, size;
    uint32_t adler;
    char path[1024];
    FILE *f;
} Member13302;

typedef struct Arc13302
{
    uint8_t *head; /* the archive's 20-byte header and table, the moved entries changed */
    uint64_t headLen, baseSize, total;
    Member13302 *m; /* sorted by at */
    int count;
} Arc13302;

static uint32_t le32_13302(const uint8_t *p) { return p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24); }
static void wr32_13302(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

/* 2 header bytes, a 5-byte header per 65535 bytes (one block at least), the Adler-32: as ps2_pak_v2.cpp's */
static uint64_t storedSize13302(uint64_t n)
{
    const uint64_t blocks = n ? (n + BLOCK13302 - 1u) / BLOCK13302 : 1u;
    return 2u + n + 5u * blocks + 4u;
}

int ps2xModArc13302On(void)
{
    const char *e = getenv("PS2X_13302_OFF");
    return !(e && e[0] == '1');
}

static void lowerSlash13302(char *s)
{
    for (; *s; ++s)
        *s = *s == '\\' ? '/' : (char)tolower((unsigned char)*s);
}

static const char *leaf13302(const char *s)
{
    const char *a = strrchr(s, '/');
    return a ? a + 1 : s;
}

typedef struct Found13302
{
    char rel[512], full[1024];
    uint64_t size;
    int mod;
} Found13302;

typedef struct Collect13302
{
    Found13302 *f;
    int count, cap, mod;
} Collect13302;

static void collect13302(void *user, const char *rel, const char *full, unsigned long long size)
{
    Collect13302 *c = (Collect13302 *)user;
    Found13302 *x;
    if (c->count == c->cap)
    {
        const int cap = c->cap ? c->cap * 2 : 32;
        void *p = realloc(c->f, sizeof(Found13302) * (size_t)cap);
        if (!p)
            return;
        c->f = (Found13302 *)p;
        c->cap = cap;
    }
    x = &c->f[c->count++];
    snprintf(x->rel, sizeof x->rel, "%s", rel);
    snprintf(x->full, sizeof x->full, "%s", full);
    lowerSlash13302(x->rel);
    x->size = size;
    x->mod = c->mod;
}

static uint32_t adlerFile13302(const char *path, uint64_t size, int *ok)
{
    FILE *f = (FILE *)ps2xMods13300Open(path);
    uint32_t a = 1, b = 0;
    uint64_t done = 0;
    static uint8_t buf[1 << 16];
    *ok = 0;
    if (!f)
        return 0;
    while (done < size)
    {
        const size_t want = (size_t)((size - done) < sizeof buf ? (size - done) : sizeof buf);
        const size_t got = fread(buf, 1, want, f);
        size_t i;
        if (got != want)
        {
            fclose(f);
            return 0;
        }
        for (i = 0; i < got; ++i)
        {
            a += buf[i];
            if (a >= 65521u)
                a -= 65521u;
            b += a;
            if (b >= 65521u)
                b -= 65521u;
        }
        done += got;
    }
    fclose(f);
    *ok = 1;
    return (b << 16) | a;
}

void *ps2xModArc13302Build(const char *arcLeaf, unsigned long long baseSize, Ps2xModArcRead13302 read, void *user,
                           const char *listPath, unsigned long long *newSize)
{
    Collect13302 c;
    Arc13302 *arc = NULL;
    uint8_t h[20];
    uint32_t count, namesOff, i;
    uint64_t headLen, namesEnd, at;
    uint8_t *names = NULL;
    char (*norm)[256] = NULL;
    int mod, k, j;
    memset(&c, 0, sizeof c);
    if (newSize)
        *newSize = baseSize;
    if (!ps2xModArc13302On() || !arcLeaf || !read)
        return NULL;
    /* the mods' files for this archive, top mod first */
    for (mod = 0; mod < ps2xMods13300Count(); ++mod)
    {
        char dir[1024];
        const int m = ps2xMods13300FindDir(mod, "disc_files", arcLeaf, dir, sizeof dir);
        if (m < 0)
            break;
        c.mod = m;
        ps2xMods13300EachFile(dir, collect13302, &c);
        mod = m;
    }
    if (!c.count && !listPath)
        return NULL;
    /* the archive's header, table and names */
    if (baseSize < 20u || !read(user, 0, h, 20) || memcmp(h, "A2.0", 4) != 0)
    {
        if (c.count)
            fprintf(stderr, "[mods] port 13302: %s isn't an archive the game's reader knows (no A2.0 header): its %d mod file(s) not used\n",
                    arcLeaf, c.count);
        free(c.f);
        return NULL;
    }
    count = le32_13302(h + 4);
    namesOff = le32_13302(h + 12);
    headLen = 20u + 16ull * count;
    if (count == 0u || count > 1000000u || headLen > baseSize || namesOff >= baseSize)
    {
        free(c.f);
        return NULL;
    }
    arc = (Arc13302 *)calloc(1, sizeof *arc);
    if (!arc || !(arc->head = (uint8_t *)malloc((size_t)headLen)) || !read(user, 0, arc->head, (size_t)headLen))
        goto fail;
    arc->headLen = headLen;
    arc->baseSize = baseSize;
    namesEnd = baseSize;
    for (i = 0; i < count; ++i)
    {
        const uint32_t off = le32_13302(arc->head + 20u + 16u * i + 4u);
        if (off > namesOff && off < namesEnd)
            namesEnd = off;
    }
    if (namesEnd - namesOff > (16u << 20))
        namesEnd = namesOff + (16u << 20);
    names = (uint8_t *)malloc((size_t)(namesEnd - namesOff) + 1u);
    norm = (char(*)[256])calloc(count, 256);
    if (!names || !norm || !read(user, namesOff, names, (size_t)(namesEnd - namesOff)))
        goto fail;
    names[namesEnd - namesOff] = 0;
    for (i = 0; i < count; ++i)
    {
        const uint32_t no = le32_13302(arc->head + 20u + 16u * i);
        if (no < namesEnd - namesOff)
        {
            snprintf(norm[i], 256, "%s", (const char *)names + no);
            lowerSlash13302(norm[i]);
        }
    }
    if (listPath)
    {
        FILE *lf = fopen(listPath, "wb");
        if (lf)
        {
            fprintf(lf, "# %s: %u files. A mod's copy goes in mods\\<mod>\\disc_files\\%s\\<name> (port 13302)\n", arcLeaf, count, arcLeaf);
            for (i = 0; i < count; ++i)
            {
                const uint8_t *e = arc->head + 20u + 16u * i;
                const uint32_t full = le32_13302(e + 12);
                fprintf(lf, "%s\t%u\n", (const char *)names + (le32_13302(e) < namesEnd - namesOff ? le32_13302(e) : 0u),
                        full ? full : le32_13302(e + 8));
            }
            fclose(lf);
            fprintf(stderr, "[mods] port 13302: %s's %u file names written to %s (PS2X_13302_LIST=1)\n", arcLeaf, count, listPath);
        }
    }
    /* each mod file to its entry */
    arc->m = c.count ? (Member13302 *)calloc((size_t)c.count, sizeof(Member13302)) : NULL;
    at = (baseSize + 2047u) & ~2047ull;
    for (k = 0; k < c.count; ++k)
    {
        const Found13302 *x = &c.f[k];
        int entry = -1, dup = 0, ok = 0;
        uint32_t adler;
        Member13302 *m;
        for (i = 0; i < count && entry < 0; ++i)
            if (norm[i][0] && !strcmp(norm[i], x->rel))
                entry = (int)i;
        if (entry < 0 && !strchr(x->rel, '/'))
        {
            int hits = 0;
            for (i = 0; i < count; ++i)
                if (norm[i][0] && !strcmp(leaf13302(norm[i]), x->rel))
                {
                    if (!hits)
                        entry = (int)i;
                    ++hits;
                }
            if (hits > 1)
            {
                fprintf(stderr, "[mods] port 13302: %s from mod %s: %d files in %s have that name: put it in its folder (PS2X_13302_LIST=1 writes the names)\n",
                        x->rel, ps2xMods13300Id(x->mod), hits, arcLeaf);
                continue;
            }
        }
        if (entry < 0)
        {
            fprintf(stderr, "[mods] port 13302: %s from mod %s: no file of that name in %s, not used (PS2X_13302_LIST=1 writes the names)\n",
                    x->rel, ps2xMods13300Id(x->mod), arcLeaf);
            continue;
        }
        for (j = 0; j < arc->count; ++j)
            if (arc->m[j].entry == (uint32_t)entry)
                dup = 1;
        if (dup)
        {
            fprintf(stderr, "[mods] port 13302: %s: also in mod %s, the one above it wins\n", norm[entry], ps2xMods13300Id(x->mod));
            continue;
        }
        if (x->size == 0u) /* (the game reads a file with no size as stored plain: an empty one can't be served) */
        {
            fprintf(stderr, "[mods] port 13302: %s from mod %s is empty, not used\n", x->full, ps2xMods13300Id(x->mod));
            continue;
        }
        adler = adlerFile13302(x->full, x->size, &ok);
        if (!ok || x->size >= 0xFFFFFFFFull || at + storedSize13302(x->size) >= 0xFFFFFFFFull)
        {
            fprintf(stderr, "[mods] port 13302: %s from mod %s can't be read or is too big, not used\n", x->full, ps2xMods13300Id(x->mod));
            continue;
        }
        m = &arc->m[arc->count++];
        m->entry = (uint32_t)entry;
        m->at = at;
        m->size = x->size;
        m->stored = storedSize13302(x->size);
        m->adler = adler;
        snprintf(m->path, sizeof m->path, "%s", x->full);
        {
            uint8_t *e = arc->head + 20u + 16u * (uint32_t)entry;
            const uint32_t was = le32_13302(e + 12) ? le32_13302(e + 12) : le32_13302(e + 8);
            wr32_13302(e + 4, (uint32_t)m->at);
            wr32_13302(e + 8, (uint32_t)m->stored);
            wr32_13302(e + 12, (uint32_t)m->size);
            fprintf(stderr, "[mods] port 13302: %s: %s (file %d) from mod %s, %llu bytes (the game's was %u)\n", arcLeaf, norm[entry], entry,
                    ps2xMods13300Id(x->mod), (unsigned long long)m->size, was);
        }
        at = (at + m->stored + 2047u) & ~2047ull;
    }
    free(c.f);
    free(names);
    free(norm);
    if (!arc->count)
    {
        ps2xModArc13302Free(arc);
        return NULL;
    }
    arc->total = at;
    if (newSize)
        *newSize = at;
    fprintf(stderr, "[mods] port 13302: %s: %d file(s) from mods (PS2X_13302_OFF=1: none)\n", arcLeaf, arc->count);
    return arc;
fail:
    free(c.f);
    free(names);
    free(norm);
    ps2xModArc13302Free(arc);
    return NULL;
}

/* bytes [p, p + n) of member m's zlib stream */
static int stream13302(Member13302 *m, uint64_t p, uint8_t *dst, size_t n)
{
    const uint64_t blocks = m->size ? (m->size + BLOCK13302 - 1u) / BLOCK13302 : 1u;
    while (n)
    {
        if (p < 2u)
        {
            *dst++ = p == 0u ? 0x78u : 0x01u;
            ++p;
            --n;
        }
        else if (p >= m->stored - 4u)
        {
            const unsigned sh = (unsigned)(3u - (p - (m->stored - 4u))) * 8u; /* big-endian */
            *dst++ = (uint8_t)(m->adler >> sh);
            ++p;
            --n;
        }
        else
        {
            const uint64_t q = p - 2u, blk = q / (BLOCK13302 + 5u), r = q % (BLOCK13302 + 5u);
            const uint64_t first = blk * BLOCK13302;
            const uint32_t blen = (uint32_t)(m->size - first < BLOCK13302 ? m->size - first : BLOCK13302);
            if (r < 5u)
            {
                uint8_t hb[5];
                hb[0] = blk + 1u == blocks ? 1u : 0u;
                hb[1] = (uint8_t)blen;
                hb[2] = (uint8_t)(blen >> 8);
                hb[3] = (uint8_t)~blen;
                hb[4] = (uint8_t)(~blen >> 8);
                *dst++ = hb[r];
                ++p;
                --n;
            }
            else
            {
                const uint64_t inBlock = r - 5u, have = blen - inBlock;
                const size_t k = (size_t)(have < n ? have : n);
                if (!m->f)
                    m->f = (FILE *)ps2xMods13300Open(m->path);
                if (!m->f)
                    return 0;
#if defined(_WIN32)
                if (_fseeki64(m->f, (long long)(first + inBlock), SEEK_SET) != 0)
#else
                if (fseeko(m->f, (off_t)(first + inBlock), SEEK_SET) != 0)
#endif
                    return 0;
                if (fread(dst, 1, k, m->f) != k)
                    return 0;
                dst += k;
                p += k;
                n -= k;
            }
        }
    }
    return 1;
}

int ps2xModArc13302Read(void *h, unsigned long long off, void *dstv, size_t n, Ps2xModArcRead13302 read, void *user)
{
    Arc13302 *arc = (Arc13302 *)h;
    uint8_t *dst = (uint8_t *)dstv;
    int ok = 1, j;
    if (!arc)
        return 0;
    while (n)
    {
        size_t k;
        if (off >= arc->total)
        {
            memset(dst, 0, n);
            break;
        }
        if (off < arc->headLen)
        {
            k = (size_t)(arc->headLen - off < n ? arc->headLen - off : n);
            memcpy(dst, arc->head + off, k);
        }
        else if (off < arc->baseSize)
        {
            k = (size_t)(arc->baseSize - off < n ? arc->baseSize - off : n);
            if (!read(user, off, dst, k))
            {
                memset(dst, 0, k);
                ok = 0;
            }
        }
        else
        {
            /* a moved file, or the zeros between them */
            uint64_t next = arc->total;
            k = 0;
            for (j = 0; j < arc->count; ++j)
            {
                Member13302 *m = &arc->m[j];
                if (off >= m->at && off < m->at + m->stored)
                {
                    k = (size_t)(m->at + m->stored - off < n ? m->at + m->stored - off : n);
                    if (!stream13302(m, off - m->at, dst, k))
                    {
                        memset(dst, 0, k);
                        ok = 0;
                    }
                    break;
                }
                if (m->at > off && m->at < next)
                    next = m->at;
            }
            if (!k)
            {
                k = (size_t)(next - off < n ? next - off : n);
                memset(dst, 0, k);
            }
        }
        dst += k;
        off += k;
        n -= k;
    }
    return ok;
}

void ps2xModArc13302Free(void *h)
{
    Arc13302 *arc = (Arc13302 *)h;
    int j;
    if (!arc)
        return;
    for (j = 0; j < arc->count; ++j)
        if (arc->m[j].f)
            fclose(arc->m[j].f);
    free(arc->m);
    free(arc->head);
    free(arc);
}

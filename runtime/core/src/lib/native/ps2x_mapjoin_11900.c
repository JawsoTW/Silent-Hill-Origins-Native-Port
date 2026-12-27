/* port 11900: the map screen's tiles joined into whole map pictures (ps2x_mapjoin_11900.h says why). Plain C. */
#include "ps2x_mapjoin_11900.h"

#include <stdlib.h>
#include <string.h>

int ps2xMapJoin11900On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11900_OFF");
        v = (e && e[0] == '1') ? 0 : 1;
    }
    return v;
}

static uint32_t ld32(const uint8_t *p)
{
    uint32_t v;
    memcpy(&v, p, 4); /* (little-endian, as the PS2 and the PC both are) */
    return v;
}

/* one layer's grid: where it is in the file, how many words it may hold, its tile size in map pixels */
static int layerInfo(const uint8_t *cmi, int layer, uint32_t *table, uint32_t *words, int *shift, int *cols, int *rows)
{
    const int32_t w = (int32_t)ld32(cmi + 4), h = (int32_t)ld32(cmi + 8);
    if (ld32(cmi) != 0x31494D43u || w <= 0 || h <= 0) /* 'CMI1' */
        return 0;
    *shift = layer == 0 ? 5 : 4;
    *table = layer == 0 ? 0xA0E0u : 0x20E0u;
    *words = layer == 0 ? 0x800u : 0x2000u; /* (up to the next part of the file) */
    *cols = w >> *shift; /* (DrawMapView's stride and row count) */
    *rows = h >> *shift;
    return *cols > 0 && *rows > 0 && (uint32_t)(*cols) * (uint32_t)(*rows) <= *words;
}

int ps2xMapJoinSize11900(const uint8_t *cmi, int layer, int *texW, int *texH, int *mapW, int *mapH)
{
    uint32_t table, words;
    int shift, cols, rows;
    if (!cmi || !layerInfo(cmi, layer, &table, &words, &shift, &cols, &rows))
        return 0;
    *texW = cols * 16; /* (16 texels a tile in both layers) */
    *texH = rows * 16;
    *mapW = cols << shift;
    *mapH = rows << shift;
    return 1;
}

uint64_t ps2xMapJoinHash11900(const uint8_t *cmi)
{
    uint64_t h = 0xCBF29CE484222325ull;
    uint32_t k;
    for (k = 0; k + 8u <= PS2X_MAPJOIN_FILE_BYTES_11900; k += 8u)
    {
        uint64_t v;
        memcpy(&v, cmi + k, 8);
        h = (h ^ v) * 0x100000001B3ull;
        h ^= h >> 29;
    }
    return h;
}

/* the atlas texel (x, y), wrapped as the GS's REPEAT does: 4-bit, blocks of 32 x 8 texels, 16-byte rows, the even
   texel in the low nibble (as port 4416 decodes it) */
static int atlasIndex(const uint8_t *atlas, int x, int y)
{
    uint8_t b;
    x &= 511;
    y &= 511;
    b = atlas[(((size_t)(y >> 3) * 16u + (size_t)(x >> 5)) * 8u + (size_t)(y & 7)) * 16u + (size_t)((x & 31) >> 1)];
    return (x & 1) ? (b >> 4) & 15 : b & 15;
}

int ps2xMapJoinBuild11900(const uint8_t *cmi, int layer, uint8_t *out)
{
    uint32_t table, words;
    int shift, cols, rows, row, col, i;
    uint8_t clut[16][4];
    const uint8_t *atlas, *pal;
    size_t texW, n;
    if (!cmi || !out || !layerInfo(cmi, layer, &table, &words, &shift, &cols, &rows))
        return 0;
    pal = cmi + (layer == 0 ? 0x20u : 0x60u); /* (InitTextures_196780: 0x6CBFA0 for 0x338B98, 0x6CBFE0 for 0x338B9C) */
    for (i = 0; i < 16; ++i)
    {
        const uint8_t *c = pal + 4 * i;
        uint8_t least = c[0] < c[1] ? c[0] : c[1];
        least = least < c[2] ? least : c[2];
        clut[i][0] = c[0];
        clut[i][1] = c[1];
        clut[i][2] = c[2];
        clut[i][3] = (uint8_t)(0x80u - (least >> 1));
    }
    atlas = cmi + 0xC0E0u;
    texW = (size_t)cols * 16u;
    n = texW * (size_t)rows * 16u;
    for (i = 0; (size_t)i < n; ++i) /* no tile: white with no alpha (what the map's own white is: see-through) */
    {
        out[(size_t)i * 4u + 0u] = 255u;
        out[(size_t)i * 4u + 1u] = 255u;
        out[(size_t)i * 4u + 2u] = 255u;
        out[(size_t)i * 4u + 3u] = 0u;
    }
    for (row = 0; row < rows; ++row)
        for (col = 0; col < cols; ++col)
        {
            const uint32_t word = ld32(cmi + table + 4u * ((uint32_t)row * (uint32_t)cols + (uint32_t)col));
            int u, v, tx, ty;
            if (word == 0xFFFFFFFFu) /* (DrawMapView skips these) */
                continue;
            u = (int)(word & 0x1FFu);
            v = (int)((word >> 9) & 0x1FFu);
            for (ty = 0; ty < 16; ++ty)
            {
                uint8_t *dst = out + (((size_t)row * 16u + (size_t)ty) * texW + (size_t)col * 16u) * 4u;
                for (tx = 0; tx < 16; ++tx, dst += 4)
                    memcpy(dst, clut[atlasIndex(atlas, u + tx, v + ty)], 4);
            }
        }
    return 1;
}

/* port 12700: PSP settings switched while playing (see ps2x_live_12700.h). Plain C. */
#include "ps2x_live_12700.h"
#include "ps2x_mem_9700.h" /* port 9702: pages a memory check locked are opened before a write */

#include <stdlib.h>
#include <string.h>

int ps2xLive12700Off(void)
{
    static int s_off = -1;
    if (s_off < 0)
    {
        const char *e = getenv("PS2X_12700_OFF");
        s_off = e && *e == '1';
    }
    return s_off;
}

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24); }

/* entry i of a head: its place, packed size and full size (the 12 bytes after the name word) */
static const uint8_t *sizes(const uint8_t *head, uint32_t i) { return head + 20u + 16u * i + 4u; }

int ps2xLiveArcTable12700(uint8_t *ram, uint32_t ramBytes, const uint8_t *oldHead, const uint8_t *newHead, uint32_t count,
                          uint32_t *firstAt)
{
    int copies = 0;
    if (firstAt)
        *firstAt = 0u;
    if (!ram || !oldHead || !newHead || count == 0u)
        return 0;
    const uint64_t tableBytes = 16ull * count;
    if (tableBytes > ramBytes)
        return 0;
    /* the first entry whose 12 bytes aren't all zero is what the search looks for (entry e at table + 16e + 4) */
    uint32_t key = 0u;
    while (key < count && rd32(sizes(oldHead, key)) == 0u && rd32(sizes(oldHead, key) + 4) == 0u)
        ++key;
    if (key == count)
        return 0;
    const uint8_t *want = sizes(oldHead, key);
    const uint64_t keyAt = 16ull * key + 4u;
    const uint64_t last = (uint64_t)ramBytes - tableBytes; /* the highest table start */
    for (uint64_t at = 0; at <= last; at += 4u)
    {
        const uint8_t *k = ram + at + keyAt;
        if (memcmp(k, want, 12) != 0)
            continue;
        /* every entry's place and sizes must match the old table, or it isn't the game's copy */
        uint32_t i = 0;
        while (i < count && memcmp(ram + at + 16u * i + 4u, sizes(oldHead, i), 12) == 0)
            ++i;
        if (i != count)
            continue;
        ps2xMemOpen9702(ram + at, (size_t)tableBytes);
        for (i = 0; i < count; ++i)
            if (memcmp(sizes(oldHead, i), sizes(newHead, i), 12) != 0)
                memcpy(ram + at + 16u * i + 4u, sizes(newHead, i), 12);
        if (copies == 0 && firstAt)
            *firstAt = (uint32_t)at;
        ++copies;
        at += tableBytes - 4u; /* (the next copy can't overlap this one) */
    }
    return copies;
}

/* each language's "At the next start." and its "From the next room." (the texts ps2xPcTr gives) */
static const char *const kNextStart[][2] = {
    {"At the next start.", "From the next room."},
    {"Au prochain d\xC3\xA9marrage.", "D\xC3\xA8s la pi\xC3\xA8\x63\x65 suivante."},
    {"Al prossimo avvio.", "Dalla stanza successiva."},
    {"Beim n\xC3\xA4\x63hsten Start.", "Ab dem n\xC3\xA4\x63hsten Raum."},
    {"En el pr\xC3\xB3ximo inicio.", "Desde la siguiente sala."},
    {"\xE6\xAC\xA1\xE3\x81\xAE\xE8\xB5\xB7\xE5\x8B\x95\xE3\x81\x8B\xE3\x82\x89\xE3\x80\x82", /* 次の起動から。 */
     "\xE6\xAC\xA1\xE3\x81\xAE\xE9\x83\xA8\xE5\xB1\x8B\xE3\x81\x8B\xE3\x82\x89\xE3\x80\x82"}, /* 次の部屋から。 */
};

const char *ps2xLiveHelp12700(const char *text, char *buf, size_t size)
{
    if (!text || !buf || size == 0u)
        return text;
    const size_t n = strlen(text);
    for (size_t k = 0; k < sizeof kNextStart / sizeof kNextStart[0]; ++k)
    {
        const size_t m = strlen(kNextStart[k][0]);
        if (n < m || strcmp(text + n - m, kNextStart[k][0]) != 0)
            continue;
        const size_t r = strlen(kNextStart[k][1]);
        if (n - m + r + 1u > size)
            return text;
        memcpy(buf, text, n - m);
        memcpy(buf + n - m, kNextStart[k][1], r + 1u);
        return buf;
    }
    return text;
}

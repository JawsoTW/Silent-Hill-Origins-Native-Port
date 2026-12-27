/* port 10106: joined see-through draws remembered between pictures. See ps2x_joinkeep_10106.h */
#include "ps2x_joinkeep_10106.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    uint64_t *keys;
    size_t count, cap;
    uint64_t token;
} Slot10106;

static int s_on = -1;
static Slot10106 *s_slots = NULL;
static size_t s_slotCount = 0;
static uint64_t s_nextToken = 3ull << 60; /* (never a game pose number nor port 9950's) */
static unsigned long long s_reused = 0, s_made = 0, s_forgot = 0;
static long long s_at = 0;

int ps2xJoinKeep10106On(void)
{
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_10106_OFF");
        s_on = (e && e[0] && e[0] != '0') ? 0 : 1;
        fprintf(stderr, "[librw draw] port 10106: joined see-through draws kept between pictures %s\n",
                s_on ? "(on)" : "(off: PS2X_10106_OFF=1, made again every picture)");
    }
    return s_on;
}

static Slot10106 *slotAt(size_t slot)
{
    if (slot >= s_slotCount)
    {
        size_t n = s_slotCount ? s_slotCount : 16;
        Slot10106 *grown;
        while (n <= slot)
            n *= 2;
        grown = (Slot10106 *)realloc(s_slots, n * sizeof(Slot10106));
        if (!grown)
            return NULL;
        memset(grown + s_slotCount, 0, (n - s_slotCount) * sizeof(Slot10106));
        s_slots = grown;
        s_slotCount = n;
    }
    return &s_slots[slot];
}

int ps2xJoinKeep10106Check(size_t slot, const uint64_t *keys, size_t count, uint64_t *token)
{
    Slot10106 *s = slotAt(slot);
    if (!s || !keys || count == 0)
    {
        if (token)
            *token = 0;
        return 0;
    }
    if (s->token != 0 && s->count == count && memcmp(s->keys, keys, count * sizeof(uint64_t)) == 0)
    {
        ++s_reused;
        if (token)
            *token = s->token;
        return 1;
    }
    if (s->cap < count)
    {
        uint64_t *k = (uint64_t *)realloc(s->keys, count * sizeof(uint64_t));
        if (!k)
        {
            s->token = 0;
            s->count = 0;
            if (token)
                *token = 0;
            return 0;
        }
        s->keys = k;
        s->cap = count;
    }
    memcpy(s->keys, keys, count * sizeof(uint64_t));
    s->count = count;
    s->token = ++s_nextToken;
    ++s_made;
    if (token)
        *token = s->token;
    return 0;
}

void ps2xJoinKeep10106Forget(size_t slot)
{
    Slot10106 *s = slotAt(slot);
    if (s)
    {
        s->token = 0;
        s->count = 0;
    }
    ++s_forgot;
}

void ps2xJoinKeep10106Log(long long nowMs)
{
    if (s_at == 0)
        s_at = nowMs;
    if (nowMs - s_at < 30000)
        return;
    fprintf(stderr, "[librw draw] port 10106: last 30 s: %llu joined see-through draws kept from the picture before, %llu made again, %llu not keepable\n",
            s_reused, s_made, s_forgot);
    s_reused = s_made = s_forgot = 0;
    s_at = nowMs;
}

/* port 10105: a ring of small vertex buffers for draws whose vertices aren't kept. See ps2x_stream_10105.h */
#include "ps2x_stream_10105.h"

#include <stdio.h>
#include <stdlib.h>

static int s_on = -1;
static size_t s_bytes[kPs2xStream10105Ring];
static int s_next = 0;
static unsigned long long s_draws = 0, s_sent = 0, s_made = 0;
static long long s_at = 0;

int ps2xStream10105On(void)
{
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_10105_OFF");
        s_on = (e && e[0] && e[0] != '0') ? 0 : 1;
        fprintf(stderr, "[librw draw] port 10105: vertices not kept go into a ring of small GPU buffers %s\n",
                s_on ? "(on)" : "(off: PS2X_10105_OFF=1, librw's own upload)");
    }
    return s_on;
}

int ps2xStream10105Next(size_t *bytesWas)
{
    const int slot = s_next;
    s_next = (s_next + 1) % kPs2xStream10105Ring;
    if (bytesWas)
        *bytesWas = s_bytes[slot];
    return slot;
}

void ps2xStream10105Filled(int slot, size_t bytes)
{
    if (slot < 0 || slot >= kPs2xStream10105Ring)
        return;
    if (s_bytes[slot] == 0)
        ++s_made;
    s_bytes[slot] = bytes;
    ++s_draws;
    s_sent += bytes;
}

void ps2xStream10105Log(long long nowMs)
{
    if (s_at == 0)
        s_at = nowMs;
    if (nowMs - s_at < 30000)
        return;
    fprintf(stderr, "[librw draw] port 10105: last 30 s: %llu draws from the ring, %.1f MB sent, %llu buffers made\n", s_draws,
            (double)s_sent / (1024.0 * 1024.0), s_made);
    s_draws = s_sent = s_made = 0;
    s_at = nowMs;
}

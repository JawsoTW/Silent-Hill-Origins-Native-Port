/* port 10102: the alpha pass's CPU time in parts (log only). See ps2x_alphasplit_10102.h */
#include "ps2x_alphasplit_10102.h"

#include <stdio.h>
#include <stdlib.h>

static int s_on = -1;
static int64_t s_ns[kAlpha10102Parts];
static uint64_t s_count[kAlpha10102Counts];
static uint64_t s_calls = 0;
static int64_t s_from = 0;

int ps2xAlpha10102On(void)
{
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_10102_OFF");
        s_on = (e && e[0] && e[0] != '0') ? 0 : 1;
        fprintf(stderr, "[librw draw] port 10102: alpha pass split into parts %s\n", s_on ? "(on, every 5 s)" : "(off: PS2X_10102_OFF=1)");
    }
    return s_on;
}

void ps2xAlpha10102Time(int part, int64_t ns)
{
    if (part >= 0 && part < kAlpha10102Parts && ns > 0)
        s_ns[part] += ns;
}

void ps2xAlpha10102Count(int what, uint32_t n)
{
    if (what >= 0 && what < kAlpha10102Counts)
        s_count[what] += n;
}

void ps2xAlpha10102Done(int64_t nowNs)
{
    int i;
    double secs, c;
    ++s_calls;
    if (s_from == 0)
    {
        s_from = nowNs;
        return;
    }
    if (nowNs - s_from < 5000000000ll)
        return;
    secs = (double)(nowNs - s_from) / 1e9;
    c = s_calls ? (double)s_calls : 1.0;
    fprintf(stderr,
            "[librw draw] port 10102: %.0f alpha-pass calls a second; each, CPU us: models %.1f, sort %.1f, join %.1f, draws %.1f; "
            "each holds %.1f entries (%.1f fire/smoke fx_, %.1f posed) -> %.1f draws (%.1f joined, %.0f corners copied); "
            "joins stopped by: cap %.1f, other state %.1f, other array %.1f, other texture %.1f; alone %.1f\n",
            (double)s_calls / secs, (double)s_ns[kAlpha10102Models] / c / 1000.0, (double)s_ns[kAlpha10102Sort] / c / 1000.0,
            (double)s_ns[kAlpha10102Join] / c / 1000.0, (double)s_ns[kAlpha10102Draw] / c / 1000.0,
            (double)s_count[kAlpha10102Entries] / c, (double)s_count[kAlpha10102Fx] / c, (double)s_count[kAlpha10102Posed] / c,
            (double)s_count[kAlpha10102Draws] / c, (double)s_count[kAlpha10102Joined] / c, (double)s_count[kAlpha10102Verts] / c,
            (double)s_count[kAlpha10102StopCap] / c, (double)s_count[kAlpha10102StopState] / c,
            (double)s_count[kAlpha10102StopLayer] / c, (double)s_count[kAlpha10102StopTex] / c, (double)s_count[kAlpha10102Alone] / c);
    for (i = 0; i < kAlpha10102Parts; ++i)
        s_ns[i] = 0;
    for (i = 0; i < kAlpha10102Counts; ++i)
        s_count[i] = 0;
    s_calls = 0;
    s_from = nowNs;
}

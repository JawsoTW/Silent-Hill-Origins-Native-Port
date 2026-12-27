/* port 12800: the in-game debugger's switches on sho.exe's side (ps2x_dbg_12800.h). Plain C, C11 atomics. */
#include "ps2x_dbg_12800.h"

#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

unsigned char g_ps2xDbgCallBits12800[(PS2X_DBG_CODE_HI - PS2X_DBG_CODE_LO) / 4u / 8u];
volatile int g_ps2xDbgCallsAny12800 = 0;

static atomic_int s_off = -1;
static atomic_int s_hold = 0;
static atomic_int s_steps = 0;
static atomic_int s_speedMilli = 1000; /* speed x 1000 */
static atomic_uint_fast64_t s_stepsDone = 0;
static atomic_int s_soundHold = 0;
static atomic_int s_eat = 0;
static atomic_int s_trail = 0;
static atomic_uint s_trailNext = 0;
static uint32_t s_trailTarget[64], s_trailSource[64];

int ps2xDbgOff12800(void)
{
    int v = atomic_load(&s_off);
    if (v < 0)
    {
        const char *e = getenv("PS2X_12800_OFF");
        v = (e && e[0] == '1') ? 1 : 0;
        atomic_store(&s_off, v);
    }
    return v;
}

int ps2xDbgVblankWait12800(void)
{
    if (!atomic_load_explicit(&s_hold, memory_order_relaxed))
        return 0;
    int left = atomic_load(&s_steps);
    while (left > 0)
    {
        if (atomic_compare_exchange_weak(&s_steps, &left, left - 1))
        {
            atomic_fetch_add(&s_stepsDone, 1u);
            return 0;
        }
    }
    return 1;
}

int ps2xDbgHeld12800(void) { return atomic_load_explicit(&s_hold, memory_order_relaxed); }

void ps2xDbgSetHold12800(int hold)
{
    if (ps2xDbgOff12800())
        hold = 0;
    atomic_store(&s_hold, hold ? 1 : 0);
    if (!hold)
        atomic_store(&s_steps, 0);
}

void ps2xDbgAddSteps12800(int vsyncs)
{
    if (vsyncs > 0 && vsyncs <= 6000)
        atomic_fetch_add(&s_steps, vsyncs);
}

double ps2xDbgPeriodScale12800(void)
{
    const int m = atomic_load_explicit(&s_speedMilli, memory_order_relaxed);
    return m == 1000 || m <= 0 ? 1.0 : 1000.0 / (double)m;
}

void ps2xDbgSetSpeed12800(double speed)
{
    if (ps2xDbgOff12800() || !(speed > 0.0))
        speed = 1.0;
    if (speed < 0.1)
        speed = 0.1;
    if (speed > 4.0)
        speed = 4.0;
    atomic_store(&s_speedMilli, (int)(speed * 1000.0 + 0.5));
}

uint64_t ps2xDbgStepsDone12800(void) { return (uint64_t)atomic_load(&s_stepsDone); }

void ps2xDbgSetSoundHold12800(int hold) { atomic_store(&s_soundHold, (hold && !ps2xDbgOff12800()) ? 1 : 0); }
int ps2xDbgSoundHeld12800(void) { return atomic_load_explicit(&s_soundHold, memory_order_relaxed); }

void ps2xDbgSetEatInput12800(int eat) { atomic_store(&s_eat, (eat && !ps2xDbgOff12800()) ? 1 : 0); }

void ps2xDbgPadFilter12800(uint8_t *data)
{
    if (!data || !atomic_load_explicit(&s_eat, memory_order_relaxed))
        return;
    /* scePadRead's 32 bytes: +0 status, +1 mode, +2/+3 the buttons (a set bit = not pressed), +4..+7 the sticks
     * (0x80 = centred), +8.. the pressure of each button (0 = not pressed) */
    data[2] = 0xFF;
    data[3] = 0xFF;
    data[4] = data[5] = data[6] = data[7] = 0x80;
    memset(data + 8, 0, 12);
}

void ps2xDbgWantCall12800(uint32_t pc, int on)
{
    if (pc < PS2X_DBG_CODE_LO || pc >= PS2X_DBG_CODE_HI || ps2xDbgOff12800())
        return;
    const uint32_t bit = (pc - PS2X_DBG_CODE_LO) >> 2;
    if (on)
    {
        g_ps2xDbgCallBits12800[bit >> 3] |= (unsigned char)(1u << (bit & 7u));
        g_ps2xDbgCallsAny12800 = 1;
    }
    else
        g_ps2xDbgCallBits12800[bit >> 3] &= (unsigned char)~(1u << (bit & 7u));
}

void ps2xDbgWantNone12800(void)
{
    g_ps2xDbgCallsAny12800 = 0;
    memset(g_ps2xDbgCallBits12800, 0, sizeof g_ps2xDbgCallBits12800);
}

int ps2xDbgCallsWanted12800(void) { return g_ps2xDbgCallsAny12800; }

void ps2xDbgSetTrail12800(int on) { atomic_store(&s_trail, (on && !ps2xDbgOff12800()) ? 1 : 0); }
int ps2xDbgTrailOn12800(void) { return atomic_load_explicit(&s_trail, memory_order_relaxed); }

void ps2xDbgTrailAdd12800(uint32_t target, uint32_t source)
{
    const unsigned i = atomic_fetch_add_explicit(&s_trailNext, 1u, memory_order_relaxed) & 63u;
    s_trailTarget[i] = target;
    s_trailSource[i] = source;
}

int ps2xDbgTrailGet12800(uint32_t *targets, uint32_t *sources, int max)
{
    const unsigned next = atomic_load(&s_trailNext);
    int n = 0;
    for (unsigned k = 1; k <= 64u && n < max && k <= next; ++k)
    {
        const unsigned i = (next - k) & 63u;
        if (targets)
            targets[n] = s_trailTarget[i];
        if (sources)
            sources[n] = s_trailSource[i];
        ++n;
    }
    return n;
}

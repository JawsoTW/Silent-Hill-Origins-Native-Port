// rwa 0x19C38 Object *SpuOutUpdate(Object *o): one tick of the second SPU output, driven by the flags F at +0x240
// and a tick counter (+0x23C, u16) against a limit (+0x23E). With p = o + 0x40:
//   0x40 (fading in): at tick 0 saves both core volumes (sceSdGetParam 0x981 / 0xA81 to +0x238 / +0x23A), sets them
//        to 0xA002 and the limit to 15; at the limit clears 0x40, sets 4 and zeroes params 0x1080 and 0xF80.
//   0x80 (fading out): at tick 0 sets both volumes to 0x9002 and the limit to 15; at the limit clears 0x80, 2 and
//        0x100, sets 0x200 (stopped) and, with interrupts off, core attribute 10 = 0x80 when +0x7C is 2, else 0,
//        and ChannelsSetMode(1).
//   4 (start the rings): counter 0, clears 4 and 0x10, sets 8; a running ring 1 (0x400) is stopped first; both
//        rings' two blocks point at the silent buffer (+0x204); both rings start (interrupts off); sets 0x400.
//   8 (starting) for 6 or more ticks: clears 8, sets 0x10, stops both rings, clears 0x400; then flag 1 sets core
//        attribute 10 = 1 (| 0x80 when +0x7C is 2) and ChannelsSetMode(2), counter 0, sets 0x20; else flag 2 sets
//        0x80 and counter 0.
//   0x20: at tick 3 clears 0x20, 0x10 and 1 and sets 0x100 (running); the counter always counts on.
// Then by the mode +0x60: mode 1 with pause (0x1000) while running stops (SpuOutCommand 2); in state 8 with none of
// 1 / 2 set, 0x10 flushes (SpuOutFlush(o, 1), PlayerStop) and clears 0x10, else, not starting (8) and running,
// sets 4. Mode 2: running without ring 1 on and a request waiting starts ring 1 (sets 0x400, interrupts off) and
// stops the player (PlayerStop); then SpuOutRetire. Modes 2 and 3: paused while stopped starts (SpuOutCommand 1);
// state 7 with requests queued (+0x94 != +0x8C) goes to 4 (mode 3) or 6; state 4 with a request waiting stops the
// player; an empty write slot (+0x94 of +0x84) is filled from the source (CallbackCall(o + 0x50)), marked busy
// (bit 31) and the index moves on (wrapping at +0x98); when nothing is queued in mode 2 the state goes to 7.
// Returns o.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t BufferRingStop = 0xE3D8, BufferRingStart = 0xE304, ChannelsSetMode = 0xCE24;
static constexpr uint32_t PlayerStop = 0x9968, CallbackCall = 0x9BF0;
static constexpr uint32_t SpuOutRetire = 0x1A354, SpuOutCommand = 0x1A514, SpuOutFlush = 0x1A5D8;

IOP_DECOMP(rwa, 0x19C38, SpuOutUpdate)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x30);
    const uint32_t p = o + 0x40, F = o + 0x240, tick = o + 0x23C, limit = o + 0x23E, state = fr + 0x2C;
    auto setF = [&](uint32_t v) { st16(c, F, v); };
    auto attrBits = [&] { return ld32(c, p + 0x3C) == 2 ? 0x80u : 0u; };
    auto slot = [&](uint32_t index) { return ld32(c, p + 0x44) + ld32(c, p + index) * 4; };

    if (ld16(c, F) & 0x40)
    {
        if (ld16(c, tick) == 0)
        {
            st16(c, p + 0x1F8, call(c, mod(c, stub::sceSdGetParam), 0x981));
            st16(c, p + 0x1FA, call(c, mod(c, stub::sceSdGetParam), 0xA81));
            call(c, mod(c, stub::sceSdSetParam), 0x981, 0xA002);
            call(c, mod(c, stub::sceSdSetParam), 0xA81, 0xA002);
            st16(c, limit, 0xF);
        }
        if (ld16(c, tick) == ld16(c, limit))
        {
            setF(ld16(c, F) & 0xFFBF);
            setF(ld16(c, F) | 4);
            call(c, mod(c, stub::sceSdSetParam), 0x1080, 0);
            call(c, mod(c, stub::sceSdSetParam), 0xF80, 0);
        }
        st16(c, tick, ld16(c, tick) + 1);
    }
    if (ld16(c, F) & 0x80)
    {
        if (ld16(c, tick) == 0)
        {
            call(c, mod(c, stub::sceSdSetParam), 0x981, 0x9002);
            call(c, mod(c, stub::sceSdSetParam), 0xA81, 0x9002);
            st16(c, limit, 0xF);
        }
        if (ld16(c, tick) == ld16(c, limit))
        {
            setF(ld16(c, F) & 0xFF7F);
            setF(ld16(c, F) & 0xFFFD);
            setF(ld16(c, F) & 0xFEFF);
            setF(ld16(c, F) | 0x200);
            call(c, mod(c, stub::CpuSuspendIntr), state);
            call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, attrBits());
            call(c, mod(c, ChannelsSetMode), 1);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        }
        st16(c, tick, ld16(c, tick) + 1);
    }
    if (ld16(c, F) & 4)
    {
        st16(c, tick, 0);
        setF(ld16(c, F) & 0xFFFB);
        setF(ld16(c, F) & 0xFFEF);
        setF(ld16(c, F) | 8);
        if (ld16(c, F) & 0x400)
        {
            call(c, mod(c, BufferRingStop), p + 0x80);
            setF(ld16(c, F) & 0xFBFF);
        }
        for (uint32_t i = 0; i < 2; ++i)
        {
            st32(c, p + i * 0x38 + 0x128, ld32(c, p + 0x204));
            st32(c, p + i * 0x38 + 0x198, ld32(c, p + 0x204));
        }
        call(c, mod(c, stub::CpuSuspendIntr), state);
        call(c, mod(c, BufferRingStart), p + 0x80);
        call(c, mod(c, BufferRingStart), p + 0xCC);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        setF(ld16(c, F) | 0x400);
    }
    if ((ld16(c, F) & 8) && ld16(c, tick) >= 6)
    {
        setF(ld16(c, F) & 0xFFF7);
        setF(ld16(c, F) | 0x10);
        call(c, mod(c, BufferRingStop), p + 0xCC);
        call(c, mod(c, BufferRingStop), p + 0x80);
        setF(ld16(c, F) & 0xFBFF);
        const uint32_t f = ld16(c, F);
        if (f & 1)
        {
            const uint32_t attr = attrBits() | 1;
            call(c, mod(c, stub::CpuSuspendIntr), state);
            call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, attr);
            call(c, mod(c, ChannelsSetMode), 2);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            st16(c, tick, 0);
            setF(ld16(c, F) | 0x20);
        }
        else if (f & 2)
        {
            setF(f | 0x80);
            st16(c, tick, 0);
        }
    }
    if (ld16(c, F) & 0x20)
    {
        if (ld16(c, tick) == 3)
        {
            setF(ld16(c, F) & 0xFFDF);
            setF(ld16(c, F) & 0xFFEF);
            setF(ld16(c, F) & 0xFFFE);
            setF(ld16(c, F) | 0x100);
        }
        st16(c, tick, ld16(c, tick) + 1);
    }

    const uint32_t mode = ld32(c, o + 0x60);
    if (mode == 1)
    {
        uint32_t f = ld16(c, F);
        if ((f & 0x1000) && (f & 0x100))
            call(c, mod(c, SpuOutCommand), o, 2);
        if (ld32(c, o + 0x68) != 8)
        {
            ret(c, o);
            return;
        }
        f = ld16(c, F);
        if ((f & 1) || (f & 2))
            ;
        else if (f & 0x10)
        {
            call(c, mod(c, SpuOutFlush), o, 1);
            call(c, mod(c, PlayerStop), o);
            setF(ld16(c, F) & 0xFFEF);
        }
        else if (!(f & 8) && (f & 0x100))
            setF(f | 4);
        ret(c, o);
        return;
    }
    if (mode != 2 && mode != 3)
    {
        ret(c, o);
        return;
    }
    if (mode == 2)
    {
        const uint32_t f = ld16(c, F);
        if (!(f & 0x400) && (f & 0x100) && ld32(c, slot(0x54)) != 0)
        {
            call(c, mod(c, stub::CpuSuspendIntr), state);
            call(c, mod(c, BufferRingStart), p + 0x80);
            setF(ld16(c, F) | 0x400);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            call(c, mod(c, PlayerStop), o);
        }
        call(c, mod(c, SpuOutRetire), o);
    }
    {
        const uint32_t f = ld16(c, F);
        if ((f & 0x1000) && (f & 0x200))
            call(c, mod(c, SpuOutCommand), o, 1);
    }
    const uint32_t st = ld32(c, o + 0x68);
    if (st == 7)
    {
        if (ld32(c, p + 0x54) != ld32(c, p + 0x4C))
            st32(c, o + 0x68, ld32(c, o + 0x60) == 3 ? 4 : 6);
    }
    else if (st == 4)
    {
        if (ld32(c, slot(0x54)) != 0)
            call(c, mod(c, PlayerStop), o);
    }
    if (ld32(c, slot(0x54)) == 0)
    {
        const uint32_t r = call(c, mod(c, CallbackCall), o + 0x50);
        st32(c, slot(0x54), r);
        if (ld32(c, slot(0x54)) != 0)
        {
            const uint32_t req = ld32(c, slot(0x54));
            st32(c, req, ld32(c, req) | 0x80000000u);
            st32(c, p + 0x54, ld32(c, p + 0x54) + 1);
            if (ld32(c, p + 0x54) == ld32(c, p + 0x58))
                st32(c, p + 0x54, 0);
        }
    }
    if (ld32(c, p + 0x54) == ld32(c, p + 0x4C) && ld32(c, slot(0x4C)) == 0 && ld32(c, o + 0x60) == 2)
        st32(c, o + 0x68, 7);
    ret(c, o);
}

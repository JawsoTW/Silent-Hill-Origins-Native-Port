// ps2x_clock.h (sho patch 4840): the game's clock, made by us.
//
// The game's time (what its EE timers count, timer 0 for its frame steps and alarms) comes from this clock, not
// from the PC's clock and not from counting emulated CPU cycles. It moves on with the game's own vsyncs: each
// vsync is one frame of game time (the vsync period), and between two vsyncs the time runs on with the host's
// time, never past the next frame. So the game sees the time a PS2 shows it: a fast-forward makes its time go
// faster with its frames, a slow stretch (frames late) makes it slow, never jumping ahead of its own frames.
//
// The host time is the only thing a platform gives it: setHostSource() (SDL3's SDL_GetTicksNS, a console's
// tick counter); the default is the C++ standard library's steady clock, which every platform has. Nothing
// here is tied to an operating system.
#pragma once
#include <cstdint>

namespace ps2x::clock
{
    using HostNsFn = uint64_t (*)();
    // the platform's monotonic time in nanoseconds; hostNs() runs on from where it was when the source is swapped
    // (port 4842), so it can be set any time
    void setHostSource(HostNsFn fn);
    uint64_t hostNs();
    // port 8153: the platform's time without 8153's pauses (the window marks its drawing with it); hostNs() is this
    // with the time a stuck window took out (ps2x_stall_8153.h)
    uint64_t rawHostNs();

    // PS2X_4840_OFF=1: the EE timers count emulated CPU cycles as before
    bool drivesTimers();

    // the scheduler calls this at each vsync, with the vsync period
    void vsync(uint64_t periodNs);
    // the game's time in nanoseconds, and in EE cycles (294.912 MHz)
    uint64_t gameNs();
    uint64_t gameEeCycles();
    // the host time at which the game's time reaches targetGameNs, or UINT64_MAX when that is past the current
    // frame (it then gets there only after the next vsync)
    uint64_t hostNsWhenGameReaches(uint64_t targetGameNs);
}

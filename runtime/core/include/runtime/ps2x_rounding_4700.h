#pragma once
// port 4700: the game's float math rounds toward zero, as the EE's FPU and VU0 do.
//
// The EE FPU and both VUs only round toward zero (they chop the last bit). The PC rounds to the nearest by default,
// so every add.s / sub.s / mul.s / div.s / madd.s and every VU0 macro instruction (vadd, vmul, vmadd ...) in the
// recompiled game code could come out one step different from the PS2's, and over many frames positions and
// timers drift (one cause named for Travis's 1 cm bounce on steep ground, ApplyContacts_123028). The VU0 / VU1
// microprograms already ran with round-toward-zero (VU1Interpreter::run); the game code itself did not.
//
// Now the game thread runs in round-toward-zero for its whole life. The PC-side code the game calls on that
// thread that is not game math keeps round-to-nearest, as before, so its results do not change:
//   - the GS (drawing from the game's packets: GS memory stays as it was; VU1 / PATH1 packets keep the VU's
//     round-toward-zero as before, since they are drawn inside a VU run),
//   - the host libm stand-ins for the game's sin / cos / pow / log / floor (the PC's libm is written for
//     round-to-nearest).
// PS2X_4700_OFF=1: the old behaviour (round to nearest everywhere).
#include <cfenv>
#include <cstdlib>
#include <iostream>

namespace ps2x4700
{
    inline thread_local bool t_guestThread = false; // this thread runs the game's code (the EE)
    inline thread_local int t_vuDepth = 0;          // inside a VU0 / VU1 run (it sets its own rounding)

    inline bool enabled()
    {
        static const bool on = []
        {
            const char *e = std::getenv("PS2X_4700_OFF");
            const bool off = e && e[0] == '1';
            std::cerr << "[fpu] port 4700: game float math rounds toward zero as on the PS2"
                      << (off ? " is OFF (PS2X_4700_OFF=1: round to nearest)" : "") << std::endl;
            return !off;
        }();
        return on;
    }

    // called once at the start of the game thread
    inline void enterGuestThread()
    {
        if (!enabled())
            return;
        t_guestThread = true;
        if (std::fesetround(FE_TOWARDZERO) != 0)
            std::cerr << "[fpu] port 4700: could not set round toward zero" << std::endl;
    }

    // true on the game thread outside a VU run, where the mode is now round-toward-zero but PC-side code wants
    // what it had before (round to nearest)
    inline bool wantsHostRounding()
    {
        return t_guestThread && t_vuDepth == 0;
    }

    // the rounding mode a GS packet handed on to another thread should be drawn with (the VIF's queue)
    inline int gsRounding()
    {
        return wantsHostRounding() ? FE_TONEAREST : std::fegetround();
    }

    // round to nearest for this scope when on the game thread (outside a VU run); nothing elsewhere
    struct HostRounding
    {
        int previous = -1;
        HostRounding()
        {
            if (wantsHostRounding())
            {
                const int now = std::fegetround();
                if (now != FE_TONEAREST && std::fesetround(FE_TONEAREST) == 0)
                    previous = now;
            }
        }
        ~HostRounding()
        {
            if (previous != -1)
                std::fesetround(previous);
        }
        HostRounding(const HostRounding &) = delete;
        HostRounding &operator=(const HostRounding &) = delete;
    };

    // marks a VU run (VU1Interpreter::run) so the GS called from inside it keeps the VU's rounding
    struct VuRun
    {
        VuRun() { ++t_vuDepth; }
        ~VuRun() { --t_vuDepth; }
        VuRun(const VuRun &) = delete;
        VuRun &operator=(const VuRun &) = delete;
    };
}

// sho_debug_god.cpp (sho-origins-native port 6403, was port 5542 in sho.exe): TEST ONLY god mode (12-03: test
// combat with unlimited health). PS2X_GOD=1 keeps the player's health full: the player's message handler
// OnPlayerMessage_12E2A0(player, message) runs every frame: health +0xBDC = the maximum +0xBD8 there, and again when
// Burn_1268F8(obj, f12) is about to take a hit from that player (so one hit smaller than the maximum never reaches
// 0). sho.exe hands over those two calls (dispatchGuestBranch, recompiled and hand-written code alike) only while
// this DLL is loaded.
#include "sho_debug_internal.h"

#include <cstdint>
#include <cstring>

namespace
{
    uint32_t s_player = 0u;

    int godEnabled()
    {
        static const bool on = []
        {
            const char *e = shodebug::env("PS2X_GOD");
            const bool yes = e && e[0] == '1';
            if (yes)
                shodebug::log("[test] port 5542: PS2X_GOD=1: the player's health stays full");
            return yes;
        }();
        return on ? 1 : 0;
    }

    void godOnCall(uint8_t *rdram, uint32_t targetPc, uint32_t obj)
    {
        if (!rdram || !godEnabled())
            return;
        if (targetPc == 0x12E2A0u)
            s_player = obj;
        // port 9714: through sho.exe's guest reads / writes (the player lives in the game heap, in the window since 9713)
        if (obj != 0u && obj == s_player && shodebug::g_host && shodebug::g_host->readGuest && shodebug::g_host->writeGuest)
        {
            float most = 0.0f;
            if (shodebug::g_host->readGuest(obj + 0xBD8u, &most, 4) && most > 0.0f)
                shodebug::g_host->writeGuest(obj + 0xBDCu, &most, 4);
        }
    }
}

namespace shodebug
{
    void installGod(Ps2xDebugTools &t)
    {
        t.godEnabled = godEnabled;
        t.godOnCall = godOnCall;
    }
}

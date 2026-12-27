// sho-decomp-clean port 3100: reference replays (record_replay.bat / play_replay.bat, NATIVE_RUNTIME_PLAN.md step 1).
// port 6402: the replay tool itself is in the debug tools DLL now (src/debug_dll/sho_debug_replay.cpp, built into
// debug\sho_debug.dll); sho.exe keeps these calls. Without the DLL (or in a release build, PS2X_DEBUG_TOOLS=0)
// PS2X_REPLAY_RECORD / PS2X_REPLAY_PLAY do nothing but say so once.
#include "native/ps2x_dbg_12800.h" // port 12800
#include "ps2x_debug_tools.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>

// called once at start (PS2Runtime::run)
void ps2xReplayInstall()
{
    if (const Ps2xDebugTools *t = ps2xDebugTable(); t && t->replayInstall)
    {
        t->replayInstall();
        return;
    }
    const char *rec = std::getenv("PS2X_REPLAY_RECORD");
    const char *play = std::getenv("PS2X_REPLAY_PLAY");
    if ((rec && *rec) || (play && *play))
        std::fprintf(stderr, "[replay] PS2X_REPLAY_%s is set, but replays need the debug tools (debug\\sho_debug.dll): "
                             "playing normally (port 6402)\n", rec && *rec ? "RECORD" : "PLAY");
}

// every scePadRead (Kernel/Stubs/Pad.cpp), with the 32 bytes the game gets, before the PC's own uses of them
void ps2xReplayOnPadRead(uint8_t *rdram, uint8_t *data, int port, int slot)
{
    if (!ps2xDebugTools())
        return;
    if (const Ps2xDebugTools *t = ps2xDebugTable(); t && t->replayOnPadRead)
        t->replayOnPadRead(rdram, data, port, slot);
    // port 12800: while the in-game debugger (F1) has the controller and keyboard, the game gets a released controller
    ps2xDbgPadFilter12800(data);
}

// the main loop's frame count (for the hash lines)
void ps2xReplayOnFrame()
{
    if (!ps2xDebugTools())
        return;
    if (const Ps2xDebugTools *t = ps2xDebugTable(); t && t->replayOnFrame)
        t->replayOnFrame();
}

// the main loop asks this before it shows a frame: a file name when the window picture for a snapshot is due (then
// the loop saves the window there), else empty
std::string ps2xReplayTakeShot()
{
    if (!ps2xDebugTools())
        return {};
    const Ps2xDebugTools *t = ps2xDebugTable();
    char name[1024];
    if (t && t->replayTakeShot && t->replayTakeShot(name, sizeof name))
        return name;
    return {};
}

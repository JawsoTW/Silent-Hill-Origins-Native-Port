// 0x295CA0 CreateCdSemaphores(): unless all three command semaphores exist already (0x67E7E8 / 0x67E7EC / 0x67E7F0
// not -1; then returns the third), creates them (CreateSema 0x321320, count 1 of 1: "SceCdNcmdSema",
// "SceCdScmdSema", "SceCdRcmdSema") and the callback one (0x67E7E0, "SceCdCallbackSema", starting at 0), clears
// 0x67E7F4 and returns 0x680000 (the game's leftover v0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x295CA0, CreateCdSemaphores, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: the semaphore settings are at its +0
    constexpr uint32_t kNcmd = 0x67E7E8u, kScmd = 0x67E7ECu, kRcmd = 0x67E7F0u, kCallback = 0x67E7E0u;
    if (g.ld32(kNcmd) != 0xFFFFFFFFu && g.ld32(kScmd) != 0xFFFFFFFFu && g.ld32(kRcmd) != 0xFFFFFFFFu)
        return ret(ctx, g.ld32(kRcmd));
    const uint32_t settings = stackFrame.at(0); // ee_sema_t: +4 max count, +8 initial count, +0x14 option (a name)
    g.st32(settings + 4u, 1);
    g.st32(settings + 0x14u, 0x6AD430u);
    g.st32(settings + 8u, 1);
    g.st32(kNcmd, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(settings + 0x14u, 0x6AD440u);
    g.st32(kScmd, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(settings + 0x14u, 0x6AD450u);
    g.st32(kRcmd, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(settings + 0x14u, 0x6AD460u);
    g.st32(settings + 8u, 0);
    g.st32(kCallback, call(rdram, ctx, runtime, 0x321320u, {settings}));
    g.st32(0x67E7F4u, 0);
    return ret(ctx, 0x680000u);
}

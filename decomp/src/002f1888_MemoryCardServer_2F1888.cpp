// 0x2F1888 MemoryCardServer_2F1888(): the memory card server thread; never returns. Waits on the request
// semaphore (0x70F620 +4), runs the request at 0x70F100 (+0 the port, +4 the command, +8 the result, +0xC.. +0x18
// arguments, +0x41C and +0x49C names): 2 CheckMemoryCard_2F2BC0, 3 FormatMemoryCard_2F2F58, 4
// InitPortRecord_2F3888, 5 ReadFileAt_2F50B0, 6 WriteMemoryCardFile_2F52B8, 7 and 11 CreateEntry_2F4B20, 8
// RemoveEntry_2F5898, 9 RenameFile_2F6298, 10 ListDirectory_2F5BF0, 12 ChangeDirectory_2F5AC8, 13
// SetFileMode_2F6110 (the argument as a u16), 14 StatFileInChannel_2F4A30, 15 OpenFileInChannel_2F6418 (the game's
// table, 0x6B00E0); other commands do nothing. The answer goes to +8, 0x81019FFF turned into 0x81010002, then
// signals the reply semaphore (+8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F1888, MemoryCardServer_2F1888, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sema = 0x70F620u, req = 0x70F100u, name = req + 0x41C;
    auto port = [&]() { return g.ld32(req); };
    auto argw = [&](uint32_t o) { return g.ld32(req + o); };
    for (;;)
    {
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema + 4)}); // WaitSema
        switch (g.ld32(req + 4))
        {
        case 2: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F2BC0u, {port(), argw(0xC)})); break;
        case 3: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F2F58u, {port()})); break;
        case 4: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F3888u, {port()})); break;
        case 5:
            g.st32(req + 8, call(rdram, ctx, runtime, 0x2F50B0u, {port(), name, argw(0xC), argw(0x10), argw(0x14)}));
            break;
        case 6:
            g.st32(req + 8, call(rdram, ctx, runtime, 0x2F52B8u, {port(), name, argw(0xC), argw(0x10), argw(0x14)}));
            break;
        case 7:
        case 11: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F4B20u, {port(), name, argw(0xC)})); break;
        case 8: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F5898u, {port(), name})); break;
        case 9: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F6298u, {port(), name, req + 0x49C})); break;
        case 10:
            g.st32(req + 8,
                   call(rdram, ctx, runtime, 0x2F5BF0u, {port(), name, argw(0xC), argw(0x10), argw(0x14), argw(0x18)}));
            break;
        case 12: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F5AC8u, {port(), name, argw(0xC)})); break;
        case 13: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F6110u, {port(), name, g.ld16(req + 0xC)})); break;
        case 14: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F4A30u, {port(), name, argw(0xC)})); break;
        case 15: g.st32(req + 8, call(rdram, ctx, runtime, 0x2F6418u, {port(), name})); break;
        default: break;
        }
        if (g.ld32(req + 8) == 0x81019FFFu)
            g.st32(req + 8, 0x81010002u);
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(sema + 8)}); // SignalSema
    }
}

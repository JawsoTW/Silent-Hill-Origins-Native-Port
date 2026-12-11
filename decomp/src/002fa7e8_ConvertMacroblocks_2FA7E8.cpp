// 0x2FA7E8 ConvertMacroblocks_2FA7E8(mpeg, data, count): libmpeg's colour-space step: has the IPU turn count
// macroblocks at data into RGBA (CSC, 0x3FF a command) and waits for it. The DMAC handler for the IPU's out
// channel (3; 0x2FAE80, AddDmacHandler_321040) gets a block on the stack: +0x20 the chunks done (0), +0x24 an
// error flag (0), +0x28 count, +0x2C the next chunk's address (data + 0xFFC00, the top bits off), +0x30 the chunk
// count (count / 0x3FF + 1). Once the IPU is idle (IPU_CTRL bit 31 clear) it clears channel 3's status, enables
// it, sends data to the IPU's in channel (MADR, QWC 0xFFC0, CHCR 0x100) with interrupts held off (enabled again
// when they were on), writes the CSC command (0x700003FF) and tells the module (+0x868, CallModuleHandler_2F99A8
// with {4}). It waits until the handler has done every chunk; when the error flag was set by then (it is read
// before the wait, as the game has it) it reports "CSC handler error" (SendOrHandle_2FDD70, 0x6B0728). Then it
// waits for the IPU to be idle again, disables channel 3 and removes the handler; v0 is what that answers.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2FA7E8, ConvertMacroblocks_2FA7E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mpeg = arg(ctx, 0), data = arg(ctx, 1);
    const int32_t count = static_cast<int32_t>(arg(ctx, 2));
    const Frame frame(ctx, 0x80);
    auto at = [&](uint32_t o) { return frame.at(o); };
    const int32_t chunks = count / 0x3FF;
    ctx->lo = static_cast<uint64_t>(static_cast<int64_t>(chunks));
    ctx->hi = static_cast<uint64_t>(static_cast<int64_t>(count % 0x3FF));
    g.st32(at(0x28), static_cast<uint32_t>(count));
    g.st32(at(0x2C), (data + 0xFFC00u) & 0x0FFFFFFFu);
    g.st32(at(0x24), 0);
    g.st32(at(0x20), 0);
    g.st32(at(0x30), static_cast<uint32_t>(chunks + 1));
    setReg(ctx, 8, static_cast<uint32_t>(chunks + 1));
    while (static_cast<int32_t>(g.ld32(0x10002010u)) < 0)
        pollStop(rdram, ctx, runtime); // port 5510
    const uint32_t handler = call(rdram, ctx, runtime, 0x321040u, {3, 0x2FAE80u, 0, at(0x20)});
    g.st32(0x1000E010u, 8);
    call(rdram, ctx, runtime, 0x321E90u, {3});
    const uint32_t wasOn = call(rdram, ctx, runtime, 0x326E90u, {});
    g.st32(0x1000B010u, data & 0x0FFFFFFFu);
    g.st32(0x1000B020u, 0xFFC0u);
    g.st32(0x1000B000u, 0x100u);
    if (wasOn != 0)
        call(rdram, ctx, runtime, 0x326EE0u, {});
    g.st32(0x10002000u, 0x700003FFu);
    g.st32(at(0), 4);
    call(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(mpeg + 0x868), at(0), 4});
    const uint32_t failed = g.ld32(at(0x24));
    while (static_cast<int32_t>(g.ld32(at(0x20))) < static_cast<int32_t>(g.ld32(at(0x30))))
        pollStop(rdram, ctx, runtime); // port 5510
    if (failed != 0)
        call(rdram, ctx, runtime, 0x2FDD70u, {mpeg, 0x6B0728u});
    while (static_cast<int32_t>(g.ld32(0x10002010u)) < 0)
        pollStop(rdram, ctx, runtime); // port 5510
    call(rdram, ctx, runtime, 0x321E28u, {3});
    (static_cast<void>(call(rdram, ctx, runtime, 0x321050u, {3, handler})), retVoid(ctx));
}

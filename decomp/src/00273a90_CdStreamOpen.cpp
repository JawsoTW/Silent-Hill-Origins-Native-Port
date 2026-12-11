// 0x273A90 CdStreamOpen(device, file, name, mode): opens a disc file through the IOP stream module. The device's
// prefix (its +0x1C, called with the same arguments) and 0x274D88(name) are joined into a 0x100-byte path on the
// stack (0x274DF8(path, 0x100, prefix, rest, '\\'); failure gives 5). Mode bits 0xE give 4; bit 0x10 sets +0x30
// (buffered). Under the semaphore at gp-0x7074 (0x321360 / 0x321340) the module gets, at 0x705480, command 7 with
// the word at gp-0x7070, then (after RwEngineInstance strncpy +0xD0 of the path) command 3 (open; reply at
// 0x705600: id, size); a negative id gives 3. The file gets id (+0x64), position 0 (+0x10), size (+0, 64-bit);
// a buffered file also sends command 8 {id, 1, mode & 0x20}. Then +0x6C = +0x74, state +0x38 = 2, +0x3C = 1, and
// a buffered file is filled (0x275158). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273A90, CdStreamOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x190); // the game's stack frame: the path is at +0x10, the RPC's 9th argument at +0
    constexpr uint32_t kCommand = 0x705480u, kReply = 0x705600u, kClient = 0x705448u;
    const uint32_t device = arg(ctx, 0), file = arg(ctx, 1), name = arg(ctx, 2), mode = arg(ctx, 3);
    const uint32_t gp = reg(ctx, 28), path = stackFrame.at(0x10);
    const uint32_t prefix = call(rdram, ctx, runtime, g.ld32(device + 0x1Cu), {device, file, name, mode});
    const uint32_t rest = call(rdram, ctx, runtime, 0x274D88u, {name});
    if (call(rdram, ctx, runtime, 0x274DF8u, {path, 0x100u, prefix, rest, 0x5Cu}) == 0)
        return ret(ctx, 5);
    if ((mode & 0xEu) != 0)
        return ret(ctx, 4);
    g.st32(file + 0x30u, (mode & 0x10u) != 0 ? 1u : 0u);
    auto rpc = [&](uint32_t function, uint32_t sendBytes, uint32_t reply, uint32_t replyBytes) {
        g.st32(stackFrame.at(0), 0);
        call(rdram, ctx, runtime, 0x324BB8u, {kClient, function, 0, kCommand, sendBytes, reply, replyBytes, 0});
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(gp - 0x7074u)});
    };
    g.st32(kCommand, g.ld32(gp - 0x7070u));
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7074u)});
    rpc(7, 4, 0, 0);
    call(rdram, ctx, runtime, g.ld32(0x731098u), {kCommand, path, 0x100u}); // RwEngineInstance +0xD0 strncpy
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7074u)});
    rpc(3, 0x40u, kReply, 0x10u);
    const uint32_t id = g.ld32(kReply);
    if (static_cast<int32_t>(id) < 0)
        return ret(ctx, 3);
    g.st32(file + 0x64u, id);
    g.st64(file + 0x10u, 0);
    g.st64(file, static_cast<uint64_t>(g.ld32(kReply + 4u)));
    if (g.ld32(file + 0x30u) != 0)
    {
        g.st32(kCommand, id);
        g.st32(kCommand + 8u, mode & 0x20u);
        g.st32(kCommand + 4u, g.ld32(file + 0x30u));
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(gp - 0x7074u)});
        rpc(8, 0x40u, kReply, 0x10u);
    }
    g.st32(file + 0x6Cu, g.ld32(file + 0x74u));
    g.st32(file + 0x38u, 2);
    g.st32(file + 0x3Cu, 1);
    if (g.ld32(file + 0x30u) != 0)
    {
        setReg(ctx, 5, g.ld32(file + 0x30u)); // a1 is left from the game's load of +0x30
        call(rdram, ctx, runtime, 0x275158u, {file});
    }
    return ret(ctx, 1);
}

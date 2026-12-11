// 0x274118 CdStreamSeek(result, file, offset, whence): seeks a buffered disc file (64-bit size +0, position +0x10,
// buffer position +0x6C, buffer fill +0x74, file id +0x64) and returns its 16-byte position record (+0x10) through
// result. whence 1 = offset, 2 = position + offset, 3 = size - offset (clamped to 0..size); 0 or anything else
// gives -1 and copies the next 8 stack bytes as they are (the game's uninitialised local). A target inside the
// buffer only moves the buffer position (and calls 0x275158); else the buffer is dropped and a
// seek command to the IOP module {id, sector = target / 2048, 0} at 0x705480 (0x324BB8 on 0x705448, function 6) under the semaphore
// at gp-0x7074 (0x321360 / 0x321340), state +0x38 = 3, and when +0x30 is 0 the file's refill (vtable +0x50,
// entry +0x3C) runs with 1. Returns result.
// PS2RECOMP-QUIRK: the "below 0" clamp is the game's bltzl on the 64-bit target, which PS2Recomp tests as a 32-bit
// value (GPR_S32): a target whose low word has bit 31 set becomes 0 here, where the EE tests bit 63.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274118, CdStreamSeek, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: the target is at +0x10, the RPC's 9th argument at +0
    const uint32_t result = arg(ctx, 0), file = arg(ctx, 1), whence = arg(ctx, 3);
    const int64_t offset = static_cast<int64_t>(reg64(ctx, 6));
    const uint32_t target = stackFrame.at(0x10);
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    saveRegister(0x50, 17, true);
    saveRegister(0x40, 18, true);
    saveRegister(0x30, 19, true);
    saveRegister(0x60, 16, true);
    saveRegister(0x20, 31, false);
    const uint32_t vtable = g.ld32(file + 0x50u) + 0x28u; // read after the saves, as the game does (the frame can be the file)
    auto copyOut = [&](uint32_t from) { // lq / sq: both addresses lose their low 4 bits, as on the EE
        const uint32_t to = result & ~15u;
        from &= ~15u;
        g.st64(to, g.ld64(from));
        g.st64(to + 8u, g.ld64(from + 8u));
        loadRegister(0x60, 16, true);
        loadRegister(0x50, 17, true);
        loadRegister(0x40, 18, true);
        loadRegister(0x30, 19, true);
        loadRegister(0x20, 31, false);
        return ret(ctx, result);
    };
    int64_t pos;
    switch (whence)
    {
    case 1: pos = offset; break;
    case 2: pos = offset + static_cast<int64_t>(g.ld64(file + 0x10u)); break;
    case 3: pos = static_cast<int64_t>(g.ld64(file)) - offset; break;
    default:
        g.st64(target, 0xFFFFFFFFFFFFFFFFull);
        return copyOut(target);
    }
    const int64_t size = static_cast<int64_t>(g.ld64(file));
    if (size < pos)
        pos = size;
    else if (static_cast<int32_t>(pos) < 0) // PS2RECOMP-QUIRK: see the header
        pos = 0;
    g.st64(target, static_cast<uint64_t>(pos));
    const int32_t fill = static_cast<int32_t>(g.ld32(file + 0x74u));
    const int32_t inBuffer = static_cast<int32_t>(g.ld32(file + 0x6Cu));
    if (inBuffer < fill)
    {
        const int64_t current = static_cast<int64_t>(g.ld64(file + 0x10u));
        const int64_t start = current - inBuffer, end = current + (fill - inBuffer);
        if (!(pos < start) && !(end < pos))
        {
            g.st64(file + 0x10u, static_cast<uint64_t>(pos));
            g.st32(file + 0x6Cu, static_cast<uint32_t>(pos - start));
            setReg64(ctx, 5, static_cast<uint64_t>(pos)); // what the game leaves in a1-a3
            setReg64(ctx, 6, static_cast<uint64_t>(end));
            setReg(ctx, 7, static_cast<uint32_t>(fill));
            call(rdram, ctx, runtime, 0x275158u, {file});
            return copyOut(file + 0x10u);
        }
    }
    constexpr uint32_t kCommand = 0x705480u;
    const int64_t rounded = pos > -1 ? pos : pos + 0x7FF;
    const uint32_t sector = static_cast<uint32_t>(static_cast<int64_t>(static_cast<uint64_t>(rounded) << 21) >> 32);
    const uint32_t id = g.ld32(file + 0x64u);
    g.st32(file + 0x6Cu, static_cast<uint32_t>(fill));
    g.st64(file + 0x10u, static_cast<uint64_t>(pos));
    const uint32_t sema = g.ld32(reg(ctx, 28) - 0x7074u);
    g.st32(kCommand, id);
    g.st32(kCommand + 4u, sector);
    g.st32(file + 0x38u, 3);
    g.st32(kCommand + 8u, 0);
    setReg(ctx, 5, 0x700000u);
    setReg(ctx, 6, id);
    setReg(ctx, 7, static_cast<uint32_t>(fill));
    call(rdram, ctx, runtime, 0x321360u, {sema});
    g.st32(stackFrame.at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {0x705448u, 6, 0, kCommand, 0x10u, 0, 0, 0});
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(reg(ctx, 28) - 0x7074u)});
    if (g.ld32(file + 0x30u) == 0)
        call(rdram, ctx, runtime, g.ld32(vtable + 0x14u), {file, 1});
    return copyOut(file + 0x10u);
}

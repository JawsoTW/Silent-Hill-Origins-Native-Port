// 0x285DF8 CreateTypedBlock(count, kind, data): makes a block of kind 1 or 2 holding `count` 12-byte records copied
// from data. The header is (count + kind) * 12 + 0x44 bytes from the RenderWare allocator (*(0x730FC8 + 0x108),
// flags 0x3000C): +0 byte = 12, +8 = count + kind + 1, +0xC = kind, +0x10 = 0, +0x18 byte = 0; it is then set up
// by 0x2846F0(block, data) (0 = failed: the header is freed with *(0x730FC8 + 0x10C) and 0 returned). The records
// get their own count * 12 bytes (+0x14) and are copied with 0x1D7F70. Out of memory: error {0x102,
// 0x24A120(0x80000013, size)} is set with 0x24A068 and 0 returned; another kind sets {0x102, 0x24A120(1, kind)}.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x285DF8, CreateTypedBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the error records are built at +0x00 / +0x10 / +0x20 / +0x30
    const uint32_t count = arg(ctx, 0), kind = arg(ctx, 1), data = arg(ctx, 2);
    constexpr uint32_t kRw = 0x730FC8u, kNoMemory = 0x80000013u, kErrorCode = 0x102u;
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
    saveRegister(0x80, 18, true);
    saveRegister(0x70, 19, true);
    saveRegister(0x50, 21, true);
    saveRegister(0xA0, 16, true);
    saveRegister(0x90, 17, true);
    saveRegister(0x60, 20, true);
    saveRegister(0x40, 31, false);
    auto finish = [&](uint32_t value) {
        loadRegister(0xA0, 16, true);
        loadRegister(0x90, 17, true);
        loadRegister(0x80, 18, true);
        loadRegister(0x70, 19, true);
        loadRegister(0x60, 20, true);
        loadRegister(0x50, 21, true);
        loadRegister(0x40, 31, false);
        return ret(ctx, value);
    };

    // the error record {0x102, 0x24A120(code, value)} at the given frame offset, then 0x24A068(record)
    auto setError = [&](uint32_t at, uint32_t code, uint32_t value) {
        const uint32_t record = stackFrame.at(at);
        g.st32(record, kErrorCode);
        setReg(ctx, 4, code);
        setReg(ctx, 5, value);
        g.st32(record + 4u, call(rdram, ctx, runtime, 0x24A120u));
        setReg(ctx, 4, record);
        call(rdram, ctx, runtime, 0x24A068u);
        return finish(0);
    };

    if (kind != 1 && kind != 2)
        return setError(0x20, 1, kind); // a1 / a2 still hold kind / data

    const uint32_t headerSize = (count + kind) * 12u + 0x44u;
    setReg(ctx, 4, headerSize);
    setReg(ctx, 5, 0x3000Cu);
    setReg(ctx, 6, 0x730000u); // what the game leaves in a2
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u));
    if (block == 0)
        return setError(kind == 1 ? 0x00 : 0x10, kNoMemory, headerSize);

    g.st32(block + 8u, count + kind + 1u);
    g.st32(block + 0xCu, kind);
    g.st32(block + 0x10u, 0);
    g.st8(block + 0x18u, 0);
    g.st8(block + 0x0u, 12);
    setReg(ctx, 4, block);
    setReg(ctx, 5, data);
    if (call(rdram, ctx, runtime, 0x2846F0u) == 0)
    {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu));
        return finish(0);
    }
    g.st8(block + 0x0u, 12); // stored again after the set-up

    const uint32_t recordsSize = count * 12u;
    setReg(ctx, 4, recordsSize);
    setReg(ctx, 5, 0x3000Cu);
    const uint32_t records = call(rdram, ctx, runtime, g.ld32(kRw + 0x108u));
    g.st32(block + 0x14u, records);
    if (records == 0)
    {
        setReg(ctx, 4, block);
        call(rdram, ctx, runtime, g.ld32(kRw + 0x10Cu));
        return setError(0x30, kNoMemory, recordsSize);
    }
    setReg(ctx, 4, records);
    setReg(ctx, 5, data);
    setReg(ctx, 6, recordsSize);
    call(rdram, ctx, runtime, 0x1D7F70u);
    return finish(block);
}

// 0x2052A8 LoadFile(name, out, keep): opens the file (0x205110(name, 0, 1)); while it is read the lower-case copy
// of its name is kept at 0x5C0294 and keep at 0x5C0290. out (if given) gets the stream at +8. The chunks are read
// through ReadMapChunks_1FF980; a result gets the name (ReplaceBuffer206D58_204868) and, unless keep is set, one
// more count (IncCountChain20_204970). The stream is closed (0x24D9A8(stream, 0)) unless an item in the static item
// list (GetStatic_735570) already uses it (item +0x20's +0xC). Then ReportAndReset_19F0D0 and
// ProcessPendingEntry_2054D8, and the name copy is freed. Returns the result.
// When the file can't be opened nothing else happens and out itself is returned (the game's s0 still holds it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2052A8, LoadFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), out = arg(ctx, 1), keep = arg(ctx, 2);
    const Frame frame(ctx, 0x60);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[20], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t stream = call(rdram, ctx, runtime, 0x205110u, {name, 0u, 1u});
    setReg(ctx, 4, name);
    if (stream == 0)
    {
        ret(ctx, out);
        return;
    }
    const uint32_t globals = 0x5C0000u;
    uint32_t result;
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name, 0u}); // DuplicateString
        g.st32(globals + 0x294u, copy);
        setReg(ctx, 3, globals);
        call(rdram, ctx, runtime, 0x3172D8u, {copy}); // strlwr
        if (out != 0)
            g.st32(out + 8u, stream);
        g.st32(globals + 0x290u, keep);
        result = call(rdram, ctx, runtime, 0x1FF980u, {stream}); // ReadMapChunks_1FF980
        g.st32(globals + 0x290u, 0u);
        setReg(ctx, 5, name);
        if (result != 0)
        {
            call(rdram, ctx, runtime, 0x204868u, {result, name}); // ReplaceBuffer206D58_204868
            if (keep == 0)
                call(rdram, ctx, runtime, 0x204970u, {result}); // IncCountChain20_204970
        }

        // is the stream still used by an item in the static list?
        const uint32_t list = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
        const uint32_t id = g.ld32(stream + 0xCu);
        setReg(ctx, 6, id);
        uint32_t found = 0;
        for (uint32_t link = g.ld32(list + 4u); link != 0; link = g.ld32(link + 4u))
        {
            const uint32_t item = g.ld32(link);
            setReg(ctx, 5, item);
            setReg(ctx, 3, g.ld32(g.ld32(item + 0x20u) + 0xCu));
            if (id == g.ld32(g.ld32(item + 0x20u) + 0xCu))
            {
                found = item;
                break;
            }
        }
        setReg(ctx, 4, stream);
        if (found == 0)
            call(rdram, ctx, runtime, 0x24D9A8u, {stream, 0u});
        call(rdram, ctx, runtime, 0x19F0D0u, {}); // ReportAndReset_19F0D0
    }
    call(rdram, ctx, runtime, 0x2054D8u, {}); // ProcessPendingEntry_2054D8
    const uint32_t copy = g.ld32(globals + 0x294u);
    if (copy != 0)
        call(rdram, ctx, runtime, 0x202350u, {copy}); // OperatorDeleteArray
    g.st32(globals + 0x294u, 0u);
    ret(ctx, result);
}

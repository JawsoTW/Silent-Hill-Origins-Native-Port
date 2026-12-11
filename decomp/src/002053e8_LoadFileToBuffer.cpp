// 0x2053E8 LoadFileToBuffer(name, &size, extra): opens name (0x205110(name, &size, 1)); when it opens, the size goes
// to *size (if given), a buffer of size + extra bytes comes from 0x202490(.., 2) and the file is read into it
// (0x24D518(file, buffer, size)). The file is closed (0x24D9A8(file, 0)) unless an entry in the registry's list
// (0x2056C8 +4, links {item, next}) has a stream (+0x20) with the file's id (+0xC); then 0x19F0D0 and 0x2054D8 run.
// Returns the buffer, or 0 when nothing opened.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2053E8, LoadFileToBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), sizeOut = arg(ctx, 1), extra = arg(ctx, 2);
    Frame frame(ctx, 0x60);
    // the game's own frame holds what its prologue saved (0x205110 is handed a pointer into it)
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[16], 16); // s0, all 128 bits (sq)
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[17], 16); // s1
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[18], 16); // s2
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[19], 16); // s3
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t size = frame.at(0x0);
    g.st32(size, 0);
    const uint32_t file = call(rdram, ctx, runtime, 0x205110u, {name, size, 1u});
    uint32_t buffer = 0;
    if (file != 0)
    {
        if (sizeOut != 0)
            g.st32(sizeOut, g.ld32(size));
        buffer = call(rdram, ctx, runtime, 0x202490u, {g.ld32(size) + extra, 2u});
        call(rdram, ctx, runtime, 0x24D518u, {file, buffer, g.ld32(size)});
        const uint32_t registry = call(rdram, ctx, runtime, 0x2056C8u, {});
        const uint32_t id = g.ld32(file + 0xCu);
        setReg(ctx, 6, id); // a delay slot loads it into a2, where the callees below still see it
        uint32_t found = 0;
        for (uint32_t link = g.ld32(registry + 0x4u); link != 0; link = g.ld32(link + 0x4u))
        {
            const uint32_t item = g.ld32(link);
            if (g.ld32(g.ld32(item + 0x20u) + 0xCu) == id)
            {
                found = item;
                break;
            }
        }
        if (found == 0)
            call(rdram, ctx, runtime, 0x24D9A8u, {file, 0u});
        else
        {
            setReg(ctx, 4, file); // what the game leaves in a0-a2 for 0x19F0D0
            setReg(ctx, 5, found);
        }
        call(rdram, ctx, runtime, 0x19F0D0u, {});
        call(rdram, ctx, runtime, 0x2054D8u, {});
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x50)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x40)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x30)), 16);
    std::memcpy(&ctx->r[19], mem(rdram, frame.at(0x20)), 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    ret(ctx, buffer);
}

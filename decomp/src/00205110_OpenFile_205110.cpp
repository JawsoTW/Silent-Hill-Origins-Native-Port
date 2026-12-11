// 0x205110 OpenFile(name, outSize, _): with the loose-file folder on (0x5C0288) the name is put after the folder
// (sprintf(buf, 0x6A3EA8, [0x5C028C], name)) and, if that file exists (FileExists_205E08(name, buf, 1, 0)), opened
// as a file stream (0x24DAB8(2, 1, buf); outSize gets its size, stream +0xC's +0). Otherwise the name is looked up
// in the archives (FindNamedEntry_204FC8 over GetStatic_735570): the archive's stream (directory +0x20) is pointed
// at the entry {+4 offset, +8 size, +0xC packed size} by its type (1 / 2: a file, seek and limit set; 3: memory,
// position and end set) and a packed entry is opened through OpenBufferStream_2064F8. outSize gets the packed size
// if any, else the size. Returns the stream or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205110, OpenFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), outSize = arg(ctx, 1);
    const Frame frame(ctx, 0x160);
    std::memcpy(mem(rdram, frame.at(0x150)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x140)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x130)), &ctx->r[18], 16);
    st<uint64_t>(rdram, frame.at(0x110), reg64(ctx, 31));
    const uint32_t path = frame.at(0), dirSlot = frame.at(0x100);

    uint32_t stream = 0;
    if (g.ld32(0x5C0288u) != 0)
    {
        call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A3EA8u, g.ld32(0x5C028Cu), name}); // sprintf
        if (call(rdram, ctx, runtime, 0x205E08u, {name, path, 1u, 0u}) != 0)          // FileExists_205E08
        {
            stream = call(rdram, ctx, runtime, 0x24DAB8u, {2u, 1u, path}); // NewStreamObject24DAB8
            if (stream != 0 && outSize != 0)
                g.st32(outSize, g.ld32(g.ld32(stream + 0xCu)));
        }
    }
    if (stream != 0)
        return ret(ctx, stream);

    const uint32_t archives = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    const uint32_t entry = call(rdram, ctx, runtime, 0x204FC8u, {archives, name, dirSlot}); // FindNamedEntry_204FC8
    if (entry == 0)
        return ret(ctx, 0u);
    const uint32_t dir = g.ld32(dirSlot);
    const uint32_t base = g.ld32(dir + 0x20u);
    const int32_t type = static_cast<int32_t>(g.ld32(base));
    if (type > 0)
    {
        if (type < 3)
        {
            const uint32_t file = g.ld32(base + 0xCu);
            g.st64(file, static_cast<uint64_t>(g.ld32(dir + 0x24u)));
            setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(entry + 4u)));
            setReg(ctx, 6, 0u);
            call(rdram, ctx, runtime, 0x273388u, {g.ld32(base + 0xCu)}); // FileSeek273388(file, offset, 0)
            g.st64(file, static_cast<uint64_t>(g.ld32(entry + 4u) + g.ld32(entry + 8u)));
        }
        else if (type == 3)
        {
            g.st32(base + 0xCu, g.ld32(entry + 4u));
            g.st32(g.ld32(dir + 0x20u) + 0x10u, g.ld32(entry + 4u) + g.ld32(entry + 8u));
        }
    }
    stream = base;
    const uint32_t packed = g.ld32(entry + 0xCu);
    if (packed != 0)
        stream = call(rdram, ctx, runtime, 0x2064F8u, {base, g.ld32(entry + 8u), packed}); // OpenBufferStream_2064F8
    if (outSize != 0)
    {
        g.st32(outSize, g.ld32(entry + 8u));
        if (g.ld32(entry + 0xCu) != 0)
            g.st32(outSize, g.ld32(entry + 0xCu));
    }
    ret(ctx, stream);
}

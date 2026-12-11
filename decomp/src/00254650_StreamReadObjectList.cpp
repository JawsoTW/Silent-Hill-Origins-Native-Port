// 0x254650 StreamReadObjectList(stream, list): reads a list chunk. 0x249C28(stream, 1, &size, &version) finds the
// struct chunk (none: 0); the version must be 0x35000..0x37002 (else error 0x80000004 is reported: 0); the count is
// read with 0x24D518(stream, &count, 4) (not 4 bytes: 0). list = {array +0, used +4 = 0}: the array of count words
// comes from the engine's malloc (0x730FC8+0x108)(count*4, 0x3000F) (fails: error {2, 0x24A120(0x80000013, count*4)}
// reported, 0). Then each of the count objects: its chunk 0x249C28(stream, 0xF, 0, &version) with a good version,
// read by 0x256D38(stream) into the array, used++; any failure destroys the list (0x2545C0(list)): 0. Returns list.
// 0x80-byte frame: the error record at +0, size +0x10, version +0x14, count +0x18, ra +0x20, s4..s0 +0x30..+0x70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254650, StreamReadObjectList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream64 = reg64(ctx, 4), list64 = reg64(ctx, 5);
    const uint32_t list = static_cast<uint32_t>(list64);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t s[10];
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 5; ++i)
    {
        g.st64(f.at(0x70u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x78u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    const auto finish = [&](uint64_t v0) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, v0);
        retVoid(ctx);
    };
    const auto goodVersion = [&]() { return g.ld32(sp + 0x14u) - 0x35000u < 0x2003u; };
    setReg64(ctx, 17, list64);
    setReg64(ctx, 19, stream64);
    setReg(ctx, 20, sp + 0x14u);
    setReg64(ctx, 4, stream64);
    setReg(ctx, 5, 1u);
    setReg(ctx, 6, sp + 0x10u);
    setReg(ctx, 7, sp + 0x14u);
    call(rdram, ctx, runtime, 0x249C28u);
    setReg64(ctx, 4, stream64);
    const bool found = reg64(ctx, 2) != 0;
    setReg64(ctx, 3, sx(g.ld32(sp + 0x14u)));
    if (!found)
    {
        finish(0);
        return;
    }
    setReg64(ctx, 4, stream64);
    if (!goodVersion())
    {
        setReg(ctx, 3, 0);
        setReg(ctx, 2, 2);
        g.st32(sp, 2u);
        call(rdram, ctx, runtime, 0x24A120u, {0x80000004u});
        g.st32(sp + 4u, reg(ctx, 2));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        finish(0);
        return;
    }
    setReg64(ctx, 4, stream64);
    setReg(ctx, 5, sp + 0x18u);
    setReg(ctx, 6, 4u);
    call(rdram, ctx, runtime, 0x24D518u);
    const bool readAll = reg64(ctx, 2) == 4u;
    setReg(ctx, 3, 4u);
    if (!readAll)
    {
        finish(0);
        return;
    }
    const int32_t count = static_cast<int32_t>(g.ld32(sp + 0x18u));
    g.st32(list + 4u, 0);
    if (count > 0)
    {
        setReg(ctx, 3, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(0x7310D0u), {static_cast<uint32_t>(count) << 2, 0x3000Fu});
        const uint32_t array = reg(ctx, 2);
        g.st32(list, array);
        if (array == 0)
        {
            setReg(ctx, 2, 2);
            g.st32(sp, 2u);
            call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(sp + 0x18u) << 2});
            g.st32(sp + 4u, reg(ctx, 2));
            call(rdram, ctx, runtime, 0x24A068u, {sp});
            finish(0);
            return;
        }
    }
    else
        g.st32(list, 0);
    setReg(ctx, 16, 0);
    if (static_cast<int32_t>(g.ld32(sp + 0x18u)) > 0)
    {
        setReg(ctx, 18, 0xFFFCB000u);
        uint32_t i = 0;
        do
        {
            setReg(ctx, 16, i);
            setReg64(ctx, 4, stream64);
            setReg(ctx, 5, 0xFu);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, sp + 0x14u);
            call(rdram, ctx, runtime, 0x249C28u);
            bool ok = reg64(ctx, 2) != 0 && goodVersion();
            if (ok)
            {
                setReg64(ctx, 4, stream64);
                call(rdram, ctx, runtime, 0x256D38u);
                const uint32_t object = reg(ctx, 2);
                const uint32_t array = g.ld32(list);
                g.st32(array + (i << 2), object);
                ok = reg64(ctx, 2) != 0;
                if (ok)
                {
                    g.st32(list + 4u, g.ld32(list + 4u) + 1u);
                    setReg(ctx, 3, array);
                    setReg64(ctx, 4, stream64);
                }
            }
            if (!ok)
            {
                setReg64(ctx, 4, list64);
                call(rdram, ctx, runtime, 0x2545C0u);
                finish(0);
                return;
            }
            ++i;
        } while (static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(sp + 0x18u)));
    }
    finish(list64);
}

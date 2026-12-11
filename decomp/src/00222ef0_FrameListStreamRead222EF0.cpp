// 0x222EF0 FrameListStreamRead222EF0(stream, frameList) (RenderWare's _rwFrameListStreamRead): finds the struct chunk
// (0x249C28 type 1; a version outside 0x35000..0x37002 reports 0x80000004 through 0x24A120 / 0x24A068 and returns
// NULL), reads the frame count into list +4 and allocates the frame pointers (0x730FC8 +0x108, hint 0x3000E; failure
// reports 0x80000013 with the size). Each frame's 0x38 bytes (right / up / at / pos, parent index +0x30) are read
// (0x24D518, a short read frees the pointers and returns NULL), a frame created (0x226248, NULL frees the pointers)
// and its matrix (frame +0x10) filled; the matrix flags (+0xC) lose bits 16-17, and bits 0-1 (orthonormal) too
// unless 0x24B220 and 0x24B188 both give at most 0.01 and 0x24B108 at least 0.99 (c.le.s). A frame with a parent
// (index >= 0) is attached to it: 0x2265D0 when gp - 0x7C70 is set, else 0x226570. Then each frame's plugin data is
// read (0x24DC20 with 0x5C0400; failure destroys frame 0's hierarchy 0x226498, frees the pointers and returns NULL)
// and, when gp - 0x7C70 is 1, root frames (0x226568 gives the frame itself) are updated (0x2264B8). Returns the list.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x222EF0, FrameListStreamRead222EF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xF0);
    static const uint32_t kAt[7] = {0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70}; // s0-s6
    for (int i = 0; i < 7; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    st<uint64_t>(rdram, frame.at(0x60), reg64(ctx, 31));
    g.stf(frame.at(0xE0), ctx->f[20]);
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 7; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        ctx->f[20] = g.ldf(frame.at(0xE0));
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0), gp = reg(ctx, 28);
    const uint64_t stream = reg64(ctx, 4);
    const uint32_t list = reg(ctx, 5);
    const uint32_t length = sp + 0x50u, version = sp + 0x54u, countAt = sp + 0x58u, data = sp + 0x10u;
    const uint32_t engine = 0x730FC8u;
    auto read = [&](uint32_t to, uint32_t bytes) // 0x24D518(stream, to, bytes)
    {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, bytes);
        return call(rdram, ctx, runtime, 0x24D518u);
    };
    auto report = [&](uint32_t code)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {code}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
    };
    auto freeList = [&]()
    {
        call(rdram, ctx, runtime, g.ld32(engine + 0x10Cu), {g.ld32(list)});
        finish(0);
    };

    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, length);
    setReg(ctx, 7, version);
    if (call(rdram, ctx, runtime, 0x249C28u) == 0)
        return finish(0);
    if (g.ld32(version) - 0x35000u >= 0x2003u)
    {
        setReg(ctx, 5, countAt);
        report(0x80000004u);
        return finish(0);
    }
    if (read(countAt, 4) != 4)
        return finish(0);
    const uint32_t count = g.ld32(countAt);
    g.st32(list + 4u, count);
    const uint32_t frames = call(rdram, ctx, runtime, g.ld32(engine + 0x108u), {count << 2, 0x3000Eu});
    g.st32(list, frames);
    if (frames == 0)
    {
        g.st32(sp, 1);
        g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {0x80000013u, g.ld32(countAt) << 2}));
        call(rdram, ctx, runtime, 0x24A068u, {sp});
        return finish(0);
    }

    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(countAt)); ++i)
    {
        if (read(data, 0x38) != 0x38)
            return freeList();
        const uint32_t f = call(rdram, ctx, runtime, 0x226248u);
        if (f == 0)
            return freeList();
        const uint32_t matrix = f + 0x10u;
        for (uint32_t row = 0; row < 4; ++row) // right, up, at, pos (12 bytes each)
            for (uint32_t b = 0; b < 12; ++b)
                g.st8(matrix + 0x10u * row + b, g.ld8(data + 12u * row + b));
        ctx->f[20] = fbits(0x3C23D70Au); // 0.01
        uint32_t keep = 0xFFFCFFFCu; // bits 16-17 always go; bits 0-1 unless orthonormal
        call(rdram, ctx, runtime, 0x24B220u, {matrix}); // these leave their result in f0
        if (setCC(ctx, le_s(ctx->f[0], ctx->f[20])))
        {
            call(rdram, ctx, runtime, 0x24B188u, {matrix});
            if (setCC(ctx, le_s(ctx->f[0], ctx->f[20])))
            {
                call(rdram, ctx, runtime, 0x24B108u, {matrix});
                ctx->f[1] = fbits(0x3F7D70A4u); // 0.99
                if (setCC(ctx, le_s(ctx->f[1], ctx->f[0])))
                    keep = 0xFFFCFFFFu;
            }
        }
        g.st32(matrix + 0xCu, g.ld32(matrix + 0xCu) & keep);
        g.st32((static_cast<uint32_t>(i) << 2) + g.ld32(list), f);
        const int32_t parent = static_cast<int32_t>(g.ld32(data + 0x30u));
        if (parent >= 0)
        {
            const uint32_t attach = g.ld32(gp - 0x7C70u) != 0 ? 0x2265D0u : 0x226570u;
            call(rdram, ctx, runtime, attach, {g.ld32((static_cast<uint32_t>(parent) << 2) + g.ld32(list)), f});
        }
    }

    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(countAt)); ++i)
    {
        const uint32_t f = g.ld32((static_cast<uint32_t>(i) << 2) + g.ld32(list));
        setReg(ctx, 4, 0x5C0400u);
        setReg64(ctx, 5, stream);
        setReg(ctx, 6, f);
        if (call(rdram, ctx, runtime, 0x24DC20u) == 0)
        {
            call(rdram, ctx, runtime, 0x226498u, {g.ld32(g.ld32(list))});
            return freeList();
        }
        if (call(rdram, ctx, runtime, 0x226568u, {f}) == f && g.ld32(gp - 0x7C70u) == 1u)
            call(rdram, ctx, runtime, 0x2264B8u, {f});
    }
    finish(list);
}

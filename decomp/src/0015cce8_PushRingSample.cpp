// 0x15CCE8 PushRingSample(obj, src): r = obj->+0x20, a ring {entries +0 (0x14 bytes: +0 a vector array,
// +4 and +8 floats), +4 vectors per entry, +8 filled, +0xC next slot, +0x18 size}: copies the r->+4 vectors (12
// bytes each) of src->+0 into slot next's array, then its +4 = src->+4 clamped to 0 .. 1 and +8 = src->+8; next
// goes up by one (back to 0 at the size) and filled up to the size; returns the slot
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x15CCE8, PushRingSample, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t r = g.ld32(obj + 0x20);
    const float w = g.ldf(src + 4);
    const uint32_t pos = g.ld32(r + 0xC);
    const uint32_t base = g.ld32(r);
    const float z = g.ldf(src + 8);
    const int32_t nv = static_cast<int32_t>(g.ld32(r + 4));
    uint32_t from = g.ld32(src);
    const uint32_t slot = base + pos * 0x14u;
    if (nv > 0)
    {
        uint32_t off = 0;
        for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(r + 4)); from += 0xC)
        {
            const uint32_t to = g.ld32(slot) + off;
            ++k;
            const uint64_t xy = g.ldu64(from);
            const uint32_t zz = g.ld32(from + 8);
            g.stu64(to, xy);
            off += 0xC;
            g.st32(to + 8, zz);
        }
    }
    float v = w;
    if (setCC(ctx, FPU_C_LT_S(w, 0.0f)))
    {
        v = 0.0f;
        ctx->f[0] = 0.0f;
    }
    else
    {
        ctx->f[0] = 1.0f;
        if (setCC(ctx, FPU_C_LT_S(1.0f, w)))
            v = 1.0f;
    }
    g.stf(slot + 4, v);
    g.stf(slot + 8, z);
    const uint32_t nextPos = g.ld32(r + 0xC) + 1;
    const int32_t filled = static_cast<int32_t>(g.ld32(r + 8)), size = static_cast<int32_t>(g.ld32(r + 0x18));
    g.st32(r + 0xC, nextPos);
    if (filled < size)
        g.st32(r + 8, static_cast<uint32_t>(filled + 1));
    if (g.ld32(r + 0xC) == g.ld32(r + 0x18))
        g.st32(r + 0xC, 0);
    ret(ctx, slot);
}

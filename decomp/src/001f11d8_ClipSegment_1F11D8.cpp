// 0x1F11D8 ClipSegment_1F11D8(seg, plane): by the side +0xC: 0 = +0xC = 0 and +0x14 = seg; 1 = +0x14 = seg; -1 =
// +0x14 = 0 (both return -1 except side 0). Otherwise the point where the segment +4 -> +8 crosses the plane
// (nx, ny, nz, d) is added with 0x1F24F8(list +0x18, &point, end, start) (+0x10/+0x14 cleared), and the part on the
// plane's front, 0x1F2558(list, start, cut) or 0x1F2558(list, cut, end), becomes +0x14 with its +0xC = 1. Returns
// that part.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1F11D8, ClipSegment_1F11D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t seg = arg(ctx, 0), plane = arg(ctx, 1);
    const int32_t side = static_cast<int32_t>(g.ld32(seg + 0xCu));
    setReg(ctx, 3, static_cast<uint32_t>(side));
    if (side == 0)
    {
        g.st32(seg + 0xCu, 0);
        g.st32(seg + 0x14u, seg);
        retVoid(ctx);
        return;
    }
    if (side == 1 || side == -1)
    {
        g.st32(seg + 0x14u, side == 1 ? seg : 0u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    Frame f(ctx, 0x50);
    g.st64(f.at(0x10u), reg64(ctx, 31)); // the prologue's saves, which 0x1F24F8 sees next to the point
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x30u), q[0]);
        g.st64(f.at(0x38u), q[1]);
        g.st64(f.at(0x20u), q[2]);
        g.st64(f.at(0x28u), q[3]);
    }
    g.stf(f.at(0x40u), ctx->f[20]);
    const uint32_t start = g.ld32(seg + 4u), end = g.ld32(seg + 8u);
    const float nx = g.ldf(plane), ny = g.ldf(plane + 4u), nz = g.ldf(plane + 8u), d = g.ldf(plane + 0xCu);
    const float ax = g.ldf(start + 4u), ay = g.ldf(start + 8u), az = g.ldf(start + 0xCu);
    const float bx = g.ldf(end + 4u), by = g.ldf(end + 8u), bz = g.ldf(end + 0xCu);
    const float distA = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(ax, nx), FPU_MUL_S(ay, ny)), FPU_MUL_S(az, nz)), d);
    const float distB = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(bx, nx), FPU_MUL_S(by, ny)), FPU_MUL_S(bz, nz)), d);
    const float t = FPU_DIV_S(FPU_NEG_S(distA), FPU_SUB_S(distB, distA));
    g.stf(f.at(0), FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(bx, ax), t), ax));
    g.stf(f.at(4u), FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(end + 8u), g.ldf(start + 8u)), t), g.ldf(start + 8u)));
    g.stf(f.at(8u), FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(g.ldf(end + 0xCu), g.ldf(start + 0xCu)), t), g.ldf(start + 0xCu)));
    const uint32_t cut = call(rdram, ctx, runtime, 0x1F24F8u, {g.ld32(seg + 0x18u), f.at(0), end, start});
    g.st32(cut + 0x14u, 0);
    g.st32(cut + 0x10u, 0);
    ctx->f[0] = g.ldf(cut + 0x14u);
    const uint32_t part = FPU_C_OLE_S(ctx->f[0], distA)
        ? call(rdram, ctx, runtime, 0x1F2558u, {g.ld32(seg + 0x18u), g.ld32(seg + 4u), cut})
        : call(rdram, ctx, runtime, 0x1F2558u, {g.ld32(seg + 0x18u), cut, g.ld32(seg + 8u)});
    g.st32(seg + 0x14u, part);
    g.st32(part + 0xCu, 1);
    ret(ctx, part);
}

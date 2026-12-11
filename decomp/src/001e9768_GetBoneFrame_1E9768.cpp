// 0x1E9768 GetBoneFrame_1E9768(obj, pos, dir): with no skeleton (+0x18) gives the defaults (pos from 0x6A1D38,
// dir from 0x33E788). Else picks a random frame (0x281D28() % frame count +8) of the skeleton's first set
// (0x1ECDF8), takes its direction +0x10 normalized (0x24EA20; the default when its squared length is under
// 0.0001) and, when the current bone (list *(+4)+8, index +0xC) is moving (+0x14), moves pos and turns dir by the
// bone's matrix (0x1EC080, then 0x1EC020; 0x24EBA8 / 0x24EC28), else copies the frame's position into pos.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// PS2RECOMP-QUIRK: divu by 0 leaves the dividend in HI and the game's break 7 does not stop it; the PS2 traps.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E9768, GetBoneFrame_1E9768, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pos = arg(ctx, 1), dir = arg(ctx, 2);
    const uint32_t skeleton = g.ld32(arg(ctx, 0) + 0x18u);
    const uint32_t set = g.ld32(skeleton); // read even with no skeleton (from address 0), as the game does
    auto copy12 = [&](uint32_t to, uint32_t from)
    {
        g.st32(to, g.ld32(from));
        g.st32(to + 4u, g.ld32(from + 4u));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    auto ld64 = [&](uint32_t a) { return static_cast<uint64_t>(g.ld32(a)) | (static_cast<uint64_t>(g.ld32(a + 4u)) << 32); };
    const uint32_t defaultPos = 0x6A1D38u, defaultDir = 0x33E788u;
    if (skeleton == 0)
    {
        copy12(pos, defaultPos);
        copy12(dir, defaultDir);
        setReg(ctx, 3, 0x340000u);
        setReg(ctx, 4, g.ld32(defaultDir + 8u));
        setReg(ctx, 5, g.ld32(defaultPos + 8u));
        setReg(ctx, 6, defaultDir);
        setReg(ctx, 7, defaultPos);
        setReg64(ctx, 2, ld64(defaultDir));
        retVoid(ctx);
        return;
    }
    const uint32_t r = call(rdram, ctx, runtime, 0x281D28u, {});
    const uint32_t frames = g.ld32(set + 8u);
    const uint32_t frame = call(rdram, ctx, runtime, 0x1ECDF8u, {set, frames != 0 ? r % frames : r});
    const float x = g.ldf(frame + 0x10u), y = g.ldf(frame + 0x14u), z = g.ldf(frame + 0x18u);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    if (FPU_C_OLT_S(len2, asFloat(0x38D1B717u)))
    {
        copy12(dir, defaultDir);
        setReg(ctx, 6, defaultDir);
    }
    else
    {
        copy12(dir, frame + 0x10u);
        setReg64(ctx, 7, ld64(frame + 0x10u));
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    }
    const uint32_t bones = g.ld32(skeleton + 4u);
    const uint32_t bone = g.ld32(g.ld32(bones + 8u) + g.ld32(skeleton + 0xCu) * 4u);
    setReg(ctx, 5, bones);
    const uint32_t matrix = call(rdram, ctx, runtime, 0x1EC080u, {skeleton});
    call(rdram, ctx, runtime, 0x1EC020u, {skeleton});
    if (g.ld32(bone + 0x14u) != 0)
    {
        call(rdram, ctx, runtime, 0x24EBA8u, {pos, frame, matrix});
        call(rdram, ctx, runtime, 0x24EC28u, {dir, dir, matrix});
        retVoid(ctx);
        return;
    }
    copy12(pos, frame);
    setReg(ctx, 3, 0);
    setReg(ctx, 4, pos);
    setReg64(ctx, 5, ld64(frame));
    setReg(ctx, 6, g.ld32(frame + 8u));
    retVoid(ctx); // v0 keeps 0x1EC020's value
}

// 0x139D28 ToLocalMatrix_139D28(out, obj, m): brings the matrix m into obj's space: its position (+0x30) and
// the position plus each axis (+0x20, +0x10, +0) go through CallGetPart40ThenGetPart10_139A68 (0x139A68)(to, obj,
// point);
// the axes are the turned points less the turned position. The new matrix (axes in the order +0, +0x10, +0x20, then
// the
// position; each row's fourth word is what the stack held) gets its flags cleared (ClearFlags20003_24B650 (0x24B650))
// and
// is copied to out, which is returned.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x139D28, ToLocalMatrix_139D28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), obj = arg(ctx, 1), m = arg(ctx, 2);
    const Frame frame(ctx, 0x120);
    const uint32_t origin = frame.at(0), pos = frame.at(0x10), axisZ = frame.at(0x20), axisY = frame.at(0x30);
    const uint32_t axisX = frame.at(0x40), result = frame.at(0x80);
    const uint32_t point2 = frame.at(0x40), point3 = frame.at(0x50);
    auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(to + i, g.ld32(from + i));
    };
    copy12(origin, m + 0x30);
    call(rdram, ctx, runtime, 0x139A68u, {pos, obj, origin});
    // each axis end: the position plus the axis, built in a scratch slot and copied to the point handed over
    copy12(frame.at(0x40), m + 0x20);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(frame.at(0x50) + i, FPU_ADD_S(g.ldf(origin + i), g.ldf(frame.at(0x40) + i)));
    copy12(frame.at(0x30), frame.at(0x50));
    setReg(ctx, 7, g.ld32(frame.at(0x38))); // a3: left by the copy
    call(rdram, ctx, runtime, 0x139A68u, {axisZ, obj, frame.at(0x30)});
    copy12(frame.at(0x50), m + 0x10);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(frame.at(0x60) + i, FPU_ADD_S(g.ldf(origin + i), g.ldf(frame.at(0x50) + i)));
    copy12(frame.at(0x40), frame.at(0x60));
    setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(point2 + 4)) << 32 | g.ld32(point2)); // a3 / t0: left by the copy
    setReg(ctx, 8, g.ld32(frame.at(0x48)));
    call(rdram, ctx, runtime, 0x139A68u, {axisY, obj, frame.at(0x40)});
    copy12(frame.at(0x60), m + 0);
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.stf(frame.at(0x70) + i, FPU_ADD_S(g.ldf(origin + i), g.ldf(frame.at(0x60) + i)));
    copy12(frame.at(0x50), frame.at(0x70));
    setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(point3 + 4)) << 32 | g.ld32(point3)); // t0: left by the copy
    call(rdram, ctx, runtime, 0x139A68u, {axisX, obj, frame.at(0x50)});
    for (const uint32_t axis : {axisZ, axisY, axisX})
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(axis + i, FPU_SUB_S(g.ldf(axis + i), g.ldf(pos + i)));
    copy12(result + 0x30, pos);
    copy12(result + 0x20, axisZ);
    copy12(result + 0x10, axisY);
    copy12(result + 0x00, axisX);
    // a1 / a2 / a3: left by the copies
    setReg(ctx, 5, g.ld32(axisX + 8));
    setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(axisY + 4)) << 32 | g.ld32(axisY));
    setReg(ctx, 7, g.ld32(axisY + 8));
    call(rdram, ctx, runtime, 0x24B650u, {result});
    for (uint32_t i = 0; i < 0x40; i += 4)
        g.st32(out + i, g.ld32(result + i));
    ret(ctx, out);
}

// 0x1E7AA8 DrawFullScreen_1E7AA8(screen, slot, f12 u, f13 v): starts a packet (0x1E73E8(1)) and adds the GS
// register writes (0x1E7438(register, 64-bit value)) for one sprite over the screen: 0x3F / 0x18 = 0, the scissor
// 0x40 from screen +0 / +4 (width << 16, height << 48), 0x4E = *0x6B34C0 | 1 << 32, 0x47 = 0x30002, 0x14 = 0x201,
// 0x4C = 0x80000 | +8 >> 5, 0x06 = the texture (*0x6B34C8 & 0x1FF) << 5 | (width / 64) << 14 | 0x664000000,
// 0x00 = 0x116, 0x01 = 0x80808080, the UV 0x03 = (int)(16 u) | (int)(16 v) << 16 and the XYZ 0x05 pair slot << 7,
// (slot + 1) << 7 | 0x2000000; then puts back 0x18 / 0x42 / 0x40 / 0x4E / 0x4C from 0x6B34D8 / 0x6B3500 / 0x6B34E0
// / 0x6B34C0 / 0x6B34C8 and ends the packet (0x1E7280(0)). Returns 0.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1E7AA8, DrawFullScreen_1E7AA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t screen = arg(ctx, 0), slot = arg(ctx, 1);
    const float u = ctx->f[12], v = ctx->f[13];
    auto gsWrite = [&](uint32_t reg, uint64_t value)
    {
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    gsWrite(0x3Fu, 0);
    gsWrite(0x18u, 0);
    gsWrite(0x40u, (sext(g.ld32(screen)) << 16) | (sext(g.ld32(screen + 4u)) << 48));
    gsWrite(0x4Eu, g.ld64(0x6B34C0u) | (0x8000ull << 17));
    gsWrite(0x47u, 0x30002u);
    gsWrite(0x14u, 0x201u);
    gsWrite(0x4Cu, sext(0x80000u | static_cast<uint32_t>(static_cast<int32_t>(g.ld32(screen + 8u)) >> 5)));
    {
        const int32_t width = static_cast<int32_t>(g.ld32(screen));
        const uint64_t extra = 0xCC80ull << 19;
        setReg(ctx, 3, -1 < width ? 1u : 0u);
        setReg64(ctx, 6, extra);
        const int32_t pages = (width < 0 ? width + 63 : width) >> 6;
        gsWrite(0x06u, ((g.ld64(0x6B34C8u) & 0x1FFu) << 5) | (sext(static_cast<uint32_t>(pages)) << 14) | extra);
    }
    gsWrite(0x00u, 0x116u);
    gsWrite(0x01u, 0x80808080ull);
    const float v16 = FPU_MUL_S(v, 16.0f), u16 = FPU_MUL_S(u, 16.0f);
    gsWrite(0x03u, sext(static_cast<uint32_t>(cvtWS(u16))) | (sext(static_cast<uint32_t>(cvtWS(v16))) << 16));
    gsWrite(0x05u, sext(slot << 7));
    gsWrite(0x05u, sext(((slot + 1u) << 7) | 0x2000000u));
    gsWrite(0x18u, g.ld64(0x6B34D8u));
    gsWrite(0x42u, g.ld64(0x6B3500u));
    gsWrite(0x40u, g.ld64(0x6B34E0u));
    gsWrite(0x4Eu, g.ld64(0x6B34C0u));
    gsWrite(0x4Cu, g.ld64(0x6B34C8u));
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    ret(ctx, 0);
}

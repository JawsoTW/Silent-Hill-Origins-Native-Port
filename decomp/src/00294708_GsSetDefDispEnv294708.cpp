// 0x294708 GsSetDefDispEnv294708(disp, psm, w, h, dx, dy): sceGsSetDefDispEnv. The size / offset arguments are
// shorts. Fills the display environment for the library's video mode (state +2: 2 NTSC, 3 PAL, 0x50 480p):
//  - the display offset correction: (0, 0, 0, 0), or for modes other than NTSC / PAL, when 0x294658(mode) says the
//    mode has one, the four words 0x2946F8(mode, ...) gives;
//  - +0 PMODE 0x66; +8 SMODE2: 2 progressive, else 1 / 3 (field / frame) by the frame mode (state +4);
//  - +0x10 DISPFB: FBW (w + 63) / 64, PSM;
//  - +0x18 DISPLAY: NTSC / PAL: MAGH = (w + 2559) / w, DX = 636 / 656 + offset + dx * MAGH, DY = 50 / 72 + offset
//    + dy (interlace) or 25 / 36 + ... (progressive), DW = w * MAGH - 1, DH = 2h - 1 in frame mode, else h - 1;
//    480p: MAGH 1, DX = (720 - w) / 2 * 2 + offset + 2 dx + 232, DY = offset + dy + 35, DW = 2w - 1, DH = h - 1;
//    other modes: not written, the "unsupported mode" message at 0x6AD028 is printed (0x323AF0);
//  - +0x20 BGCOLOR 0.
// Returns what the game leaves in v0 (DISPLAY for NTSC / PAL, 0x800000 for 480p, the print's result otherwise).
// A zero w divides by zero as the game does (break 7, then the R5900's quotient: -1, or 1 for a negative dividend).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x294708, GsSetDefDispEnv294708, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x90);
    static const int kSave[7] = {16, 17, 18, 19, 20, 21, 22};
    static const uint32_t kAt[7] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70};
    for (int i = 0; i < 7; ++i)
        st<uint64_t>(rdram, frame.at(kAt[i]), reg64(ctx, kSave[i]));
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint32_t disp = arg(ctx, 0);
    const int32_t psm = static_cast<int16_t>(arg(ctx, 1));
    const int32_t w = static_cast<int16_t>(arg(ctx, 2));
    const int32_t h = static_cast<int16_t>(arg(ctx, 3));
    const int32_t dx = static_cast<int16_t>(arg(ctx, 4));
    const int32_t dy = static_cast<int16_t>(arg(ctx, 5));
    for (int r = 5; r <= 9; ++r) // the game shifts a1-t1 up in place
        setReg64(ctx, r, sext(reg(ctx, r) << 16));
    setReg64(ctx, 16, sext(static_cast<uint32_t>(w)));
    setReg64(ctx, 18, sext(static_cast<uint32_t>(h)));
    setReg64(ctx, 19, reg64(ctx, 4));
    setReg64(ctx, 20, sext(static_cast<uint32_t>(dy)));
    setReg64(ctx, 21, sext(static_cast<uint32_t>(dx)));
    setReg64(ctx, 22, sext(static_cast<uint32_t>(psm)));
    const uint32_t state = call(rdram, ctx, runtime, 0x2945E0u, {});
    setReg64(ctx, 17, reg64(ctx, 2));

    // the display offset correction (four words on the stack)
    const uint16_t videoMode = g.ld16(state + 2u);
    bool haveOffsets = false;
    if (static_cast<uint32_t>(videoMode) - 2u >= 2u)
        haveOffsets = call(rdram, ctx, runtime, 0x294658u, {videoMode}) != 0;
    if (haveOffsets)
        call(rdram, ctx, runtime, 0x2946F8u, {static_cast<uint32_t>(static_cast<int16_t>(g.ld16(state + 2u))), sp, sp + 4u, sp + 8u, sp + 0xCu});
    else
        for (uint32_t o = 0; o < 0x10u; o += 4u)
            g.st32(sp + o, 0);
    const int32_t mode = static_cast<int16_t>(g.ld16(state + 2u));
    const uint16_t interlace = g.ld16(state);

    g.st64(disp, 0x66u);
    uint64_t smode2;
    if (static_cast<int16_t>(interlace) == 0)
        smode2 = 2;
    else
        smode2 = static_cast<int16_t>(g.ld16(state + 4u)) != 0 ? 3 : 1;
    g.st64(disp + 8u, smode2);
    g.st64(disp + 0x10u, (static_cast<uint64_t>(psm & 0xF) << 15) | (static_cast<uint64_t>(((w + 0x3F) >> 6) & 0x3F) << 9));

    const int64_t offX = static_cast<int32_t>(g.ld32(sp)), offY = static_cast<int32_t>(g.ld32(sp + 4u));
    auto divide = [&](int32_t dividend) -> int32_t {
        if (w == 0)
        {
            runtime->handleBreak(rdram, ctx);
            return dividend < 0 ? 1 : -1;
        }
        return dividend / w;
    };
    auto s32 = [](int64_t v) { return static_cast<int64_t>(static_cast<int32_t>(v)); };
    // DISPLAY for NTSC / PAL: DX base, DY base for interlace / progressive
    auto display = [&](int64_t baseX, int32_t baseYInterlace, int32_t baseYProgressive) -> uint64_t {
        const int32_t magh = divide(w + 0x9FF);
        const int64_t dwField = s32(s32(static_cast<int64_t>(magh) * w) - 1); // DW
        const uint64_t maghBits = static_cast<uint64_t>(s32(magh - 1)) << 23;
        const uint64_t x = static_cast<uint64_t>(s32(static_cast<int64_t>(dx) * magh) + offX + baseX) & 0xFFFu;
        uint64_t dh, y;
        if (static_cast<int16_t>(interlace) == 1)
        {
            y = (static_cast<uint64_t>(dy + static_cast<int32_t>(offY) + baseYInterlace) & 0xFFFu) << 12;
            dh = static_cast<int16_t>(g.ld16(state + 4u)) != 0 ? static_cast<uint64_t>(s32(2 * h - 1)) : static_cast<uint64_t>(s32(h - 1));
        }
        else
        {
            y = (static_cast<uint64_t>(dy + static_cast<int32_t>(offY) + baseYProgressive) & 0xFFFu) << 12;
            dh = static_cast<uint64_t>(s32(h - 1));
        }
        return maghBits | (static_cast<uint64_t>(dwField) << 32) | x | (dh << 44) | y;
    };
    uint64_t v0;
    if (mode == 2)
        v0 = display(0x27C, 0x32, 0x19);
    else if (mode == 3)
        v0 = display(0x290, 0x48, 0x24);
    else if (mode == 0x50)
    {
        const int32_t half = (0x2D0 - w) / 2;
        const int64_t x = s32(static_cast<int64_t>(half) * 2) + offX + (s32(static_cast<int64_t>(dx) * 2) + 0xE8);
        v0 = 0x800000u;
        g.st64(disp + 0x18u, (static_cast<uint64_t>(s32(h - 1)) << 44) | (static_cast<uint64_t>(s32(2 * w - 1)) << 32) |
                                 (static_cast<uint64_t>(x) & 0xFFFu) | v0 |
                                 ((static_cast<uint64_t>(dy + static_cast<int32_t>(offY) + 0x23) & 0xFFFu) << 12));
    }
    else
    {
        setReg64(ctx, 5, sext(static_cast<uint32_t>(mode)));
        setReg64(ctx, 6, interlace);
        call(rdram, ctx, runtime, 0x323AF0u, {0x6AD028u});
        v0 = reg64(ctx, 2);
    }
    if (mode == 2 || mode == 3)
        g.st64(disp + 0x18u, v0);
    g.st64(disp + 0x20u, 0);
    setReg64(ctx, 2, v0);
    for (int i = 0; i < 7; ++i)
        setReg64(ctx, kSave[i], ld<uint64_t>(rdram, frame.at(kAt[i])));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x80)));
    ctx->pc = reg(ctx, 31);
}

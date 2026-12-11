// 0x146498 DrawClumpPackets_146498(): while the object *0x3384C8 is set, draws it into a 512 x 512 area through GS
// packets (PacketBegin_1E73E8 / PacketAddQword_1E7438 / FlushPacket_1E7280): a setup packet (FRAME from 0x6B34C8,
// TEST, XYOFFSET, ZBUF from 0x6B34C0 masked off, SCISSOR 0x30002, PRIM, the colour 0x808080 and 16 vertical strips of
// 32 x 512, then the frame registers back from 0x6B34D8 / 0x6B34C0), its atomics (RpClumpForAllAtomics_255168 with
// the callback 0x146C68), then the closing registers (0x6B34C8, 0x6B34C0, 0x6B3500). Returns 0x80, or 0 with no
// object. (The GS register names are from the register numbers: 0x4C FRAME_1, 0x18 XYOFFSET_1, 0x40 SCISSOR..., as a
// guess.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146498, DrawClumpPackets_146498, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    if (g.ld32(0x3384C8u) == 0)
    {
        setReg(ctx, 3, 0x340000u); // (the game's lui)
        ret(ctx, 0);
        return;
    }
    auto begin = [&] { call(rdram, ctx, runtime, 0x1E73E8u, {1}); };
    auto add = [&](uint32_t reg, uint64_t value) { // one register write: a0 = register, a1 = the 64-bit value
        setReg(ctx, 4, reg);
        setReg64(ctx, 5, value);
        call(rdram, ctx, runtime, 0x1E7438u);
    };
    auto flush = [&] { call(rdram, ctx, runtime, 0x1E7280u, {0}); };
    auto word = [&](uint32_t at) { return static_cast<uint64_t>(g.ld32(at)); };
    const uint64_t kHigh = 0x100000000ull;
    begin();
    add(0x4C, word(0x6B34C8u) | 0x00FFFFFF00000000ull);
    add(0x18, 0);
    add(0x40, 0x01C0000002000000ull);
    add(0x4E, g.ldu64(0x6B34C0u) | kHigh);
    add(0x47, 0x30002);
    add(0, 0x146);
    add(1, 0x808080);
    for (uint32_t i = 0; i < 16; ++i) // two corners per strip
    {
        add(5, i << 9);
        add(5, (0x200u * (i + 1)) | 0x1C000000u);
    }
    add(0x18, g.ldu64(0x6B34D8u));
    add(0x4E, g.ldu64(0x6B34C0u));
    add(0x4A, 1);
    add(0x4E, g.ldu64(0x6B34C0u) | kHigh);
    flush();
    call(rdram, ctx, runtime, 0x255168u, {g.ld32(g.ld32(0x3384C8u) + 0x4C), 0x146C68u, 0});
    begin();
    add(0x4A, 0);
    add(0x4C, word(0x6B34C8u));
    add(0x4E, g.ldu64(0x6B34C0u));
    add(0x42, g.ldu64(0x6B3500u));
    flush();
    ret(ctx, 0x80);
}

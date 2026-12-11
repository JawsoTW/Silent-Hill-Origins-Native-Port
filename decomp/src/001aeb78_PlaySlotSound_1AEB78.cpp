// 0x1AEB78 PlaySlotSound_1AEB78(self, slot, on): when self's settings (+0x44) have something in slot (+0x1D0 +
// 4 * slot) and the slot has a sound, fires the sound reference for it (NotifyAndRelease on a {ref, 0} pair on the
// stack, unless the ref is the empty one [0x701A70] or already gone): slots 0, 2, 3 -> [0x6B43B8] when on, else
// [0x6B43C0]; 1 -> [0x6B43C8] / [0x6B43C0]; 4-7 -> [0x6B4390] / [0x6B4398] / [0x6B43A0] / [0x6B43A8] when on, else
// [0x6B43B0]; 10, 11 -> [0x6B4400] / [0x6B43B0]; 8, 9, 12, 13 have no sound (jump table 0x69BAA0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AEB78, PlaySlotSound_1AEB78, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
        retVoid(ctx);
    };
    const uint32_t self = arg(ctx, 0);
    const uint64_t slot = reg64(ctx, 5);
    const bool on = reg64(ctx, 6) != 0;
    const uint32_t offset = static_cast<uint32_t>(slot) << 2;
    setReg(ctx, 4, offset);
    const uint32_t entry = g.ld32(self + 0x44u) + offset;
    setReg(ctx, 2, entry);
    setReg(ctx, 3, g.ld32(entry + 0x1D0u));
    setReg(ctx, 2, slot < 14u ? 1u : 0u);
    if (g.ld32(entry + 0x1D0u) == 0)
        return finish();
    setReg(ctx, 2, 0x6A0000u);
    if (slot >= 14u)
        return finish();
    setReg(ctx, 2, offset + 0x69BAA0u);
    setReg(ctx, 3, g.ld32(offset + 0x69BAA0u));
    uint32_t ref;
    switch (slot)
    {
    case 0:
    case 2:
    case 3: ref = on ? 0x6B43B8u : 0x6B43C0u; break;
    case 1: ref = on ? 0x6B43C8u : 0x6B43C0u; break;
    case 4: ref = on ? 0x6B4390u : 0x6B43B0u; break;
    case 5: ref = on ? 0x6B4398u : 0x6B43B0u; break;
    case 6: ref = on ? 0x6B43A0u : 0x6B43B0u; break;
    case 7: ref = on ? 0x6B43A8u : 0x6B43B0u; break;
    case 10:
    case 11: ref = on ? 0x6B4400u : 0x6B43B0u; break;
    default: return finish(); // 8, 9, 12, 13: no sound
    }
    setReg(ctx, 2, ref);
    setReg(ctx, 3, 0x700000u);
    const uint32_t sound = g.ld32(ref);
    setReg(ctx, 4, sound);
    setReg(ctx, 2, g.ld32(0x701A70u));
    if (sound == g.ld32(0x701A70u))
        return finish();
    setReg(ctx, 2, g.ld32(sound));
    if (g.ld32(sound) == 0)
        return finish();
    const uint32_t pair = frame.at(0u);
    g.st32(pair, sound);
    setReg(ctx, 4, pair);
    g.st32(pair + 4u, 0u);
    call(rdram, ctx, runtime, 0x1FF460u, {}); // NotifyAndRelease(&{sound, 0})
    finish();
}

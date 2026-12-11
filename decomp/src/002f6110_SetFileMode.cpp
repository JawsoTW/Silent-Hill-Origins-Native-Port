// 0x2F6110 SetFileMode (i, path, mode): StartChannel (0x2F3988(i)) and path resolved (0x2F3A30, into a 0x2E0-byte stack frame), the entry found
// (0x2F3D08: 0x81010011, else that result) and bit 5 of its flags set (else 0x81010014): its flags keep 0xE7F0 and take
// mode & 0x180F, its time is set from the clock (0x2F7860(i, &clock), BCD bytes) and it is written back (0x2F4158); then 0
// when the directory is flushed (0x2F6830), else 0x8101006F
#include "decomp_d.h"

PS2X_DECOMP(0x2F6110, SetFileMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x2E0);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), mode = arg(ctx, 2) & 0xFFFF;
    const uint32_t found = frame.at(0), entry = frame.at(0x80), clock = frame.at(0x280);
    const uint32_t w0 = frame.at(0x290), w1 = frame.at(0x294);
    jal(rdram, ctx, runtime, 0x2F3988u, {i});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, path, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, w1);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, w0});
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    const uint16_t flags = g.ld16(entry);
    if (!(flags & 0x20))
    {
        ret(ctx, 0x81010014u);
        return;
    }
    g.st16(entry, static_cast<uint16_t>((flags & 0xE7F0) | (mode & 0x180F)));
    jal(rdram, ctx, runtime, 0x2F7860u, {i, clock});
    auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(clock + at); return (b >> 4) * 10 + (b & 0xF); };
    const uint32_t year = bcd(7) + 2000, month = bcd(6), day = bcd(5), hours = bcd(3), minutes = bcd(2), seconds = bcd(1);
    g.st16(entry + 0x1E, static_cast<uint16_t>(year));
    g.st8(entry + 0x1D, static_cast<uint8_t>(month));
    g.st8(entry + 0x1C, static_cast<uint8_t>(day));
    g.st8(entry + 0x1B, static_cast<uint8_t>(hours));
    g.st8(entry + 0x1A, static_cast<uint8_t>(minutes));
    g.st8(entry + 0x19, static_cast<uint8_t>(seconds));
    jal(rdram, ctx, runtime, 0x2F4158u, {i, entry, g.ld32(w0), g.ld32(w1)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {i});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101006Fu);
}

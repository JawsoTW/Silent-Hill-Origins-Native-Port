// 0x2F4900 SetFileTime (i, path, time): finds path in channel i (0x2F2958(i, &found, path, 0), a 0x430-byte stack frame; its error is returned),
// which must name "." (0x6B0140, strcmp 0x31287C; else 0x81019002); reads that entry (0x2F2958(i, &entry, found's
// +0x10, +0x14)), sets its time from the BCD bytes of time (seconds +1, minutes +2, hours +3, day +5, month +6, year
// +7 plus 2000) and writes it back (0x2F4158(i, &entry, found's +0x10, +0x14))
#include "decomp_d.h"

PS2X_DECOMP(0x2F4900, SetFileTime, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x430);
    const uint32_t i = arg(ctx, 0), path = arg(ctx, 1), time = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x200);
    jal(rdram, ctx, runtime, 0x2F2958u, {i, found, path, 0u});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x31287Cu, {found + 0x40, 0x6B0140u});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0x81019002u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F2958u, {i, entry, g.ld32(found + 0x10), g.ld32(found + 0x14)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    auto bcd = [&](uint32_t at) { const uint32_t b = g.ld8(time + at); return (b >> 4) * 10 + (b & 0xF); };
    const uint32_t year = bcd(7) + 2000, month = bcd(6), day = bcd(5), hours = bcd(3), minutes = bcd(2), seconds = bcd(1);
    g.st16(entry + 0x1E, static_cast<uint16_t>(year));
    g.st8(entry + 0x1D, static_cast<uint8_t>(month));
    g.st8(entry + 0x1C, static_cast<uint8_t>(day));
    g.st8(entry + 0x1B, static_cast<uint8_t>(hours));
    g.st8(entry + 0x1A, static_cast<uint8_t>(minutes));
    g.st8(entry + 0x19, static_cast<uint8_t>(seconds));
    jal(rdram, ctx, runtime, 0x2F4158u, {i, entry, g.ld32(found + 0x10), g.ld32(found + 0x14)});
    retVoid(ctx);
}

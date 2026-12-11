// 0x307E88 ReadVertexFormat (reader): out = reader +0x14; the format from 0x304358 (none: 4 streams, 0x100, 0x40, mode 3, returns 0);
// copies its stream count (+0x38, none returns 0), +0x30 / +0x34 and mode +0x3C (0 means 3); then for its ten attribute entries
// (+0 name, +8 flags): none clears the slot; flag 1 (bound) or 0x10 (generated) keeps the flags and a size class from the top byte
// (0x60/0x65/0x6E 1, 0x64/0x6D 2, 0x68 3, else 4); a bound one with 0x10, with 0x2000 among 2|4, or flag 8 on an entry past 6 (or
// any past 6 without 2|4) is reported through the [0x73108C] hook and returns 0; 2|4 adds a cleared extra slot; an attribute that is
// neither is reported by its built-in name; at least one entry ends in 0x2638B8(out)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x307E88, ReadVertexFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x430);
    const uint32_t sp = reg(ctx, 29);
    const uint32_t out = g.ld32(arg(ctx, 0) + 0x14);
    const uint32_t desc = jal(rdram, ctx, runtime, 0x304358u, {arg(ctx, 0)});
    if (desc == 0)
    {
        g.st8(out + 0xB6, 4);
        g.st32(out + 0xBC, 0x100);
        g.st32(out + 0x1F4, 0x40);
        g.st32(out + 0xB0, 3);
        ret(ctx, 0);
        return;
    }
    const uint8_t streams = g.ld8(desc + 0x38);
    g.st8(out + 0xB6, streams);
    if (streams == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out + 0xBC, g.ld32(desc + 0x30));
    g.st32(out + 0x1F4, g.ld32(desc + 0x34));
    const uint32_t mode = g.ld32(desc + 0x3C);
    g.st32(out + 0xB0, mode != 0 ? mode : 3);
    g.st8(out + 0xB5, 0);

    const auto sizeClass = [](uint32_t flags) -> uint32_t {
        switch (flags & 0xFF000000u)
        {
        case 0x60000000u: case 0x65000000u: case 0x6E000000u: return 1;
        case 0x64000000u: case 0x6D000000u: return 2;
        case 0x68000000u: return 3;
        default: return 4;
        }
    };
    // the built-in attribute names (copied to the stack for the message)
    static const uint32_t kName[10] = {0x6B3D80u, 0x6B3D88u, 0x6B3D90u, 0x6B3D98u, 0x6B3DA0u,
                                       0x6B3DA8u, 0x6B3DB0u, 0x6B3DB8u, 0x6B3DC0u, 0x6B3DC8u};
    static const uint32_t kNameLen[10] = {4, 5, 3, 4, 5, 7, 6, 6, 6, 6};
    uint64_t a3 = ps2x_decomp::reg64(ctx, 7); // registers the message hook sees as the original leaves them
    uint32_t lastFlags = 0, lastEntry = 0, used = 0;
    const auto report = [&](uint32_t buf, uint32_t fmt, uint32_t name, uint32_t i) {
        ps2x_decomp::setReg64(ctx, 7, a3);
        setReg(ctx, 8, i);
        setReg(ctx, 9, desc);
        jal(rdram, ctx, runtime, g.ld32(0x73108Cu), {buf, fmt, name});
        ret(ctx, 0);
    };
    for (uint32_t i = 0; i < 10; i++)
    {
        const uint32_t entry = g.ld32(desc + i * 4);
        if (entry == 0)
        {
            g.st32(out + i * 8 + 0x20, 0);
            continue;
        }
        used++;
        const uint32_t flags = g.ld32(entry + 8);
        lastFlags = flags;
        lastEntry = entry;
        if (flags & 1)
        {
            a3 = i * 8;
            g.st32(out + i * 8 + 0x20, flags);
            if (g.ld32(entry + 8) & 0x10)
                return report(sp, 0x6B0B20u, g.ld32(entry), i);
            g.st32(out + i * 8 + 0x24, sizeClass(flags));
            const uint32_t now = g.ld32(entry + 8);
            if (now & 6)
            {
                if (now & 0x2000)
                    return report(sp + 0x100, 0x6B0BA0u, g.ld32(entry), i);
                const uint8_t extra = g.ld8(out + 0xB5);
                g.st32(out + extra * 4 + 0x80, 0);
                g.st8(out + 0xB5, static_cast<uint8_t>(extra + 1));
            }
            else if (!(i < 6))
                return report(sp + 0x200, 0x6B0C30u, g.ld32(entry), i);
            else if (now & 8)
                return report(sp + 0x300, 0x6B0CC0u, g.ld32(entry), i);
        }
        else if (flags & 0x10)
        {
            a3 = i * 8;
            g.st32(out + i * 8 + 0x20, flags);
            g.st32(out + i * 8 + 0x24, sizeClass(flags));
        }
        else
        {
            for (uint32_t k = 0; k < kNameLen[i]; k++)
                g.st8(sp + 0x100 + k, g.ld8(kName[i] + k));
            return report(sp, 0x6B0D98u, sp + 0x100, i);
        }
    }
    if (used == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, lastFlags);
    setReg(ctx, 6, lastEntry);
    ps2x_decomp::setReg64(ctx, 7, a3);
    setReg(ctx, 8, 10);
    setReg(ctx, 9, desc);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2638B8u, {out})), retVoid(ctx));
}

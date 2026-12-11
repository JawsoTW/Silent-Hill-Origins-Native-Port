// 0x2F4B20 CreateEntry (dev, path, mode) (memory card file system: a new file or, with mode flag 0x20, directory; mode 0
// means 0x8417): the path is checked (0x2F3988) and made whole (0x2F3A30 into a buffer); directories only at the top
// (0x2F2010 depth below 2, else 0x81019004); it must not exist yet (LookupPath 0x2F3D08 gives 0x81010002, the parent's
// entry); a parent below the top holds at most 0x14 entries (counted against the caller's s3: the game reads a register
// it never set); enough free clusters (0x2F2880 plus one when 0x2F4300 is positive) or 0x8101001C; a directory gets a
// cluster (0x2F2750, ended by 0x2F2620); the 0x200-byte entry (mode, count 2 / 0, cluster, created = modified = the clock
// from 0x2F7860 in BCD turned to binary, year + 2000, the name after the last "/") is added (AddDirEntry 0x2F4430); a
// directory's cluster gets "." and ".." (0x2F6D98); the parent's time is updated (0x2F4900) and the card flushed (0x2F23C8,
// 0x2F6830, else 0x8101006F)
#include "decomp_d.h"

PS2X_DECOMP(0x2F4B20, CreateEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x540);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1);
    uint32_t mode = arg(ctx, 2);
    const uint32_t callerS3 = reg(ctx, 19); // never set here: whatever the caller left in s3
    const uint32_t parent = frame.at(0), entry = frame.at(0x200), whole = frame.at(0x400), clock = frame.at(0x480);
    const uint32_t err = frame.at(0x490);
    uint32_t r = jal(rdram, ctx, runtime, 0x2F3988u);
    g.st32(err, r);
    if (r != 0)
    {
        ret(ctx, r);
        return;
    }
    r = jal(rdram, ctx, runtime, 0x2F3A30u, {dev, path, whole});
    g.st32(err, r);
    if (r != 0)
    {
        ret(ctx, r);
        return;
    }
    if (mode == 0)
        mode = 0x8417;
    const bool isDir = (mode & 0x20) != 0;
    if (isDir && static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F2010u, {whole})) >= 2)
    {
        ret(ctx, 0x81019004u);
        return;
    }
    const bool top = jal(rdram, ctx, runtime, 0x2F2010u, {whole}) == 1;
    setReg(ctx, 8, 0);
    r = jal(rdram, ctx, runtime, 0x2F3D08u, {dev, whole, parent, 0});
    g.st32(err, r);
    if (r != 0x81010002u)
    {
        ret(ctx, r);
        return;
    }
    if (!top && static_cast<int32_t>(g.ld32(parent + 4) - callerS3) >= 0x14)
    {
        ret(ctx, 0x81010017u);
        return;
    }
    const uint32_t freeClusters = jal(rdram, ctx, runtime, 0x2F2880u, {dev, err});
    if (g.ld32(err) != 0)
    {
        ret(ctx, g.ld32(err));
        return;
    }
    const int32_t more = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2F4300u, {dev, g.ld32(parent + 0x10), g.ld32(parent + 4), err}));
    if (g.ld32(err) != 0)
    {
        ret(ctx, g.ld32(err));
        return;
    }
    if (static_cast<int32_t>(freeClusters + (more > 0 ? 1u : 0u)) < (isDir ? 2 : 1))
    {
        ret(ctx, 0x8101001Cu);
        return;
    }
    uint32_t cluster = 0;
    if (isDir)
    {
        cluster = jal(rdram, ctx, runtime, 0x2F2750u, {dev, err});
        if (g.ld32(err) != 0)
        {
            ret(ctx, g.ld32(err));
            return;
        }
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, cluster, 0xFFFFFFFFu, err});
        if (g.ld32(err) != 0)
        {
            ret(ctx, g.ld32(err));
            return;
        }
    }
    g.st32(frame.at(0x494), clock);
    jal(rdram, ctx, runtime, 0x2F7860u, {dev, clock}); // the clock in BCD: +1 seconds .. +7 year
    jal(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x200});
    auto bcd = [&](uint32_t at) {
        const uint32_t b = g.ld8(at);
        return (b >> 4) * 10 + (b & 0xF);
    };
    auto stamp = [&](uint32_t e) { // the created time at +8
        g.st16(e + 0xE, static_cast<uint16_t>(bcd(clock + 7) + 2000));
        g.st8(e + 0xD, static_cast<uint8_t>(bcd(clock + 6)));
        g.st8(e + 0xC, static_cast<uint8_t>(bcd(clock + 5)));
        g.st8(e + 0xB, static_cast<uint8_t>(bcd(clock + 3)));
        g.st8(e + 0xA, static_cast<uint8_t>(bcd(clock + 2)));
        g.st8(e + 9, static_cast<uint8_t>(bcd(clock + 1)));
    };
    auto copyTime = [&](uint32_t e) { // modified = created
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(e + 0x18 + i, g.ld8(e + 8 + i));
    };
    auto ld64any = [&](uint32_t at) { // a doubleword at any alignment (ldl / ldr)
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(at + i)) << (i * 8);
        return v;
    };
    g.st16(entry, static_cast<uint16_t>(mode));
    g.st32(entry + 0x10, isDir ? cluster : 0xFFFFFFFFu);
    g.st32(entry + 4, isDir ? 2u : 0u);
    stamp(entry);
    g.st16(entry + 2, 0);
    g.st8(entry + 8, 0);
    g.st32(entry + 0x14, 0);
    copyTime(entry);
    g.st32(entry + 0x20, 0);
    // registers the time conversion leaves for the next call
    setReg(ctx, 6, g.ld8(clock + 3) & 0xF);
    setReg(ctx, 7, g.ld8(clock + 5) & 0xF);
    setReg(ctx, 8, bcd(clock + 1));
    setReg(ctx, 9, g.ld8(clock + 6) & 0xF);
    setReg(ctx, 10, bcd(clock + 5));
    setReg(ctx, 11, bcd(clock + 3));
    // the name: 32 bytes after the last "/"
    const uint32_t slash = jal(rdram, ctx, runtime, 0x317420u, {whole, 0x2F});
    for (uint32_t i = 0; i < 0x20; ++i)
        g.st8(entry + 0x40 + i, g.ld8(slash + 1 + i));
    setReg64(ctx, 9, ld64any(slash + 1));
    const uint32_t slot = jal(rdram, ctx, runtime, 0x2F4430u, {dev, entry, g.ld32(parent + 0x10), g.ld32(parent + 4), err});
    if (static_cast<int32_t>(slot) < 0)
    {
        ret(ctx, g.ld32(err));
        return;
    }
    if (isDir)
    {
        // the new directory's cluster: "." and ".."
        const uint32_t dot = 0x71C880u, dotDot = 0x71CA80u;
        jal(rdram, ctx, runtime, 0x3124F4u, {dot, 0, 0x200});
        g.st16(dot, 0x8427);
        stamp(dot);
        g.st32(dot + 0x14, slot);
        g.st32(dot + 4, 0);
        g.st16(dot + 2, 0);
        g.st32(dot + 0x10, 0);
        copyTime(dot);
        g.st8(dot + 0x40, g.ld8(0x6B0140u));
        g.st8(dot + 0x41, g.ld8(0x6B0141u));
        setReg64(ctx, 7, g.ld64(dot + 8));
        setReg(ctx, 8, 0x6B0140u);
        setReg(ctx, 9, bcd(clock + 2));
        setReg(ctx, 10, g.ld8(clock + 2) & 0xF);
        setReg(ctx, 11, bcd(clock + 6));
        jal(rdram, ctx, runtime, 0x3124F4u, {dotDot, 0, 0x200});
        g.st16(dotDot, 0x8427);
        stamp(dotDot);
        g.st32(dotDot + 4, 0);
        g.st16(dotDot + 2, 0);
        g.st8(dotDot + 8, 0);
        g.st32(dotDot + 0x10, 0);
        g.st32(dotDot + 0x14, 0);
        copyTime(dotDot);
        g.st32(dotDot + 0x20, 0);
        for (uint32_t i = 0; i < 3; ++i)
            g.st8(dotDot + 0x40 + i, g.ld8(0x6B0148u + i));
        setReg(ctx, 8, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(0x6B0148u)))));
        setReg(ctx, 9, sext(static_cast<uint32_t>(static_cast<int8_t>(g.ld8(0x6B0149u)))));
        setReg(ctx, 10, bcd(clock + 3));
        setReg(ctx, 11, bcd(clock + 2));
        if (jal(rdram, ctx, runtime, 0x2F6D98u, {dev, dot, g.ld32(entry + 0x10), 1}) == 0)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
    }
    r = jal(rdram, ctx, runtime, 0x2F4900u, {dev, g.ld32(parent + 0x10), g.ld32(frame.at(0x494))});
    g.st32(err, r);
    if (r != 0)
    {
        ret(ctx, r);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x2F23C8u, {dev}) == 0 || jal(rdram, ctx, runtime, 0x2F6830u, {dev}) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    ret(ctx, g.ld32(err));
}

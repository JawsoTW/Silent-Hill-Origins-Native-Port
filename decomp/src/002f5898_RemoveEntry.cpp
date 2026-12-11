// 0x2F5898 RemoveEntry (dev, path) (0x370-byte stack frame): 0x2F3988 (its error returned), the path resolved (0x2F3A30(dev, path,
// buf)) and looked up (0x2F3D08(dev, buf, &entry, &dirCluster, &dirSlot) must say 0x81010011); 0x8101000D for an entry not
// in use (bit 2); a directory (0x20) must hold under 3 entries (0x2F5BF0 on path + 0x6B01B0 counts them; else
// 0x8101005A); the entry's in-use bit 0x8000 is flipped and written back (0x2F4158); 0x8101006F when 0x2F6830(dev) fails;
// then its cluster chain is freed: each next cluster from 0x2F2570 (its error returned; -3 or a non-negative one ends it)
// is written back with bit 31 flipped (0x2F2620); afterwards 0x2F23C8(dev) and 0x2F6830(dev) (0x8101006F when either
// fails) and the device's word 0x71B748 + dev * 0x898 + 0x890 = 0; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F5898, RemoveEntry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x370);
    const uint32_t dev = arg(ctx, 0), path = arg(ctx, 1);
    const uint32_t errAt = frame.at(0x31C);
    auto failed = [&]() {
        g.st32(errAt, reg(ctx, 2));
        return reg64(ctx, 2) != 0;
    };
    jal(rdram, ctx, runtime, 0x2F3988u);
    if (failed())
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {dev, path, frame.at(0x210)});
    if (failed())
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, frame.at(0x314));
    jal(rdram, ctx, runtime, 0x2F3D08u, {dev, frame.at(0x210), frame.at(0), frame.at(0x310)});
    g.st32(errAt, reg(ctx, 2));
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    uint16_t attr = g.ld16(frame.at(0));
    if (!(attr & 2))
    {
        ret(ctx, 0x8101000Du);
        return;
    }
    if (attr & 0x20)
    {
        const uint32_t dirPath = frame.at(0x290);
        jal(rdram, ctx, runtime, 0x3129C8u, {dirPath, frame.at(0x210)});
        jal(rdram, ctx, runtime, 0x3125ACu, {dirPath, 0x6B01B0u});
        setReg(ctx, 8, 0);
        setReg(ctx, 9, frame.at(0x318));
        jal(rdram, ctx, runtime, 0x2F5BF0u, {dev, dirPath, 0, 0xFFFFFFFFu});
        if (failed())
        {
            retVoid(ctx);
            return;
        }
        if (static_cast<int32_t>(g.ld32(frame.at(0x318))) >= 3)
        {
            ret(ctx, 0x8101005Au);
            return;
        }
        attr = g.ld16(frame.at(0));
    }
    g.st16(frame.at(0), static_cast<uint16_t>(attr ^ 0x8000));
    jal(rdram, ctx, runtime, 0x2F4158u, {dev, frame.at(0), g.ld32(frame.at(0x310)), g.ld32(frame.at(0x314))});
    if (failed())
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {dev});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t first = g.ld32(frame.at(0x10));
    if (first == 0xFFFFFFFFu)
    {
        ret(ctx, 0);
        return;
    }
    uint64_t cluster = sext(first);
    for (;;)
    {
        const uint64_t at = cluster;
        jal(rdram, ctx, runtime, 0x2F2570u, {dev, static_cast<uint32_t>(at), errAt});
        if (g.ld32(errAt) != 0)
        {
            ret(ctx, g.ld32(errAt));
            return;
        }
        const uint64_t next = reg64(ctx, 2);
        if (next == sext(0xFFFFFFFDu))
            break;
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(static_cast<uint32_t>(next)) >= 0)
            break;
        setReg64(ctx, 6, next ^ 0xFFFFFFFF80000000ull);
        setReg(ctx, 7, errAt);
        jal(rdram, ctx, runtime, 0x2F2620u, {dev, static_cast<uint32_t>(at)});
        if (g.ld32(errAt) != 0)
        {
            ret(ctx, g.ld32(errAt));
            return;
        }
        if (next == ~0ull)
            break;
        cluster = next & 0x7FFFFFFFu;
    }
    jal(rdram, ctx, runtime, 0x2F23C8u, {dev});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {dev});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    g.st32(0x71B748u + dev * 0x898u + 0x890u, 0);
    ret(ctx, 0);
}

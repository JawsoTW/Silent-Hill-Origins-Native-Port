// 0x1A00B8 SetEntryValueByName(table, ref, value f12): ref = {name, entry}; when entry is not cached, it is found
// with FindEntryByName20 (0x1A0190), or the first free (+0 == 0) of the 64 entries of 0x20 bytes gets the name
// (strncpy 20 bytes at +8), kind 3 and IdHash(name, 20) at +0x1C; then entry+4 = value (as bits, also returned).
// With no free entry the cache is 0 and the value goes to address 4, as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A00B8, SetEntryValueByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kEntrySize = 0x20, kEntries = 0x40, kName = 0x8, kHash = 0x1C, kValue = 0x4;
    const uint64_t table = reg64(ctx, 4);
    const uint32_t t = static_cast<uint32_t>(table), ref = arg(ctx, 1);
    const float value = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &value, 4);
    uint32_t entry = g.ld32(ref + 4u);
    if (entry == 0)
    {
        setReg64(ctx, 4, table);
        setReg(ctx, 5, g.ld32(ref));
        call(rdram, ctx, runtime, 0x1A0190u);
        entry = reg(ctx, 2);
        if (entry == 0)
        {
            const uint32_t name = g.ld32(ref);
            for (uint32_t k = 0; k < kEntries; ++k)
            {
                const uint32_t slot = t + k * kEntrySize;
                if (g.ld32(slot) != 0)
                    continue;
                setReg(ctx, 3, k + 1u);
                setReg(ctx, 4, slot + kName);
                setReg(ctx, 5, name);
                setReg(ctx, 6, 0x14);
                call(rdram, ctx, runtime, 0x312FA8u);
                g.st32(slot, 3);
                setReg(ctx, 4, slot + kName);
                setReg(ctx, 5, 0x14);
                call(rdram, ctx, runtime, 0x197100u);
                g.st32(slot + kHash, reg(ctx, 2));
                entry = slot;
                break;
            }
        }
        g.st32(ref + 4u, entry);
    }
    setReg(ctx, 3, bits);
    setReg(ctx, 4, entry);
    g.st32(entry + kValue, bits);
    ret(ctx, bits);
}

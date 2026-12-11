// cdvdstm 0x3C10 CopyMemory(dst, src, n): copies n bytes and returns n. Whole words first (as many single words as
// (n/4) % 12, then blocks of 12 words), picking aligned or unaligned loads and stores by the two pointers' alignment,
// then the last n & 3 bytes one at a time.
#include "cdvdstm.h"
using namespace cdvdstm;

namespace
{
    // PS2RECOMP-QUIRK: an unaligned source word is read with lwl/lwr on one register. PS2Recomp's IOP core gives the
    // lwr the register as it was before the lwl (its load delay has no lwl->lwr forwarding), so only the bytes the
    // lwr supplies (src .. the end of its aligned word) are read; the upper bytes keep what the register held
    // before: the word that register loaded last time round (v0 in the single-word loop and the first block's v0,
    // v1 = 0, t0-t9 = whatever the caller left in them; the kit enters with them 0, which is what we use). The real
    // IOP forwards the lwl, so all four source bytes are copied.
    uint32_t LoadUnaligned(Ctx &c, uint32_t address, uint32_t old)
    {
        const uint32_t k = address & 3;
        const uint32_t word = ld32(c, address & ~3u);
        return (old & (0xFFFFFFFFu << (32 - 8 * k))) | (word >> (8 * k));
    }
}

IOP_DECOMP(cdvdstm, 0x3C10, CopyMemory)
{
    uint32_t dst = arg(c, 0), src = arg(c, 1);
    const uint32_t n = arg(c, 2);

    if (n >> 2)
    {
        const bool srcAligned = (src & 3) == 0, dstAligned = (dst & 3) == 0;
        uint32_t blocks = (n >> 2) / 12, singles = (n >> 2) % 12;
        // the registers the unaligned-source loops load into: v0 (also the single-word loop's), v1, t0-t9
        uint32_t regs[12] = {c.v0};

        auto load = [&](uint32_t address, uint32_t &reg) {
            reg = srcAligned ? ld32(c, address) : LoadUnaligned(c, address, reg);
            return reg;
        };
        auto store = [&](uint32_t address, uint32_t v) {
            if (dstAligned)
                st32(c, address, v);
            else
                StoreUnaligned(c, address, v);
        };

        for (; singles; --singles, src += 4, dst += 4)
            store(dst, load(src, regs[0]));
        for (; blocks; --blocks, src += 0x30, dst += 0x30)
        {
            for (uint32_t i = 0; i < 12; ++i)
                load(src + 4 * i, regs[i]);
            for (uint32_t i = 0; i < 12; ++i)
                store(dst + 4 * i, regs[i]);
        }
    }
    for (uint32_t left = n & 3; left; --left)
        st8(c, dst++, ld8(c, src++));
    ret(c, n);
}

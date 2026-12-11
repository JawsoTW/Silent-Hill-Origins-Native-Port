// 0x24FDC0 HAnimPluginWrite24FDC0(stream, length, object, offset, size): the HAnim plugin's stream write callback.
// Writes (0x249E08 RwStreamWriteInt32, 4 bytes each) the version 0x100, the extension's id (object + the plugin
// offset at gp - 0x6ED0) and, when the extension has a hierarchy (+4) that is not a sub-hierarchy (flags bit 0):
// its node count (+4), flags (+0), the key size (*(+0x20) + 0x20) and then id / index / flags of each node (0x10
// bytes each, from +0x10). Without such a hierarchy it writes a node count of 0. Returns stream, or 0 if a write fails.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24FDC0, HAnimPluginWrite24FDC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    std::memcpy(&rdram[frame.at(0x50)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x40)], &ctx->r[17], 16);
    std::memcpy(&rdram[frame.at(0x30)], &ctx->r[18], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint64_t stream = reg64(ctx, 4);
    setReg64(ctx, 16, reg64(ctx, 6)); // s0 = object
    setReg64(ctx, 19, stream);
    // one 4-byte write of the word at addr; true when it worked
    auto writeInt32 = [&](uint32_t addr) {
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, addr);
        setReg(ctx, 6, 4);
        return call(rdram, ctx, runtime, 0x249E08u, {}) != 0;
    };

    uint64_t result = 0;
    g.st32(sp + 0x0u, 0x100u); // version
    if (writeInt32(sp))
    {
        const uint32_t ext = reg(ctx, 16) + g.ld32(gp - 0x6ED0u);
        setReg(ctx, 16, ext);
        if (writeInt32(ext))
        {
            const uint32_t hier = g.ld32(ext + 0x4u);
            setReg(ctx, 17, hier);
            if (hier == 0 || (g.ld32(hier) & 1u) != 0)
            {
                g.st32(sp + 0x4u, 0); // no nodes
                const bool ok = writeInt32(sp + 0x4u);
                setReg64(ctx, 3, reg64(ctx, 2));
                if (ok)
                    result = stream;
            }
            else if (writeInt32(hier + 0x4u) && writeInt32(hier) && writeInt32(g.ld32(hier + 0x20u) + 0x20u))
            {
                setReg(ctx, 18, 0);
                uint32_t node = g.ld32(hier + 0x10u);
                setReg(ctx, 16, node);
                bool ok = true;
                for (int32_t i = 0; ok && i < static_cast<int32_t>(g.ld32(hier + 0x4u));)
                {
                    ok = writeInt32(node) && writeInt32(node + 0x4u);
                    if (ok)
                    {
                        ok = writeInt32(node + 0x8u);
                        setReg(ctx, 18, ++i);
                        if (ok)
                        {
                            node += 0x10u;
                            setReg(ctx, 16, node);
                        }
                    }
                }
                if (ok)
                    result = stream;
            }
        }
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x50)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x40)], 16);
    std::memcpy(&ctx->r[18], &rdram[frame.at(0x30)], 16);
    std::memcpy(&ctx->r[19], &rdram[frame.at(0x20)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}

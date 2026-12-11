// 0x2F4158 WriteSectorInChain (dev, data, cluster, sector): follows the cluster chain (0x2F2570(dev, cluster, &err): err is returned when set,
// 0x8101006F at the end of the chain, else the next cluster & 0x7FFFFFFF) two sectors at a time until sector < 2; then the
// cluster is read into the buffer 0x71C880 (0x2F6D78(dev, buf, cluster, 1)), the 0x200 bytes of data replace that sector
// and it is written back (0x2F6D98); 0 when both work, else 0x8101006F
#include "decomp_d.h"

PS2X_DECOMP(0x2F4158, WriteSectorInChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t dev = arg(ctx, 0), data = arg(ctx, 1);
    uint64_t cluster = reg64(ctx, 6);
    int64_t sector = static_cast<int64_t>(reg64(ctx, 7));
    g.st32(frame.at(0), 0);
    while (sector >= 2)
    {
        jal(rdram, ctx, runtime, 0x2F2570u, {dev, static_cast<uint32_t>(cluster), frame.at(0)});
        const uint32_t err = g.ld32(frame.at(0));
        if (err != 0)
        {
            ret(ctx, err);
            return;
        }
        const uint64_t next = reg64(ctx, 2);
        if (next == ~0ull)
        {
            ret(ctx, 0x8101006Fu);
            return;
        }
        cluster = next & 0x7FFFFFFFu;
        sector = static_cast<int32_t>(static_cast<uint32_t>(sector) - 2u);
    }
    jal(rdram, ctx, runtime, 0x2F6D78u, {dev, 0x71C880u, static_cast<uint32_t>(cluster), 1});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101006Fu);
        return;
    }
    const uint32_t to = 0x71C880u + (static_cast<uint32_t>(sector) << 9);
    for (uint32_t i = 0; i < 0x200; ++i)
        g.st8(to + i, g.ld8(data + i));
    jal(rdram, ctx, runtime, 0x2F6D98u, {dev, 0x71C880u, static_cast<uint32_t>(cluster), 1});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101006Fu);
}

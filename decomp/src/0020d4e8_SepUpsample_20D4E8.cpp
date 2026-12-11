// 0x20D4E8 SepUpsample(cinfo, in, inGroup*, inAvail, out t0, outRow* t1, outAvail t2): libjpeg jdsample
// sep_upsample. When the upsampler (+0x1C4) has used up its rows (next_row_out +0x5C >= max_v_samp_factor +0x138),
// each component's method (+0x34 + ci * 4) upsamples its row group (height +0x64 + ci * 4) into color_buf (+0xC +
// ci * 4), and next_row_out starts again. Then as many rows as are left, still to go (+0x60) and fit in the output
// go through color_convert (cinfo +0x1C8's +4); the counters move on and a used-up group bumps *inGroup. Returns 1,
// or the new *inGroup.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D4E8, SepUpsample, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), in = arg(ctx, 1), inGroup = arg(ctx, 2);
    const uint32_t out = reg(ctx, 8), outRow = reg(ctx, 9), outAvail = reg(ctx, 10);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{20, 0x60}, {23, 0x30}, {30, 0x20}, {16, 0xA0}, {17, 0x90}, {18, 0x80}, {19, 0x70}, {22, 0x40}, {21, 0x50}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    g.st32(frame.at(0), inGroup);
    g.st32(frame.at(4), out);

    const uint32_t up = g.ld32(cinfo + 0x1C4u);
    if (!(static_cast<int32_t>(g.ld32(up + 0x5Cu)) < static_cast<int32_t>(g.ld32(cinfo + 0x138u))))
    {
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
        {
            const uint32_t k = static_cast<uint32_t>(ci) * 4u;
            const uint32_t height = g.ld32(up + 0x64u + k);
            const uint32_t group = g.ld32(g.ld32(frame.at(0)));
            const int64_t p = static_cast<int64_t>(static_cast<int32_t>(group)) * static_cast<int32_t>(height);
            ctx->lo = sext(static_cast<uint32_t>(p));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
            const uint32_t buf = g.ld32(in + k);
            const uint32_t fn = g.ld32(up + 0x34u + k);
            setReg(ctx, 2, height);
            setReg(ctx, 3, fn);
            setReg(ctx, 8, buf);
            call(rdram, ctx, runtime, fn, {cinfo, comp, buf + static_cast<uint32_t>(p) * 4u, up + 0xCu + k});
        }
        g.st32(up + 0x5Cu, 0u);
    }

    const uint32_t next = g.ld32(up + 0x5Cu);
    uint32_t rows = g.ld32(cinfo + 0x138u) - next;
    const uint32_t toGo = g.ld32(up + 0x60u);
    if (toGo < rows)
        rows = toGo;
    const uint32_t done = g.ld32(outRow);
    const uint32_t room = outAvail - done;
    if (room < rows)
        rows = room;
    const uint32_t fn = g.ld32(g.ld32(cinfo + 0x1C8u) + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 2, g.ld32(frame.at(4)));
    setReg(ctx, 8, rows);
    call(rdram, ctx, runtime, fn, {cinfo, up + 0xCu, next, g.ld32(frame.at(4)) + done * 4u}); // color_convert
    g.st32(outRow, g.ld32(outRow) + rows);
    g.st32(up + 0x60u, g.ld32(up + 0x60u) - rows);
    const uint32_t nextOut = g.ld32(up + 0x5Cu) + rows;
    g.st32(up + 0x5Cu, nextOut);
    if (static_cast<int32_t>(nextOut) < static_cast<int32_t>(g.ld32(cinfo + 0x138u)))
        return ret(ctx, 1u);
    const uint32_t group = g.ld32(frame.at(0));
    const uint32_t bumped = g.ld32(group) + 1u;
    g.st32(group, bumped);
    ret(ctx, bumped);
}

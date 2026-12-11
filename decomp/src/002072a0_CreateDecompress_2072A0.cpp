// 0x2072A0 CreateDecompress(cinfo, version, structsize): libjpeg jpeg_CreateDecompress. A version other than 0x3E
// is error 0xC (bad library version: 0x3E, version), a size other than 0x1D0 error 0x15 (bad struct size: 0x1D0,
// size). The struct is cleared, keeping its error manager (+0) and client data (+0xC), is_decompressor (+0x10) = 1,
// the memory manager made (0x20EED0 jinit_memory_mgr), progress (+8) and source (+0x18) cleared, the four quant
// tables (+0xA4..+0xB0) and four DC / AC huffman tables (+0xB4 / +0xC4) cleared, the marker list (+0x130) cleared,
// the marker reader (JpegInitMarkerReader_20A378) and input controller (CreateState1B4_208168) made, and the global
// state (+0x14) set to 0xC8 (DSTATE_START). Leaves 0xC8 in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2072A0, CreateDecompress, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), version = arg(ctx, 1), size = arg(ctx, 2);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // err->msg_code, msg_parm.i[0..1], then err->error_exit(cinfo)
    const auto error = [&](uint32_t code, uint32_t want, uint32_t got, bool setA3) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, want);
        g.st32(g.ld32(cinfo) + 0x1Cu, got);
        const uint32_t fn = g.ld32(g.ld32(cinfo));
        setReg(ctx, 3, fn);
        setReg(ctx, 5, err);
        setReg(ctx, 6, want);
        if (setA3)
            setReg(ctx, 7, got);
        call(rdram, ctx, runtime, fn, {cinfo});
    };

    g.st32(cinfo + 4u, 0u); // mem = NULL
    setReg(ctx, 7, version);
    setReg(ctx, 6, 0x3Eu);
    if (version != 0x3Eu)
        error(0xCu, 0x3Eu, version, true);
    setReg(ctx, 6, 0x1D0u);
    if (size != 0x1D0u)
        error(0x15u, 0x1D0u, size, false);

    const uint32_t err = g.ld32(cinfo), client = g.ld32(cinfo + 0xCu);
    call(rdram, ctx, runtime, 0x3124F4u, {cinfo, 0u, 0x1D0u}); // memset
    g.st32(cinfo, err);
    g.st32(cinfo + 0xCu, client);
    g.st32(cinfo + 0x10u, 1u);
    call(rdram, ctx, runtime, 0x20EED0u, {cinfo}); // jinit_memory_mgr
    g.st32(cinfo + 8u, 0u);
    g.st32(cinfo + 0x18u, 0u);
    for (uint32_t i = 0; i < 4; ++i)
        g.st32(cinfo + 0xB0u - 4u * i, 0u);
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st32(cinfo + 0xB4u + 4u * i, 0u);
        g.st32(cinfo + 0xC4u + 4u * i, 0u);
    }
    g.st32(cinfo + 0x130u, 0u);
    call(rdram, ctx, runtime, 0x20A378u, {cinfo, cinfo + 0xB4u}); // JpegInitMarkerReader_20A378
    call(rdram, ctx, runtime, 0x208168u, {cinfo});                // CreateState1B4_208168
    g.st32(cinfo + 0x14u, 0xC8u);
    ret(ctx, 0xC8u);
}

// 0x1D3438 BuildSaveRecords(save, text): sets the two globals (SwapGlobal6F882C with 0x6A0F18, SwapGlobal6F8830
// with 0x6A0F38) and adds the records of a save (AddRecord98(save, kind, data, extra, size, 0)): kind 0x14 with
// 0x6A0F50 unless save+4 is 1, kinds 1, 3 and 4 with the text, kind 0x14 with 0x6A0F68 unless save+4 is 1, and then,
// with the text formatted into a local buffer (FormatWith6A1098), kind 7 (with save+0x1C, 0x34 bytes), 6 and 0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3438, BuildSaveRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0), text = arg(ctx, 1);
    const Frame frame(ctx, 0x440);
    std::memcpy(mem(rdram, frame.at(0x420u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x430u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x410u)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    setReg(ctx, 17, text);
    setReg(ctx, 16, save);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t buffer = frame.at(0u);
    const auto addRecord = [&](uint32_t kind, uint32_t data, uint32_t extra, uint32_t size) {
        setReg(ctx, 4, save);
        setReg(ctx, 5, kind);
        setReg(ctx, 6, data);
        setReg(ctx, 7, extra);
        setReg(ctx, 8, size);
        setReg(ctx, 9, 0u);
        callAt(0x1D6180u); // AddRecord98(save, kind, data, extra, size, 0)
    };

    setReg(ctx, 5, 0x6A0F18u);
    callAt(0x1D65A8u); // SwapGlobal6F882C(save, 0x6A0F18)
    setReg(ctx, 18, 1u);
    setReg(ctx, 4, save);
    setReg(ctx, 5, 0x6A0F38u);
    callAt(0x1D65B8u); // SwapGlobal6F8830(save, 0x6A0F38)
    setReg(ctx, 3, g.ld32(save + 4u));
    setReg(ctx, 6, 0x6A0000u);
    if (g.ld32(save + 4u) != 1u)
        addRecord(0x14u, 0x6A0F50u, 0u, 0u);
    addRecord(1u, text, 0u, 0u);
    addRecord(3u, text, 0u, 0u);
    addRecord(4u, text, 0u, 0u);
    setReg(ctx, 3, g.ld32(save + 4u));
    setReg(ctx, 6, 0x6A0000u);
    if (g.ld32(save + 4u) != 1u)
        addRecord(0x14u, 0x6A0F68u, 0u, 0u);
    setReg(ctx, 6, buffer);
    setReg(ctx, 5, text);
    setReg(ctx, 4, save);
    callAt(0x1D63F8u); // FormatWith6A1098(save, text, buffer)
    addRecord(7u, buffer, save + 0x1Cu, 0x34u);
    addRecord(6u, buffer, 0u, 0u);
    addRecord(0x10u, buffer, 0u, 0u);

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x430u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x420u)), 16);
    std::memcpy(&ctx->r[18], mem(rdram, frame.at(0x410u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}

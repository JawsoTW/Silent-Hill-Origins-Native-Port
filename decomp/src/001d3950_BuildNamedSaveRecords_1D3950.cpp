// 0x1D3950 BuildNamedSaveRecords(save): like BuildSaveRecords (0x1D3438) but with a text it makes itself: the
// value of Global33EAD0 printed with the format at 0x6A1070 into a local buffer. It sets the two globals
// (SwapGlobal6F882C with 0x6A0F18, SwapGlobal6F8830 with 0x6A0F38) and adds the records (AddRecord98(save, kind,
// data, extra, size, 0)): 0x14 with 0x6A0F50, then 1, 3, 4 and 0x16 with the text, 0x14 with 0x6A0F68, and 0x17,
// 7 (with save+0x1C, 0x34 bytes), 6 and 0x10 with the text.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3950, BuildNamedSaveRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0);
    const Frame frame(ctx, 0x420);
    std::memcpy(mem(rdram, frame.at(0x410u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    setReg(ctx, 16, save);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t text = frame.at(0u);
    const auto addRecord = [&](uint32_t kind, uint32_t data, uint32_t extra, uint32_t size) {
        setReg(ctx, 4, save);
        setReg(ctx, 5, kind);
        setReg(ctx, 6, data);
        setReg(ctx, 7, extra);
        setReg(ctx, 8, size);
        setReg(ctx, 9, 0u);
        callAt(0x1D6180u); // AddRecord98(save, kind, data, extra, size, 0)
    };

    callAt(0x1F3750u); // Global33EAD0
    setReg64(ctx, 6, reg64(ctx, 2));
    setReg(ctx, 4, text);
    setReg(ctx, 5, 0x6A1070u);
    callAt(0x313F10u); // sprintf(text, 0x6A1070, value)
    setReg(ctx, 4, save);
    setReg(ctx, 5, 0x6A0F18u);
    callAt(0x1D65A8u); // SwapGlobal6F882C(save, 0x6A0F18)
    setReg(ctx, 4, save);
    setReg(ctx, 5, 0x6A0F38u);
    callAt(0x1D65B8u); // SwapGlobal6F8830(save, 0x6A0F38)
    addRecord(0x14u, 0x6A0F50u, 0u, 0u);
    for (const uint32_t kind : {1u, 3u, 4u, 0x16u})
        addRecord(kind, text, 0u, 0u);
    addRecord(0x14u, 0x6A0F68u, 0u, 0u);
    addRecord(0x17u, text, 0u, 0u);
    addRecord(7u, text, save + 0x1Cu, 0x34u);
    addRecord(6u, text, 0u, 0u);
    addRecord(0x10u, text, 0u, 0u);

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x410u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}

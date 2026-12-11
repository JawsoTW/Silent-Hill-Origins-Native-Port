// 0x1D3598 BuildGameSaveRecords(save, text, data, size): builds the records of a full game save. It sets the save's
// globals (SwapGlobal6F882C 0x6A0F80, SwapGlobal6F8830 0x6A0FA0, Swap9C_1D65C8 0x6A0FB8), makes the icon
// (MakeSaveIcon_1D3C88(save, text)), stores the size at save+0x1C with the CRCs of the data (+0x20) and of the 0x28
// bytes at save+0x28 (+0x24), and then adds its records (AddRecord98(save, kind, data, extra, size, more)) in the
// game's order, using the text, the text printed with the format at 0x6A0FD8, and three names formatted into a local
// buffer (FormatWith6A1098And339B80 / ...339B84 / FormatWith6A1098).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3598, BuildGameSaveRecords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t save = arg(ctx, 0), text = arg(ctx, 1), data = arg(ctx, 2), size = arg(ctx, 3);
    const Frame frame(ctx, 0x460);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x440}, {16, 0x450}, {18, 0x430}, {19, 0x420}, {20, 0x410}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0x400u)), &ctx->r[31], 8);
    setReg(ctx, 17, text);
    setReg(ctx, 16, save);
    setReg(ctx, 18, size);
    setReg(ctx, 19, data);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t buffer = frame.at(0u);
    const auto call2 = [&](uint32_t fn, uint32_t a0, uint32_t a1) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        return callAt(fn);
    };
    const auto addRecord = [&](uint32_t kind, uint32_t what, uint32_t extra = 0, uint32_t n = 0, uint32_t more = 0) {
        setReg(ctx, 4, save);
        setReg(ctx, 5, kind);
        setReg(ctx, 6, what);
        setReg(ctx, 7, extra);
        setReg(ctx, 8, n);
        setReg(ctx, 9, more);
        callAt(0x1D6180u); // AddRecord98(save, kind, what, extra, n, more)
    };
    const auto format = [&](uint32_t fn) {
        setReg(ctx, 6, buffer);
        call2(fn, save, text);
    };

    call2(0x1D65A8u, save, 0x6A0F80u); // SwapGlobal6F882C
    setReg(ctx, 20, save + 0x1Cu);
    call2(0x1D65B8u, save, 0x6A0FA0u); // SwapGlobal6F8830
    call2(0x1D65C8u, save, 0x6A0FB8u); // Swap9C_1D65C8
    call2(0x1D3C88u, save, text);      // MakeSaveIcon_1D3C88(save, text)
    g.st32(save + 0x1Cu, size);
    g.st32(save + 0x20u, call2(0x1D3380u, data, size));      // Crc32_1D3380(data, size)
    g.st32(save + 0x24u, call2(0x1D3380u, save + 0x28u, 0x28u)); // Crc32_1D3380(save+0x28, 0x28)
    addRecord(0x14u, 0x6A0F50u);
    for (const uint32_t kind : {1u, 3u, 4u, 0x16u})
        addRecord(kind, text);
    addRecord(0x11u, text, 0u, size);
    addRecord(0x15u, text);
    addRecord(0xDu, text);
    setReg(ctx, 6, text);
    call2(0x313F10u, buffer, 0x6A0FD8u); // sprintf(buffer, 0x6A0FD8, text)
    addRecord(3u, buffer);
    addRecord(4u, buffer);
    addRecord(0xEu, text);
    addRecord(0x14u, 0x6A0FE0u);
    addRecord(1u, text);
    addRecord(8u, text);
    format(0x1D6438u); // FormatWith6A1098And339B80(save, text, buffer)
    addRecord(9u, buffer);
    addRecord(0xAu, buffer, g.ld32(save + 0x10u), 0x3C4u);
    format(0x1D6478u); // FormatWith6A1098And339B84(save, text, buffer)
    addRecord(9u, buffer);
    addRecord(0xAu, buffer, g.ld32(save + 0x14u), g.ld32(save + 0x18u));
    format(0x1D63F8u); // FormatWith6A1098(save, text, buffer)
    addRecord(9u, buffer);
    addRecord(0xAu, buffer, save + 0x50u, 0x34u);
    addRecord(0xAu, buffer, data, size, 0x34u);
    addRecord(0xAu, buffer, save + 0x1Cu, 0x34u);
    addRecord(7u, buffer, save + 0x1Cu, 0x34u);
    addRecord(6u, buffer);
    addRecord(0x10u, buffer);

    for (const auto &s : saves)
        std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x400u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}

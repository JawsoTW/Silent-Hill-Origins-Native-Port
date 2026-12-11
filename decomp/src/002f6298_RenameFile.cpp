// 0x2F6298 RenameFile (i, from, to): StartChannel (0x2F3988(i)) and from resolved (0x2F3A30, into a 0x380-byte stack frame); their errors are
// returned; 0x81010016 when to holds a '/' (strchr 0x3126DC) or is not a valid name (0x2F1D10), 0x8101005B when too long
// (0x2F1CA0); the new path (from's directory + to: strcpy 0x3129C8, strrchr 0x317420) must not exist (0x2F3D08 gives
// 0x81010002, else that result) and from must (0x81010011); the entry's name becomes to and it is written back (0x2F4158;
// its error returned); then 0 when the directory is flushed (0x2F6830), else 0x8101006F
#include "decomp_d.h"

PS2X_DECOMP(0x2F6298, RenameFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x380);
    const uint32_t i = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    const uint32_t entry = frame.at(0), found = frame.at(0x200), newPath = frame.at(0x280);
    const uint32_t w0 = frame.at(0x300), w1 = frame.at(0x304);
    jal(rdram, ctx, runtime, 0x2F3988u, {i});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F3A30u, {i, from, found});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3126DCu, {to, '/'});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x3129C8u, {newPath, found});
    const uint32_t slash = jal(rdram, ctx, runtime, 0x317420u, {newPath, '/'});
    jal(rdram, ctx, runtime, 0x3129C8u, {slash + 1, to});
    jal(rdram, ctx, runtime, 0x2F1D10u, {to});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x81010016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F1CA0u, {to});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x8101005Bu);
        return;
    }
    setReg(ctx, 8, w1);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, newPath, entry, w0});
    if (reg64(ctx, 2) != sext(0x81010002u))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 8, w1);
    jal(rdram, ctx, runtime, 0x2F3D08u, {i, found, entry, w0});
    if (reg64(ctx, 2) != sext(0x81010011u))
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3129C8u, {entry + 0x40, to});
    jal(rdram, ctx, runtime, 0x2F4158u, {i, entry, g.ld32(w0), g.ld32(w1)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F6830u, {i});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x8101006Fu);
}

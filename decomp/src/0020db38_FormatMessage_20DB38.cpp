// 0x20DB38 FormatMessage(cinfo, buffer): libjpeg's format_message. The message text for the error manager's code
// (+0x14) comes from the library table (+0x78, codes 1..+0x7C) or the add-on table (+0x80, codes +0x84..+0x88);
// an unknown code is put in the first parameter (+0x18) and text 0 used. When the text's first '%' is a "%s" the
// string parameter (+0x18) is printed (sprintf(buffer, text, err+0x18)), else the eight integer parameters
// (+0x18..+0x34; the last two on the stack).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20DB38, FormatMessage, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t err = g.ld32(arg(ctx, 0)), buffer = arg(ctx, 1);
    const Frame frame(ctx, 0x20);

    const int32_t code = static_cast<int32_t>(g.ld32(err + 0x14u));
    uint32_t text = 0;
    if (code > 0)
    {
        if (!(static_cast<int32_t>(g.ld32(err + 0x7Cu)) < code))
            text = g.ld32(g.ld32(err + 0x78u) + static_cast<uint32_t>(code) * 4u);
        else
        {
            const uint32_t addon = g.ld32(err + 0x80u);
            const int32_t first = static_cast<int32_t>(g.ld32(err + 0x84u));
            if (addon != 0 && !(code < first) && !(static_cast<int32_t>(g.ld32(err + 0x88u)) < code))
                text = g.ld32(addon + static_cast<uint32_t>(code - first) * 4u);
        }
    }
    if (text == 0)
    {
        g.st32(err + 0x18u, static_cast<uint32_t>(code));
        text = g.ld32(g.ld32(err + 0x78u));
    }
    bool isString = false;
    for (uint32_t at = text;;)
    {
        const int8_t c = static_cast<int8_t>(g.ld8(at++));
        if (c == 0)
            break;
        if (c == '%')
        {
            isString = static_cast<int8_t>(g.ld8(at)) == 's';
            break;
        }
    }
    setReg(ctx, 7, '%');
    setReg(ctx, 8, 1);
    setReg(ctx, 10, err);
    if (isString)
    {
        call(rdram, ctx, runtime, 0x313F10u, {buffer, text, err + 0x18u}); // sprintf
        return retVoid(ctx);
    }
    g.st32(frame.at(0), g.ld32(err + 0x30u));
    g.st32(frame.at(8), g.ld32(err + 0x34u));
    call(rdram, ctx, runtime, 0x313F10u, {buffer, text, g.ld32(err + 0x18u), g.ld32(err + 0x1Cu), g.ld32(err + 0x20u),
                                          g.ld32(err + 0x24u), g.ld32(err + 0x28u), g.ld32(err + 0x2Cu)}); // sprintf
    retVoid(ctx);
}

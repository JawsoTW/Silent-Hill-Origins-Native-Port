// 0x193230 HandlePadMessage_193230(self, msg): the pad object's message handler; msg = {+0 id, +4 value}.
//  - The two update ids [0x6F8880] / [0x6F8898] (msg+4 -> the frame time): unless rumble is held (+0x170), steps
//    the two rumble motors (+0x140, +0x154) toward their targets and works out the actuator bytes (+0x168 on when
//    motor 2's level is above 0, +0x169 = motor 1's level * 255), sends them (PadSetActAlign(+0x68, +0x6C,
//    self+0x168)), reads the pad (ReadPad_194458) and maps its buttons (MapPadButtons). When the menu HUD
//    [0x33EAF8] is up (+0x24) it hands it the buttons (bits of +0x44) and the left stick (HandleMenuInput 2..10)
//    and is done; otherwise it feeds the HUD (FeedPadToHud_194018, unless Busy_1AE480) and goes on below.
//  - [0x6CBDA8] asks for the pad's port (+0x13C).
//  - Unless Busy_1AE480: an id that is one of the button query ids (+0x74..+0x134) gets the button's state in
//    msg+4: any button (+0x124: 1 or 0), a button (+1.0 / -1.0), a pair of buttons as an axis (1.0, 0 or -1.0) or a
//    stick axis (+0x104..+0x11C: bytes +0x4C..+0x4F as a curve, (128 - b) / 128 squared, sign kept).
//  - [0x6CBDB8] / [0x6CBDC0] (msg+4 -> {port, a, b, c}) set motor 1 / 2's fade (SetFadeTarget(motor, a, b, c));
//    [0x6CBDC8] / [0x6CBDD0] the same with (0, a, 0); [0x6CBDD8] stops both; [0x6CBDE0] / [0x6CBDE8] hold or free
//    the rumble (+0x170). The fade messages are only for this pad's port (+0x68).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

namespace
{
struct ButtonQuery_193230
{
    enum Kind { Any, Button, Axis, Stick } kind;
    uint32_t field; // the query id's field in self
    uint32_t a, b;  // Button: the bit; Axis: the plus and minus bits; Stick: the byte
};

const ButtonQuery_193230 kQueries_193230[] = {
    {ButtonQuery_193230::Any, 0x124u, 0xF9FCu, 0},
    {ButtonQuery_193230::Button, 0x74u, 0x800u, 0},
    {ButtonQuery_193230::Button, 0x7Cu, 0x100u, 0},
    {ButtonQuery_193230::Button, 0x84u, 0x10u, 0},
    {ButtonQuery_193230::Button, 0x8Cu, 0x40u, 0},
    {ButtonQuery_193230::Button, 0x94u, 0x80u, 0},
    {ButtonQuery_193230::Button, 0x9Cu, 0x20u, 0},
    {ButtonQuery_193230::Button, 0xA4u, 0x1000u, 0},
    {ButtonQuery_193230::Button, 0xACu, 0x4000u, 0},
    {ButtonQuery_193230::Button, 0xB4u, 0x8000u, 0},
    {ButtonQuery_193230::Button, 0xBCu, 0x2000u, 0},
    {ButtonQuery_193230::Axis, 0xC4u, 0x2000u, 0x8000u},
    {ButtonQuery_193230::Axis, 0xCCu, 0x1000u, 0x4000u},
    {ButtonQuery_193230::Axis, 0xD4u, 0x4u, 0x8u},
    {ButtonQuery_193230::Axis, 0xDCu, 0x1u, 0x2u},
    {ButtonQuery_193230::Button, 0xE4u, 0x4u, 0},
    {ButtonQuery_193230::Button, 0xECu, 0x1u, 0},
    {ButtonQuery_193230::Button, 0x12Cu, 0x200u, 0},
    {ButtonQuery_193230::Button, 0x134u, 0x400u, 0},
    {ButtonQuery_193230::Button, 0xF4u, 0x8u, 0},
    {ButtonQuery_193230::Button, 0xFCu, 0x2u, 0},
    {ButtonQuery_193230::Stick, 0x104u, 0x4Eu, 0},
    {ButtonQuery_193230::Stick, 0x10Cu, 0x4Fu, 0},
    {ButtonQuery_193230::Stick, 0x114u, 0x4Cu, 0},
    {ButtonQuery_193230::Stick, 0x11Cu, 0x4Du, 0},
};

// A stick byte as a curve: s = (128 - b) / 128, then s * s with s's sign. Leaves f0..f2 as the game does.
float stickCurve_193230(R5900Context *ctx, uint8_t b)
{
    using namespace ps2x_decomp_fpu;
    ctx->f[0] = fbits(0x43000000u); // 128.0
    const float v = cvtsw(b);
    ctx->f[1] = fbits(0x3C000000u); // 1 / 128
    ctx->f[2] = 0.0f;
    ctx->f[0] = sub_s(ctx->f[0], v);
    const float s = mul_s(ctx->f[0], ctx->f[1]);
    if (lt_s(ctx->f[2], s))
        return mul_s(s, s);
    ctx->f[0] = mul_s(s, s);
    return neg_s(ctx->f[0]);
}
} // namespace

PS2X_DECOMP(0x193230, HandlePadMessage_193230, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    static const struct { int reg; uint32_t at; } saves[] = {{17, 0x40}, {18, 0x30}, {16, 0x50}, {19, 0x20}, {20, 0x10}};
    for (const auto &s : saves)
        std::memcpy(mem(rdram, frame.at(s.at)), &ctx->r[s.reg], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    g.stf(frame.at(0x68u), ctx->f[21]);
    g.stf(frame.at(0x60u), ctx->f[20]);
    const uint64_t selfReg = reg64(ctx, 4), msgReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    setReg64(ctx, 18, msgReg);
    setReg64(ctx, 17, selfReg);
    const auto finish = [&]() {
        for (const auto &s : saves)
            std::memcpy(&ctx->r[s.reg], mem(rdram, frame.at(s.at)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        ctx->f[21] = g.ldf(frame.at(0x68u));
        ctx->f[20] = g.ldf(frame.at(0x60u));
        retVoid(ctx);
    };
    const uint32_t buttons = self + 0x44u;

    const uint32_t id = g.ld32(msg);
    setReg(ctx, 2, g.ld32(0x6F8880u));
    setReg(ctx, 5, id);
    bool update = id == g.ld32(0x6F8880u);
    if (!update)
    {
        setReg(ctx, 3, g.ld32(0x6F8898u));
        update = id == g.ld32(0x6F8898u);
        if (!update)
            setReg(ctx, 2, 0x6D0000u);
    }
    if (update)
    {
        const uint32_t time = g.ld32(msg + 4u);
        setReg(ctx, 19, time);
        setReg(ctx, 2, g.ld32(self + 0x170u));
        g.st8(self + 0x168u, 0);
        g.st8(self + 0x169u, 0);
        if (g.ld32(self + 0x170u) == 0)
        {
            // Rumble: step both motors, then the actuator bytes.
            ctx->f[12] = g.ldf(time);
            setReg(ctx, 20, self + 0x140u);
            setReg(ctx, 4, self + 0x140u);
            setReg(ctx, 16, self + 0x154u);
            call(rdram, ctx, runtime, 0x1922D0u, {}); // StepTowardTarget(motor 1, time)
            ctx->f[12] = g.ldf(time);
            setReg(ctx, 4, self + 0x154u);
            call(rdram, ctx, runtime, 0x1922D0u, {}); // StepTowardTarget(motor 2, time)
            ctx->f[1] = g.ldf(self + 0x158u);
            ctx->f[0] = 0.0f;
            const bool on = lt_s(ctx->f[0], ctx->f[1]);
            setReg(ctx, 2, on ? 1u : 0u);
            g.st8(self + 0x168u, on ? 1u : 0u);
            ctx->f[0] = fbits(0x437F0000u); // 255.0
            ctx->f[1] = mul_s(g.ldf(self + 0x144u), ctx->f[0]);
            const int32_t level = cvtws(ctx->f[1]);
            ctx->f[0] = std::bit_cast<float>(level);
            setReg(ctx, 2, static_cast<uint32_t>(level));
            g.st8(self + 0x169u, static_cast<uint8_t>(level));
        }
        setReg(ctx, 5, g.ld32(self + 0x6Cu));
        setReg(ctx, 6, self + 0x168u);
        setReg(ctx, 4, g.ld32(self + 0x68u));
        call(rdram, ctx, runtime, 0x294220u, {}); // PadSetActAlign(port, slot, self+0x168)
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x194458u, {}); // ReadPad_194458(self)
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x193E90u, {}); // MapPadButtons(self)
        setReg(ctx, 2, 0x340000u);
        const uint32_t hud = g.ld32(0x33EAF8u);
        setReg(ctx, 16, hud);
        if (hud != 0)
            setReg(ctx, 2, g.ld32(hud + 0x24u));
        if (hud != 0 && g.ld32(hud + 0x24u) != 0)
        {
            // The menu HUD is up: hand it the buttons and the left stick.
            ctx->f[21] = stickCurve_193230(ctx, g.ld8(self + 0x4Cu));
            setReg(ctx, 2, g.ld8(self + 0x4Du));
            ctx->f[20] = stickCurve_193230(ctx, g.ld8(self + 0x4Du));
            const auto input = [&](uint32_t n, float value, bool fromButton, uint32_t bit) {
                if (fromButton)
                    setReg(ctx, 2, g.ld32(buttons) & bit);
                setReg(ctx, 4, hud);
                ctx->f[12] = value;
                setReg(ctx, 5, n);
                call(rdram, ctx, runtime, 0x1F3BC8u, {}); // HandleMenuInput_1F3BC8(hud, n, value)
            };
            const auto button = [&](uint32_t bit) { return cvtsw(static_cast<int32_t>(g.ld32(buttons) & bit)); };
            input(2, button(0x800u), true, 0x800u);
            input(3, ctx->f[21], false, 0);
            input(4, ctx->f[20], false, 0);
            input(5, button(0x40u), true, 0x40u);
            input(7, button(0x8000u), true, 0x8000u);
            input(8, button(0x2000u), true, 0x2000u);
            input(9, button(0x1000u), true, 0x1000u);
            input(10, button(0x4000u), true, 0x4000u);
            return finish();
        }
        call(rdram, ctx, runtime, 0x1AE480u, {}); // Busy_1AE480()
        if (reg64(ctx, 2) == 0)
        {
            setReg64(ctx, 4, selfReg);
            call(rdram, ctx, runtime, 0x194018u, {}); // FeedPadToHud_194018(self)
        }
        setReg(ctx, 2, 0x6D0000u);
    }

    // The port query.
    setReg(ctx, 4, g.ld32(msg));
    setReg(ctx, 3, g.ld32(0x6CBDA8u));
    if (g.ld32(msg) == g.ld32(0x6CBDA8u))
    {
        setReg(ctx, 2, g.ld32(self + 0x13Cu));
        g.st32(msg + 4u, g.ld32(self + 0x13Cu));
    }

    // The button queries.
    call(rdram, ctx, runtime, 0x1AE480u, {}); // Busy_1AE480()
    if (reg64(ctx, 2) == 0)
    {
        const uint32_t query = g.ld32(msg);
        setReg(ctx, 3, query);
        for (const auto &q : kQueries_193230)
        {
            setReg(ctx, 2, g.ld32(self + q.field));
            if (query != g.ld32(self + q.field))
                continue;
            const uint32_t held = g.ld32(buttons);
            switch (q.kind)
            {
            case ButtonQuery_193230::Any:
                setReg(ctx, 2, (held & q.a) != 0 ? 1u : 0u);
                g.st32(msg + 4u, (held & q.a) != 0 ? 1u : 0u);
                break;
            case ButtonQuery_193230::Button:
                setReg(ctx, 2, held & q.a);
                ctx->f[0] = fbits((held & q.a) != 0 ? 0x3F800000u : 0xBF800000u); // 1.0 or -1.0
                g.stf(msg + 4u, ctx->f[0]);
                break;
            case ButtonQuery_193230::Axis:
                setReg(ctx, 3, held);
                ctx->f[1] = (held & q.a) != 0 ? fbits(0x3F800000u) : 0.0f;
                setReg(ctx, 2, held & q.b);
                if ((held & q.b) != 0)
                {
                    ctx->f[0] = fbits(0x3F800000u);
                    ctx->f[1] = sub_s(ctx->f[1], ctx->f[0]);
                }
                g.stf(msg + 4u, ctx->f[1]);
                break;
            case ButtonQuery_193230::Stick:
                setReg(ctx, 2, g.ld8(self + q.a));
                ctx->f[3] = stickCurve_193230(ctx, g.ld8(self + q.a));
                g.stf(msg + 4u, ctx->f[3]);
                break;
            }
            break;
        }
    }
    setReg(ctx, 3, 0x6D0000u);

    // The rumble messages.
    const uint32_t port = g.ld32(self + 0x68u);
    const uint32_t which = g.ld32(msg);
    setReg(ctx, 4, which);
    setReg(ctx, 2, g.ld32(0x6CBDB8u));
    // The fade value msg+4 -> {port, ...}, when it is for this pad.
    const auto fadeFor = [&]() -> uint32_t {
        setReg(ctx, 2, 0x6D0000u);
        const uint32_t value = g.ld32(msg + 4u);
        setReg(ctx, 5, value);
        if (value == 0)
            return 0;
        setReg(ctx, 3, g.ld32(value));
        setReg(ctx, 2, port);
        return g.ld32(value) == port ? value : 0u;
    };
    const auto fade = [&](uint32_t motor, float a, float b, float c) {
        setReg(ctx, 4, motor);
        ctx->f[12] = a;
        ctx->f[13] = b;
        ctx->f[14] = c;
        call(rdram, ctx, runtime, 0x192380u, {}); // SetFadeTarget(motor, a, b, c)
    };
    const uint32_t fullIds[] = {0x6CBDB8u, 0x6CBDC0u}, halfIds[] = {0x6CBDC8u, 0x6CBDD0u};
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (i != 0)
            setReg(ctx, 3, g.ld32(fullIds[i])); // (the first id was loaded into v0 above)
        if (which != g.ld32(fullIds[i]))
        {
            setReg(ctx, 2, 0x6D0000u);
            continue;
        }
        if (const uint32_t value = fadeFor())
        {
            ctx->f[14] = g.ldf(value + 0xCu);
            fade(self + 0x140u + 0x14u * i, g.ldf(value + 4u), g.ldf(value + 8u), ctx->f[14]);
        }
        return finish();
    }
    for (uint32_t i = 0; i < 2; ++i)
    {
        setReg(ctx, 3, g.ld32(halfIds[i]));
        if (which != g.ld32(halfIds[i]))
        {
            setReg(ctx, 2, 0x6D0000u);
            continue;
        }
        if (const uint32_t value = fadeFor())
            fade(self + 0x140u + 0x14u * i, 0.0f, g.ldf(value + 4u), 0.0f);
        return finish();
    }
    setReg(ctx, 3, g.ld32(0x6CBDD8u));
    if (which == g.ld32(0x6CBDD8u))
    {
        ctx->f[20] = 0.0f;
        fade(self + 0x140u, ctx->f[20], ctx->f[20], ctx->f[20]);
        ctx->f[12] = ctx->f[20];
        fade(self + 0x154u, ctx->f[12], ctx->f[12], ctx->f[12]);
        return finish();
    }
    setReg(ctx, 2, 0x6D0000u);
    setReg(ctx, 3, g.ld32(0x6CBDE0u));
    if (which == g.ld32(0x6CBDE0u))
    {
        setReg(ctx, 2, 1u);
        g.st32(self + 0x170u, 1u);
        return finish();
    }
    setReg(ctx, 3, g.ld32(0x6CBDE8u));
    if (which == g.ld32(0x6CBDE8u))
        g.st32(self + 0x170u, 0u);
    finish();
}

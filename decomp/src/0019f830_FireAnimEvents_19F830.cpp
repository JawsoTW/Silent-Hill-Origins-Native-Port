// 0x19F830 FireAnimEvents(anim, owner): fires the events of the current clip (anim+0x804's table at +8, 0x98 bytes
// each, picked by anim+0x80C; events at +0x90, count +0x78, 0x14 bytes {a, b, c, time, kind}) whose time falls in
// the window from start +0x820 to end +0x81C: time <= end && (start <= time || end <= start), as the game tests. An event with a == 0 sends {owner, c} to the handler at
// [0x6CBDD0] (kind 0) or [0x6CBDC8]; else {owner, a, b, c} to [0x6CBDC0] (kind 0) or [0x6CBDB8], through
// NotifyAndRelease (0x1FF460) with {handler, &message} on the stack, unless the handler is [0x701A70] or has no
// first word. Leaves lo / hi from the last index mult and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x19F830, FireAnimEvents, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t anim = arg(ctx, 0), owner = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t message = frame.at(0), shortCall = frame.at(0x10), longCall = frame.at(0x20);
    const int saves[8][2] = {{16, 0xA0}, {17, 0x90}, {18, 0x80}, {21, 0x50}, {19, 0x70}, {20, 0x60}, {22, 0x40}, {31, 0x30}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto mult = [&](uint32_t a, uint32_t b) {
        const int64_t p = static_cast<int64_t>(static_cast<int32_t>(a)) * static_cast<int32_t>(b);
        ctx->lo = sext(static_cast<uint32_t>(p));
        ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(p) >> 32));
        return static_cast<uint32_t>(p);
    };
    constexpr uint32_t kNone = 0x701A70u;

    setReg(ctx, 6, 0x98u);
    const uint32_t clipOff = mult(g.ld32(anim + 0x80Cu), 0x98u);
    const uint32_t table = g.ld32(g.ld32(anim + 0x804u) + 8u);
    const uint32_t clip = table + clipOff;
    if (static_cast<int32_t>(g.ld32(clip + 0x78u)) <= 0)
        return finish(table);

    // the message to a handler, unless it is the empty one
    const auto send = [&](uint32_t handlerAt, uint32_t callAt) {
        const uint32_t handler = g.ld32(handlerAt);
        if (handler == g.ld32(kNone) || g.ld32(handler) == 0)
            return;
        g.st32(callAt, handler);
        g.st32(callAt + 4u, message);
        setReg(ctx, 4, callAt);
        call(rdram, ctx, runtime, 0x1FF460u, {}); // NotifyAndRelease
    };
    // PS2RECOMP-QUIRK: c.le.s / c.eq.s with host float rules
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(clip + 0x78u)); ++i)
    {
        const uint32_t ev = g.ld32(clip + 0x90u) + mult(i, 0x14u);
        const float end = g.ldf(anim + 0x81Cu), time = g.ldf(ev + 0xCu);
        if (!le_s(time, end))
            continue;
        const float start = g.ldf(anim + 0x820u);
        ctx->f[0] = start;
        if (!le_s(start, time) && !le_s(end, start))
            continue;
        const float a = g.ldf(ev);
        if (eq_s(a, 0.0f))
        {
            g.st32(message, owner);
            g.stf(message + 4u, g.ldf(ev + 8u));
            ctx->f[0] = g.ldf(ev + 0x10u);
            send(eq_s(ctx->f[0], 0.0f) ? 0x6CBDD0u : 0x6CBDC8u, shortCall);
        }
        else
        {
            ctx->f[0] = g.ldf(ev + 4u);
            const float c = g.ldf(ev + 8u);
            g.stf(message + 4u, a);
            g.stf(message + 8u, ctx->f[0]);
            g.stf(message + 0xCu, c);
            g.st32(message, owner);
            ctx->f[0] = g.ldf(ev + 0x10u);
            send(eq_s(ctx->f[0], 0.0f) ? 0x6CBDC0u : 0x6CBDB8u, longCall);
        }
    }
    finish(0x14u); // the loop branch's delay slot
}

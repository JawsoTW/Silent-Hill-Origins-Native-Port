// 0x181130 FeedMcStream(stream): one step of feeding the ring buffer (base +0x44, size +0x48, read start +0x4C) to
// the IOP side. State +0 0 or 3 does nothing. State 1 (filling) takes one span {base + pos % size, size - pos} with
// pos +0x5C. State 2 (playing) asks the IOP for its position (McCallRpc 0x2F88B0, 0x8100 on channel 1; low 24 bits)
// and splits the free part behind it (RingBufferSpans 0x181760); the spans' total past +0x50 adds to +0x54 (lost).
// Any other state uses the four stack words as they are, as the game does. Then, unless both the spans and what is
// left of +0x38 (whole 0x400s, at most to the end of the source ring +0x30 / +0x3C at +0x34 - +0x38) are under
// 0x400, SendRing (0x181830) copies; what it sent moves +0x4C / +0x5C on and comes off +0x38, and +0x50 becomes the
// spans' total (state 2) less it. Returns the amount sent. A size of 0 hits the game's "break 7" before each div.
#include "ps2x_decomp.h"
#include "decomp_d.h"

PS2X_DECOMP(0x181130, FeedMcStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t stream = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t start = frame.at(0), len = frame.at(4), wrapStart = frame.at(8), wrapLen = frame.at(0xC);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {18, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto field = [&](uint32_t off) { return g.ld32(stream + off); };
    const auto lt = [](uint32_t a, uint32_t b) { return static_cast<int32_t>(a) < static_cast<int32_t>(b); };
    // PS2RECOMP-QUIRK: div by zero (lo / hi as PS2Recomp leaves them after the break)
    const auto mod = [&](uint32_t a, uint32_t b, bool breakFirst) {
        if (breakFirst && b == 0)
            divZeroBreak(rdram, ctx, runtime);
        divLo(ctx, a, b);
        if (!breakFirst && b == 0)
            divZeroBreak(rdram, ctx, runtime);
        return static_cast<uint32_t>(ctx->hi);
    };

    const uint32_t state = field(0);
    uint32_t total = 0; // s2
    if (state == 0 || state == 3)
        return finish(0u);
    if (state == 1) // one span from the write position
    {
        const uint32_t size = field(0x48u), pos = field(0x5Cu);
        const uint32_t at = mod(pos, size, true);
        g.st32(wrapStart, 0u);
        g.st32(len, size - pos);
        g.st32(wrapLen, 0u);
        g.st32(start, field(0x44u) + at);
    }
    else if (state == 2) // the free part behind the IOP's position
    {
        setReg(ctx, 4, 1u);
        setReg(ctx, 5, 0x8100u);
        setReg(ctx, 6, 1u);
        const uint32_t pos = call(rdram, ctx, runtime, 0x2F88B0u, {}) & 0xFFFFFFu; // McCallRpc
        setReg(ctx, 9, pos - field(0x44u));
        setReg(ctx, 4, start);
        setReg(ctx, 5, len);
        setReg(ctx, 6, wrapStart);
        setReg(ctx, 7, wrapLen);
        setReg(ctx, 8, stream);
        call(rdram, ctx, runtime, 0x181760u, {}); // RingBufferSpans
        total = g.ld32(len) + g.ld32(wrapLen);
        uint32_t lost = total - field(0x50u);
        if (!lt(0xFFFFFFFFu, lost))
            lost = 0;
        g.st32(stream + 0x54u, field(0x54u) + lost);
    }

    // what is left to send: whole 0x400s of +0x38, at most to the end of the source ring
    const uint32_t left = field(0x38u), ringSize = field(0x3Cu);
    const uint32_t rounded = static_cast<uint32_t>(static_cast<int32_t>(lt(0xFFFFFFFFu, left) ? left : left + 0x3FFu) >> 10) << 10;
    const uint32_t from = mod(field(0x34u) - left + ringSize, ringSize, false);
    const uint32_t first = g.ld32(len), second = g.ld32(wrapLen);
    const uint32_t toEnd = ringSize - from;
    const uint32_t chunk = lt(toEnd, rounded) ? toEnd : rounded;
    uint32_t sent = 0; // s1
    if (!lt(first + second, 0x400u) && !lt(chunk + (rounded - chunk), 0x400u))
    {
        const uint32_t source = field(0x30u);
        setReg(ctx, 4, g.ld32(start));
        setReg(ctx, 5, first);
        setReg(ctx, 6, g.ld32(wrapStart));
        setReg(ctx, 7, second);
        setReg(ctx, 8, source + from);
        setReg(ctx, 9, chunk);
        setReg(ctx, 10, source);
        setReg(ctx, 11, rounded - chunk);
        sent = call(rdram, ctx, runtime, 0x181830u, {}); // SendRing
    }
    // the read start moves on by what was sent, in the ring's size (the div runs before the stores, the break after)
    const uint32_t size = field(0x48u);
    const uint32_t readAt = field(0x4Cu) + sent;
    divLo(ctx, readAt, size);
    g.st32(stream + 0x50u, total - sent);
    g.st32(stream + 0x38u, field(0x38u) - sent);
    g.st32(stream + 0x5Cu, field(0x5Cu) + sent);
    if (size == 0)
        divZeroBreak(rdram, ctx, runtime);
    g.st32(stream + 0x4Cu, static_cast<uint32_t>(ctx->hi));
    finish(sent);
}

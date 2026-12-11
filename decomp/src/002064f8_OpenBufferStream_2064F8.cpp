// 0x2064F8 OpenBufferStream(source, sink, user): with all three given, a 0x2060-byte stream state (0x2023C0(0x2060,
// 2)) {+0 source, +4 sink, +0x2010 user, +0x2040 / +0x2044 the callbacks 0x206608 / 0x206628, the rest it uses 0}
// whose +0x2018 block is set up by Call212570Mode15(state+0x2018, 0x6A3F30, 0x48), then a custom RenderWare stream
// (NewStreamObject24DAB8(4, 1, table)) over the stack table {0x206648, 0x206680, 0x206868, 0x206870, state}.
// Returns the stream, or 0 when an argument is 0.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2064F8, OpenBufferStream, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t source = arg(ctx, 0), sink = arg(ctx, 1), user = arg(ctx, 2);
    const Frame frame(ctx, 0x70);

    if (source == 0 || sink == 0 || user == 0)
        return ret(ctx, 0);
    const uint32_t state = call(rdram, ctx, runtime, 0x2023C0u, {0x2060u, 2u});
    g.st32(state + 0x2040u, 0x206608u);
    g.st32(state + 0x2044u, 0x206628u);
    g.st32(state + 0x0u, source);
    g.st32(state + 0x4u, sink);
    g.st32(state + 0x2010u, user);
    g.st32(state + 0x2008u, 0);
    g.st32(state + 0x200Cu, 0);
    g.st32(state + 0x2014u, 0);
    g.st32(state + 0x2048u, 0);
    g.st32(state + 0x201Cu, 0);
    g.st32(state + 0x2018u, 0);
    setReg(ctx, 3, 0x206608u);
    setReg(ctx, 7, 0x206628u);
    call(rdram, ctx, runtime, 0x214348u, {state + 0x2018u, 0x6A3F30u, 0x48u}); // Call212570Mode15
    const uint32_t table = frame.at(0);
    g.st32(table + 0x8u, 0x206868u);
    g.st32(table + 0x0u, 0x206648u);
    g.st32(table + 0x4u, 0x206680u);
    g.st32(table + 0xCu, 0x206870u);
    g.st32(table + 0x10u, state);
    setReg(ctx, 2, 0x206680u);
    setReg(ctx, 3, 0x206648u);
    setReg(ctx, 7, 0x206870u);
    (static_cast<void>(call(rdram, ctx, runtime, 0x24DAB8u, {4u, 1u, table})), retVoid(ctx)); // NewStreamObject24DAB8
}

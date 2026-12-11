// 0x182BB0 OpenStreamFile(path, offset): opens a stream file into the stream state at 0x6C3BC0. A path "dev:name"
// whose device is the one at 0x697E78 (the disc) has its name upper-cased with '/' made '\\' and becomes "%s%s"
// (0x697E90) with ";1" unless it has a ';' (0x697E80 / 0x697E88), and is read from the disc: the IOP buffer
// (Query324BB8Small 0x3266B0 with 0x28010, rounded to 16, at +0x2C, SifRpcRequest5 / 0x296AD8), the file looked up
// (Call295EF8NoFlags 0x2961F8 into +8; on failure the buffer is freed and 0 returned), size +4 from +0xC, the start
// sector moved by offset / 0x800 and the read started (SifRpcRequest1 0x296EB8). Any other path ("%s%s" 0x697E98,
// with the device at 0x697EA0 when there is none) is opened through sceOpen (0x8001) into +0x30, waited on with
// sceIoctl, sized with sceStdioGetstat (+4) and sought to offset; then [0x338A18] = 0. +0 says which. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x182BB0, OpenStreamFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t path = arg(ctx, 0);
    const uint64_t offset = reg64(ctx, 5);
    const Frame frame(ctx, 0x210);
    const uint32_t full = frame.at(0), device = frame.at(0x100), request = frame.at(0x140), stat = frame.at(0x150),
                   status = frame.at(0x190);
    const int saves[7][2] = {{19, 0x1D0}, {20, 0x1C0}, {18, 0x1E0}, {16, 0x200}, {17, 0x1F0}, {21, 0x1B0}, {31, 0x1A0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { return call(rdram, ctx, runtime, fn, {}); };
    const auto args = [&](std::initializer_list<uint32_t> v) {
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kStream = 0x6C3BC0u, kIndex = 0x317238u, kSprintf = 0x313F10u, kUpper = 0x6B11D1u;

    args({path, 0x3Au});
    uint32_t colon = callAt(kIndex); // index(path, ':')
    if (colon != 0)
    {
        const uint32_t devLen = colon - path;
        args({device, path, devLen});
        ++colon; // the name
        callAt(0x312FA8u); // strncpy
        g.st8(device + devLen, 0u);
        args({device, 0x697E78u});
        if (callAt(0x31287Cu) == 0) // strcmp: the disc
        {
            setReg(ctx, 4, colon);
            const uint32_t len = callAt(0x312AE0u); // strlen
            g.st32(kStream, 1u);
            if (static_cast<int32_t>(len) > 0)
                for (uint32_t p = colon, left = len; left != 0; --left, ++p)
                {
                    if (static_cast<int8_t>(g.ld8(p)) == '/')
                        g.st8(p, '\\');
                    const int32_t c = static_cast<int8_t>(g.ld8(p));
                    const bool lower = (g.ld8(kUpper + static_cast<uint32_t>(c)) & 2u) != 0;
                    g.st8(p, static_cast<uint8_t>(lower ? c - 0x20 : c));
                }
            args({path, 0x3Bu});
            const uint32_t version = callAt(kIndex) != 0 ? 0x697E80u : 0x697E88u;
            args({full, 0x697E90u, colon, version});
            callAt(kSprintf);
        }
        else
        {
            g.st32(kStream, 0u);
            args({full, 0x697E98u, device, colon});
            callAt(kSprintf);
        }
    }
    else // no device: the default one
    {
        g.st32(device, g.ld32(0x697EA0u));
        g.st16(device + 4u, g.ld16(0x697EA4u));
        g.st32(kStream, 0u);
        args({full, 0x697E98u, device, path});
        callAt(kSprintf);
    }

    if (g.ld32(kStream) != 0) // from the disc
    {
        setReg(ctx, 4, 0x28010u);
        const uint32_t buffer = callAt(0x3266B0u); // Query324BB8Small
        g.st32(kStream + 0x2Cu, buffer);
        args({0x50u, 5u, ((buffer + 0xFu) >> 4) << 4});
        callAt(0x296E88u); // SifRpcRequest5
        setReg(ctx, 4, 0u);
        callAt(0x296AD8u);
        args({kStream + 8u, full});
        if (callAt(0x2961F8u) == 0) // Call295EF8NoFlags
        {
            setReg(ctx, 4, g.ld32(kStream + 0x2Cu));
            callAt(0x326798u); // Forward326798To326720
            return finish(0u);
        }
        g.st8(request, 0u);
        g.st32(kStream + 4u, g.ld32(kStream + 0xCu));
        g.st8(request + 1u, 0u);
        g.st8(request + 2u, 0u);
        if (offset != 0)
            g.st32(kStream + 8u, g.ld32(kStream + 8u) + static_cast<uint32_t>(static_cast<int64_t>(offset << 21) >> 32));
        args({g.ld32(kStream + 8u), request});
        callAt(0x296EB8u); // SifRpcRequest1
        return finish(1u);
    }

    args({full, 0x8001u});
    g.st32(kStream + 0x30u, callAt(0x3257D8u)); // sceOpen
    do
    {
        args({g.ld32(kStream + 0x30u), 1u, status});
        callAt(0x326090u); // sceIoctl
    } while (g.ld32(status) == 1u);
    args({full, stat});
    if (callAt(0x326448u) == 0) // sceStdioGetstat
        g.st32(kStream + 4u, g.ld32(stat + 8u));
    setReg(ctx, 4, g.ld32(kStream + 0x30u));
    setReg64(ctx, 5, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(offset))));
    setReg(ctx, 6, 0u);
    callAt(0x325BE0u); // sceLseek
    g.st32(0x338A18u, 0u);
    finish(1u);
}

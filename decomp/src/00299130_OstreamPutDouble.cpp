// 0x299130 OstreamPutDouble(stream, value) (C++ library): ostream::operator<<(double): nothing for a stream in a bad
// state; else the tied ostream (ios +4) is flushed (0x299680) and the number is formatted by 0x29E908(value,
// streambuf, conversion, width, precision, flags, sign, fill): 'f' for fixed (flags 0x1800 = 0x1000), 'e' for
// scientific (0x800), else 'g', upper case with flag 0x200 (not 'f'); precision +0x1C, 6 when not above 0 unless
// fixed; '+' with showpos (0x400); the width (+8) is used up. A failure sets badbit|failbit (6). Flushes the stream
// (0x299960) with unitbuf or stdio (flags 0x6000); returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299130, OstreamPutDouble, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t stream = arg(ctx, 0);
    const uint64_t value = reg64(ctx, 5); // the double's bits
    uint32_t ios = g.ld32(stream);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, stream);
    const uint32_t tie = g.ld32(ios + 4u);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u, {tie});
    ios = g.ld32(stream);
    const uint64_t flags = g.ld64(ios + 0x10u);
    uint32_t conversion;
    switch (flags & 0x1800u)
    {
    case 0x1000u: conversion = 'f'; break;
    case 0x800u: conversion = (flags & 0x200u) ? 'E' : 'e'; break;
    default: conversion = (flags & 0x200u) ? 'G' : 'g'; break;
    }
    int32_t precision = static_cast<int32_t>(g.ld32(ios + 0x1Cu));
    const uint64_t flagsNow = g.ld64(ios + 0x10u);
    if (precision <= 0 && (flagsNow & 0x1000u) == 0)
        precision = 6;
    const uint32_t width = g.ld32(ios + 8u);
    const uint32_t sign = (flagsNow & 0x400u) ? '+' : 0u;
    const int32_t fill = static_cast<int16_t>(g.ld16(ios + 0x18u));
    g.st32(ios + 8u, 0);
    setReg64(ctx, 4, value);
    setReg(ctx, 5, g.ld32(ios));
    setReg(ctx, 6, conversion);
    setReg(ctx, 7, width);
    setReg(ctx, 8, static_cast<uint32_t>(precision));
    setReg(ctx, 9, static_cast<uint32_t>(flagsNow));
    setReg(ctx, 10, sign);
    setReg(ctx, 11, static_cast<uint32_t>(fill));
    call(rdram, ctx, runtime, 0x29E908u);
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        const uint32_t now = g.ld32(stream);
        g.st8(now + 0x1Au, static_cast<uint8_t>(g.ld8(now + 0x1Au) | 6u));
    }
    if (g.ld64(g.ld32(stream) + 0x10u) & 0x6000u)
        call(rdram, ctx, runtime, 0x299960u, {stream});
    return ret(ctx, stream);
}

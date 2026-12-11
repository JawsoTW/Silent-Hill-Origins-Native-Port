// 0x1FA240 ReadCieAugmentation(fde, info): reads the start of an exception-frame CIE for the unwinder. The CIE is at
// fde - fde[1]; its augmentation string at +0xD goes in info[0]. Strings other than 0x6A2D30 and 0x6A2D38 that do not
// start with 'z' are not understood: 0. Otherwise after the string comes, for 0x6A2D38 only, a 4-byte word
// (info[1], else 0), then the code alignment (ReadVarint, info[2]), the data alignment (ReadSVarint, info[3]) and
// the return-address column byte (info[4]); a 'z' string then has an augmentation length (ReadVarint) to skip.
// Returns where the CIE's data goes on.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FA240, ReadCieAugmentation, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fde = arg(ctx, 0), info = arg(ctx, 1);
    constexpr uint32_t kPlain = 0x6A2D30u, kWithWord = 0x6A2D38u;
    Frame frame(ctx, 0x50);
    // the game's own frame holds what its prologue saved (callees are handed pointers into it)
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 18));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 16));
    const auto strcmp = [&](uint32_t a, uint32_t b) { return call(rdram, ctx, runtime, 0x31287Cu, {a, b}); };

    const uint32_t augmentation = fde - g.ld32(fde + 4u) + 0xDu;
    g.st32(info, augmentation);
    if (strcmp(augmentation, kPlain) != 0 && strcmp(g.ld32(info), kWithWord) != 0 &&
        static_cast<int8_t>(g.ld8(g.ld32(info))) != 'z')
        return ret(ctx, 0);
    const uint32_t end = g.ld32(info) + call(rdram, ctx, runtime, 0x312AE0u, {g.ld32(info)}); // strlen
    uint32_t at = end + 1u;
    if (strcmp(g.ld32(info), kWithWord) == 0)
    {
        at = end + 5u;
        g.st32(info + 4u, g.ldu32(end + 1u));
    }
    else
        g.st32(info + 4u, 0);
    at = call(rdram, ctx, runtime, 0x1F9B48u, {at, info + 8u}); // ReadVarint
    at = call(rdram, ctx, runtime, 0x1F9B90u, {at, info + 0xCu}); // ReadSVarint
    g.st32(info + 0x10u, g.ld8(at));
    ++at;
    if (static_cast<int8_t>(g.ld8(g.ld32(info))) == 'z')
    {
        const uint32_t lengthWord = frame.at(0);
        at = call(rdram, ctx, runtime, 0x1F9B48u, {at, lengthWord}); // ReadVarint
        at += g.ld32(lengthWord);
    }
    ret(ctx, at);
}

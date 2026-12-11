// 0x1F3310 LoadDebugConfig(): reads a text config through the archive handle at 0x33EAD4: 0x205E08(handle, 0, 0, 1)
// checks it, 0x2053E8(handle, &size, 1) loads it (size at sp+0x11F0, the text NUL-terminated) and a tokenizer at sp
// is opened on it (0x1977A8(tok, text, 1, 1)). Until the tokenizer's end flag (+0xDEC) is 1, the next token is
// matched by 0x197CB0(tok, keyword, value buf sp+0xDF0, 0x400) against five keyword strings:
//   0x33EAD8: 0x33EAD0 = 0x206D58(value, 0);
//   0x33EADC: the value is looked up in the 7-entry table at 0x33EA34 (stride 0x14, 0x317258 compares); the first
//             time (0x33EAC0 clear) the index (7 when not found) goes to 0x33EAC4; 0x33EAC0 = 1 either way;
//   0x33EAE0: 0x1D2D68(value);
//   0x33EAE4: id = 0x1AED80(value), unless 0x32: 0x1B3868(id);
//   0x33EAE8: id = 0x1AED80(value), unless 0x32: 0x1B3878(id);
// then 0x1972E8(tok) steps on. At the end 0x2022E0(text) frees the text and 0x1977E0(tok, 2) closes the tokenizer.
// 0x12A0-byte frame: tokenizer at +0 (its end flag at +0xDEC), value at +0xDF0, size at +0x11F0, ra at +0x1200,
// fp at +0x1210, s7..s0 at +0x1220..+0x1290.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3310, LoadDebugConfig, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x12A0);
    const uint32_t tok = f.at(0), value = f.at(0xDF0), sizeAt = f.at(0x11F0);
    uint64_t s[18]; // s0-s7, then fp
    std::memcpy(s, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(s + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x1290u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x1298u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x1210u), s[16]);
    g.st64(f.at(0x1218u), s[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x1200u), ra);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], s, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], s + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        retVoid(ctx);
    };
    setReg(ctx, 16, 0x340000u);
    call(rdram, ctx, runtime, 0x205E08u, {g.ld32(0x33EAD4u), 0u, 0u, 1u});
    const bool ok = reg64(ctx, 2) != 0;
    setReg(ctx, 4, g.ld32(0x33EAD4u));
    if (!ok)
    {
        finish();
        return;
    }
    g.st32(sizeAt, 0);
    call(rdram, ctx, runtime, 0x2053E8u, {g.ld32(0x33EAD4u), sizeAt, 1u});
    const uint64_t text64 = reg64(ctx, 2);
    const uint32_t text = static_cast<uint32_t>(text64);
    setReg64(ctx, 19, text64);
    const uint32_t size = g.ld32(sizeAt);
    setReg(ctx, 2, size);
    if (text64 == 0)
    {
        finish();
        return;
    }
    g.st8(text + size, 0);
    setReg(ctx, 2, text + size);
    setReg64(ctx, 5, text64);
    setReg(ctx, 6, 1u);
    setReg(ctx, 7, 1u);
    call(rdram, ctx, runtime, 0x1977A8u, {tok});
    if (g.ld32(tok + 0xDECu) != 1u)
    {
        setReg(ctx, 17, value);
        setReg(ctx, 22, 0x33EA34u);
        setReg(ctx, 21, 1);
        setReg(ctx, 20, 0x32);
        setReg(ctx, 30, 0x340000u);
        setReg(ctx, 23, 0x340000u);
        const auto token = [&](uint32_t keyword) {
            call(rdram, ctx, runtime, 0x197CB0u, {tok, g.ld32(keyword), value, 0x400u});
            return reg64(ctx, 2) != 0;
        };
        do
        {
            if (token(0x33EAD8u))
            {
                call(rdram, ctx, runtime, 0x206D58u, {value, 0u});
                setReg(ctx, 3, 0x340000u);
                g.st32(0x33EAD0u, reg(ctx, 2));
            }
            else if (token(0x33EADCu))
            {
                setReg(ctx, 16, 0);
                setReg(ctx, 18, 0x340000u);
                int32_t i = 0;
                for (;; ++i)
                {
                    setReg(ctx, 16, static_cast<uint32_t>(i));
                    setReg(ctx, 2, i < 7 ? 1u : 0u);
                    if (i >= 7)
                        break;
                    setReg(ctx, 2, 0x14u);
                    const uint32_t entry = 0x33EA34u + static_cast<uint32_t>(i) * 0x14u;
                    setReg(ctx, 3, static_cast<uint32_t>(i) * 0x14u);
                    call(rdram, ctx, runtime, 0x317258u, {value, g.ld32(entry)});
                    if (reg64(ctx, 2) == 0)
                    {
                        const uint32_t seen = g.ld32(0x33EAC0u);
                        setReg(ctx, 2, seen);
                        if (seen == 0)
                            g.st32(0x33EAC4u, static_cast<uint32_t>(i));
                        setReg(ctx, 2, 0x340000u);
                        break;
                    }
                }
                g.st32(0x33EAC0u, 1u);
            }
            else if (token(0x33EAE0u))
            {
                setReg(ctx, 5, g.ld32(0x33EAE4u));
                call(rdram, ctx, runtime, 0x1D2D68u, {value});
            }
            else
            {
                setReg(ctx, 4, tok);
                setReg(ctx, 6, value);
                setReg(ctx, 7, 0x400u);
                call(rdram, ctx, runtime, 0x197CB0u, {tok, g.ld32(0x33EAE4u)});
                const bool four = reg64(ctx, 2) != 0;
                setReg(ctx, 5, g.ld32(0x33EAE8u));
                if (four)
                {
                    call(rdram, ctx, runtime, 0x1AED80u, {value});
                    const uint64_t id = reg64(ctx, 2);
                    if (id != 0x32u)
                        {
                        setReg64(ctx, 4, id);
                        call(rdram, ctx, runtime, 0x1B3868u);
                    }
                }
                else
                {
                    setReg(ctx, 4, tok);
                    setReg(ctx, 6, value);
                    setReg(ctx, 7, 0x400u);
                    call(rdram, ctx, runtime, 0x197CB0u);
                    if (reg64(ctx, 2) != 0)
                    {
                        call(rdram, ctx, runtime, 0x1AED80u, {value});
                        const uint64_t id = reg64(ctx, 2);
                        if (id != 0x32u)
                            {
                            setReg64(ctx, 4, id);
                            call(rdram, ctx, runtime, 0x1B3878u);
                        }
                    }
                }
            }
            call(rdram, ctx, runtime, 0x1972E8u, {tok});
            setReg(ctx, 2, 0x340000u);
        } while (g.ld32(tok + 0xDECu) != 1u);
    }
    else
        setReg(ctx, 2, 0x340000u);
    setReg64(ctx, 4, text64);
    call(rdram, ctx, runtime, 0x2022E0u);
    call(rdram, ctx, runtime, 0x1977E0u, {tok, 2u});
    finish();
}

// 0x2EA470 StreamRpcCallback(stream, command, value, value2, thread): the EE side of the streaming RPC, by command
// (0x12..0x47 through the jump table at 0x6AFE10, others ignored):
//   0x12 / 0x1A: gp-0x7368 = 0 / 1; 0x1B: gp-0x7370 = value, gp-0x736C = value2; 0x1C: stream +0x13A4 = value;
//   0x1D: gp-0x7364 = 0; 0x19: 0x2EBF98(word gp-0x7350, value);
//   0x1E / 0x24: the request at 0x70E680 / 0x70E6C0 = {itself, value}, flushed (0x321B90(r, r + 0x3F)) and sent as
//     command 0x20 / 0x26 (t2 = value, t3 = the request);
//   0x1F: with the request r at 0x70E680, when 0x2EB240(r +0x14, r +0x10, r +0x18) holds r +0x24 = 0x2ED948(r +0xC) and,
//     when that is set, r +0x20 = 0x2EDA08(it), otherwise 0x2EB5A0(r +0x18); flushed and answered with command 0x21
//     (0x40 bytes from r to r +4);
//   0x22: 0x2EB5A0(r +0x18), 0x2ED9B0(r +0x24), flushed, command 0x23 (t2 = r +4, t3 = r);
//   0x25 / 0x28: with r at 0x70E6C0, r +0x14 = 0x2EDB40 / 0x2EDB80(r +0x10), flushed, then command 0x27 (0x40 bytes
//     to r +4) / 0x29 (t2 = r +4, t3 = r);
//   0x3E: with r at 0x70E540, when r +4 is 5 its callback r +0x18 runs (r + 8, r +0x1C, r + 0x20, 0); flushed (0x80
//     bytes) and sent back as command 0x3F to gp-0x7378 (t1 = thread);
//   the odd commands from 0x2B: *value = value2 when value is set, and 0x321250(thread) when thread is above 0.
// Each command goes out with RwaRPCTransfer 0x2E8E00. Returns what the last call returned, otherwise 0x6AFE10 (0 for a
// command out of range). 0x40-byte frame: ra +0, s2..s0 +0x10..+0x30. Reached only through a pointer; its funcs2 entry
// 0x2EA468 starts with two dead instructions of the function before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EA470, StreamRpcCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t stream = reg64(ctx, 4), value = reg64(ctx, 6), value2 = reg64(ctx, 7), thread = reg64(ctx, 8);
    const uint32_t command = reg(ctx, 5), gp = reg(ctx, 28);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[6]; // s0-s2
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x20u, saved[2]);
    g.st64(sp + 0x28u, saved[3]);
    g.st64(sp + 0x10u, saved[4]);
    g.st64(sp + 0x18u, saved[5]);
    g.st64(sp + 0x30u, saved[0]);
    g.st64(sp + 0x38u, saved[1]);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, value2);
    const uint32_t table = 0x6AFE10u, index = command - 0x12u;
    uint64_t result = 0;
    const auto flush = [&](uint32_t r, uint32_t last) {
        setReg(ctx, 4, r);
        setReg(ctx, 5, r + last);
        call(rdram, ctx, runtime, 0x321B90u);
    };
    const auto transfer = [&](uint64_t a0, uint64_t a1, uint32_t a2, uint32_t cmd, uint64_t t1, uint64_t t2,
                              uint64_t t3) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, cmd);
        setReg(ctx, 8, 0);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
        call(rdram, ctx, runtime, 0x2E8E00u);
        result = reg64(ctx, 2);
    };
    if (index < 0x36u)
    {
        const uint32_t target = g.ld32(table + index * 4u);
        setReg(ctx, 4, target);
        result = table;
        switch (target)
        {
        case 0x2EA4BCu:
            g.st32(gp - 0x7368u, 1);
            result = 1;
            break;
        case 0x2EA4CCu:
            g.st32(gp - 0x7368u, 0);
            break;
        case 0x2EA4D8u:
            g.st32(gp - 0x7370u, static_cast<uint32_t>(value));
            g.st32(gp - 0x736Cu, static_cast<uint32_t>(value2));
            break;
        case 0x2EA4E8u:
            g.st32(static_cast<uint32_t>(stream) + 0x13A4u, static_cast<uint32_t>(value));
            break;
        case 0x2EA4F0u:
            setReg(ctx, 4, g.ld32(gp - 0x7350u));
            setReg64(ctx, 5, value);
            call(rdram, ctx, runtime, 0x2EBF98u);
            result = reg64(ctx, 2);
            break;
        case 0x2EA504u:
            g.st32(gp - 0x7364u, 0);
            break;
        case 0x2EA510u:
        case 0x2EA5FCu:
        {
            const uint32_t r = target == 0x2EA510u ? 0x70E680u : 0x70E6C0u;
            g.st32(r, r);
            g.st32(r + 4u, static_cast<uint32_t>(value));
            flush(r, 0x3Fu);
            transfer(0, 0, 0, target == 0x2EA510u ? 0x20u : 0x26u, 0, value, r);
            break;
        }
        case 0x2EA548u:
        {
            const uint32_t r = 0x70E680u;
            const uint32_t reply = g.ld32(r + 4u);
            setReg(ctx, 4, g.ld32(r + 0x14u));
            setReg(ctx, 5, g.ld32(r + 0x10u));
            setReg(ctx, 6, r + 0x18u);
            call(rdram, ctx, runtime, 0x2EB240u);
            if (reg64(ctx, 2) != 0)
            {
                setReg(ctx, 4, g.ld32(r + 0xCu));
                call(rdram, ctx, runtime, 0x2ED948u);
                const uint64_t buffer = reg64(ctx, 2);
                g.st32(r + 0x24u, static_cast<uint32_t>(buffer));
                if (buffer != 0)
                {
                    setReg64(ctx, 4, buffer);
                    call(rdram, ctx, runtime, 0x2EDA08u);
                    g.st32(r + 0x20u, reg(ctx, 2));
                }
                else
                {
                    // No buffer: give the stream slot back.
                    setReg(ctx, 4, r + 0x18u);
                    call(rdram, ctx, runtime, 0x2EB5A0u);
                }
            }
            flush(r, 0x3Fu);
            transfer(sext(reply), r, 0x40u, 0x21u, 0, sext(reply), r);
            break;
        }
        case 0x2EA5B8u:
        {
            const uint32_t r = 0x70E680u;
            const uint32_t reply = g.ld32(r + 4u);
            setReg(ctx, 4, r + 0x18u);
            call(rdram, ctx, runtime, 0x2EB5A0u);
            setReg(ctx, 4, g.ld32(r + 0x24u));
            call(rdram, ctx, runtime, 0x2ED9B0u);
            flush(r, 0x3Fu);
            transfer(0, 0, 0, 0x23u, 0, sext(reply), r);
            break;
        }
        case 0x2EA634u:
        case 0x2EA684u:
        {
            const uint32_t r = 0x70E6C0u;
            setReg(ctx, 4, g.ld32(r + 0x10u));
            const uint32_t reply = g.ld32(r + 4u);
            call(rdram, ctx, runtime, target == 0x2EA634u ? 0x2EDB40u : 0x2EDB80u);
            g.st32(r + 0x14u, reg(ctx, 2));
            flush(r, 0x3Fu);
            if (target == 0x2EA634u)
                transfer(sext(reply), r, 0x40u, 0x27u, 0, sext(reply), r);
            else
                transfer(0, 0, 0, 0x29u, 0, sext(reply), r);
            break;
        }
        case 0x2EA6D4u:
        {
            const uint32_t r = 0x70E540u;
            setReg(ctx, 4, 5);
            if (g.ld32(r + 4u) == 5u)
            {
                const uint32_t fn = g.ld32(r + 0x18u);
                setReg(ctx, 4, r + 8u);
                setReg(ctx, 5, g.ld32(r + 0x1Cu));
                setReg(ctx, 6, r + 0x20u);
                setReg(ctx, 7, 0);
                call(rdram, ctx, runtime, fn);
            }
            flush(r, 0x7Fu);
            transfer(sext(g.ld32(gp - 0x7378u)), r, 0x80u, 0x3Fu, thread, 0, 0);
            break;
        }
        case 0x2EA73Cu:
            if (value != 0)
                g.st32(static_cast<uint32_t>(value), static_cast<uint32_t>(value2));
            if (static_cast<int64_t>(thread) > 0)
            {
                setReg64(ctx, 4, thread);
                call(rdram, ctx, runtime, 0x321250u);
                result = reg64(ctx, 2);
            }
            break;
        default:
            break;
        }
    }
    setReg64(ctx, 2, result);
    saved[0] = g.ld64(sp + 0x30u);
    saved[1] = g.ld64(sp + 0x38u);
    saved[2] = g.ld64(sp + 0x20u);
    saved[3] = g.ld64(sp + 0x28u);
    saved[4] = g.ld64(sp + 0x10u);
    saved[5] = g.ld64(sp + 0x18u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}

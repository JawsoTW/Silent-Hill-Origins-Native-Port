// 0x325070 FileIoRpcDone (data) (the file I/O client's RPC end callback): the answer slot (data +0xC when 0x6875E0 is set,
// else 0; noted at 0x6875D8) is the 0x440-byte block at 0x72C740 + slot * 0x440, read uncached: result, command, buffer,
// size; a result of 0 or more copies size bytes from +0x10 to the buffer (memcpy 0x1D7F70); then by command (a jump
// table at 0x6B27B0): 2 copies the two partial-line pieces (+0x24 / +0x64, counts +0x14 / +0x18, to +0x1C / +0x20,
// cached and uncached), 11 the 0x144-byte stat (when the buffer's first word is above 0), 12 the 0x40-byte one, 23 /
// 25 / 26 up to 0x400 bytes from +0x1C; a result of 0 or more signals the caller (0x321350), a negative one frees that
// handle from the 32 open-file slots at 0x687558 (-1)
#include "decomp_d.h"

PS2X_DECOMP(0x325070, FileIoRpcDone, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t data = arg(ctx, 0);
    const uint32_t slot = g.ld32(0x6875E0u) != 0 ? g.ld32(data + 0xC) : 0;
    g.st32(0x6875D8u, slot);
    const uint32_t block = (0x72C740u + slot * 0x440) | 0x20000000u; // uncached
    const int32_t result = static_cast<int32_t>(g.ld32(block));
    const uint32_t command = g.ld32(block + 4), buffer = g.ld32(block + 8), size = g.ld32(block + 0xC);
    for (uint32_t i = 0; i < 0x10; i += 4)
        g.st32(frame.at(i), g.ld32(block + i));
    auto copyBytes = [&](uint32_t dst, uint32_t src, uint32_t n) {
        for (uint32_t i = 0; i < n; ++i)
            g.st8(dst + i, g.ld8(src + i));
    };
    auto ld64any = [&](uint32_t p) {
        uint64_t v = 0;
        for (uint32_t i = 0; i < 8; ++i)
            v |= static_cast<uint64_t>(g.ld8(p + i)) << (i * 8);
        return v;
    };
    if (result >= 0)
    {
        setReg(ctx, 7, size);
        jal(rdram, ctx, runtime, 0x1D7F70u, {buffer, block + 0x10, size});
    }
    switch (command)
    {
    case 2: // the bytes before and after the aligned part of a read
    {
        const uint32_t counts = block + 0x14;
        setReg(ctx, 7, counts);
        for (uint32_t k = 0; k < 2; ++k)
        {
            if (static_cast<int32_t>(g.ld32(counts + k * 4)) <= 0)
                continue;
            const uint32_t dst = g.ld32(counts + 8 + k * 4), uncached = dst | 0x20000000u, src = block + 0x24 + k * 0x40;
            uint32_t i = 0;
            do
            {
                const uint8_t b = g.ld8(src + i);
                g.st8(uncached + i, b);
                g.st8(dst + i, b);
                setReg(ctx, 5, uncached + i);
                ++i;
            } while (static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(counts + k * 4)));
            setReg(ctx, 6, i);
            setReg(ctx, 8, dst);
            setReg(ctx, 9, src);
            setReg(ctx, 10, uncached);
        }
        break;
    }
    case 11: // a 0x144-byte stat
        if (static_cast<int32_t>(g.ld32(buffer)) > 0)
        {
            const uint32_t dst = g.ld32(block + 0x14);
            g.st32(frame.at(0x10), dst);
            copyBytes(dst, block + 0x18, 0x144);
            setReg64(ctx, 5, ld64any(block + 0x148));
            setReg(ctx, 6, dst + 0x140);
            setReg(ctx, 8, g.ld32(block + 0x158));
        }
        break;
    case 12: // a 0x40-byte one
    {
        const uint32_t dst = g.ld32(block + 0x14);
        g.st32(frame.at(0x10), dst);
        copyBytes(dst, block + 0x18, 0x40);
        setReg64(ctx, 5, ld64any(block + 0x48));
        setReg64(ctx, 6, ld64any(block + 0x50));
        break;
    }
    case 23:
    case 25:
    case 26: // up to 0x400 bytes
    {
        const uint32_t dst = g.ld32(block + 0x14);
        uint32_t n = g.ld32(block + 0x18);
        g.st32(frame.at(0x10), dst);
        if (n > 0x400)
            n = 0x400;
        g.st32(frame.at(0x14), n);
        setReg(ctx, 7, dst);
        jal(rdram, ctx, runtime, 0x1D7F70u, {dst, block + 0x1C, n});
        break;
    }
    default:
        break;
    }
    setReg(ctx, 7, 0x680000u);
    if (result >= 0)
    {
        jal(rdram, ctx, runtime, 0x321350u, {static_cast<uint32_t>(result)});
        retVoid(ctx);
        return;
    }
    // a failed request: its handle's open-file slot is free again
    const uint32_t handle = static_cast<uint32_t>(-result);
    g.st32(frame.at(0), handle);
    if (g.ld32(0x687558u) == handle)
    {
        g.st32(0x687558u, 0xFFFFFFFFu);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    for (uint32_t i = 1; i < 0x20; ++i)
        if (g.ld32(0x687558u + i * 4) == handle)
        {
            g.st32(0x687558u + i * 4, 0xFFFFFFFFu);
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    ret(ctx, 0x687558u);
}

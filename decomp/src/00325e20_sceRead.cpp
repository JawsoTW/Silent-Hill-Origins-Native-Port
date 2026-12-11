// 0x325E20 sceRead (fd, buf, size) (the file I/O client, call 2): as sceLseek (0x325BE0) with lock 2, the request's buffer and
// size, the entry index at +0x1C and name 0x6B2878; the buffer's cache lines are written back first (0x3242E0(buf,
// size)) unless the file was opened uncached (0x20000000), then the request's (0x3242E0(0x72BAC0, 0x20)); RPC 0x20 bytes;
// returns 0 (no-wait) or the count the server wrote
#include "decomp_d.h"

PS2X_DECOMP(0x325E20, sceRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t buf = arg(ctx, 1), size = arg(ctx, 2);
    const uint32_t request = 0x72BAC0u, reply = 0x72C700u;
    const uint32_t file = jal(rdram, ctx, runtime, 0x325000u);
    const uint64_t found = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x325480u, {2});
    uint32_t mode = 0;
    if (g.ld32(0x6875DCu) == 0 || found == 0 || (mode = g.ld32(file + 4)) == 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF7u); // -9: a bad file
        return;
    }
    g.st32(request + 0xC, g.ld32(file));
    g.st32(request + 0x1C, static_cast<uint32_t>(static_cast<int32_t>(file - 0x72CFC0u) >> 4));
    g.st32(request + 0x10, buf);
    g.st32(request + 0x14, size);
    g.st32(frame.at(0x14), 1);
    g.st32(frame.at(0x24), 0x6B2878u);
    g.st32(frame.at(0x18), 0);
    const uint32_t nowait = mode & 0x8000;
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0x10), 1});
    g.st32(request + 8, 4);
    g.st32(request + 4, frame.at(0x30));
    g.st32(request, sema);
    if (nowait != 0)
    {
        // a request that is not waited for: its semaphore goes into a free slot of the table at 0x687558 (negated in the request)
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875ECu)});
        const uint32_t table = 0x687558u;
        if (g.ld32(table) == 0xFFFFFFFFu)
        {
            const uint32_t v = g.ld32(request);
            g.st32(table, v);
            g.st32(request, 0u - v);
        }
        else
            for (uint32_t i = 1; i < 0x20; ++i)
                if (g.ld32(table + i * 4) == 0xFFFFFFFFu)
                {
                    const uint32_t v = g.ld32(request);
                    g.st32(table + i * 4, v);
                    g.st32(request, 0u - v);
                    break;
                }
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875ECu)});
    }
    if ((mode & 0x20000000u) == 0)
        jal(rdram, ctx, runtime, 0x3242E0u, {buf, size});
    jal(rdram, ctx, runtime, 0x3242E0u, {request, 0x20});
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), nowait);
    setReg(ctx, 8, 0x20);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 2, 0, request});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF5u); // -11
        return;
    }
    const uint32_t answer = g.ld32(reply | 0x20000000u); // read uncached
    jal(rdram, ctx, runtime, 0x3254B0u);
    if (answer == 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    if (nowait != 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {sema});
    jal(rdram, ctx, runtime, 0x321330u, {sema});
    ret(ctx, g.ld32(frame.at(0x30)));
}

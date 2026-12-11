// 0x3257D8 sceOpen (name, flags, mode, ...) (the file I/O client, call 0): the variable arguments are kept on the stack (+0x120..);
// under the RPC lock (0x325480(0) / 0x3254B0(); the client set up first by 0x325508 when 0x6875DC is 0): 0xFFFEFFFC when
// 0x325710() says the client is busy, -19 when no file entry is free (0x324E88); the name (up to 0x400 bytes, cut at
// 0x3FF) goes to 0x72BAD4, flags without bit 31, mode and the entry index to the request at 0x72BAC0 with a semaphore
// (0x321320, name 0x6B2830); RPC 0x324F10 (0x418 bytes, answer at 0x72C700): -11 when it fails or the answer word is 0;
// then it waits (0x321360); a negative handle frees the entry (+4 = 0, under the semaphore at 0x6875E8) and is returned;
// else the entry gets the handle (+0) and the flags (+4 |= flags) and its index is returned
#include "decomp_d.h"

PS2X_DECOMP(0x3257D8, sceOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x150);
    const uint32_t name = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    for (int i = 0; i < 6; ++i)
        g.st64(frame.at(0x120 + i * 8), reg64(ctx, 6 + i)); // a2, a3, t0..t3: the variable arguments
    const uint32_t request = 0x72BAC0u, reply = 0x72C700u, fileLock = 0x6875E8u;
    jal(rdram, ctx, runtime, 0x325480u, {0});
    if (g.ld32(0x6875DCu) == 0)
        jal(rdram, ctx, runtime, 0x325508u);
    jal(rdram, ctx, runtime, 0x325710u);
    if (reg64(ctx, 2) != 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFEFFFCu);
        return;
    }
    const uint32_t file = jal(rdram, ctx, runtime, 0x324E88u);
    if (reg64(ctx, 2) == 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFEDu); // -19: no free file entry
        return;
    }
    const uint32_t mode = g.ld32(frame.at(0x120));
    uint32_t n = 0;
    uint8_t c = g.ld8(name);
    g.st8(request + 0x14, c);
    if (c != 0)
        for (n = 1; n < 0x400; ++n)
        {
            c = g.ld8(name + n);
            g.st8(request + 0x14 + n, c);
            if (c == 0)
                break;
        }
    if (n == 0x400)
        g.st8(request + 0x413, 0);
    const uint32_t index = static_cast<uint32_t>(static_cast<int32_t>(file - 0x72CFC0u) >> 4);
    g.st32(request + 0xC, static_cast<uint32_t>(flags) & 0x7FFFFFFFu);
    g.st32(request + 0x10, mode);
    g.st32(frame.at(0x14), 1);
    g.st32(frame.at(0x24), 0x6B2830u);
    g.st32(request + 0x414, index);
    g.st32(frame.at(0x18), 0);
    setReg(ctx, 6, n);
    setReg(ctx, 7, 0x730000u);
    setReg(ctx, 8, mode);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0x10), 0x6B2830u});
    g.st32(request + 4, frame.at(0x30));
    g.st32(request, sema);
    g.st32(request + 8, 4);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, 0x418);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 0, 0, request});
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
    jal(rdram, ctx, runtime, 0x321360u, {sema});
    jal(rdram, ctx, runtime, 0x321330u, {sema});
    if (static_cast<int32_t>(g.ld32(frame.at(0x30))) < 0)
    {
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(fileLock)});
        g.st32(file + 4, 0);
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(fileLock)});
        ret(ctx, g.ld32(frame.at(0x30)));
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(fileLock)});
    const uint32_t opened = g.ld32(file + 4) | static_cast<uint32_t>(flags);
    const uint32_t handle = g.ld32(frame.at(0x30));
    const uint32_t unlockWith = g.ld32(fileLock);
    g.st32(file + 4, opened);
    g.st32(file, handle);
    jal(rdram, ctx, runtime, 0x321340u, {unlockWith});
    ret(ctx, index);
}

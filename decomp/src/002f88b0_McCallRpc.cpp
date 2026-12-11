// 0x2F88B0 McCallRpc (nowait, cmd, ...) (the memory card client): the request block 0x727C00 points at itself and gets the six
// argument words (+4..); a waited call (nowait 0) runs with the client's gp (0x68666C) when 0x686668 is set; commands
// 0x8160 / 0x8170 first swap in a new callback and data (0x686680.. / 0x686684.. / 0x686688.., with the caller's gp) and
// return the old callback; RPC 0x324BB8 (client 0x727C40): 0x8130 / 0x81A0 / 0x81B0 send cmd | arg 0 with 0x40 bytes,
// 0x8140 sends arg 1 | 0x8140 with 0x40 bytes and returns 0; 0x81C0 / 0x81D0 send a list (count arg 1, 16-bit into the
// list's +2; 0x81D0 also +4 = arg 4) and answer into arg 2 (or the stack); 0x9000-0x90F0 send arg 0 / arg 1 sizes, others
// 0x40 bytes; returns the answer word
#include "decomp_d.h"

PS2X_DECOMP(0x2F88B0, McCallRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x100);
    const uint64_t nowait = reg64(ctx, 4);
    for (int i = 0; i < 7; ++i)
        g.st64(frame.at(0xC8 + i * 8), reg64(ctx, 5 + i)); // a1..t3: cmd and the variable arguments
    const uint32_t block = 0x727C00u, client = 0x727C40u;
    const uint32_t cmd = g.ld32(frame.at(0xC8));
    g.st32(block, block);
    for (uint32_t i = 0; i < 6; ++i)
        g.st32(block + 4 + i * 4, g.ld32(frame.at(0xD0 + i * 8)));
    setReg(ctx, 3, frame.at(0x100));
    setReg(ctx, 5, 0xFFFFFFFFu);
    setReg(ctx, 6, block + 0x1C); // left from the copy loop
    uint32_t wait = 0, useGp = 0;
    if (nowait == 0)
    {
        wait = 1;
        useGp = g.ld32(0x686668u);
    }
    uint32_t old = 0;
    const uint32_t gp = reg(ctx, 28);
    if (cmd == 0x8160)
    {
        const uint32_t data = g.ld32(block + 0xC);
        if (g.ld32(block + 4) == 0)
        {
            old = g.ld32(0x686680u);
            g.st32(0x686680u, g.ld32(block + 8));
            g.st32(0x68668Cu, data);
            g.st32(0x686698u, gp);
        }
        else
        {
            old = g.ld32(0x686684u);
            g.st32(0x686684u, g.ld32(block + 8));
            g.st32(0x686690u, data);
            g.st32(0x68669Cu, gp);
        }
    }
    else if (cmd == 0x8170)
    {
        const uint32_t data = g.ld32(block + 8), fn = g.ld32(block + 4);
        old = g.ld32(0x686688u);
        g.st32(0x686688u, fn);
        g.st32(0x686694u, data);
        g.st32(0x6866A0u, gp);
    }
    g.st32(frame.at(0x10), 0);
    uint64_t savedGp = 0;
    auto enter = [&]() {
        if (useGp != 0)
        {
            savedGp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(0x68666Cu));
        }
    };
    auto leave = [&]() {
        if (useGp != 0)
            setReg64(ctx, 28, savedGp);
    };
    auto call = [&](uint32_t fno, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t stack) {
        g.st32(frame.at(0), stack);
        setReg(ctx, 8, t0);
        setReg(ctx, 9, t1);
        setReg(ctx, 10, t2);
        setReg(ctx, 11, useGp);
        jal(rdram, ctx, runtime, 0x324BB8u, {client, fno, wait, a3});
    };
    if (cmd == 0x8130 || cmd == 0x81A0 || cmd == 0x81B0)
    {
        enter();
        call(cmd | g.ld32(block + 4), g.ld32(block + 8), 0x40, block, 0x40, g.ld32(block));
        leave();
        g.st32(frame.at(0x10), g.ld32(block));
    }
    else if (cmd == 0x8140)
    {
        enter();
        const uint32_t data = g.ld32(block + 8);
        call(g.ld32(block + 4) | 0x8140, block, 0x40, data, 0x40, data);
        leave();
    }
    else if (cmd == 0x81C0 || cmd == 0x81D0)
    {
        const uint32_t list = g.ld32(block + 4);
        g.st16(list + 2, g.ld16(block + 8));
        if (cmd == 0x81D0)
            g.st32(list + 4, g.ld32(block + 0x14));
        uint32_t recv = g.ld32(block + 0xC), recvSize = g.ld32(block + 0x10);
        if (recv == 0)
        {
            recv = frame.at(0x10);
            recvSize = 4;
        }
        enter();
        call(cmd, g.ld32(block + 4), (g.ld32(block + 8) + 1) << 3, recv, recvSize, block);
        leave();
        const uint32_t answerAt = g.ld32(block + 0xC);
        if (answerAt != 0)
            g.st32(frame.at(0x10), g.ld32(answerAt));
    }
    else
    {
        enter();
        if (cmd - 0x9000u < 0xF1)
            call(cmd, g.ld32(block + 4), g.ld32(block + 8), block, 0x10, block);
        else
            call(cmd, block, 0x40, block, 0x10, block);
        leave();
        g.st32(frame.at(0x10), g.ld32(block));
    }
    if (cmd == 0x8160 || cmd == 0x8170)
        g.st32(frame.at(0x10), old);
    ret(ctx, g.ld32(frame.at(0x10)));
}

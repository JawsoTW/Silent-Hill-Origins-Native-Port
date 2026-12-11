// 0x3249D8 SifBindRpc (client, id, mode): clears client->+0x10 and +0x24; takes a request slot (0x324558(0x72BA40), -1 without one): client->+0
// = slot, +4 = the slot's +0x18; the slot gets +0x20 = id, +0x14 = itself, +0x1C = client; sends it (0x324118(0x80000009, slot,
// 0x40, 0, 0, 0), -2 when that fails, with the slot freed by 0x324600); with mode bit 0 (no wait) client->+8 = -1 and 0;
// else a semaphore (CreateSema 0x321320, init 0, max 1, option 0x6B2768; -3 when it fails) in client->+8 is waited on
// (0x321360) before it is deleted (0x321330); 0
#include "decomp_d.h"

PS2X_DECOMP(0x3249D8, SifBindRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t client = arg(ctx, 0), id = arg(ctx, 1), mode = arg(ctx, 2);
    g.st32(client + 0x10, 0);
    g.st32(client + 0x24, 0);
    jal(rdram, ctx, runtime, 0x324558u, {0x72BA40u});
    const uint32_t slot = reg(ctx, 2);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(client, slot);
    g.st32(client + 4, g.ld32(slot + 0x18));
    g.st32(slot + 0x20, id);
    g.st32(slot + 0x14, slot);
    g.st32(slot + 0x1C, client);
    auto send = [&]()
    {
        setReg(ctx, 8, 0);
        setReg(ctx, 9, 0);
        jal(rdram, ctx, runtime, 0x324118u, {0x80000009u, slot, 0x40u, 0u});
        return reg64(ctx, 2) != 0;
    };
    if (mode & 1)
    {
        g.st32(client + 8, 0xFFFFFFFFu);
        if (!send())
        {
            jal(rdram, ctx, runtime, 0x324600u, {slot});
            ret(ctx, 0xFFFFFFFEu);
            return;
        }
        ret(ctx, 0);
        return;
    }
    const uint32_t param = frame.at(0);
    g.st32(param + 4, 1);
    g.st32(param + 0x14, 0x6B2768u);
    g.st32(param + 8, 0);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {param});
    g.st32(client + 8, sema);
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(sema) < 0)
    {
        jal(rdram, ctx, runtime, 0x324600u, {slot});
        ret(ctx, 0xFFFFFFFDu);
        return;
    }
    if (!send())
    {
        jal(rdram, ctx, runtime, 0x324600u, {slot});
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(client + 8)});
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(client + 8)});
    jal(rdram, ctx, runtime, 0x321330u, {g.ld32(client + 8)});
    ret(ctx, 0);
}

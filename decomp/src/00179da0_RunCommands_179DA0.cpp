// 0x179DA0 RunCommands_179DA0(obj): runs the queued commands in the list at obj+0x14 (count, head, tail; nodes {next,
// prev, kind, +0xC / +0x10 buffers}) by kind (jump table 0x696E40): 0 func_17AA98, 1 PlayCue_17B3D8, 2
// CallStrncpyThenDoNothingWithFrame_17B488, 3 HandleMessage_17B4C8, 4 ResetFieldC_17B550, 5 StopChain_17B320, 6
// Unload_17A940, 8 SpawnFromMessage_17B580, 9 func_17B5F0, 10 Call1EFF88ReturnTrue_17B7C0, 11 ShutDownSystems_17B6C0,
// 12 StartFade_17A6F8, 13 Start_17A7E8, 14 ResetScene_17B700, 15 StepFade_17B7E0, 16 StopGlobalSound_17B888, 17
// CallReturn1_17B8D0 (obj, node); kind 7 and others count as not done. A done command is unlinked and deleted with its
// buffers (OperatorDelete (0x2022E0)); the first one not done stops the run. When the queue ends up empty it calls
// SetGlobal338B30_192468 (0x192468)(1) and returns its answer, else returns the count (0 for an empty queue).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179DA0, RunCommands_179DA0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    static const uint32_t kRun[18] = {0x17AA98u, 0x17B3D8u, 0x17B488u, 0x17B4C8u, 0x17B550u, 0x17B320u,
                                      0x17A940u, 0,         0x17B580u, 0x17B5F0u, 0x17B7C0u, 0x17B6C0u,
                                      0x17A6F8u, 0x17A7E8u, 0x17B700u, 0x17B7E0u, 0x17B888u, 0x17B8D0u};
    const uint32_t list = obj + 0x14;
    if (g.ld32(list) == 0)
        return ret(ctx, 0);
    uint32_t node = g.ld32(list + 4);
    while (node != 0)
    {
        const uint32_t next = g.ld32(node);
        const uint32_t kind = g.ld32(node + 8);
        const bool done = kind < 18 && kRun[kind] != 0 && call(rdram, ctx, runtime, kRun[kind], {obj, node}) != 0;
        if (!done)
            break;
        // unlink the node
        const uint32_t prev = g.ld32(node + 4);
        g.st32(prev == 0 ? list + 4 : prev, g.ld32(node));
        const uint32_t next2 = g.ld32(node);
        g.st32(next2 == 0 ? list + 8 : next2 + 4, g.ld32(node + 4));
        g.st32(list, g.ld32(list) - 1);
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0xC)});
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(node + 0x10)});
        call(rdram, ctx, runtime, 0x2022E0u, {node});
        node = next;
    }
    const uint32_t count = g.ld32(list);
    if (count != 0)
        return ret(ctx, count);
    (static_cast<void>(call(rdram, ctx, runtime, 0x192468u, {1})), retVoid(ctx));
}

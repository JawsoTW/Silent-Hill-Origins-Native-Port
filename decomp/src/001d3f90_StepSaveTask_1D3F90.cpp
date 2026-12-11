// 0x1D3F90 StepSaveTask(task): one step of a save task, only while task+0 is clear. It polls the card
// (Call2F1AA0On(&result, &detail)). Nothing yet (0): DoNothing_1D64B8(task, result). Done (1): StepSaveMenu_1D5280.
// Failed (-1): with task+0x90 at 0 it runs the event script (StepEventScript_1D40E0(task, result, detail)); at 1 it
// sets the word at 0x339B88 to 1, calls the task's method +0x90 (task+8 table) with 0x6A10A0 and asks the card
// for its state (GetOrCreate2F0F60 on the card at 0x6F8800 and 0x6F8808): state 0x2F posts a request
// (PostRequest3(card, result)) and task+0x90 becomes 2, any other state goes on to StepSaveMenu_1D5280.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D3F90, StepSaveTask, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t task = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    std::memcpy(mem(rdram, frame.at(0x30u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    setReg(ctx, 16, task);
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const uint32_t sp = frame.at(0u);
    const auto onResult = [&](uint32_t fn) {
        setReg(ctx, 4, task);
        setReg(ctx, 5, g.ld32(sp));
        callAt(fn);
    };

    const auto body = [&]() {
        setReg(ctx, 2, g.ld32(task));
        if (g.ld32(task) != 0)
            return;
        setReg(ctx, 4, sp);
        setReg(ctx, 5, sp + 4u);
        callAt(0x2F1B48u); // Call2F1AA0On(&result, &detail)
        // the answer is tested on the whole 64-bit register (bgtz / beq with -1), as on the EE
        const int64_t state = static_cast<int64_t>(reg64(ctx, 2));
        setReg64(ctx, 6, static_cast<uint64_t>(state));
        if (state == 0)
        {
            setReg(ctx, 6, g.ld32(sp + 4u));
            onResult(0x1D64B8u); // DoNothing_1D64B8(task, result)
            return;
        }
        setReg(ctx, 2, 1u);
        if (state > 0)
        {
            if (state == 1)
            {
                setReg(ctx, 6, g.ld32(sp + 4u));
                onResult(0x1D5280u); // StepSaveMenu_1D5280(task, result)
            }
            return;
        }
        setReg(ctx, 2, 0xFFFFFFFFu);
        if (state != -1)
            return;
        const uint32_t phase = g.ld32(task + 0x90u);
        setReg(ctx, 3, phase);
        setReg(ctx, 2, 1u);
        if (phase == 1u)
        {
            setReg(ctx, 2, 0x340000u);
            g.st32(0x339B88u, 1u);
            const uint32_t vt = g.ld32(task + 8u);
            setReg(ctx, 3, vt);
            setReg(ctx, 5, 0x6A10A0u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, 0u);
            setReg(ctx, 8, 0u);
            setReg(ctx, 9, 0u);
            setReg(ctx, 17, 0x700000u);
            setReg(ctx, 2, g.ld32(vt + 0x94u));
            setReg(ctx, 4, task + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 0x90u))));
            callAt(g.ld32(vt + 0x94u)); // task's method +0x90 (0x6A10A0)
            setReg(ctx, 4, g.ld32(0x6F8800u));
            setReg(ctx, 5, 0x6F8808u);
            const uint32_t cardState = callAt(0x2F1B98u); // GetOrCreate2F0F60(card, 0x6F8808)
            setReg64(ctx, 6, reg64(ctx, 2));
            setReg(ctx, 3, 0x2Fu);
            setReg(ctx, 2, cardState & 0xFFFFu);
            setReg(ctx, 5, g.ld32(sp));
            if ((cardState & 0xFFFFu) != 0x2Fu)
            {
                setReg(ctx, 4, task);
                callAt(0x1D5280u); // StepSaveMenu_1D5280(task, result)
                return;
            }
            setReg(ctx, 4, g.ld32(0x6F8800u));
            callAt(0x2F0E00u); // PostRequest3(card, result)
            setReg(ctx, 3, 2u);
            g.st32(task + 0x90u, 2u);
            return;
        }
        setReg(ctx, 2, static_cast<int32_t>(phase) < 2 ? 1u : 0u);
        if (static_cast<int32_t>(phase) >= 2 || phase != 0)
            return;
        setReg(ctx, 6, g.ld32(sp + 4u));
        onResult(0x1D40E0u); // StepEventScript_1D40E0(task, result, detail)
    };
    body();

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x30u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    retVoid(ctx); // v0 is whatever is left in it
}

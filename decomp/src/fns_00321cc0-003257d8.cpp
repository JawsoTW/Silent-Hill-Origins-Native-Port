// Hand-written game functions 0x321CC0 to 0x3257D8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x321CC0 InvalidateDCache
//   0x321D48 InterruptsMasked
//   0x321D58 DisableIntcSafe
//   0x321DC0 EnableIntcSafe
//   0x321E28 DisableDmacSafe
//   0x321E90 EnableDmacSafe
//   0x321EF8 TtyThreadLoop
//   0x321FD0 StartTtyThread
//   0x3220C0 iWakeupThreadDeferred
//   0x322160 DelayThread
//   0x322228 ResetAndStartThread
//   0x3223A0 SignalSemaAndEnable
//   0x3223C8 InitList729B00
//   0x3223F0 RingStep3223F0
//   0x322430 RingBufferPop
//   0x322470 TtyRequestDone
//   0x322608 TtyWrite
//   0x322780 TtyRead
//   0x322850 InitTtyRpc
//   0x322910 SioPutChar
//   0x322948 TtyPutChar
//   0x3229F8 PutCharCrLf
//   0x322A30 DoubleToIntRounded
//   0x322AC0 PrintScientific
//   0x322C98 FormatToCallback
//   0x3239B0 PutCharLimited
//   0x323A08 Call322948IfSet
//   0x323A30 Call3229F8IfSet
//   0x323A58 FormatAndCount
//   0x323AA8 FormatToCallback3239B0
//   0x323AF0 PrintfWith323A08
//   0x323B70 PrintfWith323A30
//   0x323BF0 StoreIntoTable
//   0x323C10 CopyField10To8
//   0x323C20 Table72A1C0
//   0x323C48 SifInitCmd
//   0x323EC8 StopTimerAlarm
//   0x323F00 SetGlobalPair72A02C
//   0x323F18 SetHandleEntry
//   0x323F90 ClearHandleEntry
//   0x323FE0 SendPacketDma
//   0x324118 Call323FE0Mode0
//   0x324158 Call323FE0Mode1
//   0x324198 SifCmdInterrupt
//   0x3242E0 SyncDCacheRange
//   0x32438C ReturnLoweringSp
//   0x324390 SifInitRpc
//   0x324530 Call323EC8AndClear7554
//   0x324558 AllocIdSlot
//   0x324600 ClearBit0Field10
//   0x324620 NextRingSlot
//   0x324650 GetEntry64
//   0x324690 FinishRpcRequest
//   0x324760 SendRpc8With
//   0x3247A0 SendRequestC
//   0x324878 FindById
//   0x3248C8 SendRpc8
//   0x324908 SendRequest9
//   0x3249D8 SifBindRpc
//   0x324B28 CopyRequestToSlot
//   0x324BB8 SifCallRpc
//   0x324DB8 OwnerMatches324DB8
//   0x324E10 CreateSemas75E8
//   0x324E88 ClaimSlot72CFC0
//   0x324F10 SifCallRpcRetry
//   0x325000 LockedEntry72CFC0
//   0x325070 FileIoRpcDone
//   0x325428 GetSemaphore75E4
//   0x325480 Call325428ThenSignal
//   0x3254B0 SignalSema6875E4
//   0x3254C0 CallHandlerThenEi
//   0x325508 InitFileIoRpc
//   0x325710 Tag4Differs72D1E8
//   0x3257A0 Reset72D1E8
//   0x3257D8 sceOpen

// ===== 0x321CC0 InvalidateDCache (was 00321cc0_InvalidateDCache.cpp) =====
// 0x321CC0 InvalidateDCache (start, end): 0x321C18 on the 64-byte aligned range with interrupts off (0x326E90; back on through a
// tail jump to 0x326EE0 when they were on)
#include "decomp_d.h"
namespace fn_00321cc0 {
PS2X_DECOMP(0x321CC0, InvalidateDCache, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t start = reg64(ctx, 4), end = reg64(ctx, 5); // kept whole in s2 / s1
    bool wasOn;
    {
        const Frame frame(ctx, 0x40);
        wasOn = (ctx->cop0_status & 0x10000u) != 0;
        if (wasOn)
            jal(rdram, ctx, runtime, 0x326E90u);
        setReg64(ctx, 5, end & ~0x3Full);
        setReg64(ctx, 4, start & ~0x3Full);
        jal(rdram, ctx, runtime, 0x321C18u);
    }
    if (wasOn)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
} // namespace fn_00321cc0

// ===== 0x321D48 InterruptsMasked (was 00321d48_InterruptsMasked.cpp) =====
// 0x321D48 InterruptsMasked (): 1 when Status.IE (bit 0) is clear (running in an interrupt handler), else 0
#include "decomp_d.h"
namespace fn_00321d48 {
PS2X_DECOMP(0x321D48, InterruptsMasked, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, (ctx->cop0_status ^ 1u) & 1u);
}
} // namespace fn_00321d48

// ===== 0x321D58 DisableIntcSafe (was 00321d58_DisableIntcSafe.cpp) =====
// 0x321D58 DisableIntcSafe (channel): DisableIntc (0x321070, syscall 0x15) with interrupts off (0x326E90 / 0x326EE0 when they were on); returns its result
#include "decomp_d.h"
namespace fn_00321d58 {
PS2X_DECOMP(0x321D58, DisableIntcSafe, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t channel = reg64(ctx, 4); // kept whole in s1
    const Frame frame(ctx, 0x30);
    const bool wasOn = (ctx->cop0_status & 0x10000u) != 0;
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326E90u);
    setReg64(ctx, 4, channel);
    jal(rdram, ctx, runtime, 0x321070u);
    const uint64_t result = reg64(ctx, 2);
    // sync
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00321d58

// ===== 0x321DC0 EnableIntcSafe (was 00321dc0_EnableIntcSafe.cpp) =====
// 0x321DC0 EnableIntcSafe (channel): EnableIntc (0x321060, syscall 0x14) with interrupts off (0x326E90 / 0x326EE0 when they were on); returns its result
#include "decomp_d.h"
namespace fn_00321dc0 {
PS2X_DECOMP(0x321DC0, EnableIntcSafe, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t channel = reg64(ctx, 4); // kept whole in s1
    const Frame frame(ctx, 0x30);
    const bool wasOn = (ctx->cop0_status & 0x10000u) != 0;
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326E90u);
    setReg64(ctx, 4, channel);
    jal(rdram, ctx, runtime, 0x321060u);
    const uint64_t result = reg64(ctx, 2);
    // sync
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00321dc0

// ===== 0x321E28 DisableDmacSafe (was 00321e28_DisableDmacSafe.cpp) =====
// 0x321E28 DisableDmacSafe (channel): DisableDmac (0x321090, syscall 0x17) with interrupts off (0x326E90 / 0x326EE0 when they were on); returns its result
#include "decomp_d.h"
namespace fn_00321e28 {
PS2X_DECOMP(0x321E28, DisableDmacSafe, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t channel = reg64(ctx, 4); // kept whole in s1
    const Frame frame(ctx, 0x30);
    const bool wasOn = (ctx->cop0_status & 0x10000u) != 0;
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326E90u);
    setReg64(ctx, 4, channel);
    jal(rdram, ctx, runtime, 0x321090u);
    const uint64_t result = reg64(ctx, 2);
    // sync
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00321e28

// ===== 0x321E90 EnableDmacSafe (was 00321e90_EnableDmacSafe.cpp) =====
// 0x321E90 EnableDmacSafe (channel): EnableDmac (0x321080, syscall 0x16) with interrupts off (0x326E90 / 0x326EE0 when they were on); returns its result
#include "decomp_d.h"
namespace fn_00321e90 {
PS2X_DECOMP(0x321E90, EnableDmacSafe, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t channel = reg64(ctx, 4); // kept whole in s1
    const Frame frame(ctx, 0x30);
    const bool wasOn = (ctx->cop0_status & 0x10000u) != 0;
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326E90u);
    setReg64(ctx, 4, channel);
    jal(rdram, ctx, runtime, 0x321080u);
    const uint64_t result = reg64(ctx, 2);
    // sync
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
} // namespace fn_00321e90

// ===== 0x321EF8 TtyThreadLoop (was 00321ef8_TtyThreadLoop.cpp) =====
// TESTED (first pass) in the never-return (jump-out) mode of kit decomp-0900 (JUMPOUT=1, JUMPOUT_NORET = the four
// handlers 0x321250 0x3211D0 0x321290 0x323B70): 4000 cases, 0 differ, compared at the first handler call. The
// ordinary kit cannot run it (endless loop). The saves and s-registers are mirrored because the frame is live there.
// 0x321EF8 TtyThreadLoop(ring): the TTY output thread. Each time the semaphore *0x7296C0 is signalled
// (WaitSema 0x321360), it takes the next entry of the ring: the counter at +0 (its low 9 bits are the index; it is
// stored back as index + 1), entries of two bytes at +8 (kind, then data). Kind 0 -> 0x321250(data), 1 ->
// 0x3211D0(data), 2 -> 0x321290(data), any other -> 0x323B70 (a0 = 0x6B24C0).
#include "ps2x_decomp.h"
namespace fn_00321ef8 {
PS2X_DECOMP(0x321EF8, TtyThreadLoop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t ring = arg(ctx, 0);
    const uint32_t kinds = ring + 8u, data = ring + 9u;
    constexpr uint32_t kSema = 0x7296C0u;
    // the game's saves (sd) and its s-registers, which are live while the loop runs
    for (auto [at, r] : {std::pair{0x10u, 17}, {0x60u, 22}, {0x50u, 21}, {0x40u, 20}, {0x30u, 19}, {0x20u, 18},
                         {0x0u, 16}, {0x70u, 31}})
        g.st64(frame.at(at), reg64(ctx, r));
    setReg(ctx, 17, ring);
    setReg(ctx, 22, 0x730000u);
    setReg(ctx, 21, 0x6B0000u);
    setReg(ctx, 20, 1);
    setReg(ctx, 19, 2);
    setReg(ctx, 18, kinds);
    setReg(ctx, 16, data);
    for (;;)
    {
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(kSema)}); // WaitSema
        const uint32_t index = g.ld32(ring) & 0x1FFu;
        g.st32(ring, index + 1u);
        const uint32_t at = index * 2u;
        const uint32_t kind = g.ld8(kinds + at);
        setReg(ctx, 2, kind); // v0, a1 (kind < 2) and a2 (the data's address) as the game leaves them
        setReg(ctx, 5, kind < 2 ? 1u : 0u);
        setReg(ctx, 6, data + at);
        switch (kind)
        {
        case 0: call(rdram, ctx, runtime, 0x321250u, {g.ld8(data + at)}); break;
        case 1: call(rdram, ctx, runtime, 0x3211D0u, {g.ld8(data + at)}); break;
        case 2: call(rdram, ctx, runtime, 0x321290u, {g.ld8(data + at)}); break;
        default: call(rdram, ctx, runtime, 0x323B70u, {0x6B24C0u}); break;
        }
    }
}
} // namespace fn_00321ef8

// ===== 0x321FD0 StartTtyThread (was 00321fd0_StartTtyThread.cpp) =====
// 0x321FD0 StartTtyThread (): -1 when the TTY thread (id at 0x687548) runs already (above 0); CreateSema (0x321320) with a SemaParam at sp+0x30
// of a 0x90-byte stack frame (max 0xFF, init 0, option 0x6B24E8): the id goes to 0x7296C0, -1 when negative; CreateThread
// (0x321120) with a ThreadParam at sp (entry 0x321EF8, stack 0x7292C0, size 0x400, gp 0x6BB070, priority 0, option
// 0x6B24E8): the id goes to 0x687548; when negative DeleteSema (0x321330) and -1; else clears the words at 0x7296C8 and
// 0x7296CC, StartThread (0x322228(id, 0x7296C8)), 0x3211B0(GetThreadId (0x321210), 1); returns the thread id
#include "decomp_d.h"
namespace fn_00321fd0 {
PS2X_DECOMP(0x321FD0, StartTtyThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t threadAt = 0x687548u, semaAt = 0x7296C0u, option = 0x6B24E8u;
    if (static_cast<int32_t>(g.ld32(threadAt)) > 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t sema = frame.at(0x30);
    g.st32(sema + 4, 0xFF);
    g.st32(sema + 8, 0);
    g.st32(sema + 0x14, option);
    const uint32_t semaId = jal(rdram, ctx, runtime, 0x321320u, {sema});
    g.st32(semaAt, semaId);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(semaId) < 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t param = frame.at(0);
    g.st32(param + 4, 0x321EF8u);
    g.st32(param + 8, 0x7292C0u);
    g.st32(param + 0xC, 0x400);
    g.st32(param + 0x10, 0x6BB070u);
    g.st32(param + 0x20, option);
    g.st32(param + 0x14, 0);
    const uint32_t id = jal(rdram, ctx, runtime, 0x321120u, {param});
    g.st32(threadAt, id);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(semaAt)});
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(0x7296C8u, 0);
    g.st32(0x7296CCu, 0);
    jal(rdram, ctx, runtime, 0x322228u, {id, 0x7296C8u});
    const uint32_t self = jal(rdram, ctx, runtime, 0x321210u);
    jal(rdram, ctx, runtime, 0x3211B0u, {self, 1u});
    ret(ctx, g.ld32(threadAt));
}
} // namespace fn_00321fd0

// ===== 0x3220C0 iWakeupThreadDeferred (was 003220c0_iWakeupThreadDeferred.cpp) =====
// 0x3220C0 iWakeupThreadDeferred(thread): for interrupt handlers. A thread other than the running one (iGetThreadId,
// syscall -0x2F) is woken at once (iWakeupThread 0x321260). The running one cannot be: when the request ring is set
// up (*0x687548) and the id is under 256, a request {kind 0 = WakeupThread, id} goes on the 512-entry ring 0x7296C8
// (the next slot from +4) and the TTY thread's semaphore *0x7296C0 is signalled (iSignalSema 0x321350), which makes
// that thread (0x321EF8) do it; the id is returned. Otherwise -1.
#include "ps2x_decomp.h"
namespace fn_003220c0 {
PS2X_DECOMP(0x3220C0, iWakeupThreadDeferred, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t thread = arg(ctx, 0);
    setReg(ctx, 3, 0xFFFFFFD1u); // iGetThreadId (syscall -0x2F)
    ctx->pc = 0x3220D4u;
    runtime->handleSyscall(rdram, ctx, 0x0u);
    const uint32_t running = reg(ctx, 2);
    if (reg64(ctx, 2) != reg64(ctx, 4))
    {
        call(rdram, ctx, runtime, 0x321260u); // iWakeupThread(thread)
        return retVoid(ctx);
    }
    if (!(running < 0x100u) || g.ld32(0x687548u) == 0)
        return ret(ctx, 0xFFFFFFFFu);
    constexpr uint32_t kRing = 0x7296C8u; // {.., next +4, entries {kind, id} from +8}
    const uint32_t at = g.ld32(kRing + 4u) & 0x1FFu;
    g.st32(kRing + 4u, at + 1);
    const uint32_t entry = kRing + at * 2u;
    g.st8(entry + 8u, 0);
    g.st8(entry + 9u, static_cast<uint8_t>(running));
    call(rdram, ctx, runtime, 0x321350u, {g.ld32(0x7296C0u), entry, at * 2u}); // iSignalSema
    ret(ctx, running);
}
} // namespace fn_003220c0

// ===== 0x322160 DelayThread (was 00322160_DelayThread.cpp) =====
// 0x322160 DelayThread (usec): sleeps by a semaphore (0x321320 CreateSema: max 1, initial 0, option 0x6B2500) an alarm
// signals (0x328180 SetAlarm(0x328050(0, usec) ticks, 0x3223A0, sema)), then 0x321360 WaitSema and 0x321330
// DeleteSema; 0x80008008 when interrupts are off, 0x80008003 when no semaphore, the SetAlarm error when it fails
#include "decomp_d.h"
namespace fn_00322160 {
PS2X_DECOMP(0x322160, DelayThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t usec = reg64(ctx, 4); // kept whole in s1
    const Frame frame(ctx, 0x50);
    const uint32_t param = frame.at(0);
    if ((ctx->cop0_status & 0x10000u) == 0)
    {
        ret(ctx, 0x80008008u);
        return;
    }
    g.st32(param + 4, 1);
    g.st32(param + 0x14, 0x6B2500u);
    g.st32(param + 8, 0);
    const int32_t sema = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x321320u, {param}));
    setReg64(ctx, 5, usec);
    if (sema < 0)
    {
        ret(ctx, 0x80008003u);
        return;
    }
    const uint32_t ticks = jal(rdram, ctx, runtime, 0x328050u, {0});
    const int32_t alarm = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x328180u, {ticks, 0x3223A0u, static_cast<uint32_t>(sema)}));
    if (alarm < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {static_cast<uint32_t>(sema)});
        ret(ctx, static_cast<uint32_t>(alarm));
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {static_cast<uint32_t>(sema)});
    jal(rdram, ctx, runtime, 0x321330u, {static_cast<uint32_t>(sema)});
    ret(ctx, 0);
}
} // namespace fn_00322160

// ===== 0x322228 ResetAndStartThread (was 00322228_ResetAndStartThread.cpp) =====
// 0x322228 ResetAndStartThread (thread, arg): with interrupts on (0x321D48 answers 0) and after disabling them (0x326E90 answers the
// old state; none were on: -1), the thread's status (0x321220 into a frame struct) must be dormant (0x10), else the
// interrupts go back on (0x326EE0) and the result is the status call's (below 0) or -1; then the 0x280-byte saved
// context below its stack top (stack + size - 0x2A0) is cleared but for +0x1C0..+0x1FF, whose four words are widened to
// doublewords (each high one cleared), a0 (+0x40) becomes arg, interrupts go back on, and the result is
// 0x321140(thread, arg)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00322228 {
PS2X_DECOMP(0x322228, ResetAndStartThread, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t thread = arg(ctx, 0), param = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t info = frame.at(0);
    if (jal(rdram, ctx, runtime, 0x321D48u) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (jal(rdram, ctx, runtime, 0x326E90u) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const int32_t status = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x321220u, {thread, info}));
    if (status < 0)
    {
        jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, static_cast<uint32_t>(status));
        return;
    }
    if (g.ld32(info) != 0x10)
    {
        jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    const uint32_t context = g.ld32(info + 8) + g.ld32(info + 0xC) - 0x2A0;
    const uint32_t q = context & ~15u; // sq
    for (uint32_t off = 0; off < 0x280; off += 8)
        if (off < 0x1C0 || off >= 0x200)
            g.st64(q + off, 0);
    g.st64(context + 0x40, sext(param));
    for (uint32_t off = 0x1C0; off < 0x200; off += 0x10)
    {
        g.st64(context + off, sext(g.ld32(context + off)));
        g.st64(context + off + 8, 0);
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321140u, {thread, param})), retVoid(ctx));
}
} // namespace fn_00322228

// ===== 0x3223A0 SignalSemaAndEnable (was 003223a0_SignalSemaAndEnable.cpp) =====
// 0x3223A0 SignalSemaAndEnable (.., .., .., sema): the alarm handler of DelayThread (0x322160): iSignalSema(sema) (0x321350), sync, ei; returns 0
#include "decomp_d.h"
namespace fn_003223a0 {
PS2X_DECOMP(0x3223A0, SignalSemaAndEnable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Frame frame(ctx, 0x10);
    setReg64(ctx, 4, reg64(ctx, 7)); // a0 = a3, all 64 bits
    jal(rdram, ctx, runtime, 0x321350u);
    ctx->cop0_status |= 0x10000u; // sync; ei
    ret(ctx, 0);
}
} // namespace fn_003223a0

// ===== 0x3223C8 InitList729B00 (was 003223c8_InitList729B00.cpp) =====
// 0x3223C8 InitList729B00(value): the list header at 0x729B00: +0 = value, +4 = 0, +8 and +0xC = 0x729B10; returns
// 0x729B00.
#include "ps2x_decomp.h"
namespace fn_003223c8 {
PS2X_DECOMP(0x3223C8, InitList729B00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x729B00u, value);
    g.st32(0x729B08u, 0x729B10u);
    g.st32(0x729B04u, 0);
    g.st32(0x729B0Cu, 0x729B10u);
    ret(ctx, 0x729B00u);
}
} // namespace fn_003223c8

// ===== 0x3223F0 RingStep3223F0 (was 003223f0_RingStep3223F0.cpp) =====
// 0x3223F0 RingStep3223F0 (q): q->+4 += 1 and the byte cursor q->+0xC moves on one, back to q + 0x10 when it reaches
// q + 0x10 + q->+0. Returns the new count, or q + 0x10 when it wrapped
#include "decomp_d.h"
namespace fn_003223f0 {
PS2X_DECOMP(0x3223F0, RingStep3223F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t q = arg(ctx, 0);
    const uint32_t count = g.ld32(q + 4) + 1, cur = g.ld32(q + 0xC) + 1;
    g.st32(q + 4, count);
    g.st32(q + 0xC, cur);
    if (cur != q + (g.ld32(q) + 0x10))
    {
        ret(ctx, count);
        return;
    }
    g.st32(q + 0xC, q + 0x10);
    ret(ctx, q + 0x10);
}
} // namespace fn_003223f0

// ===== 0x322430 RingBufferPop (was 00322430_RingBufferPop.cpp) =====
// 0x322430 RingBufferPop (ring): takes one entry off a ring buffer {u32 size, u32 count, u32 read pointer, ..., data at +0x10}:
// count -= 1, read pointer += 1 and wraps back to the data start at its end. v0 = count - 1, or the data start when it
// wrapped
#include "decomp_d.h"
namespace fn_00322430 {
PS2X_DECOMP(0x322430, RingBufferPop, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0);
    const uint32_t count = g.ld32(ring + 4) - 1;
    const uint32_t read = g.ld32(ring + 8) + 1;
    const uint32_t end = ring + g.ld32(ring) + 0x10;
    g.st32(ring + 4, count);
    g.st32(ring + 8, read);
    if (read != end)
    {
        ret(ctx, count);
        return;
    }
    g.st32(ring + 8, ring + 0x10);
    ret(ctx, ring + 0x10);
}
} // namespace fn_00322430

// ===== 0x322470 TtyRequestDone (was 00322470_TtyRequestDone.cpp) =====
// 0x322470 TtyRequestDone (cmd, n, rec): the TTY server's answer for command cmd on request record rec: 3 (read) takes the answer (0x328568(rec->+0,
// rec->+0x10, rec->+4 & 0xFFFF)) into the buffer (+0x10 and +4 moved on; on failure the message 0x6B2558 (0x323B70) and
// +0xC = 0); 1 and 2 (write) with n bytes send them (0x328530(rec->+0, buffer +0x14 + +8, n), messages 0x6B2518 when they
// pass 0x140 bytes and 0x6B2540 when it fails) and +8 grows; with no bytes the line at +0x14 (from byte 12 to its length
// halfword) goes out a byte at a time (0x3223F0 on rec->+0x18) and +8 = 0; 4 (close) prints 0x6B2570 when bytes are left
// and clears +0xC. The values it returns are what the game leaves in v0
#include "decomp_d.h"
namespace fn_00322470 {
PS2X_DECOMP(0x322470, TtyRequestDone, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint64_t cmd = reg64(ctx, 4), n = reg64(ctx, 5);
    const uint32_t rec = arg(ctx, 2);
    if (cmd == 3)
    {
        jal(rdram, ctx, runtime, 0x328568u, {g.ld32(rec), g.ld32(rec + 0x10), g.ld32(rec + 4) & 0xFFFF});
        const uint64_t got = reg64(ctx, 2);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(got) < 0)
        {
            setReg64(ctx, 5, got);
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2558u});
            g.st32(rec + 0xC, 0);
            retVoid(ctx);
            return;
        }
        const uint32_t to = g.ld32(rec + 0x10) + static_cast<uint32_t>(got);
        const uint32_t left = g.ld32(rec + 4) - static_cast<uint32_t>(got);
        g.st32(rec + 0x10, to);
        g.st32(rec + 4, left);
        ret(ctx, to);
        return;
    }
    if (!(static_cast<int64_t>(cmd) < 4))
    {
        if (cmd != 4)
        {
            ret(ctx, 4);
            return;
        }
        const uint32_t left = g.ld32(rec + 4);
        if (left != 0)
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2570u, left});
        else
            setReg(ctx, 2, 0);
        g.st32(rec + 0xC, 0);
        retVoid(ctx);
        return;
    }
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(cmd) <= 0)
    {
        ret(ctx, 4); // v0 is still the 4 the game loaded in a delay slot
        return;
    }
    if (n != 0)
    {
        if (!(g.ld32(rec + 8) + static_cast<uint32_t>(n) < 0x141))
        {
            setReg64(ctx, 5, n);
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2518u});
        }
        jal(rdram, ctx, runtime, 0x328530u, {g.ld32(rec), g.ld32(rec + 0x14) + g.ld32(rec + 8), static_cast<uint32_t>(n) & 0xFFFF});
        const uint64_t sent = reg64(ctx, 2);
        // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(sent) < 0)
            jal(rdram, ctx, runtime, 0x323B70u, {0x6B2540u});
        const uint32_t total = g.ld32(rec + 8) + static_cast<uint32_t>(sent);
        g.st32(rec + 8, total);
        ret(ctx, total);
        return;
    }
    const uint32_t line = g.ld32(rec + 0x14);
    uint32_t from = line;
    for (int32_t k = 12; k < static_cast<int32_t>(g.ld16(line)); from = g.ld32(rec + 0x14))
    {
        const uint8_t ch = g.ld8(from + static_cast<uint32_t>(k));
        ++k;
        g.st8(g.ld32(g.ld32(rec + 0x18) + 0xC), ch);
        jal(rdram, ctx, runtime, 0x3223F0u, {g.ld32(rec + 0x18)});
    }
    g.st32(rec + 8, 0);
    ret(ctx, 0);
}
} // namespace fn_00322470

// ===== 0x322608 TtyWrite (was 00322608_TtyWrite.cpp) =====
// 0x322608 TtyWrite (text, length): unless busy (0x729C10 +0xC: -1), with interrupts off copies up to 0x100 bytes of text into
// the uncached packet at 0x729C40 + 0xC, a CR before each LF, sends it (0x3284D0(+0, the packet's byte 7), the size
// halfword +0 = length + 0xC) and waits while +0xC is set (0x328500(+0)); a failed send clears it and returns -1; else
// returns the bytes of text taken
#include "decomp_d.h"
namespace fn_00322608 {
PS2X_DECOMP(0x322608, TtyWrite, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t text = arg(ctx, 0);
    const uint32_t base = 0x729C10u;
    const uint32_t length = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    if (g.ld32(base + 0xC) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    g.st32(base + 0xC, 1);
    const uint32_t packet = 0x729C40u | 0x20000000u;
    g.st32(base + 0x10, packet);
    uint32_t out = packet + 0xC, put = 0, taken = 0, left = length, in = text;
    while (--left != 0xFFFFFFFFu)
    {
        if (static_cast<int8_t>(g.ld8(in)) == 0xA)
        {
            g.st8(out++, 0xD);
            if (static_cast<int32_t>(++put) >= 0x100)
                break;
        }
        g.st8(out++, g.ld8(in++));
        ++taken;
        if (static_cast<int32_t>(++put) >= 0x100)
            break;
    }
    g.st32(base + 4, put + 0xC);
    const int32_t tag = static_cast<int8_t>(g.ld8(packet + 7));
    g.st16(packet, static_cast<uint16_t>(g.ld32(base + 4)));
    setReg(ctx, 6, packet);
    setReg(ctx, 7, 0xA);
    setReg64(ctx, 8, ~0ull);
    jal(rdram, ctx, runtime, 0x3284D0u, {g.ld32(base), static_cast<uint32_t>(tag)});
    // PS2RECOMP-QUIRK: bgez on the send result tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(reg64(ctx, 2)) < 0)
    {
        g.st32(base + 0xC, 0);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    while (g.ld32(base + 0xC) != 0)
        jal(rdram, ctx, runtime, 0x328500u, {g.ld32(base)});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, taken);
}
} // namespace fn_00322608

// ===== 0x322780 TtyRead (was 00322780_TtyRead.cpp) =====
// 0x322780 TtyRead (buf, n): reads up to n characters from the TTY channel (record at 0x729C28): for each, waits until the channel has
// one (+4 set), copies the byte at the channel's read pointer (+8) to buf and advances it (0x322430(channel)); stops
// after a newline or carriage return; returns the count
#include "decomp_d.h"
namespace fn_00322780 {
PS2X_DECOMP(0x322780, TtyRead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    int32_t count = 0;
    while (count < n)
    {
        const uint32_t at = buf + static_cast<uint32_t>(count);
        ++count;
        const uint32_t channel = g.ld32(0x729C28u);
        while (g.ld32(channel + 4) == 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        const uint32_t ch = g.ld32(0x729C10u + 0x18);
        g.st8(at, g.ld8(g.ld32(ch + 8)));
        jal(rdram, ctx, runtime, 0x322430u, {g.ld32(0x729C10u + 0x18)});
        const int8_t c = static_cast<int8_t>(g.ld8(at));
        if (c == 10 || c == 13)
            break;
    }
    ret(ctx, static_cast<uint32_t>(count));
}
} // namespace fn_00322780

// ===== 0x322850 InitTtyRpc (was 00322850_InitTtyRpc.cpp) =====
// 0x322850 InitTtyRpc (): 0x3215A0(0), then the TTY channel record at 0x729C10: +0 = 0x328480(0x210, record, 0x322470) (0 when negative);
// +4/+8/+0xC = 0, +0x14 = 0x20729D80, +0x10 = the uncached request 0x20729C40 (half +4 = 0x210, bytes +6 = 'E', +7 = 'H',
// +8 = 0, half +2 = 0), +0x18 = 0x3223C8(0x100); returns 1
#include "decomp_d.h"
namespace fn_00322850 {
PS2X_DECOMP(0x322850, InitTtyRpc, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = 0x729C10u;
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    const uint32_t id = jal(rdram, ctx, runtime, 0x328480u, {0x210u, rec, 0x322470u});
    g.st32(rec, id);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(g.ld32(rec)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t req = 0x729C40u | 0x20000000u;
    g.st32(rec + 0xC, 0);
    g.st32(rec + 4, 0);
    g.st32(rec + 8, 0);
    g.st32(rec + 0x14, 0x729D80u | 0x20000000u);
    g.st32(rec + 0x10, req);
    g.st16(req + 4, 0x210);
    g.st8(req + 6, 0x45);
    g.st8(req + 7, 0x48);
    g.st32(req + 8, 0);
    g.st16(req + 2, 0);
    g.st32(rec + 0x18, jal(rdram, ctx, runtime, 0x3223C8u, {0x100u}));
    ret(ctx, 1);
}
} // namespace fn_00322850

// ===== 0x322910 SioPutChar (was 00322910_SioPutChar.cpp) =====
// 0x322910 SioPutChar (c): waits while the SIO ISR (0x1000F130) has bit 15 set, then writes c to SIO_TXFIFO (0x1000F180); returns c
#include "decomp_d.h"
namespace fn_00322910 {
PS2X_DECOMP(0x322910, SioPutChar, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t c = reg64(ctx, 4);
    while ((g.ld32(0x1000F130u) & 0x8000u) != 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    setReg(ctx, 3, 0x1000F180u);
    g.st8(0x1000F180u, static_cast<uint8_t>(c));
    setReg64(ctx, 2, c);
    retVoid(ctx);
}
} // namespace fn_00322910

// ===== 0x322948 TtyPutChar (was 00322948_TtyPutChar.cpp) =====
// 0x322948 TtyPutChar (c): adds c to the line buffer at 0x729EC0 (length at 0x68754C); when it holds 0x7E already it is sent first (ends
// with a 0 at +0x7F, 0x3285B0(buffer)); a newline ends the line (0 after it, length 0) and sends it as a tail call;
// otherwise returns the address the character went to
#include "decomp_d.h"
namespace fn_00322948 {
PS2X_DECOMP(0x322948, TtyPutChar, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = 0x729EC0u, lenAt = 0x68754Cu;
    const uint64_t c = reg64(ctx, 4);
    uint32_t len = g.ld32(lenAt);
    if (!(static_cast<int32_t>(len) < 0x7E))
    {
        g.st32(lenAt, 0);
        g.st8(buf + 0x7F, 0);
        jal(rdram, ctx, runtime, 0x3285B0u, {buf});
        len = g.ld32(lenAt);
    }
    if (c == 10)
    {
        g.st32(lenAt, 0);
        g.st8(len + buf, static_cast<uint8_t>(c));
        g.st8(len + buf + 1, 0);
        setReg(ctx, 4, buf);
        tailJump(ctx, 0x3285B0u);
        return;
    }
    g.st32(lenAt, len + 1);
    g.st8(len + buf, static_cast<uint8_t>(c));
    ret(ctx, len + buf);
}
} // namespace fn_00322948

// ===== 0x3229F8 PutCharCrLf (was 003229f8_PutCharCrLf.cpp) =====
// 0x3229F8 PutCharCrLf (c): writes c with 0x322910; a newline (10) goes out as 13 then 10
#include "decomp_d.h"
namespace fn_003229f8 {
PS2X_DECOMP(0x3229F8, PutCharCrLf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    if (reg64(ctx, 4) == 10)
    {
        jal(rdram, ctx, runtime, 0x322910u, {13u});
        setReg(ctx, 4, 10);
    }
    tailJump(ctx, 0x322910u);
}
} // namespace fn_003229f8

// ===== 0x322A30 DoubleToIntRounded (was 00322a30_DoubleToIntRounded.cpp) =====
// 0x322A30 DoubleToIntRounded(x): the size of the double x (a 64-bit register; its sign is ignored) as an integer:
// 0 below 2^-53 or so, 9999 from 2^13 up. Small values are shifted right, the last two bits dropped and rounded up
// only when both are set. Quirks kept from the original: the shift count is taken mod 64 (an exponent of -1 shifts
// by 63), and a big value shifted left keeps only its low 32 bits.
#include "ps2x_decomp.h"
namespace fn_00322a30 {
PS2X_DECOMP(0x322A30, DoubleToIntRounded, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    const int64_t e = static_cast<int64_t>((x << 1) >> 53) - 0x433;
    if (e < -0x35)
        return ret(ctx, 0);
    if (!(e < 0xD))
        return ret(ctx, 0x270F);
    uint64_t m = ((x << 12) >> 12) | (1ull << 52);
    if (e >= 0)
        m <<= static_cast<uint32_t>(e) & 63;
    else
    {
        m >>= static_cast<uint32_t>(-e - 2) & 63;
        m = (m & 3) != 3 ? m >> 2 : (m >> 2) + 1;
    }
    ret(ctx, static_cast<uint32_t>(m));
}
} // namespace fn_00322a30

// ===== 0x322AC0 PrintScientific (was 00322ac0_PrintScientific.cpp) =====
// 0x322AC0 PrintScientific (put, out, &room, x (double)): nothing when no room is left (0); a negative x prints '-' (put(out, &room, '-'),
// room - 1) and is negated; then scales x by tens into the range the constants at 0x6B25A8 / 0x6B25B0 and 1.0 give,
// counting the exponent; prints the scaled mantissa (x * the value at 0x6B25B8, made an integer by 0x329270 / 0x322A30)
// with the format at 0x6B2590 and the exponent with 0x6B2598 (or 0x6B25A0 when negative), both through 0x323A58; returns
// the characters printed (soft-float doubles: compare 0x1F7BF0, sub 0x1F7660, mul 0x1F76C8, div 0x1F7970)
#include "decomp_d.h"
namespace fn_00322ac0 {
PS2X_DECOMP(0x322AC0, PrintScientific, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint64_t put = reg64(ctx, 4), out = reg64(ctx, 5), room = reg64(ctx, 6);
    uint64_t x = reg64(ctx, 7);
    const uint32_t roomAt = arg(ctx, 2);
    auto dcall = [&](uint32_t fn, uint64_t a, uint64_t b) {
        setReg64(ctx, 4, a);
        setReg64(ctx, 5, b);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    const uint64_t ten = 0x4024000000000000ull, one = 0x3FF0000000000000ull;
    if (g.ld32(roomAt) == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t printed = 0;
    int32_t exponent = 0;
    if (static_cast<int32_t>(dcall(0x1F7BF0u, x, 0)) < 0)
    {
        x = dcall(0x1F7660u, 0, x);
        printed = 1;
        setReg64(ctx, 4, out);
        setReg64(ctx, 5, room);
        setReg(ctx, 6, '-');
        jal(rdram, ctx, runtime, static_cast<uint32_t>(put));
        g.st32(roomAt, g.ld32(roomAt) - 1);
    }
    if (static_cast<int32_t>(dcall(0x1F7BF0u, x, g.ld64(0x6B25A8u))) < 0)
    {
        while (static_cast<int32_t>(dcall(0x1F7BF0u, x, g.ld64(0x6B25B0u))) < 0)
        {
            exponent--;
            x = dcall(0x1F76C8u, x, ten);
        }
    }
    else if (static_cast<int32_t>(dcall(0x1F7BF0u, x, one)) >= 0)
    {
        while (static_cast<int32_t>(dcall(0x1F7BF0u, x, one)) >= 0) // (the game compares once more before the first divide)
        {
            exponent++;
            x = dcall(0x1F7970u, x, ten);
        }
    }
    setReg64(ctx, 4, dcall(0x1F76C8u, x, g.ld64(0x6B25B8u)));
    jal(rdram, ctx, runtime, 0x329270u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x322A30u);
    const uint64_t mantissa = reg64(ctx, 2);
    auto print = [&](uint32_t format, uint64_t value) {
        setReg64(ctx, 4, put);
        setReg64(ctx, 5, out);
        setReg64(ctx, 6, room);
        setReg(ctx, 7, format);
        setReg64(ctx, 8, value);
        jal(rdram, ctx, runtime, 0x323A58u);
        printed += reg(ctx, 2);
    };
    print(0x6B2590u, mantissa);
    print(exponent < 0 ? 0x6B25A0u : 0x6B2598u, sext(static_cast<uint32_t>(exponent)));
    ret(ctx, printed);
}
} // namespace fn_00322ac0

// ===== 0x322C98 FormatToCallback (was 00322c98_FormatToCallback.cpp) =====
// 0x322C98 FormatToCallback (out, arg, left, fmt, t0 = ap): formats fmt with the EE's 8-byte va slots, handing each character to
// out(arg, &left, c) (left is kept at sp+0x40 for it) and summing what out returns; a final out(arg, &left, 0). Flags
// - + 0 space # . (precision, or * from the arguments) and h / l; conversions d i u o x X p c s e f (e / f through
// 0x1F7E60 to float, 0 prints '0', else 0x1F8150 and 0x322AC0(out, arg, &left, the double)); "(null)" for a null %s
// is not counted; a precision longer than a string pads it with '0's, as the game does. Digits are built backwards from
// sp+0x1F (d / u through 0x329360 / 0x328AE0 and 0x3299C8 / 0x1F6C28), the sign / 0x prefix at sp+0x20. Returns the
// sum. The precision (t0) and pad character (a3) live in registers that out sees, so they are kept there
#include "decomp_d.h"
#include "ps2x_br64_10804.h" // port 10804
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_00322c98 {
PS2X_DECOMP(0x322C98, FormatToCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    uint32_t ap = reg(ctx, 8); // t0 at entry: the arguments
    const uint32_t outFn = arg(ctx, 0), outArg = arg(ctx, 1);
    uint32_t s6 = arg(ctx, 3);   // the format
    const Frame frame(ctx, 0x120);
    const uint32_t sp = frame.at(0), bufEnd = sp + 0x1F, prefix = sp + 0x20, slot = sp + 0x40;
    const uint32_t lowerDigits = 0x6B25C0u, upperDigits = 0x6B25D8u;
    g.st32(slot, arg(ctx, 2));
    uint32_t total = 0, flags = 0, prefixLen = 0;
    int32_t width = 0;
    enum : uint32_t { LEFT = 1, PLUS = 2, ZERO = 4, SPACE = 8, ALT = 0x10, DOT = 0x20, LONG = 0x40, SHORT = 0x80, ONECHAR = 0x100 };
    auto sext8 = [](uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(b))); };
    // the precision is t0 and the pad character a3: out sees them, and some loops keep them across its calls
    auto prec = [&]() { return static_cast<int32_t>(reg(ctx, 8)); };
    auto put = [&](uint32_t c) { return jal(rdram, ctx, runtime, outFn, {outArg, slot, c}); };
    auto putKeep = [&](uint32_t c, bool keepPad) {
        const uint64_t t0 = reg64(ctx, 8), a3 = reg64(ctx, 7);
        const uint32_t r = put(c);
        if (keepPad)
            setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        return r;
    };
    auto fetchU = [&]() -> uint64_t {
        ap += 8;
        if (flags & LONG)
            return g.ld64(ap - 8);
        if (flags & SHORT)
            return g.ld16(ap - 8);
        return g.ld32(ap - 8);
    };
    auto fetchS = [&]() -> uint64_t {
        ap += 8;
        if (flags & LONG)
            return g.ld64(ap - 8);
        if (flags & SHORT)
            return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int16_t>(g.ld16(ap - 8))));
        return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(ap - 8))));
    };
    // the field: the prefix, the precision's zeros, len bytes at start, padded to width
    auto emit = [&](uint32_t start, int32_t len) {
        int32_t zeros = prec();
        zeros = len < zeros ? zeros - len : 0;
        setReg(ctx, 8, static_cast<uint32_t>(zeros));
        width = width - len - static_cast<int32_t>(prefixLen) - zeros;
        const uint32_t end = start + static_cast<uint32_t>(len);
        setReg(ctx, 7, ' ');
        if (((flags & ONECHAR) ? (flags & ZERO) != 0 : (flags & (DOT | ZERO)) == ZERO) && width >= 1)
            setReg(ctx, 7, '0');
        auto putPrefix = [&](bool keepPad) {
            for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(prefixLen); ++i)
                total += putKeep(sext8(g.ld8(prefix + i)), keepPad);
        };
        auto putPad = [&]() {
            for (int32_t i = 0; i < width; ++i)
                total += putKeep(reg(ctx, 7), true);
        };
        auto putZerosAndDigits = [&]() {
            for (int32_t n = prec(); n > 0; --n)
                total += put('0');
            for (uint32_t p = start; p < end; ++p)
                total += put(sext8(g.ld8(p)));
        };
        if (flags & LEFT)
        {
            putPrefix(false);
            putZerosAndDigits();
            for (int32_t n = width; n > 0; --n)
                total += put(' ');
        }
        else if ((flags & ZERO) && reg64(ctx, 7) == '0')
        {
            putPrefix(true);
            putPad();
            putZerosAndDigits();
        }
        else
        {
            putPad();
            putPrefix(false);
            putZerosAndDigits();
        }
    };
    uint32_t c = g.ld8(s6);
    while (c != 0)
    {
        flags = 0;
        width = 0;
        setReg(ctx, 8, 0);
        prefixLen = 0;
        if (sext8(c) != '%')
        {
            total += put(sext8(c));
            ++s6;
            c = g.ld8(s6);
            continue;
        }
        bool done = false; // the format ended inside the conversion
        for (bool parsing = true; parsing;)
        {
            ++s6;
            c = g.ld8(s6);
            setReg(ctx, 6, c); // a2 keeps the character (the next callee sees it)
            uint32_t s1 = bufEnd;
            switch (c < 0x20 || c > 0x78 ? 0x100u : c) // the jump table at 0x6B25F0 covers ' '..'x'
            {
            case ' ': flags |= SPACE; continue;
            case '#': flags |= ALT; continue;
            case '+': flags |= PLUS; continue;
            case '-': flags |= LEFT; continue;
            case '0': flags |= ZERO; continue;
            case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9':
            {
                int32_t n = 0;
                setReg(ctx, 6, 10);
                do
                {
                    const int32_t digit = static_cast<int32_t>(sext8(c));
                    ++s6;
                    c = g.ld8(s6);
                    n = n * 10 - '0' + digit;
                } while (c - '0' < 10u);
                width = n;
                if (c == 0)
                    done = true;
                else
                    --s6;
                parsing = !done;
                continue;
            }
            case '.':
            {
                ++s6;
                flags |= DOT;
                c = g.ld8(s6);
                int32_t n = 0;
                if (sext8(c) == '*')
                {
                    ap += 8;
                    n = static_cast<int32_t>(g.ld32(ap - 8));
                    setReg(ctx, 8, static_cast<uint32_t>(n > -2 ? n : -1));
                    continue;
                }
                if (c - '0' < 10u)
                    setReg(ctx, 6, 10);
                while (c - '0' < 10u)
                {
                    const int32_t digit = static_cast<int32_t>(sext8(c));
                    ++s6;
                    c = g.ld8(s6);
                    n = n * 10 - '0' + digit;
                }
                setReg(ctx, 8, static_cast<uint32_t>(n > -2 ? n : -1));
                if (c == 0)
                    done = true;
                else
                    --s6;
                parsing = !done;
                continue;
            }
            case 'h': flags |= SHORT; continue;
            case 'l': flags |= LONG; continue;
            case 'o':
            {
                uint64_t v = fetchU();
                if (v == 0)
                {
                    if (!(flags & DOT) || reg64(ctx, 8) != 0)
                        g.st8(s1--, '0');
                }
                else
                {
                    do
                    {
                        g.st8(s1--, static_cast<uint8_t>((v & 7) + '0'));
                        v >>= 3;
                    } while (v != 0);
                    if (flags & ALT)
                        g.st8(s1--, '0');
                }
                emit(s1 + 1, static_cast<int32_t>(bufEnd - s1));
                break;
            }
            case 'x': case 'X': case 'p':
            {
                const uint32_t digits = c == 'X' ? upperDigits : lowerDigits;
                uint64_t v;
                if (c == 'p')
                {
                    ap += 8;
                    v = g.ld32(ap - 8);
                }
                else
                {
                    if (flags & ALT)
                    {
                        g.st8(prefix, '0');
                        g.st8(prefix + 1, static_cast<uint8_t>(c));
                        prefixLen = 2;
                    }
                    v = fetchU();
                }
                if (v == 0)
                {
                    if (c != 'p')
                        prefixLen = 0;
                    if (!(flags & DOT) || reg64(ctx, 8) != 0)
                        g.st8(s1--, '0');
                }
                else
                    do
                    {
                        g.st8(s1--, g.ld8(digits + static_cast<uint32_t>(v & 0xF)));
                        v >>= 4;
                    } while (v != 0);
                if (c == 'p')
                {
                    g.st8(prefix, '0');
                    g.st8(prefix + 1, 'x');
                    prefixLen = 2;
                }
                emit(s1 + 1, static_cast<int32_t>(bufEnd - s1));
                break;
            }
            case 'd': case 'i': case 'u':
            {
                const bool isSigned = c != 'u';
                uint64_t v = isSigned ? fetchS() : fetchU();
                if (isSigned)
                {
                    // (was PS2RECOMP-QUIRK, now port 10804: br64 tests all 64 bits as the EE does) bltz on the 64-bit value tests only its low 32 bits here; the real EE tests all 64
                    if (br64(v) < 0)
                    {
                        g.st8(prefix, '-');
                        prefixLen = 1;
                    }
                    else if (flags & PLUS)
                    {
                        g.st8(prefix, '+');
                        prefixLen = 1;
                    }
                    else if (flags & SPACE)
                    {
                        g.st8(prefix, ' ');
                        prefixLen = 1;
                    }
                }
                if (v == 0)
                {
                    if (!(flags & DOT) || reg64(ctx, 8) != 0)
                        g.st8(s1--, '0');
                }
                else
                {
                    if (isSigned && !(static_cast<int64_t>(v) > -1))
                        v = 0 - v;
                    while (v != 0) // __moddi3 / __divdi3 (or __umoddi3 / __udivdi3) by 10
                    {
                        const uint64_t t0 = reg64(ctx, 8);
                        setReg64(ctx, 4, v);
                        setReg(ctx, 5, 10);
                        jal(rdram, ctx, runtime, isSigned ? 0x329360u : 0x3299C8u);
                        const uint8_t digit = static_cast<uint8_t>(reg64(ctx, 2) + '0');
                        setReg64(ctx, 4, v);
                        setReg(ctx, 5, 10);
                        g.st8(s1, digit);
                        jal(rdram, ctx, runtime, isSigned ? 0x328AE0u : 0x1F6C28u);
                        --s1;
                        v = reg64(ctx, 2);
                        setReg64(ctx, 8, t0);
                    }
                }
                emit(s1 + 1, static_cast<int32_t>(bufEnd - s1));
                break;
            }
            case 'e': case 'f':
            {
                ap += 8;
                setReg64(ctx, 4, g.ld64(ap - 8));
                jal(rdram, ctx, runtime, 0x1F7E60u); // to float
                ctx->f[12] = ctx->f[0];
                ctx->f[0] = 0.0f;
                if (ps2x_decomp_fpu::eq_s(ctx->f[12], ctx->f[0]))
                    total += put('0');
                else
                {
                    setReg(ctx, 4, outArg);
                    jal(rdram, ctx, runtime, 0x1F8150u); // back to double
                    setReg64(ctx, 7, reg64(ctx, 2));
                    setReg(ctx, 4, outFn);
                    setReg(ctx, 5, outArg);
                    setReg(ctx, 6, slot);
                    total += jal(rdram, ctx, runtime, 0x322AC0u);
                }
                break;
            }
            case 's':
            {
                ap += 8;
                const uint32_t str = g.ld32(ap - 8);
                if (str == 0) // not counted
                {
                    for (const char *n = "(null)"; *n; ++n)
                        put(static_cast<uint32_t>(*n));
                    break;
                }
                int32_t len = 0;
                if (flags & DOT)
                {
                    if (static_cast<int64_t>(reg64(ctx, 8)) > 0 && g.ld8(str) != 0)
                        for (uint32_t q = str + 1;;)
                        {
                            ++len;
                            if (!(len < prec()))
                                break;
                            const bool more = g.ld8(q) != 0;
                            ++q;
                            if (!more)
                                break;
                        }
                }
                else
                    for (uint32_t q = str; g.ld8(q) != 0; ++q)
                        ++len;
                emit(str, len);
                break;
            }
            case 'c':
                ap += 8;
                flags |= ONECHAR;
                setReg(ctx, 8, 1);
                g.st8(s1--, g.ld8(ap - 8));
                emit(s1 + 1, 1);
                break;
            default: // any other character prints as itself (a NUL ends the format)
                if (c == 0)
                {
                    done = true;
                    parsing = false;
                    continue;
                }
                flags |= ONECHAR;
                setReg(ctx, 8, 1);
                g.st8(s1--, static_cast<uint8_t>(c));
                emit(s1 + 1, 1);
                break;
            }
            parsing = false;
        }
        if (done)
            break;
        ++s6;
        c = g.ld8(s6);
    }
    put(0);
    ret(ctx, total);
}
} // namespace fn_00322c98

// ===== 0x3239B0 PutCharLimited (was 003239b0_PutCharLimited.cpp) =====
// 0x3239B0 PutCharLimited (&p, &left, c): the snprintf output callback: 1 when no room is left; for c < 0x100 stores c (a 0 instead
// when it is the last byte of room), moves p on, left -= 1 and returns 1; else stores a 0 at p and returns 0
#include "decomp_d.h"
namespace fn_003239b0 {
PS2X_DECOMP(0x3239B0, PutCharLimited, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pp = arg(ctx, 0), pLeft = arg(ctx, 1);
    const uint32_t left = g.ld32(pLeft);
    if (left == 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t p = g.ld32(pp);
    if (static_cast<int64_t>(reg64(ctx, 6)) >= 0x100)
    {
        g.st8(p, 0);
        ret(ctx, 0);
        return;
    }
    g.st8(p, left == 1 ? 0 : static_cast<uint8_t>(arg(ctx, 2)));
    const uint32_t again = g.ld32(pLeft);
    g.st32(pp, p + 1);
    g.st32(pLeft, again - 1);
    ret(ctx, 1);
}
} // namespace fn_003239b0

// ===== 0x323A08 Call322948IfSet (was 00323a08_Call322948IfSet.cpp) =====
// 0x323A08 Call322948IfSet (unused, unused, p): calls 0x322948(p) when p is set; returns 1
#include "decomp_d.h"
namespace fn_00323a08 {
PS2X_DECOMP(0x323A08, Call322948IfSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t p = arg(ctx, 2);
    setReg(ctx, 4, p);
    if (p != 0)
        jal(rdram, ctx, runtime, 0x322948u, {p});
    ret(ctx, 1);
}
} // namespace fn_00323a08

// ===== 0x323A30 Call3229F8IfSet (was 00323a30_Call3229F8IfSet.cpp) =====
// 0x323A30 Call3229F8IfSet (unused, unused, p): calls 0x3229F8(p) when p is set; returns 1
#include "decomp_d.h"
namespace fn_00323a30 {
PS2X_DECOMP(0x323A30, Call3229F8IfSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t p = arg(ctx, 2);
    setReg(ctx, 4, p);
    if (p != 0)
        jal(rdram, ctx, runtime, 0x3229F8u, {p});
    ret(ctx, 1);
}
} // namespace fn_00323a30

// ===== 0x323A58 FormatAndCount (was 00323a58_FormatAndCount.cpp) =====
// 0x323A58 FormatAndCount (a0, a1, &left, a3, ...): varargs wrapper: t0-t3 (64-bit) at +0x60 of a 0x80-byte frame, then
// n = 0x322C98(a0, a1, left, a3, t0 = frame + 0x60) and left -= n; returns n
#include "decomp_d.h"
namespace fn_00323a58 {
PS2X_DECOMP(0x323A58, FormatAndCount, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t left = arg(ctx, 2);
    for (int i = 0; i < 4; ++i)
        g.st64(frame.at(0x60 + 8 * i), reg64(ctx, 8 + i));
    setReg(ctx, 8, frame.at(0x60));
    const uint32_t n = jal(rdram, ctx, runtime, 0x322C98u, {arg(ctx, 0), arg(ctx, 1), g.ld32(left)});
    g.st32(left, g.ld32(left) - n);
    retVoid(ctx);
}
} // namespace fn_00323a58

// ===== 0x323AA8 FormatToCallback3239B0 (was 00323aa8_FormatToCallback3239B0.cpp) =====
// 0x323AA8 FormatToCallback3239B0 (a0, fmt, a2, ...): varargs wrapper: puts a0 at the bottom of a 0x90-byte stack frame and a3, t0-t3
// (64-bit) at +0x68, then 0x322C98(0x3239B0, frame, fmt, a2, t0 = frame + 0x68); returns its v0
#include "decomp_d.h"
namespace fn_00323aa8 {
PS2X_DECOMP(0x323AA8, FormatToCallback3239B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t first = arg(ctx, 0), fmt = arg(ctx, 1), a2 = arg(ctx, 2);
    g.st64(frame.at(0x68), reg64(ctx, 7));
    g.st32(frame.at(0), first);
    for (int i = 0; i < 4; ++i)
        g.st64(frame.at(0x70 + 8 * i), reg64(ctx, 8 + i));
    setReg(ctx, 8, frame.at(0x68));
    jal(rdram, ctx, runtime, 0x322C98u, {0x3239B0u, frame.at(0), fmt, a2});
    retVoid(ctx);
}
} // namespace fn_00323aa8

// ===== 0x323AF0 PrintfWith323A08 (was 00323af0_PrintfWith323A08.cpp) =====
// 0x323AF0 PrintfWith323A08 (fmt, ...): with interrupts off (0x326E90; back on with 0x326EE0 when they were on), runs the formatter 0x322C98(0x323A08,
// &state (a 0 word), -1, fmt, t0 = the other arguments saved as doublewords in a 0xC0-byte stack frame); returns what the last
// call gave
#include "decomp_d.h"
namespace fn_00323af0 {
PS2X_DECOMP(0x323AF0, PrintfWith323A08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t fmt = arg(ctx, 0);
    for (int i = 1; i < 8; ++i)
        g.st64(frame.at(0x80 + 8 * i), reg64(ctx, 4 + i));
    g.st32(frame.at(0), 0);
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn64 = reg64(ctx, 2);
    (void)wasOn;
    setReg(ctx, 8, frame.at(0x88));
    jal(rdram, ctx, runtime, 0x322C98u, {0x323A08u, frame.at(0), 0xFFFFFFFFu, fmt});
    if (wasOn64 != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    retVoid(ctx);
}
} // namespace fn_00323af0

// ===== 0x323B70 PrintfWith323A30 (was 00323b70_PrintfWith323A30.cpp) =====
// 0x323B70 PrintfWith323A30 (fmt, ...): with interrupts off (0x326E90; back on with 0x326EE0 when they were on), runs the formatter 0x322C98(0x323A30,
// &state (a 0 word), -1, fmt, t0 = the other arguments saved as doublewords in a 0xC0-byte stack frame); returns what the last
// call gave
#include "decomp_d.h"
namespace fn_00323b70 {
PS2X_DECOMP(0x323B70, PrintfWith323A30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t fmt = arg(ctx, 0);
    for (int i = 1; i < 8; ++i)
        g.st64(frame.at(0x80 + 8 * i), reg64(ctx, 4 + i));
    g.st32(frame.at(0), 0);
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn64 = reg64(ctx, 2);
    (void)wasOn;
    setReg(ctx, 8, frame.at(0x88));
    jal(rdram, ctx, runtime, 0x322C98u, {0x323A30u, frame.at(0), 0xFFFFFFFFu, fmt});
    if (wasOn64 != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    retVoid(ctx);
}
} // namespace fn_00323b70

// ===== 0x323BF0 StoreIntoTable (was 00323bf0_StoreIntoTable.cpp) =====
// 0x323BF0 StoreIntoTable (item, owner): owner->+0x1C[item->+0x10] = item->+0x14; returns the slot address
#include "decomp_d.h"
namespace fn_00323bf0 {
PS2X_DECOMP(0x323BF0, StoreIntoTable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    const uint32_t index = g.ld32(item + 0x10), table = g.ld32(arg(ctx, 1) + 0x1C);
    const uint32_t value = g.ld32(item + 0x14);
    const uint32_t slot = (index << 2) + table;
    g.st32(slot, value);
    ret(ctx, slot);
}
} // namespace fn_00323bf0

// ===== 0x323C10 CopyField10To8 (was 00323c10_CopyField10To8.cpp) =====
// 0x323C10 CopyField10To8 (src, dst): dst->+8 = src->+0x10; returns that value
#include "decomp_d.h"
namespace fn_00323c10 {
PS2X_DECOMP(0x323C10, CopyField10To8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = g.ld32(arg(ctx, 0) + 0x10);
    g.st32(arg(ctx, 1) + 8, value);
    ret(ctx, value);
}
} // namespace fn_00323c10

// ===== 0x323C20 Table72A1C0 (was 00323c20_Table72A1C0.cpp) =====
// 0x323C20 Table72A1C0 (i): the word at 0x72A1C0 + i * 4
#include "decomp_d.h"
namespace fn_00323c20 {
PS2X_DECOMP(0x323C20, Table72A1C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32((arg(ctx, 0) << 2) + 0x72A1C0u));
}
} // namespace fn_00323c20

// ===== 0x323C48 SifInitCmd (was 00323c48_SifInitCmd.cpp) =====
// 0x323C48 SifInitCmd (): once (0x687550), with interrupts off: the SIF command state at 0x72A018 (+0 the 0x729F40 send buffer and
// +4 the 0x729FC0 receive buffer, both uncached, +0xC the 32 12-byte system handlers at 0x72A040 (cleared, the first
// three set: 0x323C10, 0x323BF0 with the state as data), +0x10 count 0x20, +0x1C the 32 user handlers at 0x72A1C0
// (cleared)); interrupts on, FlushCache(0) (0x3215A0), clears D_STAT's SIF0 flag (0x1000E010 bit 5), starts the SIF0
// channel (0x321700) when it is not running (0x1000C000 bit 8), AddDmacHandler(5, 0x324198, 0) (0x321030, id at
// 0x72A014) and EnableDmac(5) (0x321E90); then SIF register 0x80000000 (0x321730, at +8): when 0 waits for register 4
// to show 0x20000, keeps register 2 at +8 and sets SIF registers 0x80000000 (it) and 0x80000001 (the state) (0x321720);
// ends with a tail jump to 0x324118 (0x80000000 or 0x80000002, 0x72A000, 0x14, 0, 0, 0; 0x72A010 = 0x729F40)
#include "decomp_d.h"
namespace fn_00323c48 {
PS2X_DECOMP(0x323C48, SifInitCmd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t tail = 0x326EE0u;
    {
        const Frame frame(ctx, 0x60);
        jal(rdram, ctx, runtime, 0x326E90u);
        const uint32_t done = g.ld32(0x687550u);
        setReg(ctx, 2, done);
        if (done == 0)
        {
            const uint32_t cmd = 0x72A018u, sys = 0x72A040u, usr = 0x72A1C0u;
            g.st32(0x687550u, 1);
            g.st32(cmd, 0x729F40u | 0x20000000u);
            g.st32(cmd + 0x1C, usr);
            g.st32(cmd + 4, 0x729FC0u | 0x20000000u);
            g.st32(cmd + 0x10, 0x20);
            g.st32(cmd + 8, 0);
            g.st32(cmd + 0xC, sys);
            g.st32(cmd + 0x14, 0);
            g.st32(cmd + 0x18, 0);
            for (uint32_t h = sys; h < sys + 0x180; h += 0xC)
            {
                g.st32(h, 0);
                g.st32(h + 4, 0);
            }
            for (uint32_t i = 0; i < 0x20; ++i)
                g.st32(usr + i * 4, 0);
            g.st32(sys, 0x323C10u);
            g.st32(sys + 0xC, 0x323BF0u);
            g.st32(sys + 0x10, cmd);
            g.st32(sys + 4, cmd);
            setReg(ctx, 4, sys);
            setReg(ctx, 5, 0x729FC0u | 0x20000000u);
            setReg(ctx, 6, 0x729F40u | 0x20000000u);
            setReg(ctx, 7, 0x20);
            setReg(ctx, 8, sys);
            setReg(ctx, 9, 0x730000u);
            setReg(ctx, 10, 0x680000u);
            jal(rdram, ctx, runtime, 0x326EE0u);
            jal(rdram, ctx, runtime, 0x3215A0u, {0});
            if ((g.ld32(0x1000E010u) & 0x20u) != 0)
                g.st32(0x1000E010u, 0x20);
            if ((g.ld32(0x1000C000u) & 0x100u) == 0)
                jal(rdram, ctx, runtime, 0x321700u);
            jal(rdram, ctx, runtime, 0x321030u, {5, 0x324198u, 0});
            g.st32(0x72A014u, reg(ctx, 2));
            jal(rdram, ctx, runtime, 0x321E90u, {5});
            jal(rdram, ctx, runtime, 0x321730u, {0x80000000u});
            const uint64_t reg0 = reg64(ctx, 2);
            g.st32(cmd + 8, static_cast<uint32_t>(reg0));
            uint32_t first = 0x80000000u;
            if (reg0 == 0)
            {
                do
                    jal(rdram, ctx, runtime, 0x321730u, {4});
                while ((reg64(ctx, 2) & 0x20000u) == 0);
                jal(rdram, ctx, runtime, 0x321730u, {2});
                const uint64_t reg2 = reg64(ctx, 2);
                g.st32(cmd + 8, static_cast<uint32_t>(reg2));
                setReg64(ctx, 5, reg2);
                jal(rdram, ctx, runtime, 0x321720u, {0x80000000u});
                jal(rdram, ctx, runtime, 0x321720u, {0x80000001u, cmd});
                g.st32(0x72A010u, 0x729F40u);
                g.st32(0x72A00Cu, 0);
                first = 0x80000002u;
            }
            else
                g.st32(0x72A010u, 0x729F40u);
            setReg(ctx, 2, 0x729F40u);
            tail = 0x324118u;
            setReg(ctx, 4, first);
            setReg(ctx, 5, 0x72A000u);
            setReg(ctx, 6, 0x14);
            setReg(ctx, 7, 0);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, 0);
        }
    }
    tailJump(ctx, tail);
}
} // namespace fn_00323c48

// ===== 0x323EC8 StopTimerAlarm (was 00323ec8_StopTimerAlarm.cpp) =====
// 0x323EC8 StopTimerAlarm (): 0x321E28(5), 0x321050(5, the word at 0x72A014), then clears the word at 0x687550; returns what 0x321050 gave
#include "decomp_d.h"
namespace fn_00323ec8 {
PS2X_DECOMP(0x323EC8, StopTimerAlarm, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321E28u, {5u});
    const uint32_t r = jal(rdram, ctx, runtime, 0x321050u, {5u, g.ld32(0x72A014u)});
    g.st32(0x687550u, 0);
    ret(ctx, r);
}
} // namespace fn_00323ec8

// ===== 0x323F00 SetGlobalPair72A02C (was 00323f00_SetGlobalPair72A02C.cpp) =====
// 0x323F00 SetGlobalPair72A02C(value, value2): the words at 0x72A030 / 0x72A02C = b, a; returns the old 0x72A02C.
#include "ps2x_decomp.h"
namespace fn_00323f00 {
PS2X_DECOMP(0x323F00, SetGlobalPair72A02C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    const uint32_t t1 = g.ld32(0x72A02Cu);
    g.st32(0x72A030u, value2);
    g.st32(0x72A02Cu, value);
    ret(ctx, t1);
}
} // namespace fn_00323f00

// ===== 0x323F18 SetHandleEntry (was 00323f18_SetHandleEntry.cpp) =====
// 0x323F18 SetHandleEntry(h, a, b): h's 12-byte entry (h >= 0: table at *0x72A02C; h < 0, bit 31 dropped: table at
// *0x72A024; see 0x323F90 ClearHandleEntry) = {a +0, b +4, the caller's gp +8}. Returns the table's address.
#include "ps2x_decomp.h"
namespace fn_00323f18 {
PS2X_DECOMP(0x323F18, SetHandleEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t h = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    const uint32_t table = h >= 0 ? 0x72A02Cu : 0x72A024u;
    const uint32_t off = (h >= 0 ? static_cast<uint32_t>(h) : static_cast<uint32_t>(h) & 0x7FFFFFFFu) * 0xCu;
    const uint32_t e = off + g.ld32(table);
    g.st32(e + 4, b);
    g.st32(e, a);
    const uint32_t base = g.ld32(table); // read again, as the original
    g.st32(off + base + 8, reg(ctx, 28));
    ret(ctx, base);
}
} // namespace fn_00323f18

// ===== 0x323F90 ClearHandleEntry (was 00323f90_ClearHandleEntry.cpp) =====
// 0x323F90 ClearHandleEntry(h): zeroes the first word of h's 12-byte entry and returns its address: h >= 0 in the
// table at *0x72A02C, h < 0 (bit 31 dropped) in the table at *0x72A024.
#include "ps2x_decomp.h"
namespace fn_00323f90 {
PS2X_DECOMP(0x323F90, ClearHandleEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t h = static_cast<int32_t>(arg(ctx, 0));
    uint32_t e;
    if (h >= 0)
        e = static_cast<uint32_t>(h) * 0xCu + g.ld32(0x72A02Cu);
    else
        e = (static_cast<uint32_t>(h) & 0x7FFFFFFFu) * 0xCu + g.ld32(0x72A024u);
    g.st32(e, 0);
    ret(ctx, e);
}
} // namespace fn_00323f90

// ===== 0x323FE0 SendPacketDma (was 00323fe0_SendPacketDma.cpp) =====
// 0x323FE0 SendPacketDma (dest, flags, packet, size, data, dataDest, dataSize): 0 unless 16 <= size <= 0x70; the packet's first word keeps its
// low byte, gets dataSize << 8 (when dataSize > 0, with +4 = dataDest and a first DMA entry {data, dataDest, dataSize, 0}
// on the stack, written back first (0x3242E0) when flags bit 2 is set) and +8 = dest, low byte = size; the packet
// entry {packet, the word at 0x72A020, size, 0x44} follows; the packet is written back (0x3242E0(packet, size)) and the
// entries are sent (flags bit 0: 0x3216F0, else 0x3216E0) with their count; returns that result
#include "decomp_d.h"
namespace fn_00323fe0 {
PS2X_DECOMP(0x323FE0, SendPacketDma, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t dest = arg(ctx, 0), flags = arg(ctx, 1), packet = arg(ctx, 2), size = arg(ctx, 3);
    const uint64_t size64 = reg64(ctx, 7), data = reg64(ctx, 8), dataSize = reg64(ctx, 10);
    const uint32_t dataDest = arg(ctx, 5);
    const uint32_t list = frame.at(0);
    if (!(sext(size - 0x10) < 0x61))
    {
        ret(ctx, 0);
        return;
    }
    uint32_t n = 0;
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(dataSize) > 0)
    {
        const uint32_t low = g.ld8(packet);
        g.st32(packet + 4, dataDest);
        n = 1;
        g.st32(list, static_cast<uint32_t>(data));
        g.st32(packet, low | (static_cast<uint32_t>(dataSize) << 8));
        g.st32(list + 4, dataDest);
        g.st32(list + 8, static_cast<uint32_t>(dataSize));
        g.st32(list + 0xC, 0);
        if (flags & 4)
        {
            setReg64(ctx, 4, data);
            setReg64(ctx, 5, dataSize);
            jal(rdram, ctx, runtime, 0x3242E0u);
        }
    }
    else
    {
        const uint32_t low = g.ld8(packet);
        g.st32(packet + 4, 0);
        g.st32(packet, low);
    }
    const uint32_t e = list + (n << 4);
    g.st32(e, packet);
    g.st32(e + 4, g.ld32(0x72A020u));
    g.st32(e + 8, size);
    g.st32(packet + 8, dest);
    g.st8(packet, static_cast<uint8_t>(size));
    g.st32(e + 0xC, 0x44);
    setReg64(ctx, 5, size64); // a1 = size (the whole register)
    jal(rdram, ctx, runtime, 0x3242E0u, {packet});
    ++n;
    jal(rdram, ctx, runtime, (flags & 1) ? 0x3216F0u : 0x3216E0u, {list, n});
    retVoid(ctx);
}
} // namespace fn_00323fe0

// ===== 0x324118 Call323FE0Mode0 (was 00324118_Call323FE0Mode0.cpp) =====
// 0x324118 Call323FE0Mode0 (a, b, c, d, e, f): returns 0x323FE0(a, 0, b, c, d, e, f, e) (t0 = d, t1 = e, t2 = f, t3 = e)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00324118 {
PS2X_DECOMP(0x324118, Call323FE0Mode0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3), e = reg(ctx, 8), x = reg(ctx, 9);
    setReg(ctx, 11, e);
    setReg(ctx, 10, x);
    setReg(ctx, 9, e);
    setReg(ctx, 8, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x323FE0u, {a, 0u, b, c})), retVoid(ctx));
}
} // namespace fn_00324118

// ===== 0x324158 Call323FE0Mode1 (was 00324158_Call323FE0Mode1.cpp) =====
// 0x324158 Call323FE0Mode1 (a, b, c, d, e, f): returns 0x323FE0(a, 1, b, c, d, e, f, e) (t0 = d, t1 = e, t2 = f, t3 = e)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00324158 {
PS2X_DECOMP(0x324158, Call323FE0Mode1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3), e = reg(ctx, 8), x = reg(ctx, 9);
    setReg(ctx, 11, e);
    setReg(ctx, 10, x);
    setReg(ctx, 9, e);
    setReg(ctx, 8, d);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x323FE0u, {a, 1u, b, c})), retVoid(ctx));
}
} // namespace fn_00324158

// ===== 0x324198 SifCmdInterrupt (was 00324198_SifCmdInterrupt.cpp) =====
// 0x324198 SifCmdInterrupt (): the SIF0 DMA handler: when a command packet arrived (its size byte at the receive buffer +0x72A018 ->
// +0, then cleared) copies it to the stack in quadwords, re-arms the channel (0x321710), and calls the handler of its
// command id (+8): system ids (bit 31) from the table at +0xC (count +0x10), user ids from +0x14 (count +0x18), each
// entry (function, data, gp) called as function(packet, data) with its gp; then ei; returns 0
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
namespace fn_00324198 {
PS2X_DECOMP(0x324198, SifCmdInterrupt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cmd = 0x72A018u;
    const Frame frame(ctx, 0xA0);
    const uint32_t packet = frame.at(0);
    const uint32_t buffer = g.ld32(cmd);
    const uint32_t size = g.ld8(buffer);
    if (size == 0)
    {
        ret(ctx, 0);
        return;
    }
    const int32_t rounded = static_cast<int32_t>(size + 0xF) > -1 ? size + 0xF : size + 0x1E;
    const int32_t quads = rounded >> 4;
    g.st8(buffer, 0);
    for (int32_t i = 0; i < quads; ++i)
    {
        const Quad q = lq(g, buffer + i * 0x10);
        sq(g, packet + i * 0x10, q);
    }
    setReg(ctx, 4, 0);
    setReg(ctx, 5, quads);
    setReg(ctx, 6, buffer + quads * 0x10);
    setReg(ctx, 7, buffer);
    jal(rdram, ctx, runtime, 0x321710u);
    const int32_t id = static_cast<int32_t>(g.ld32(packet + 8));
    uint32_t entry = 0;
    if (id < 0)
    {
        const int32_t index = id & 0x7FFFFFFF;
        if (index < static_cast<int32_t>(g.ld32(cmd + 0x10)))
            entry = index * 0xC + g.ld32(cmd + 0xC);
    }
    else if (id < static_cast<int32_t>(g.ld32(cmd + 0x18)))
        entry = id * 0xC + g.ld32(cmd + 0x14);
    if (entry != 0)
    {
        const uint32_t handler = g.ld32(entry);
        if (handler != 0)
        {
            const uint64_t savedGp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(entry + 8));
            setReg(ctx, 6, handler);
            jal(rdram, ctx, runtime, handler, {packet, g.ld32(entry + 4)});
            setReg64(ctx, 28, savedGp);
        }
    }
    ctx->cop0_status |= 0x10000u; // sync; ei
    // a packet over 0x70 bytes (SIF packets are at most 0x70) runs over the saved s0 / s1 at sp + 0x70 / + 0x80, which
    // the game then restores as they are (more than 0x90 would reach ra)
    if (quads > 7)
        setReg64(ctx, 16, g.ld64(packet + 0x70));
    if (quads > 8)
        setReg64(ctx, 17, g.ld64(packet + 0x80));
    ret(ctx, 0);
}
} // namespace fn_00324198

// ===== 0x3242E0 SyncDCacheRange (was 003242e0_SyncDCacheRange.cpp) =====
// 0x3242E0 SyncDCacheRange (addr, size): write back and invalidate (cache 0x18, DXWBIN) every 64-byte D-cache line from addr & ~0x3F to
// (addr + size - 1) & ~0x3F, the odd ones first then eight at a time; nothing for size <= 0. v0 is left as it was
#include "decomp_d.h"
namespace fn_003242e0 {
PS2X_DECOMP(0x3242E0, SyncDCacheRange, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    // PS2RECOMP-QUIRK: PS2Recomp ignores the cache instructions (no data-cache model), so this only reads TagLo as the
    // game does and changes nothing; on the PS2 it writes back / invalidates the D-cache lines of the range.
    const uint32_t addr = arg(ctx, 0);
    const int32_t size = static_cast<int32_t>(arg(ctx, 1));
    uint32_t endLine = addr + size;
    setReg(ctx, 25, 0xFFFFFFC0u); // t9
    if (size <= 0)
    {
        setReg(ctx, 10, endLine); // t2
        retVoid(ctx);
        return;
    }
    uint32_t line = addr & ~0x3Fu;
    endLine = (endLine - 1) & ~0x3Fu;
    const uint32_t lines = ((endLine - line) >> 6) + 1;
    uint32_t single = lines & 7, blocks = lines >> 3;
    while (single != 0) // one line at a time
    {
        --single;
        line += 0x40;
    }
    while (blocks != 0) // eight lines at a time
    {
        --blocks;
        line += 0x200;
    }
    setReg(ctx, 8, line);       // t0
    setReg(ctx, 9, single);     // t1
    setReg(ctx, 10, blocks);    // t2
    setReg(ctx, 11, lines);     // t3
    retVoid(ctx);
}
} // namespace fn_003242e0

// ===== 0x32438C ReturnLoweringSp (was 0032438c_ReturnLoweringSp.cpp) =====
// 0x32438C ReturnLoweringSp(): just "jr ra". Its delay slot is the next function's first instruction (SifInitRpc's
// addiu sp, sp, -0x40), so on the PS2 it returns with sp 0x40 lower; nothing seems to call it.
#include "ps2x_decomp.h"
namespace fn_0032438c {
PS2X_DECOMP(0x32438C, ReturnLoweringSp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    // PS2RECOMP-QUIRK: PS2Recomp ends this function before the delay slot at 0x324390, so sp is left as it was; the EE
    // runs that delay slot (sp -= 0x40). Kept as PS2Recomp has it, the tested reference.
    retVoid(ctx);
}
} // namespace fn_0032438c

// ===== 0x324390 SifInitRpc (was 00324390_SifInitRpc.cpp) =====
// 0x324390 SifInitRpc (): once (0x687554, set with interrupts off): SifInitCmd (0x323C48), then with interrupts off the RPC
// state at 0x72BA40 (+0 1, +4 the 0x72A240 packet buffer, +0x14 the 0x72AA40 receive buffer and +0x1C 0x72B240, all
// uncached, sizes 0x20 at +8 / +0x18 / +0x20) and the system commands 0x80000008-0x8000000A and 0x8000000C (0x323F18
// with handlers 0x324690, 0x324908, 0x324B28, 0x3247A0); unless SIF register 0x80000002 (0x321730) is already set,
// sends command 0x80000002 (0x324118, 0x10 bytes from 0x72A280 with +0xC = 1), waits for 0x323C20(0) and sets that
// register to 1 (0x321720, a tail jump)
#include "decomp_d.h"
namespace fn_00324390 {
PS2X_DECOMP(0x324390, SifInitRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t tail = 0x326EE0u;
    {
        const Frame frame(ctx, 0x40);
        jal(rdram, ctx, runtime, 0x326E90u);
        const uint32_t done = g.ld32(0x687554u);
        setReg(ctx, 3, 0x680000u);
        setReg(ctx, 2, done);
        if (done == 0)
        {
            g.st32(0x687554u, 1);
            jal(rdram, ctx, runtime, 0x326EE0u);
            jal(rdram, ctx, runtime, 0x323C48u);
            jal(rdram, ctx, runtime, 0x326E90u);
            const uint32_t rpc = 0x72BA40u, packet = 0x72A240u;
            const uint32_t recv = 0x72AA40u | 0x20000000u, other = 0x72B240u | 0x20000000u;
            g.st32(rpc + 0x20, 0x20);
            g.st32(rpc, 1);
            g.st32(rpc + 0x14, recv);
            g.st32(rpc + 4, packet | 0x20000000u);
            g.st32(rpc + 0x1C, other);
            g.st32(rpc + 8, 0x20);
            g.st32(rpc + 0xC, 0);
            g.st32(rpc + 0x10, 0);
            g.st32(rpc + 0x18, 0x20);
            g.st32(rpc + 0x24, 0);
            setReg(ctx, 7, other);
            setReg(ctx, 8, 0x730000u);
            jal(rdram, ctx, runtime, 0x323F18u, {0x80000008u, 0x324690u, rpc});
            jal(rdram, ctx, runtime, 0x323F18u, {0x80000009u, 0x324908u, rpc});
            jal(rdram, ctx, runtime, 0x323F18u, {0x8000000Au, 0x324B28u, rpc});
            jal(rdram, ctx, runtime, 0x323F18u, {0x8000000Cu, 0x3247A0u, rpc});
            jal(rdram, ctx, runtime, 0x326EE0u);
            jal(rdram, ctx, runtime, 0x321730u, {0x80000002u});
            if (reg64(ctx, 2) != 0)
            {
                retVoid(ctx);
                return;
            }
            g.st32(packet + 0x4C, 1);
            setReg(ctx, 7, 0);
            setReg(ctx, 8, 0);
            setReg(ctx, 9, 0);
            jal(rdram, ctx, runtime, 0x324118u, {0x80000002u, packet + 0x40, 0x10});
            do
                jal(rdram, ctx, runtime, 0x323C20u, {0});
            while (reg64(ctx, 2) == 0);
            setReg(ctx, 4, 0x80000002u);
            setReg(ctx, 5, 1);
            tail = 0x321720u;
        }
    }
    tailJump(ctx, tail);
}
} // namespace fn_00324390

// ===== 0x324530 Call323EC8AndClear7554 (was 00324530_Call323EC8AndClear7554.cpp) =====
// 0x324530 Call323EC8AndClear7554 (...): calls 0x323EC8, then clears the word at 0x687554; v0 is left as 0x680000 (the high half of that address)
#include "decomp_d.h"
namespace fn_00324530 {
PS2X_DECOMP(0x324530, Call323EC8AndClear7554, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x323EC8u);
    g.st32(0x687554u, 0);
    ret(ctx, 0x680000u);
}
} // namespace fn_00324530

// ===== 0x324558 AllocIdSlot (was 00324558_AllocIdSlot.cpp) =====
// 0x324558 AllocIdSlot (table): with interrupts off (0x326E90 ... 0x326EE0), takes the first free one of table->+8 slots (0x40 bytes each
// at table->+4, free when bit 0 of +0x10 is clear): +0x10 = (index << 16) | 5, +0x14 = itself, +0x18 = the next id from
// the counter table->+0 (never 0); returns it, or 0 when all are taken
#include "decomp_d.h"
namespace fn_00324558 {
PS2X_DECOMP(0x324558, AllocIdSlot, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x326E90u);
    const int32_t n = static_cast<int32_t>(g.ld32(table + 8));
    uint32_t slot = g.ld32(table + 4);
    for (int32_t i = 0; i < n; ++i, slot += 0x40)
    {
        if (g.ld32(slot + 0x10) & 1)
            continue;
        g.st32(slot + 0x10, (static_cast<uint32_t>(i) << 16) | 5);
        const uint32_t counter = g.ld32(table);
        uint32_t id = counter + 1;
        g.st32(table, id);
        if (id == 1)
        {
            g.st32(table, counter + 2);
            id = 1;
        }
        g.st32(slot + 0x14, slot);
        g.st32(slot + 0x18, id);
        jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, slot);
        return;
    }
    jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, 0);
}
} // namespace fn_00324558

// ===== 0x324600 ClearBit0Field10 (was 00324600_ClearBit0Field10.cpp) =====
// 0x324600 ClearBit0Field10(obj): +0x18 = 0 and bit 0 of +0x10 cleared.
#include "ps2x_decomp.h"
namespace fn_00324600 {
PS2X_DECOMP(0x324600, ClearBit0Field10, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x10, g.ld32(obj + 0x10) & ~1u);
    retVoid(ctx);
}
} // namespace fn_00324600

// ===== 0x324620 NextRingSlot (was 00324620_NextRingSlot.cpp) =====
// 0x324620 NextRingSlot(ring): ring = {..., slots +0x14, count +0x18, ..., position +0x24}: k = position % count
// (signed), position = k + 1, returns slots + k * 64. A count of 0 runs the break the compiler put there (as the
// original; the remainder is then the position itself, as the EE gives).
#include "ps2x_decomp.h"
namespace fn_00324620 {
PS2X_DECOMP(0x324620, NextRingSlot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ring = arg(ctx, 0);
    const int32_t position = static_cast<int32_t>(g.ld32(ring + 0x24)), count = static_cast<int32_t>(g.ld32(ring + 0x18));
    int32_t k;
    if (count == 0)
        k = position;
    else if (count == -1 && position == INT32_MIN)
        k = 0;
    else
        k = position % count;
    if (count == 0)
        runtime->handleBreak(rdram, ctx);
    const uint32_t slots = g.ld32(ring + 0x14);
    g.st32(ring + 0x24, static_cast<uint32_t>(k) + 1);
    ret(ctx, slots + (static_cast<uint32_t>(k) << 6));
}
} // namespace fn_00324620

// ===== 0x324650 GetEntry64 (was 00324650_GetEntry64.cpp) =====
// 0x324650 GetEntry64 (table, i): entry i (0x40 bytes each) of the array at table->+0x1C when 0 <= i < table->+0x20; else returns what
// 0x324620 gives (the error path; registers passed through)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00324650 {
PS2X_DECOMP(0x324650, GetEntry64, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), i = arg(ctx, 1);
    // PS2RECOMP-QUIRK: bltz on i tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(i) >= 0 &&
        static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(sext(g.ld32(table + 0x20))))
    {
        ret(ctx, g.ld32(table + 0x1C) + (i << 6));
        return;
    }
    (static_cast<void>(jal(rdram, ctx, runtime, 0x324620u)), retVoid(ctx));
}
} // namespace fn_00324650

// ===== 0x324690 FinishRpcRequest (was 00324690_FinishRpcRequest.cpp) =====
// 0x324690 FinishRpcRequest (req): for the client at req+0x1C: command 0x8000000A (req+0x20) runs the client's end callback +0x1C (when
// set) with its own gp (+0x18) on its argument +0x20; command 0x80000009 copies req +0x24, +0x28 to client +0x24, +0x14;
// then signals the client's semaphore +8 (0x321350, when not negative), frees +0 with 0x324600 and clears it
#include "decomp_d.h"
namespace fn_00324690 {
PS2X_DECOMP(0x324690, FinishRpcRequest, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0), cmd = g.ld32(req + 0x20);
    uint32_t client = g.ld32(req + 0x1C);
    if (cmd == 0x8000000Au)
    {
        const uint32_t fn = g.ld32(client + 0x1C);
        if (fn != 0)
        {
            const uint64_t gp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(client + 0x18));
            setReg(ctx, 4, g.ld32(client + 0x20));
            jal(rdram, ctx, runtime, fn);
            setReg64(ctx, 28, gp);
            client = g.ld32(req + 0x1C);
        }
    }
    else if (cmd == 0x80000009u)
    {
        g.st32(client + 0x24, g.ld32(req + 0x24));
        g.st32(client + 0x14, g.ld32(req + 0x28));
    }
    const uint32_t sema = g.ld32(client + 8);
    if (static_cast<int32_t>(sema) >= 0)
        jal(rdram, ctx, runtime, 0x321350u, {sema});
    jal(rdram, ctx, runtime, 0x324600u, {g.ld32(client)});
    g.st32(client, 0);
    retVoid(ctx);
}
} // namespace fn_00324690

// ===== 0x324760 SendRpc8With (was 00324760_SendRpc8With.cpp) =====
// 0x324760 SendRpc8With (a0, a1, a2, req): 0x324158(0x80000008, req, 0x40, req->+0x24, t0 = req->+0x28, t1 = req->+0x2C); returns 0x800 when
// that gives 0, else 0
#include "decomp_d.h"
namespace fn_00324760 {
PS2X_DECOMP(0x324760, SendRpc8With, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 3);
    setReg(ctx, 8, g.ld32(req + 0x28));
    setReg(ctx, 9, g.ld32(req + 0x2C));
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, req, 0x40u, g.ld32(req + 0x24)});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x800u);
}
} // namespace fn_00324760

// ===== 0x3247A0 SendRequestC (was 003247a0_SendRequestC.cpp) =====
// 0x3247A0 SendRequestC (req, id): e = 0x324650(id, req->+0x10 >> 16) when bit 2 of req->+0x10 is set, else 0x324620(id); copies req's +0x14,
// +0x1C into e, +0x20 = 0x8000000C, +0x24/+0x28/+0x2C = req's +0x20/+0x24/+0x28; then 0x324158(0x80000008, e, 0x40, those
// three); when that gives 0, goes on in 0x3282B0(0x800, 0x324760, e) (a tail call); else returns it
#include "decomp_d.h"
namespace fn_003247a0 {
PS2X_DECOMP(0x3247A0, SendRequestC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0), id = arg(ctx, 1);
    const uint32_t flags = g.ld32(req + 0x10);
    const uint32_t e = (flags & 4) ? jal(rdram, ctx, runtime, 0x324650u, {id, flags >> 16})
                                   : jal(rdram, ctx, runtime, 0x324620u, {id, flags});
    const uint32_t a = g.ld32(req + 0x14), b = g.ld32(req + 0x1C);
    g.st32(e + 0x14, a);
    g.st32(e + 0x1C, b);
    g.st32(e + 0x20, 0x8000000Cu);
    g.st32(e + 0x24, g.ld32(req + 0x20));
    g.st32(e + 0x28, g.ld32(req + 0x24));
    g.st32(e + 0x2C, g.ld32(req + 0x28));
    setReg(ctx, 9, g.ld32(req + 0x28));
    const uint32_t x = g.ld32(req + 0x20);
    setReg(ctx, 8, g.ld32(req + 0x24));
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, e, 0x40u, x});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, 0x800);
    setReg(ctx, 5, 0x324760u);
    setReg(ctx, 6, e);
    tailJump(ctx, 0x3282B0u);
}
} // namespace fn_003247a0

// ===== 0x324878 FindById (was 00324878_FindById.cpp) =====
// 0x324878 FindById (id, obj): looks through the groups from obj->+0x28 (next at +0x14), each with a list of items from
// +8 (next at +0x38), for the item whose first word is id; returns it, or 0
#include "decomp_d.h"
namespace fn_00324878 {
PS2X_DECOMP(0x324878, FindById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 4);
    for (uint32_t group = g.ld32(arg(ctx, 1) + 0x28); group != 0; group = g.ld32(group + 0x14))
        for (uint32_t item = g.ld32(group + 8); item != 0; item = g.ld32(item + 0x38))
            if (sext(g.ld32(item)) == id)
            {
                ret(ctx, item);
                return;
            }
    ret(ctx, 0);
}
} // namespace fn_00324878

// ===== 0x3248C8 SendRpc8 (was 003248c8_SendRpc8.cpp) =====
// 0x3248C8 SendRpc8 (a0, a1, a2, req): 0x324158(0x80000008, req, 0x40, 0, t0 = 0, t1 = 0); returns 0x800 when that gives 0, else 0
#include "decomp_d.h"
namespace fn_003248c8 {
PS2X_DECOMP(0x3248C8, SendRpc8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t req = arg(ctx, 3);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, req, 0x40u, 0u});
    ret(ctx, reg64(ctx, 2) != 0 ? 0u : 0x800u);
}
} // namespace fn_003248c8

// ===== 0x324908 SendRequest9 (was 00324908_SendRequest9.cpp) =====
// 0x324908 SendRequest9 (req, id): e = 0x324620(id) (the slot); e->+0x1C = req->+0x1C, +0x14 = req->+0x14, +0x20 = 0x80000009; with
// r = 0x324878(req->+0x20, id), +0x24 = r and +0x28 = r->+8 (both 0 without r); then 0x324158(0x80000008, e, 0x40, 0,
// t0 = 0, t1 = 0); when that gives 0, goes on in 0x3282B0(0x800, 0x3248C8, e) (a tail call); else returns it
#include "decomp_d.h"
namespace fn_00324908 {
PS2X_DECOMP(0x324908, SendRequest9, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0), id = arg(ctx, 1);
    const uint32_t e = jal(rdram, ctx, runtime, 0x324620u, {id});
    const uint32_t a = g.ld32(req + 0x1C), b = g.ld32(req + 0x14);
    g.st32(e + 0x1C, a);
    g.st32(e + 0x14, b);
    g.st32(e + 0x20, 0x80000009u);
    const uint32_t r = jal(rdram, ctx, runtime, 0x324878u, {g.ld32(req + 0x20), id});
    if (r != 0)
    {
        g.st32(e + 0x24, r);
        g.st32(e + 0x28, g.ld32(r + 8));
    }
    else
    {
        g.st32(e + 0x24, 0);
        g.st32(e + 0x28, 0);
    }
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0);
    jal(rdram, ctx, runtime, 0x324158u, {0x80000008u, e, 0x40u, 0u});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, 0x800);
    setReg(ctx, 5, 0x3248C8u);
    setReg(ctx, 6, e);
    tailJump(ctx, 0x3282B0u);
}
} // namespace fn_00324908

// ===== 0x3249D8 SifBindRpc (was 003249d8_SifBindRpc.cpp) =====
// 0x3249D8 SifBindRpc (client, id, mode): clears client->+0x10 and +0x24; takes a request slot (0x324558(0x72BA40), -1 without one): client->+0
// = slot, +4 = the slot's +0x18; the slot gets +0x20 = id, +0x14 = itself, +0x1C = client; sends it (0x324118(0x80000009, slot,
// 0x40, 0, 0, 0), -2 when that fails, with the slot freed by 0x324600); with mode bit 0 (no wait) client->+8 = -1 and 0;
// else a semaphore (CreateSema 0x321320, init 0, max 1, option 0x6B2768; -3 when it fails) in client->+8 is waited on
// (0x321360) before it is deleted (0x321330); 0
#include "decomp_d.h"
namespace fn_003249d8 {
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
} // namespace fn_003249d8

// ===== 0x324B28 CopyRequestToSlot (was 00324b28_CopyRequestToSlot.cpp) =====
// 0x324B28 CopyRequestToSlot (req): slot = req->+0x34, q = slot->+0x40: appends slot to q's list (first q->+0xC, last q->+0x10, link +0x3C), copies
// the request fields into the slot (+0x20 = +0x14, +0x1C, +0x24 = +0x20, +0xC = +0x24, +0x28, +0x2C, +0x30, +0x34 = +0x10), then
// when q->+0 >= 0 and q->+4 is 0, goes on in 0x3220C0(q->+0, slot, q) (a tail call)
#include "decomp_d.h"
namespace fn_00324b28 {
PS2X_DECOMP(0x324B28, CopyRequestToSlot, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 0);
    const uint32_t slot = g.ld32(req + 0x34);
    const uint32_t q = g.ld32(slot + 0x40);
    const uint32_t first = g.ld32(q + 0xC);
    if (first != 0)
        g.st32(g.ld32(q + 0x10) + 0x3C, slot);
    else
        g.st32(q + 0xC, slot);
    g.st32(q + 0x10, slot);
    const uint32_t a = g.ld32(req + 0x14), b = g.ld32(req + 0x1C);
    g.st32(slot + 0x20, a);
    g.st32(slot + 0x1C, b);
    g.st32(slot + 0x24, g.ld32(req + 0x20));
    g.st32(slot + 0xC, g.ld32(req + 0x24));
    g.st32(slot + 0x28, g.ld32(req + 0x28));
    g.st32(slot + 0x2C, g.ld32(req + 0x2C));
    uint32_t v0 = g.ld32(req + 0x30);
    g.st32(slot + 0x30, v0);
    g.st32(slot + 0x34, g.ld32(req + 0x10));
    const uint32_t id = g.ld32(q);
    setReg(ctx, 5, slot);
    setReg(ctx, 6, q);
    setReg(ctx, 4, id);
    if (static_cast<int32_t>(id) >= 0)
    {
        v0 = g.ld32(q + 4);
        if (v0 == 0)
        {
            setReg(ctx, 2, v0);
            tailJump(ctx, 0x3220C0u);
            return;
        }
    }
    ret(ctx, v0);
}
} // namespace fn_00324b28

// ===== 0x324BB8 SifCallRpc (was 00324bb8_SifCallRpc.cpp) =====
// 0x324BB8 SifCallRpc (cd, fno, mode, send, ssize, recv, rsize, end, stack: endParam) (libkernel): a packet from 0x324558(0x72BA40) (-1 when none)
// gets fno, ssize, recv, rsize, itself (+0x14), cd (+0x1C) and cd +0x24; cd gets the packet, its +0x18, end, endParam and gp;
// unless mode & 2 the buffers are written back from the data cache (0x3242E0: once when send == recv, with the larger
// size); mode & 1 (no wait): cd +8 = -1, packet +0x30 = (end set), SifSendCmd 0x324118(0x8000000A, packet, 0x40, send, t0 =
// cd +0x14, t1 = ssize): 0, or -2 with the packet freed (0x324600); else a semaphore (0x321320; -3 when none) is waited on
// (0x321360) after the send and deleted (0x321330): 0, or -2 when the send failed
#include "decomp_d.h"
namespace fn_00324bb8 {
PS2X_DECOMP(0x324BB8, SifCallRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inArgs = reg(ctx, 29);
    const Frame frame(ctx, 0xC0);
    const uint32_t cd = arg(ctx, 0), fno = arg(ctx, 1), mode = arg(ctx, 2), recv = arg(ctx, 5);
    const uint64_t send64 = reg64(ctx, 7), ssize = reg64(ctx, 8), recv64 = reg64(ctx, 9), rsize = reg64(ctx, 10),
                   end = reg64(ctx, 11);
    const uint32_t packet = jal(rdram, ctx, runtime, 0x324558u, {0x72BA40u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(cd + 0x20, g.ld32(inArgs));
    g.st32(cd + 4, g.ld32(packet + 0x18));
    g.st32(cd, packet);
    g.st32(cd + 0x1C, static_cast<uint32_t>(end));
    g.st32(cd + 0x18, reg(ctx, 28));
    g.st32(packet + 0x20, fno);
    g.st32(packet + 0x24, static_cast<uint32_t>(ssize));
    g.st32(packet + 0x28, recv);
    g.st32(packet + 0x2C, static_cast<uint32_t>(rsize));
    g.st32(packet + 0x14, packet);
    const uint32_t server = g.ld32(cd + 0x24);
    g.st32(packet + 0x1C, cd);
    g.st32(packet + 0x34, server);
    auto writeBack = [&](uint64_t from, uint64_t bytes) {
        setReg64(ctx, 4, from);
        setReg64(ctx, 5, bytes);
        jal(rdram, ctx, runtime, 0x3242E0u);
    };
    if (!(mode & 2))
    {
        if (send64 == recv64)
            writeBack(send64, static_cast<int64_t>(ssize) < static_cast<int64_t>(rsize) ? rsize : ssize);
        else
        {
            // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
            if (static_cast<int32_t>(ssize) > 0)
                writeBack(send64, ssize);
            if (static_cast<int32_t>(rsize) > 0)
                writeBack(recv64, rsize);
        }
    }
    auto sendCmd = [&]() {
        setReg64(ctx, 7, send64);
        setReg(ctx, 8, g.ld32(cd + 0x14));
        setReg64(ctx, 9, ssize);
        jal(rdram, ctx, runtime, 0x324118u, {0x8000000Au, packet, 0x40});
        return reg64(ctx, 2) != 0;
    };
    if (mode & 1)
    {
        g.st32(packet + 0x30, end != 0 ? 1u : 0u);
        g.st32(cd + 8, 0xFFFFFFFFu);
        if (sendCmd())
        {
            ret(ctx, 0);
            return;
        }
        jal(rdram, ctx, runtime, 0x324600u, {packet});
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    g.st32(frame.at(8), 0);
    g.st32(frame.at(0x14), 0x6B2778u);
    g.st32(frame.at(4), 1);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)});
    g.st32(cd + 8, sema);
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(sema) < 0)
    {
        jal(rdram, ctx, runtime, 0x324600u, {packet});
        ret(ctx, 0xFFFFFFFDu);
        return;
    }
    g.st32(packet + 0x30, 1);
    if (!sendCmd())
    {
        jal(rdram, ctx, runtime, 0x321330u, {g.ld32(cd + 8)});
        jal(rdram, ctx, runtime, 0x324600u, {packet});
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(cd + 8)});
    jal(rdram, ctx, runtime, 0x321330u, {g.ld32(cd + 8)});
    ret(ctx, 0);
}
} // namespace fn_00324bb8

// ===== 0x324DB8 OwnerMatches324DB8 (was 00324db8_OwnerMatches324DB8.cpp) =====
// 0x324DB8 OwnerMatches324DB8 (h): 1 when h->+0 is set, h->+4 equals its +0x18 and bit 1 of its +0x10 is set, else 0
#include "decomp_d.h"
namespace fn_00324db8 {
PS2X_DECOMP(0x324DB8, OwnerMatches324DB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t h = arg(ctx, 0), o = g.ld32(h);
    ret(ctx, (o != 0 && g.ld32(h + 4) == g.ld32(o + 0x18) && (g.ld32(o + 0x10) & 1u) != 0) ? 1u : 0u);
}
} // namespace fn_00324db8

// ===== 0x324E10 CreateSemas75E8 (was 00324e10_CreateSemas75E8.cpp) =====
// 0x324E10 CreateSemas75E8 (): once (while the id at 0x6875E8 is -1) makes two semaphores with 0x321320 (CreateSema) from one SemaParam
// block in a 0x40-byte stack frame (count 1, max 1, name 0x6B2790 then 0x6B27A0): ids at 0x6875E8 and 0x6875EC
#include "decomp_d.h"
namespace fn_00324e10 {
PS2X_DECOMP(0x324E10, CreateSemas75E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = g.ld32(0x6875E8u);
    if (id != 0xFFFFFFFFu)
    {
        ret(ctx, id);
        return;
    }
    const Frame frame(ctx, 0x40);
    g.st32(frame.at(4), 1);
    g.st32(frame.at(0x14), 0x6B2790u);
    g.st32(frame.at(8), 1);
    g.st32(0x6875E8u, jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)}));
    g.st32(frame.at(0x14), 0x6B27A0u);
    g.st32(0x6875ECu, jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)}));
    retVoid(ctx);
}
} // namespace fn_00324e10

// ===== 0x324E88 ClaimSlot72CFC0 (was 00324e88_ClaimSlot72CFC0.cpp) =====
// 0x324E88 ClaimSlot72CFC0 (): after 0x324E10 (the semaphores), under the semaphore at 0x6875E8 (WaitSema 0x321360 / SignalSema
// 0x321340): the first of the 32 16-byte slots at 0x72CFC0 whose +4 is 0 gets 0x10000000 there and is returned; 0
// when all are taken
#include "decomp_d.h"
namespace fn_00324e88 {
PS2X_DECOMP(0x324E88, ClaimSlot72CFC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, 0x324E10u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E8u)});
    for (uint32_t slot = 0x72CFC0u; slot < 0x72CFC0u + 0x200; slot += 0x10)
        if (g.ld32(slot + 4) == 0)
        {
            g.st32(slot + 4, 0x10000000u);
            jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u), 0x10000000u});
            ret(ctx, slot);
            return;
        }
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u), 0x10000000u});
    ret(ctx, 0);
}
} // namespace fn_00324e88

// ===== 0x324F10 SifCallRpcRetry (was 00324f10_SifCallRpcRetry.cpp) =====
// 0x324F10 SifCallRpcRetry (a0..t3, stack args s0, s1): calls 0x324BB8 (SifCallRpc) with the same eight register arguments and the first stack
// argument, up to 101 times: returns 0 once the result is not negative; returns 1 at once when the second stack argument is
// set (no retry); else waits (0x322160(wait * 1000), wait 1, 2, 4 .. 128) and tries again; 1 when every try failed
#include "decomp_d.h"
namespace fn_00324f10 {
PS2X_DECOMP(0x324F10, SifCallRpcRetry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t callerArgs = frame.at(0xC0); // the caller's outgoing stack arguments
    g.st32(frame.at(0x10), arg(ctx, 0));
    g.st32(frame.at(0x14), arg(ctx, 1));
    const uint64_t a2 = reg64(ctx, 6), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10),
                   t3 = reg64(ctx, 11);
    uint32_t wait = 1, failed = 0;
    for (int tries = 0; tries < 101; ++tries)
    {
        g.st32(frame.at(0), g.ld32(callerArgs));
        setReg(ctx, 4, g.ld32(frame.at(0x10)));
        setReg(ctx, 5, g.ld32(frame.at(0x14)));
        setReg64(ctx, 6, a2);
        setReg64(ctx, 7, a3);
        setReg64(ctx, 8, t0);
        setReg64(ctx, 9, t1);
        setReg64(ctx, 10, t2);
        setReg64(ctx, 11, t3);
        failed = jal(rdram, ctx, runtime, 0x324BB8u) >> 31;
        if (failed == 0 || g.ld32(callerArgs + 8) != 0)
            break;
        jal(rdram, ctx, runtime, 0x322160u, {wait * 1000u});
        if (static_cast<int32_t>(wait) < 0x7F)
            wait <<= 1;
    }
    ret(ctx, failed);
}
} // namespace fn_00324f10

// ===== 0x325000 LockedEntry72CFC0 (was 00325000_LockedEntry72CFC0.cpp) =====
// 0x325000 LockedEntry72CFC0 (i): 0x324E10() (makes the semaphores), 0x321360(the one at 0x6875E8) (WaitSema), then 0x321340(it)
// (SignalSema); returns entry i (16 bytes each) of the table at 0x72CFC0 for i < 32, else 0
#include "decomp_d.h"
namespace fn_00325000 {
PS2X_DECOMP(0x325000, LockedEntry72CFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t i = reg64(ctx, 4);
    jal(rdram, ctx, runtime, 0x324E10u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E8u)});
    const uint32_t entry = (static_cast<uint32_t>(i) << 4) + 0x72CFC0u;
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u)});
    ret(ctx, i < 0x20 ? entry : 0u);
}
} // namespace fn_00325000

// ===== 0x325070 FileIoRpcDone (was 00325070_FileIoRpcDone.cpp) =====
// 0x325070 FileIoRpcDone (data) (the file I/O client's RPC end callback): the answer slot (data +0xC when 0x6875E0 is set,
// else 0; noted at 0x6875D8) is the 0x440-byte block at 0x72C740 + slot * 0x440, read uncached: result, command, buffer,
// size; a result of 0 or more copies size bytes from +0x10 to the buffer (memcpy 0x1D7F70); then by command (a jump
// table at 0x6B27B0): 2 copies the two partial-line pieces (+0x24 / +0x64, counts +0x14 / +0x18, to +0x1C / +0x20,
// cached and uncached), 11 the 0x144-byte stat (when the buffer's first word is above 0), 12 the 0x40-byte one, 23 /
// 25 / 26 up to 0x400 bytes from +0x1C; a result of 0 or more signals the caller (0x321350), a negative one frees that
// handle from the 32 open-file slots at 0x687558 (-1)
#include "decomp_d.h"
namespace fn_00325070 {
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
} // namespace fn_00325070

// ===== 0x325428 GetSemaphore75E4 (was 00325428_GetSemaphore75E4.cpp) =====
// 0x325428 GetSemaphore75E4 (): the semaphore id at 0x6875E4, made on first use (when it is -1) by 0x321320 (CreateSema) with
// {count 1 at +4, max 1 at +8, 0x6B2818 at +0x14} at the bottom of a 0x40-byte stack frame
#include "decomp_d.h"
namespace fn_00325428 {
PS2X_DECOMP(0x325428, GetSemaphore75E4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t id = g.ld32(0x6875E4u);
    if (id != 0xFFFFFFFFu)
    {
        ret(ctx, id);
        return;
    }
    const Frame frame(ctx, 0x40);
    g.st32(frame.at(4), 1);
    g.st32(frame.at(0x14), 0x6B2818u);
    g.st32(frame.at(8), 1);
    const uint32_t made = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0)});
    g.st32(0x6875E4u, made);
    retVoid(ctx);
}
} // namespace fn_00325428

// ===== 0x325480 Call325428ThenSignal (was 00325480_Call325428ThenSignal.cpp) =====
// 0x325480 Call325428ThenSignal (...): calls 0x325428, then 0x321360(the word at 0x6875E4); returns 0
#include "decomp_d.h"
namespace fn_00325480 {
PS2X_DECOMP(0x325480, Call325428ThenSignal, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x325428u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E4u)});
    ret(ctx, 0);
}
} // namespace fn_00325480

// ===== 0x3254B0 SignalSema6875E4 (was 003254b0_SignalSema6875E4.cpp) =====
// 0x3254B0 SignalSema6875E4(): SignalSema (0x321340, syscall 0x42) on the semaphore *0x6875E4 (a tail jump)
#include "ps2x_decomp.h"
namespace fn_003254b0 {
PS2X_DECOMP(0x3254B0, SignalSema6875E4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0x680000u); // v0: the address half (the syscall leaves v0 as it is)
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E4u)});
    retVoid(ctx);
}
} // namespace fn_003254b0

// ===== 0x3254C0 CallHandlerThenEi (was 003254c0_CallHandlerThenEi.cpp) =====
// 0x3254C0 CallHandlerThenEi(_, handler): runs an interrupt handler {fn, arg} (when fn is set) as fn(arg) with the
// library's gp *0x72D280 (the caller's gp put back after), then turns interrupts back on (sync; ei)
#include "ps2x_decomp.h"
namespace fn_003254c0 {
PS2X_DECOMP(0x3254C0, CallHandlerThenEi, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t handler = arg(ctx, 1);
    if (const uint32_t fn = g.ld32(handler))
    {
        const uint64_t savedGp = reg64(ctx, 28);
        setReg(ctx, 28, g.ld32(0x72D280u));
        call(rdram, ctx, runtime, fn, {g.ld32(handler + 4u)});
        setReg64(ctx, 28, savedGp);
    }
    ctx->cop0_status |= 0x10000u; // ei
    retVoid(ctx);
}
} // namespace fn_003254c0

// ===== 0x325508 InitFileIoRpc (was 00325508_InitFileIoRpc.cpp) =====
// 0x325508 InitFileIoRpc () (the file I/O client): 0x324390(0), the words 0x72D240 / 0x72D244 = 0, 0x326E90() (0x326EE0() afterwards when it
// was set), SIF command handlers 0x80000011 (0x325070, data 0x72D200) and 0x80000013 (0x3254C0, data 0x72D240) added
// (0x323F18); binds server 0x80000001 into 0x72D1C0 (0x3249D8; -22 when that fails) until it answers (+0x24 set; a busy
// wait of 0x100001 rounds between tries); 0x324E10(), the 32 open-file entries at 0x72CFC0 cleared (+4) under the
// semaphore at 0x6875E8 (0x321360 / 0x321340); call 0xFF (0x324F10, buffers 0x72C740 / 0x72CB80 in 0x72BA80, answer 8 bytes
// at 0x72C700; 0xFFFEFFFF when it fails): its first word goes to 0x72D1E8, 0x6875E0 = (the second word is 2), 0x6875DC
// = 1, returns 0
#include "decomp_d.h"
namespace fn_00325508 {
PS2X_DECOMP(0x325508, InitFileIoRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t cd = 0x72D1C0u, reply = 0x72C700u;
    jal(rdram, ctx, runtime, 0x324390u, {0});
    g.st32(0x72D240u, 0);
    g.st32(0x72D244u, 0);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasSet = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x323F18u, {0x80000011u, 0x325070u, 0x72D200u});
    jal(rdram, ctx, runtime, 0x323F18u, {0x80000013u, 0x3254C0u, 0x72D240u});
    if (wasSet != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {cd, 0x80000001u, 0});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            ret(ctx, 0xFFFFFFEAu);
            return;
        }
        if (g.ld32(cd + 0x24) != 0)
            break;
        for (volatile uint32_t spin = 0x100000; spin != 0xFFFFFFFFu; spin = spin - 1)
        {
        } // the game's busy wait before it tries again
    }
    jal(rdram, ctx, runtime, 0x324E10u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E8u)});
    for (uint32_t entry = 0x72CFC0u; entry < 0x72D1C0u; entry += 0x10)
        g.st32(entry + 4, 0);
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u)});
    g.st32(0x72BA80u, 0x72C740u);
    g.st32(0x72BA84u, 0x72CB80u);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, 8);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 8);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {cd, 0xFF, 0, 0x72BA80u});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFEFFFFu);
        return;
    }
    g.st32(0x72D1E8u, g.ld32(reply | 0x20000000u)); // the answer, read uncached
    g.st32(frame.at(0x10), g.ld32((reply + 4) | 0x20000000u));
    g.st32(0x6875DCu, 1);
    g.st32(0x6875E0u, g.ld32(frame.at(0x10)) == 2 ? 1u : 0u);
    ret(ctx, 0);
}
} // namespace fn_00325508

// ===== 0x325710 Tag4Differs72D1E8 (was 00325710_Tag4Differs72D1E8.cpp) =====
// 0x325710 Tag4Differs72D1E8 (): 1 when the 4 bytes at 0x72D1E8 differ from those at 0x68753C, from those at the pointer
// in 0x6875F0, and 0x68753C's from that pointer's (memcmp each, stopping at the first that matches); else 0
#include "decomp_d.h"
namespace fn_00325710 {
PS2X_DECOMP(0x325710, Tag4Differs72D1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (jal(rdram, ctx, runtime, 0x312364u, {0x72D1E8u, 0x68753Cu, 4u}) == 0 ||
        jal(rdram, ctx, runtime, 0x312364u, {0x72D1E8u, g.ld32(0x6875F0u), 4u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, jal(rdram, ctx, runtime, 0x312364u, {0x68753Cu, g.ld32(0x6875F0u), 4u}) != 0 ? 1u : 0u);
}
} // namespace fn_00325710

// ===== 0x3257A0 Reset72D1E8 (was 003257a0_Reset72D1E8.cpp) =====
// 0x3257A0 Reset72D1E8 (): clears the word at 0x6875DC and memset(0x72D1E8, 0, 4); returns 0
#include "decomp_d.h"
namespace fn_003257a0 {
PS2X_DECOMP(0x3257A0, Reset72D1E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6875DCu, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {0x72D1E8u, 0u, 4u});
    ret(ctx, 0);
}
} // namespace fn_003257a0

// ===== 0x3257D8 sceOpen (was 003257d8_sceOpen.cpp) =====
// 0x3257D8 sceOpen (name, flags, mode, ...) (the file I/O client, call 0): the variable arguments are kept on the stack (+0x120..);
// under the RPC lock (0x325480(0) / 0x3254B0(); the client set up first by 0x325508 when 0x6875DC is 0): 0xFFFEFFFC when
// 0x325710() says the client is busy, -19 when no file entry is free (0x324E88); the name (up to 0x400 bytes, cut at
// 0x3FF) goes to 0x72BAD4, flags without bit 31, mode and the entry index to the request at 0x72BAC0 with a semaphore
// (0x321320, name 0x6B2830); RPC 0x324F10 (0x418 bytes, answer at 0x72C700): -11 when it fails or the answer word is 0;
// then it waits (0x321360); a negative handle frees the entry (+4 = 0, under the semaphore at 0x6875E8) and is returned;
// else the entry gets the handle (+0) and the flags (+4 |= flags) and its index is returned
#include "decomp_d.h"
namespace fn_003257d8 {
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
} // namespace fn_003257d8

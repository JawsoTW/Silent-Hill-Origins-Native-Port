// Hand-written game functions 0x325A68 to 0x328648 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x325A68 QueryDeviceRpc
//   0x325BE0 sceLseek
//   0x325E20 sceRead
//   0x326090 sceIoctl
//   0x326448 sceStdioGetstat
//   0x326628 BindRpc80000003
//   0x3266B0 Query324BB8Small
//   0x326720 Query324BB8Mode2
//   0x326798 Forward326798To326720
//   0x3267C8 BindRpc80000006
//   0x3268C8 Tag4Differs72D6A8
//   0x326968 CallNamedRpc
//   0x326B90 Call326968WithFrame
//   0x326BD8 LoadModuleRequest
//   0x326D30 ResetIfFlag40000
//   0x326D80 LoadModuleNamed
//   0x326E90 DisableInterrupts
//   0x326EE0 EnableInterrupts
//   0x326EF8 CreateMallocSemas
//   0x326F60 CopyWords
//   0x326F98 FindWord
//   0x326FD8 FindAddress_326FD8
//   0x326FF0 FindKernelPatchSlots
//   0x3270F0 SetSyscall_3270F0
//   0x327100 InitSystem
//   0x327158 SetSyscall_327158
//   0x327168 Copy_327168
//   0x327178 CopyWords327178
//   0x3271B0 GetEntryAddress_3271B0
//   0x3271C0 IsCacheModeZero
//   0x327228 RestoreHandlers687DC8
//   0x3272D8 CopyBytes
//   0x327308 Jump328720_327308
//   0x327310 Call327308ThenJump320F40
//   0x327340 SetSyscall_327340
//   0x327350 Copy_327350
//   0x327360 CopyWords327360
//   0x327398 GetEntryAddress_327398
//   0x3273A8 RestoreKernelHandlers
//   0x327480 StoreAndEret
//   0x3274F0 Jump327480Port1000
//   0x327500 Jump327480Port1010
//   0x327510 Jump327480Port1020
//   0x327520 InitTimer0Alarms
//   0x327680 EnsureTimer0Running
//   0x327718 ScheduleTimer0Alarm
//   0x3278A8 InsertByDeadline
//   0x327930 UnlinkNode
//   0x327968 Timer0Interrupt
//   0x327C10 GetTimer0Ticks
//   0x327C60 GetTimer0TicksSafe
//   0x327CE0 AllocHandle
//   0x327D50 WithInterruptsOff327CE0
//   0x327DA8 StartTimer
//   0x327E58 WithInterruptsOff327DA8
//   0x327ED8 SetTimerHandler
//   0x327FD0 WithInterruptsOff327ED8
//   0x328050 TimeToCycles
//   0x3280D0 InitFreeList72F740
//   0x328120 CallAndFreeNode
//   0x328180 AddAlarmLocked
//   0x3282B0 AddAlarm
//   0x3283A0 ClearTable72FB48
//   0x3283D8 RunInitTable
//   0x328480 SendRequest1
//   0x3284D0 Call321750Code3
//   0x328500 Call321750Code4
//   0x328530 SendRequest5
//   0x328568 SendRequest6
//   0x3285B0 Call321750Code10
//   0x3285E0 Copy_3285E0
//   0x3285F0 CopyWords3285F0
//   0x328628 GetEntryAddress_328628
//   0x328638 SetSyscall_328638
//   0x328648 RestoreHandlers688938

// ===== 0x325A68 QueryDeviceRpc (was 00325a68_QueryDeviceRpc.cpp) =====
// 0x325A68 QueryDeviceRpc (): with the current device (0x325000(), under 0x325480(1) / 0x3254B0()): -9 when RPC is off (0x6875DC), there is no
// device or it is not open (+4); else the request 0x72BAC0 gets a new semaphore (0x321320, max 1, option 0x6B2848), the
// answer buffer (a word on the stack), 4, the device's +0 and index ((device - 0x72CFC0) >> 4), and SifCallRpcRetry
// (0x324F10(0x72D1C0, 1, 0, request, 0x14, 0x72C700, 4, 0)) sends it: -11 when that fails (device +4 kept) or no reply
// word (0x72C700, uncached) came; else after the semaphore is signalled the answer, or 0 when it is not negative
#include "decomp_d.h"
namespace fn_00325a68 {
PS2X_DECOMP(0x325A68, QueryDeviceRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t req = 0x72BAC0u, reply = 0x72C700u;
    const uint32_t dev = jal(rdram, ctx, runtime, 0x325000u);
    const uint64_t dev64 = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x325480u, {1u});
    if (g.ld32(0x6875DCu) == 0 || dev64 == 0 || g.ld32(dev + 4) == 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF7u);
        return;
    }
    g.st32(req + 0xC, g.ld32(dev));
    g.st32(req + 0x10, static_cast<uint32_t>(static_cast<int32_t>(dev - 0x72CFC0u) >> 4));
    const uint32_t param = frame.at(0x10), answer = frame.at(0x30);
    g.st32(param + 4, 1);
    g.st32(param + 0x14, 0x6B2848u);
    g.st32(param + 8, 0);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {param});
    g.st32(req, sema);
    g.st32(req + 4, answer);
    g.st32(req + 8, 4);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, 0x14);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 1u, 0u, req});
    // PS2RECOMP-QUIRK: bltz / bgez / blez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    g.st32(dev + 4, 0);
    const uint32_t got = g.ld32(reply | 0x20000000u);
    jal(rdram, ctx, runtime, 0x3254B0u);
    if (got == 0)
    {
        jal(rdram, ctx, runtime, 0x321330u, {sema});
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    jal(rdram, ctx, runtime, 0x321360u, {sema});
    jal(rdram, ctx, runtime, 0x321330u, {sema});
    const uint32_t v = g.ld32(answer);
    ret(ctx, static_cast<int32_t>(v) > -1 ? 0u : v);
}
} // namespace fn_00325a68

// ===== 0x325BE0 sceLseek (was 00325be0_sceLseek.cpp) =====
// 0x325BE0 sceLseek (fd, offset, whence) (the file I/O client, call 4): the file entry from 0x325000(fd) under the RPC lock
// (0x325480(4) / 0x3254B0()); -9 when the client is not up (0x6875DC), there is no entry or it is not open (+4); the request
// at 0x72BAC0 gets the handle, offset, whence and entry index, a semaphore (0x321320, name 0x6B2860) and the answer
// address (stack +0x30); a no-wait file (0x8000) puts the semaphore in the table at 0x687558; RPC 0x324F10 (0x1C bytes,
// answer at 0x72C700): -11 when it fails or the answer word is 0; no-wait returns 0, else it waits (0x321360) and returns
// the position the server wrote
#include "decomp_d.h"
namespace fn_00325be0 {
PS2X_DECOMP(0x325BE0, sceLseek, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint32_t offset = arg(ctx, 1), whence = arg(ctx, 2);
    const uint32_t request = 0x72BAC0u, reply = 0x72C700u;
    const uint32_t file = jal(rdram, ctx, runtime, 0x325000u);
    const uint64_t found = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x325480u, {4});
    uint32_t mode = 0;
    if (g.ld32(0x6875DCu) == 0 || found == 0 || (mode = g.ld32(file + 4)) == 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF7u); // -9: a bad file
        return;
    }
    g.st32(request + 0xC, g.ld32(file));
    g.st32(request + 0x18, static_cast<uint32_t>(static_cast<int32_t>(file - 0x72CFC0u) >> 4));
    g.st32(request + 0x10, offset);
    g.st32(request + 0x14, whence);
    g.st32(frame.at(0x14), 1);
    g.st32(frame.at(0x24), 0x6B2860u);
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
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), nowait);
    setReg(ctx, 8, 0x1C);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 4, 0, request});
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
} // namespace fn_00325be0

// ===== 0x325E20 sceRead (was 00325e20_sceRead.cpp) =====
// 0x325E20 sceRead (fd, buf, size) (the file I/O client, call 2): as sceLseek (0x325BE0) with lock 2, the request's buffer and
// size, the entry index at +0x1C and name 0x6B2878; the buffer's cache lines are written back first (0x3242E0(buf,
// size)) unless the file was opened uncached (0x20000000), then the request's (0x3242E0(0x72BAC0, 0x20)); RPC 0x20 bytes;
// returns 0 (no-wait) or the count the server wrote
#include "decomp_d.h"
namespace fn_00325e20 {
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
} // namespace fn_00325e20

// ===== 0x326090 sceIoctl (was 00326090_sceIoctl.cpp) =====
// 0x326090 sceIoctl (fd, request, arg) (the file I/O client, call 5): under the RPC lock (0x325480(5) / 0x3254B0(); the client set up
// first by 0x325508 when 0x6875DC is 0) with 0x72BA88 = arg: -9 for a file not open (0x325000); request 1 answers
// locally whether any no-wait semaphore is pending (table 0x687558) into *arg, 2 / 3 read the 32 / 64-bit status of the
// current buffer (0x72C750 + 0x6875D8 * 0x440, uncached) into *arg (0 returned); others send the handle, request and
// 0x400 bytes of arg (none: size 0) with a semaphore (0x321320, name 0x6B28A8; the request written back, 0x3242E0):
// RPC 0x324F10 (0x420 bytes, answer at 0x72C700): -11 when it fails or the answer word is 0; else it waits (0x321360)
// and returns what the server wrote
#include "decomp_d.h"
namespace fn_00326090 {
PS2X_DECOMP(0x326090, sceIoctl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xC0);
    const uint64_t request64 = reg64(ctx, 5);
    const uint64_t argFull = reg64(ctx, 6);
    const uint32_t argp = arg(ctx, 2);
    const uint32_t request = 0x72BAC0u, reply = 0x72C700u, argAt = 0x72BA88u;
    const uint32_t file = jal(rdram, ctx, runtime, 0x325000u);
    const uint64_t found = reg64(ctx, 2);
    jal(rdram, ctx, runtime, 0x325480u, {5});
    g.st32(argAt, argp);
    if (g.ld32(0x6875DCu) == 0)
        jal(rdram, ctx, runtime, 0x325508u);
    if (found == 0 || g.ld32(file + 4) == 0)
    {
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF7u); // -9
        return;
    }
    g.st32(request + 0x414, 0);
    g.st32(request + 0x418, 0);
    const uint32_t status = (g.ld32(0x6875D8u) * 0x440u + 0x72C750u) | 0x20000000u;
    if (request64 == 2)
    {
        g.st32(argp, g.ld32(status));
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0);
        return;
    }
    if (request64 == 3)
    {
        g.st64(argp, g.ld64(status));
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0);
        return;
    }
    if (request64 == 1)
    {
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875ECu)});
        const uint32_t table = 0x687558u;
        uint32_t i = 0;
        if (g.ld32(table) == 0xFFFFFFFFu)
            for (i = 1; i < 0x20 && g.ld32(table + i * 4) == 0xFFFFFFFFu; ++i)
            {
            }
        g.st32(g.ld32(argAt), i == 0x20 ? 0u : 1u); // 1 while a no-wait request is pending
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875ECu)});
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0);
        return;
    }
    g.st32(request + 0x10, static_cast<uint32_t>(request64));
    g.st32(request + 0xC, g.ld32(file));
    if (argFull == 0)
        g.st32(request + 0x41C, 0);
    else
    {
        g.st32(request + 0x41C, 0x400);
        for (uint32_t o = 0; o < 0x400; ++o)
            g.st8(request + 0x14 + o, g.ld8(argp + o)); // the game copies 32 bytes a round (ldl/ldr when unaligned)
        auto ld64u = [&](uint32_t at) {
            uint64_t v = 0;
            for (int b = 7; b >= 0; --b)
                v = v << 8 | g.ld8(at + b);
            return v;
        };
        setReg64(ctx, 5, ld64u(argp + 0x3E0)); // the registers the copy leaves for the next call
        setReg64(ctx, 7, ld64u(argp + 0x3E8));
        setReg64(ctx, 8, ld64u(argp + 0x3F0));
        setReg64(ctx, 9, ld64u(argp + 0x3F8));
        setReg(ctx, 6, argp + 0x400);
    }
    g.st32(frame.at(0x14), 1);
    g.st32(frame.at(0x24), 0x6B28A8u);
    g.st32(frame.at(0x18), 0);
    const uint32_t sema = jal(rdram, ctx, runtime, 0x321320u, {frame.at(0x10)});
    g.st32(request + 4, frame.at(0x30));
    g.st32(request + 8, 4);
    g.st32(request, sema);
    jal(rdram, ctx, runtime, 0x3242E0u, {request, 0x420});
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, 0x420);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 5, 0, request});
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
    ret(ctx, g.ld32(frame.at(0x30)));
}
} // namespace fn_00326090

// ===== 0x326448 sceStdioGetstat (was 00326448_sceStdioGetstat.cpp) =====
// 0x326448 sceStdioGetstat (name, stat): under the RPC lock (0x325480(0xC) / 0x3254B0(), RPC set up first by 0x325508 when 0x6875DC is 0) the
// name is copied to the request 0x72BAC0 +0x10 (at most 0x3FF bytes and a 0), +0xC = stat, a new semaphore
// SceStdioGetstatSema (0x321320, max 1) at +0, the answer word (on the stack) at +4, +8 = 4; SifCallRpcRetry
// (0x324F10(0x72D1C0, 0xC, 0, request, length + 0x11, 0x72C700, 4, 0)) sends it: -11 when that fails or no reply word
// (0x72C700, read uncached) came (the semaphore deleted, 0x321330); else after waiting on the semaphore (0x321360) and
// deleting it the answer word
#include "decomp_d.h"
namespace fn_00326448 {
PS2X_DECOMP(0x326448, sceStdioGetstat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t name = arg(ctx, 0), stat = arg(ctx, 1);
    const uint32_t request = 0x72BAC0u, reply = 0x72C700u;
    jal(rdram, ctx, runtime, 0x325480u, {0xC});
    if (g.ld32(0x6875DCu) == 0)
        jal(rdram, ctx, runtime, 0x325508u);
    uint32_t n = 0;
    uint8_t c = g.ld8(name);
    g.st8(request + 0x10, c);
    while (c != 0)
    {
        ++n;
        if (!(static_cast<int32_t>(n) < 0x400))
            break;
        c = g.ld8(name + n);
        g.st8(request + 0x10 + n, c);
    }
    if (n == 0x400)
    {
        g.st8(request + 0x40F, 0);
        n = 0x3FF;
    }
    g.st32(request + 0xC, stat);
    g.st32(frame.at(0x14), 1);
    g.st32(frame.at(0x24), 0x6B2968u);
    g.st32(frame.at(0x18), 0);
    jal(rdram, ctx, runtime, 0x321320u, {frame.at(0x10)});
    const uint64_t sema = reg64(ctx, 2);
    auto semaCall = [&](uint32_t fn) {
        setReg64(ctx, 4, sema);
        jal(rdram, ctx, runtime, fn);
    };
    g.st32(request + 4, frame.at(0x30));
    g.st32(request, static_cast<uint32_t>(sema));
    g.st32(request + 8, 4);
    g.st32(frame.at(0), 0);
    g.st32(frame.at(8), 0);
    setReg(ctx, 8, n + 0x11);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324F10u, {0x72D1C0u, 0xC, 0, request});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        semaCall(0x321330u);
        jal(rdram, ctx, runtime, 0x3254B0u);
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    const uint32_t answered = g.ld32(reply | 0x20000000u);
    jal(rdram, ctx, runtime, 0x3254B0u);
    if (answered == 0)
    {
        semaCall(0x321330u);
        ret(ctx, 0xFFFFFFF5u);
        return;
    }
    semaCall(0x321360u);
    semaCall(0x321330u);
    ret(ctx, g.ld32(frame.at(0x30)));
}
} // namespace fn_00326448

// ===== 0x326628 BindRpc80000003 (was 00326628_BindRpc80000003.cpp) =====
// 0x326628 BindRpc80000003 (): binds the RPC client at 0x72D2C0 to server 0x80000003 with 0x3249D8 (sceSifBindRpc), waiting (a 1M-turn
// busy loop) and asking again until the client's server field +0x24 is set; then clears 0x6875F4 and returns 0 (-1 when
// the bind fails)
#include "decomp_d.h"
namespace fn_00326628 {
PS2X_DECOMP(0x326628, BindRpc80000003, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t client = 0x72D2C0u;
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {client, 0x80000003u, 0});
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(client + 0x24) != 0)
            break;
        for (volatile uint32_t n = 0xFFFFF; n != 0xFFFFFFFFu; n = n - 1) // the game's delay loop
        {
        }
    }
    g.st32(0x6875F4u, 0);
    ret(ctx, 0);
}
} // namespace fn_00326628

// ===== 0x3266B0 Query324BB8Small (was 003266b0_Query324BB8Small.cpp) =====
// 0x3266B0 Query324BB8Small (x): 0 while the word at 0x6875F4 is negative; else the word at 0x72D340 = x, 0x324BB8(0x72D2C0, 1, 0,
// 0x72D340, t0 = 4, t1 = 0x72D300, t2 = 4, t3 = 0) with a 0 at the bottom of a 0x30-byte frame; returns the word at
// 0x72D300, or 0 on failure
#include "decomp_d.h"
namespace fn_003266b0 {
PS2X_DECOMP(0x3266B0, Query324BB8Small, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (static_cast<int32_t>(g.ld32(0x6875F4u)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x30);
    g.st32(0x72D340u, arg(ctx, 0));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 4u);
    setReg(ctx, 9, 0x72D300u);
    setReg(ctx, 10, 4u);
    setReg(ctx, 11, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x324BB8u, {0x72D2C0u, 1u, 0u, 0x72D340u});
    ret(ctx, static_cast<int32_t>(r) >= 0 ? g.ld32(0x72D300u) : 0u);
}
} // namespace fn_003266b0

// ===== 0x326720 Query324BB8Mode2 (was 00326720_Query324BB8Mode2.cpp) =====
// 0x326720 Query324BB8Mode2 (x): 0 while the word at 0x6875F4 is negative; else as Query324BB8Small (0x3266B0) with mode 2, returning -1
// on failure
#include "decomp_d.h"
namespace fn_00326720 {
PS2X_DECOMP(0x326720, Query324BB8Mode2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (static_cast<int32_t>(g.ld32(0x6875F4u)) < 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x30);
    g.st32(0x72D340u, arg(ctx, 0));
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 4u);
    setReg(ctx, 9, 0x72D300u);
    setReg(ctx, 10, 4u);
    setReg(ctx, 11, 0);
    const uint32_t r = jal(rdram, ctx, runtime, 0x324BB8u, {0x72D2C0u, 2u, 0u, 0x72D340u});
    ret(ctx, static_cast<int32_t>(r) >= 0 ? g.ld32(0x72D300u) : 0xFFFFFFFFu);
}
} // namespace fn_00326720

// ===== 0x326798 Forward326798To326720 (was 00326798_Forward326798To326720.cpp) =====
// 0x326798 Forward326798To326720 (...): calls 0x326720 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00326798 {
PS2X_DECOMP(0x326798, Forward326798To326720, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x326720u)), retVoid(ctx));
}
} // namespace fn_00326798

// ===== 0x3267C8 BindRpc80000006 (was 003267c8_BindRpc80000006.cpp) =====
// 0x3267C8 BindRpc80000006 (): 0 when bound already (the word at 0x6875F8 not negative); else binds the RPC client 0x72D680 to server 0x80000006
// (0x3249D8(client, id, 0)) until its server field (+0x24) is set, waiting 0x100001 loop turns between tries (-1 when
// the bind fails); then clears 0x6875F8, calls 0x324BB8(client, 0xFF, 0, 0, t0 = 0, t1 = 0x72D480, t2 = 4, t3 = 0, stack
// 0) and copies the word it got (0x72D480) to 0x72D6A8: 0, or 0xFFFEFFFF when the call failed
#include "decomp_d.h"
namespace fn_003267c8 {
PS2X_DECOMP(0x3267C8, BindRpc80000006, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t client = 0x72D680u, reply = 0x72D480u;
    if (static_cast<int32_t>(g.ld32(0x6875F8u)) >= 0)
    {
        ret(ctx, 0);
        return;
    }
    for (;;)
    {
        jal(rdram, ctx, runtime, 0x3249D8u, {client, 0x80000006u, 0u});
        // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
        if (static_cast<int32_t>(reg(ctx, 2)) < 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(client + 0x24) != 0)
            break;
        for (volatile int32_t wait = 0x100000; wait != -1; wait = wait - 1)
        {
        }
    }
    g.st32(0x6875F8u, 0);
    g.st32(frame.at(0), 0);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, reply);
    setReg(ctx, 10, 4);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {client, 0xFFu, 0u, 0u});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFEFFFFu);
        return;
    }
    g.stu32(0x72D6A8u, g.ldu32(reply));
    ret(ctx, 0);
}
} // namespace fn_003267c8

// ===== 0x3268C8 Tag4Differs72D6A8 (was 003268c8_Tag4Differs72D6A8.cpp) =====
// 0x3268C8 Tag4Differs72D6A8 (): 1 when the 4 bytes at 0x72D6A8 differ from those at 0x68753C, from those at the pointer
// in 0x6875FC, and 0x68753C's from that pointer's (memcmp each, stopping at the first that matches); else 0
#include "decomp_d.h"
namespace fn_003268c8 {
PS2X_DECOMP(0x3268C8, Tag4Differs72D6A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (jal(rdram, ctx, runtime, 0x312364u, {0x72D6A8u, 0x68753Cu, 4u}) == 0 ||
        jal(rdram, ctx, runtime, 0x312364u, {0x72D6A8u, g.ld32(0x6875FCu), 4u}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, jal(rdram, ctx, runtime, 0x312364u, {0x68753Cu, g.ld32(0x6875FCu), 4u}) != 0 ? 1u : 0u);
}
} // namespace fn_003268c8

// ===== 0x326968 CallNamedRpc (was 00326968_CallNamedRpc.cpp) =====
// 0x326968 CallNamedRpc (name, len, data, resultOut, fno): with server 0x80000006 bound (0x3267C8; -0x10000 when that fails) and 0x3268C8() 0
// (else 0xFFFEFFFC): the request 0x72D480 gets the name (strncpy 0x312FA8 to +8, 0xFC bytes, +0x103 = 0) and up to 0xFC
// bytes of data at +0x104 (none: +0x104 = 0), its length at +0; SifCallRpc (0x324BB8(0x72D680, fno, 0, request, 0x200,
// request, 8, 0)) sends it: 0xFFFEFFFF when that fails; else *resultOut = the answer's +4 and its +0 is returned
#include "decomp_d.h"
namespace fn_00326968 {
PS2X_DECOMP(0x326968, CallNamedRpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t name = arg(ctx, 0), resultOut = arg(ctx, 3);
    const int64_t len = static_cast<int64_t>(reg64(ctx, 5));
    const uint64_t data = reg64(ctx, 6), fno = reg64(ctx, 8);
    const uint32_t req = 0x72D480u;
    jal(rdram, ctx, runtime, 0x3267C8u);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFF0000u); // the game's v0 was loaded in the branch's delay slot
        return;
    }
    jal(rdram, ctx, runtime, 0x3268C8u);
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0xFFFEFFFCu);
        return;
    }
    jal(rdram, ctx, runtime, 0x312FA8u, {req + 8, name, 0xFC});
    g.st8(req + 0x103, 0);
    if (data == 0)
    {
        g.st8(req + 0x104, 0);
        g.st32(req, 0);
    }
    else if (len < 0xFD)
    {
        setReg64(ctx, 6, static_cast<uint64_t>(len));
        jal(rdram, ctx, runtime, 0x1D7F70u, {req + 0x104, static_cast<uint32_t>(data)});
        g.st32(req, static_cast<uint32_t>(len));
    }
    else
    {
        for (uint32_t i = 0; i < 0xFC; ++i)
            g.st8(req + 0x104 + i, g.ld8(static_cast<uint32_t>(data) + i));
        g.st32(req, 0xFC);
    }
    g.st32(frame.at(0), 0);
    setReg64(ctx, 5, fno);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, req);
    setReg(ctx, 8, 0x200);
    setReg(ctx, 9, req);
    setReg(ctx, 10, 8);
    setReg(ctx, 11, 0);
    jal(rdram, ctx, runtime, 0x324BB8u, {0x72D680u});
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(reg(ctx, 2)) < 0)
    {
        ret(ctx, 0xFFFEFFFFu);
        return;
    }
    const uint32_t answer = g.ld32(req + 4), result = g.ld32(req);
    g.st32(resultOut, answer);
    ret(ctx, result);
}
} // namespace fn_00326968

// ===== 0x326B90 Call326968WithFrame (was 00326b90_Call326968WithFrame.cpp) =====
// 0x326B90 Call326968WithFrame (a, b, c): returns 0x326968(a, b, c, &scratch, 0) with a 0x20-byte stack frame (t0 = 0)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00326b90 {
PS2X_DECOMP(0x326B90, Call326968WithFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Frame frame(ctx, 0x20);
    setReg(ctx, 8, 0);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x326968u, {arg(ctx, 0), arg(ctx, 1), arg(ctx, 2), frame.at(0)})), retVoid(ctx));
}
} // namespace fn_00326b90

// ===== 0x326BD8 LoadModuleRequest (was 00326bd8_LoadModuleRequest.cpp) =====
// 0x326BD8 LoadModuleRequest (path, argLen): 0x3283D8(0, 0) and (1, 0), 0x3215F0(), then the IOP load request at 0x72D6C0: the path (without its 0) at
// +0x18, its length +0x10, argLen +0x14, +4 = 0, +8 = 0x80000003, packet size byte 0x68; written back (0x3242E0) and sent
// by DMA (0x3216E0 with the entry {request, 0x321730(0x80000000), 0x68, 0x44}); 0 when that fails, else after the
// 0x321720 signals (4, 0x40000 before; 4, 0x10000; 4, 0x20000; 0x80000002; 0x80000000) 1
#include "decomp_d.h"
namespace fn_00326bd8 {
PS2X_DECOMP(0x326BD8, LoadModuleRequest, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t path = arg(ctx, 0), argLen = arg(ctx, 1);
    const uint32_t req = 0x72D6C0u;
    jal(rdram, ctx, runtime, 0x3283D8u, {0u, 0u});
    jal(rdram, ctx, runtime, 0x3283D8u, {1u, 0u});
    jal(rdram, ctx, runtime, 0x3215F0u);
    const uint32_t iopAddr = jal(rdram, ctx, runtime, 0x321730u, {0x80000000u});
    g.st32(req + 0x14, argLen);
    uint32_t len = 0;
    for (; static_cast<int8_t>(g.ld8(path + len)) != 0; ++len)
        g.st8(req + 0x18 + len, g.ld8(path + len));
    g.st32(req + 4, 0);
    g.st32(req + 0x10, len);
    g.st32(req + 8, 0x80000003u);
    g.st64(req, g.ld64(req) & 0xFFFFFFFF000000FFull);
    g.st8(req, 0x68);
    const uint32_t entry = frame.at(0);
    g.st32(entry + 4, iopAddr);
    g.st32(entry + 8, 0x68);
    g.st32(entry + 0xC, 0x44);
    g.st32(entry, req);
    jal(rdram, ctx, runtime, 0x3242E0u, {req, 0x68u});
    jal(rdram, ctx, runtime, 0x321720u, {4u, 0x40000u});
    jal(rdram, ctx, runtime, 0x3216E0u, {entry, 1u});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x321720u, {4u, 0x10000u});
    jal(rdram, ctx, runtime, 0x321720u, {4u, 0x20000u});
    jal(rdram, ctx, runtime, 0x321720u, {0x80000002u, 0u});
    jal(rdram, ctx, runtime, 0x321720u, {0x80000000u, 0u});
    ret(ctx, 1);
}
} // namespace fn_00326bd8

// ===== 0x326D30 ResetIfFlag40000 (was 00326d30_ResetIfFlag40000.cpp) =====
// 0x326D30 ResetIfFlag40000 (): 0 unless bit 0x40000 of 0x321730(4) is set; then 0x3217A0(), 0x3283D8(1, 1), 0x3283D8(0, 1) and
// returns 1
#include "decomp_d.h"
namespace fn_00326d30 {
PS2X_DECOMP(0x326D30, ResetIfFlag40000, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x321730u, {4u});
    if ((reg(ctx, 2) & 0x40000u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3217A0u);
    jal(rdram, ctx, runtime, 0x3283D8u, {1u, 1u});
    jal(rdram, ctx, runtime, 0x3283D8u, {0u, 1u});
    ret(ctx, 1);
}
} // namespace fn_00326d30

// ===== 0x326D80 LoadModuleNamed (was 00326d80_LoadModuleNamed.cpp) =====
// 0x326D80 LoadModuleNamed (name): 0 (with the message 0x6B2A60 printed, 0x323AF0) when the prefix 0x6B2A50 plus the name would not fit the
// 0x50 bytes (strlen(name) + 11 above 0x50); else 0x324390(0), 0x324530(), builds prefix + name on the stack (a 0x80-byte
// frame) and returns 0x326BD8(path, 0)
#include "decomp_d.h"
namespace fn_00326d80 {
PS2X_DECOMP(0x326D80, LoadModuleNamed, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t name = arg(ctx, 0);
    uint32_t end = name;
    while (static_cast<int8_t>(g.ld8(end)) != 0)
        ++end;
    if (!(end - (name - 0xB) < 0x51))
    {
        jal(rdram, ctx, runtime, 0x323AF0u, {0x6B2A60u, name});
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x324390u, {0u});
    jal(rdram, ctx, runtime, 0x324530u);
    const uint32_t path = frame.at(0);
    uint32_t to = path;
    for (uint32_t from = 0x6B2A50u; static_cast<int8_t>(g.ld8(from)) != 0; ++from)
        g.st8(to++, g.ld8(from));
    for (uint32_t from = name; g.ld8(from) != 0; ++from)
        g.st8(to++, g.ld8(from));
    g.st8(to, 0);
    jal(rdram, ctx, runtime, 0x326BD8u, {path, 0u});
    retVoid(ctx);
}
} // namespace fn_00326d80

// ===== 0x326E90 DisableInterrupts (was 00326e90_DisableInterrupts.cpp) =====
// 0x326E90 DisableInterrupts (): when Status.EIE (bit 16) is set, di until it reads back clear; returns whether it was set
#include "decomp_d.h"
namespace fn_00326e90 {
PS2X_DECOMP(0x326E90, DisableInterrupts, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t was = ctx->cop0_status & 0x10000u;
    setReg(ctx, 4, was != 0);
    if (was == 0)
    {
        setReg(ctx, 4, 0);
        ret(ctx, 0);
        return;
    }
    do
    {
        ctx->cop0_status &= ~0x10000u; // di; sync.p
        setReg(ctx, 3, 0x10000u);
    } while ((ctx->cop0_status & 0x10000u) != 0);
    ret(ctx, 1);
}
} // namespace fn_00326e90

// ===== 0x326EE0 EnableInterrupts (was 00326ee0_EnableInterrupts.cpp) =====
// 0x326EE0 EnableInterrupts (): ei; returns whether Status.EIE (bit 16) was already set
#include "decomp_d.h"
namespace fn_00326ee0 {
PS2X_DECOMP(0x326EE0, EnableInterrupts, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t was = ctx->cop0_status & 0x10000u;
    setReg(ctx, 3, 0x10000u);
    ctx->cop0_status |= 0x10000u; // ei
    ret(ctx, was != 0);
}
} // namespace fn_00326ee0

// ===== 0x326EF8 CreateMallocSemas (was 00326ef8_CreateMallocSemas.cpp) =====
// 0x326EF8 CreateMallocSemas (): makes two semaphores with 0x321320 (CreateSema) from two SemaParam blocks in a 0x50-byte stack frame
// (count 1, max 1, names 0x6B2A80 / 0x6B2A90): the ids go to 0x687618 and 0x68761C; returns the second
#include "decomp_d.h"
namespace fn_00326ef8 {
PS2X_DECOMP(0x326EF8, CreateMallocSemas, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t first = frame.at(0), second = frame.at(0x20);
    g.st32(first + 0x14, 0x6B2A80u);
    g.st32(second + 0x8, 1);
    g.st32(second + 0x14, 0x6B2A90u);
    g.st32(first + 0x4, 1);
    g.st32(first + 0x8, 1);
    g.st32(second + 0x4, 1);
    g.st32(0x687618u, jal(rdram, ctx, runtime, 0x321320u, {first, 0x6B2A90u}));
    g.st32(0x68761Cu, jal(rdram, ctx, runtime, 0x321320u, {second}));
    retVoid(ctx);
}
} // namespace fn_00326ef8

// ===== 0x326F60 CopyWords (was 00326f60_CopyWords.cpp) =====
// 0x326F60 CopyWords(dst, src, bytes): copies bytes / 4 words from src to dst, in order; returns 0
#include "ps2x_decomp.h"
namespace fn_00326f60 {
PS2X_DECOMP(0x326F60, CopyWords, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t words = arg(ctx, 2) >> 2;
    for (uint32_t i = 0; i < words; ++i, dst += 4, src += 4)
        g.st32(dst, g.ld32(src));
    ret(ctx, 0);
}
} // namespace fn_00326f60

// ===== 0x326F98 FindWord (was 00326f98_FindWord.cpp) =====
// 0x326F98 FindWord (p, end, value): the first word from p on that equals value (whole registers compared, as the game does), checking
// p before testing p < end each time; returns its address when it is still below end, else 0
#include "decomp_d.h"
namespace fn_00326f98 {
PS2X_DECOMP(0x326F98, FindWord, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t p = reg64(ctx, 4);
    const uint64_t end = reg64(ctx, 5), value = reg64(ctx, 6);
    for (;;)
    {
        const bool found = sext(g.ld32(static_cast<uint32_t>(p))) == value;
        const bool inside = p < end;
        if (found || !inside)
        {
            setReg64(ctx, 2, found && inside ? p : 0);
            retVoid(ctx);
            return;
        }
        p = sext(static_cast<uint32_t>(p) + 4);
    }
}
} // namespace fn_00326f98

// ===== 0x326FD8 FindAddress_326FD8 (was 00326fd8_FindAddress_326FD8.cpp) =====
// 0x326FD8 FindAddress: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x83: FindAddress(start, end, value): the first word in [start, end) that holds value.
// addiu v1, zero, 0x83; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00326fd8 {
PS2X_DECOMP(0x326FD8, FindAddress_326FD8, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x326FD8u, 0x83);
}
} // namespace fn_00326fd8

// ===== 0x326FF0 FindKernelPatchSlots (was 00326ff0_FindKernelPatchSlots.cpp) =====
// 0x326FF0 FindKernelPatchSlots(): after two kernel calls (syscall 0x74 wrappers 0x3270F0) with the pairs at
// 0x687608 / 0x687610, it looks through kernel memory 0x80000000-0x80080000 (0x326FD8, syscall 0x83: find a word from
// the address on) for the two patterns 0x326F98 and 0x326F60, stepping on (from the found address + 4) whichever
// match sits lower, until the first match - 0x20C and the second - 0x168 are the same address; that is stored in
// 0x687600 (the kernel table both are found from).
#include "ps2x_decomp.h"
namespace fn_00326ff0 {
PS2X_DECOMP(0x326FF0, FindKernelPatchSlots, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    constexpr uint32_t kPairs = 0x687608u, kKernelStart = 0x80000000u, kKernelEnd = 0x80080000u;
    constexpr uint32_t kPatternA = 0x326F98u, kPatternB = 0x326F60u;
    call(rdram, ctx, runtime, 0x3270F0u, {g.ld32(kPairs), g.ld32(kPairs + 4u)});
    call(rdram, ctx, runtime, 0x3270F0u, {g.ld32(kPairs + 8u), g.ld32(kPairs + 0xCu)});
    uint32_t foundA = call(rdram, ctx, runtime, 0x326FD8u, {kKernelStart, kKernelEnd, kPatternA});
    uint32_t foundB = call(rdram, ctx, runtime, 0x326FD8u, {kKernelStart, kKernelEnd, kPatternB});
    uint32_t tableA = foundA - 0x20Cu, tableB = foundB - 0x168u;
    bool stepped = false;
    while (tableA != tableB)
    {
        stepped = true;
        if (tableA < tableB)
        {
            foundA = call(rdram, ctx, runtime, 0x326FD8u, {foundA + 4u, kKernelEnd, kPatternA});
            tableA = foundA - 0x20Cu;
        }
        else
        {
            foundB = call(rdram, ctx, runtime, 0x326FD8u, {foundB + 4u, kKernelEnd, kPatternB});
            tableB = foundB - 0x168u;
        }
    }
    g.st32(0x687600u, tableA);
    // v0: the second find when they met at once, else the loop's last compare (0)
    ret(ctx, stepped ? 0u : foundB);
}
} // namespace fn_00326ff0

// ===== 0x3270F0 SetSyscall_3270F0 (was 003270f0_SetSyscall_3270F0.cpp) =====
// 0x3270F0 SetSyscall: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x74: SetSyscall(number, address): points a kernel call at new code.
// addiu v1, zero, 0x74; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003270f0 {
PS2X_DECOMP(0x3270F0, SetSyscall_3270F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3270F0u, 0x74);
}
} // namespace fn_003270f0

// ===== 0x327100 InitSystem (was 00327100_InitSystem.cpp) =====
// 0x327100 InitSystem (): runs the start-up calls 0x326EF8, 0x326FF0, 0x3273A8, 0x327520(2), 0x327680, 0x321FD0, 0x327228,
// 0x328648, then jumps to 0x3283A0
#include "decomp_d.h"
namespace fn_00327100 {
PS2X_DECOMP(0x327100, InitSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    for (uint32_t fn : {0x326EF8u, 0x326FF0u, 0x3273A8u})
        jal(rdram, ctx, runtime, fn);
    jal(rdram, ctx, runtime, 0x327520u, {2u});
    for (uint32_t fn : {0x327680u, 0x321FD0u, 0x327228u, 0x328648u})
        jal(rdram, ctx, runtime, fn);
    tailJump(ctx, 0x3283A0u);
}
} // namespace fn_00327100

// ===== 0x327158 SetSyscall_327158 (was 00327158_SetSyscall_327158.cpp) =====
// 0x327158 SetSyscall: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x74: SetSyscall(number, address): points a kernel call at new code.
// addiu v1, zero, 0x74; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00327158 {
PS2X_DECOMP(0x327158, SetSyscall_327158, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x327158u, 0x74);
}
} // namespace fn_00327158

// ===== 0x327168 Copy_327168 (was 00327168_Copy_327168.cpp) =====
// 0x327168 Copy: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x5A: Copy(dest, src, size): copies memory in kernel mode (kCopy in ps2sdk).
// addiu v1, zero, 0x5A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00327168 {
PS2X_DECOMP(0x327168, Copy_327168, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x327168u, 0x5A);
}
} // namespace fn_00327168

// ===== 0x327178 CopyWords327178 (was 00327178_CopyWords327178.cpp) =====
// 0x327178 CopyWords327178 (dst, src, bytes): copies bytes / 4 words one at a time, front to back; returns 0
#include "decomp_d.h"
namespace fn_00327178 {
PS2X_DECOMP(0x327178, CopyWords327178, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t words = arg(ctx, 2) >> 2;
    for (uint32_t i = 0; i < words; ++i, dst += 4, src += 4)
        g.st32(dst, g.ld32(src));
    ret(ctx, 0);
}
} // namespace fn_00327178

// ===== 0x3271B0 GetEntryAddress_3271B0 (was 003271b0_GetEntryAddress_3271B0.cpp) =====
// 0x3271B0 GetEntryAddress: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x5B: GetEntryAddress(syscall): the kernel address of a kernel call's handler.
// addiu v1, zero, 0x5B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003271b0 {
PS2X_DECOMP(0x3271B0, GetEntryAddress_3271B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3271B0u, 0x5B);
}
} // namespace fn_003271b0

// ===== 0x3271C0 IsCacheModeZero (was 003271c0_IsCacheModeZero.cpp) =====
// 0x3271C0 IsCacheModeZero (): with two words in a 0x30-byte stack frame: 0x3213D0(&a) (get), b = a with bits 13-15 set to 1, 0x3213C0(&b)
// (set), 0x3213D0(&b), 0x3213C0(&a) (put a back); returns whether bits 13-15 of b read back as 0
#include "decomp_d.h"
namespace fn_003271c0 {
PS2X_DECOMP(0x3271C0, IsCacheModeZero, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t a = frame.at(0), b = frame.at(4);
    jal(rdram, ctx, runtime, 0x3213D0u, {a});
    g.st32(b, (g.ld32(a) & 0xFFFF1FFFu) | 0x2000u);
    jal(rdram, ctx, runtime, 0x3213C0u, {b});
    jal(rdram, ctx, runtime, 0x3213D0u, {b});
    jal(rdram, ctx, runtime, 0x3213C0u, {a});
    ret(ctx, ((g.ld32(b) >> 13) & 7u) == 0 ? 1u : 0u);
}
} // namespace fn_003271c0

// ===== 0x327228 RestoreHandlers687DC8 (was 00327228_RestoreHandlers687DC8.cpp) =====
// 0x327228 RestoreHandlers687DC8 (): when 0x3271C0() says so (else returns 0x680000, as the game leaves it): 0x327158 for the handler pairs at
// 0x687DC8 and +8, copies 0x7A8 bytes from 0x687620 to 0x80074000 (0x327168), 0x3215A0(0) and (2) (cache flushes), then
// 0x327158(+0x10's word, 0x3271B0(it)); returns 0 (the loop's last test)
#include "decomp_d.h"
namespace fn_00327228 {
PS2X_DECOMP(0x327228, RestoreHandlers687DC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = 0x687DC8u;
    jal(rdram, ctx, runtime, 0x3271C0u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0x680000u);
        return;
    }
    jal(rdram, ctx, runtime, 0x327158u, {g.ld32(t), g.ld32(t + 4)});
    jal(rdram, ctx, runtime, 0x327168u, {0x80074000u, 0x687620u, 0x7A8u});
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    jal(rdram, ctx, runtime, 0x3215A0u, {2u});
    jal(rdram, ctx, runtime, 0x327158u, {g.ld32(t + 8), g.ld32(t + 0xC)});
    uint32_t entry = t + 0x10;
    for (uint32_t i = 2; i < 3; ++i, entry += 8)
    {
        const uint32_t handler = jal(rdram, ctx, runtime, 0x3271B0u, {g.ld32(entry)});
        jal(rdram, ctx, runtime, 0x327158u, {g.ld32(entry), handler});
    }
    ret(ctx, 0);
}
} // namespace fn_00327228

// ===== 0x3272D8 CopyBytes (was 003272d8_CopyBytes.cpp) =====
// 0x3272D8 CopyBytes (dst, src, n): copies n bytes one at a time, front to back; returns 0
#include "decomp_d.h"
namespace fn_003272d8 {
PS2X_DECOMP(0x3272D8, CopyBytes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t n = arg(ctx, 2);
    for (uint32_t i = 0; i < n; ++i)
        g.st8(dst++, g.ld8(src++));
    ret(ctx, 0);
}
} // namespace fn_003272d8

// ===== 0x327308 Jump328720_327308 (was 00327308_Jump328720_327308.cpp) =====
// 0x327308 Jump328720_327308 (...): j 0x328720 with the same arguments
#include "decomp_d.h"
namespace fn_00327308 {
PS2X_DECOMP(0x327308, Jump328720_327308, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    tailJump(ctx, 0x328720u);
}
} // namespace fn_00327308

// ===== 0x327310 Call327308ThenJump320F40 (was 00327310_Call327308ThenJump320F40.cpp) =====
// 0x327310 Call327308ThenJump320F40 (a): calls 0x327308(a), then tail jumps to 0x320F40 with a0 = a
#include "decomp_d.h"
namespace fn_00327310 {
PS2X_DECOMP(0x327310, Call327308ThenJump320F40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x327308u, {a});
    setReg(ctx, 4, a);
    tailJump(ctx, 0x320F40u);
}
} // namespace fn_00327310

// ===== 0x327340 SetSyscall_327340 (was 00327340_SetSyscall_327340.cpp) =====
// 0x327340 SetSyscall: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x74: SetSyscall(number, address): points a kernel call at new code.
// addiu v1, zero, 0x74; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00327340 {
PS2X_DECOMP(0x327340, SetSyscall_327340, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x327340u, 0x74);
}
} // namespace fn_00327340

// ===== 0x327350 Copy_327350 (was 00327350_Copy_327350.cpp) =====
// 0x327350 Copy: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x5A: Copy(dest, src, size): copies memory in kernel mode (kCopy in ps2sdk).
// addiu v1, zero, 0x5A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00327350 {
PS2X_DECOMP(0x327350, Copy_327350, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x327350u, 0x5A);
}
} // namespace fn_00327350

// ===== 0x327360 CopyWords327360 (was 00327360_CopyWords327360.cpp) =====
// 0x327360 CopyWords327360 (dst, src, bytes): copies bytes / 4 words one at a time, front to back; returns 0
#include "decomp_d.h"
namespace fn_00327360 {
PS2X_DECOMP(0x327360, CopyWords327360, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t words = arg(ctx, 2) >> 2;
    for (uint32_t i = 0; i < words; ++i, dst += 4, src += 4)
        g.st32(dst, g.ld32(src));
    ret(ctx, 0);
}
} // namespace fn_00327360

// ===== 0x327398 GetEntryAddress_327398 (was 00327398_GetEntryAddress_327398.cpp) =====
// 0x327398 GetEntryAddress: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x5B: GetEntryAddress(syscall): the kernel address of a kernel call's handler.
// addiu v1, zero, 0x5B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00327398 {
PS2X_DECOMP(0x327398, GetEntryAddress_327398, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x327398u, 0x5B);
}
} // namespace fn_00327398

// ===== 0x3273A8 RestoreKernelHandlers (was 003273a8_RestoreKernelHandlers.cpp) =====
// 0x3273A8 RestoreKernelHandlers (): unless timer 3 is counting (T3_MODE 0x10001810 bit 8): handler 0x327340(+0, +4) from the
// table at 0x688550, copies 0x740 bytes from 0x687DE8 to 0x80076000 and 0x28 from 0x688528 to 0x82000 (0x327350),
// 0x3215A0(0) and (2), then 0x327340(+8, +0xC) and, for the six entries from +0x10, 0x327340(entry,
// 0x327398(entry))
#include "decomp_d.h"
namespace fn_003273a8 {
PS2X_DECOMP(0x3273A8, RestoreKernelHandlers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t mode = g.ld32(0x10001810u);
    const Frame frame(ctx, 0x40);
    if ((mode & 0x100u) != 0)
    {
        setReg(ctx, 3, mode & 0x100u);
        setReg(ctx, 2, 0x10001810u);
        retVoid(ctx);
        return;
    }
    const uint32_t table = 0x688550u;
    jal(rdram, ctx, runtime, 0x327340u, {g.ld32(table), g.ld32(table + 4)});
    jal(rdram, ctx, runtime, 0x327350u, {0x80076000u, 0x687DE8u, 0x740});
    jal(rdram, ctx, runtime, 0x327350u, {0x82000u, 0x688528u, 0x28});
    jal(rdram, ctx, runtime, 0x3215A0u, {0});
    jal(rdram, ctx, runtime, 0x3215A0u, {2});
    jal(rdram, ctx, runtime, 0x327340u, {g.ld32(table + 8), g.ld32(table + 0xC)});
    for (uint32_t entry = table + 0x10; entry < table + 0x40; entry += 8)
    {
        jal(rdram, ctx, runtime, 0x327398u, {g.ld32(entry)});
        setReg64(ctx, 5, reg64(ctx, 2));
        jal(rdram, ctx, runtime, 0x327340u, {g.ld32(entry)});
    }
    ret(ctx, 0);
}
} // namespace fn_003273a8

// ===== 0x327480 StoreAndEret (was 00327480_StoreAndEret.cpp) =====
// 0x327480 StoreAndEret (addr, word): with interrupts off, sets Status ERL (and EXL clear) keeping EIE as it was, stores word at
// addr, then returns to the caller through ErrorEPC = ra and eret (which clears ERL again)
#include "decomp_d.h"
namespace fn_00327480 {
PS2X_DECOMP(0x327480, StoreAndEret, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t was = ctx->cop0_status & 0x10000u;
    if (was != 0)
        do
            ctx->cop0_status &= ~0x10000u; // di; sync.p
        while ((ctx->cop0_status & 0x10000u) != 0);
    const uint32_t status = ((ctx->cop0_status | 6u) ^ 2u) | was;
    setReg(ctx, 2, status);
    setReg(ctx, 3, was);
    setReg(ctx, 6, 0x10000u);
    ctx->cop0_status = status & 0xFF57FFFFu; // mtc0 Status
    g.st32(arg(ctx, 0), arg(ctx, 1));
    ctx->cop0_errorepc = reg(ctx, 31);
    // eret
    if (ctx->cop0_status & 0x4u)
    {
        ctx->pc = ctx->cop0_errorepc;
        ctx->cop0_status &= ~0x4u;
    }
    else
    {
        ctx->pc = ctx->cop0_epc;
        ctx->cop0_status &= ~0x2u;
    }
    runtime->clearLLBit(ctx);
}
} // namespace fn_00327480

// ===== 0x3274F0 Jump327480Port1000 (was 003274f0_Jump327480Port1000.cpp) =====
// 0x3274F0 Jump327480Port1000 (x): j 0x327480(0xB0001000, x)
#include "decomp_d.h"
namespace fn_003274f0 {
PS2X_DECOMP(0x3274F0, Jump327480Port1000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0xB0001000u);
    tailJump(ctx, 0x327480u);
}
} // namespace fn_003274f0

// ===== 0x327500 Jump327480Port1010 (was 00327500_Jump327480Port1010.cpp) =====
// 0x327500 Jump327480Port1010 (x): j 0x327480(0xB0001010, x)
#include "decomp_d.h"
namespace fn_00327500 {
PS2X_DECOMP(0x327500, Jump327480Port1010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0xB0001010u);
    tailJump(ctx, 0x327480u);
}
} // namespace fn_00327500

// ===== 0x327510 Jump327480Port1020 (was 00327510_Jump327480Port1020.cpp) =====
// 0x327510 Jump327480Port1020 (x): j 0x327480(0xB0001020, x)
#include "decomp_d.h"
namespace fn_00327510 {
PS2X_DECOMP(0x327510, Jump327480Port1020, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0xB0001020u);
    tailJump(ctx, 0x327480u);
}
} // namespace fn_00327510

// ===== 0x327520 InitTimer0Alarms (was 00327520_InitTimer0Alarms.cpp) =====
// 0x327520 InitTimer0Alarms (mode): unless already done (0x688598 not negative: 0x80008001): clears the tick count (0x688590) and
// +0x10, zeroes the 128 alarm slots of 64 bytes at 0x72D740 (memset 0x3124F4) and links them in a free list (+0x14 the
// head, each slot's first word the next, the last 0); 0x3280D0; adds the timer-0 interrupt handler 0x327968 (0x321010,
// cause 0xB; a negative answer: 0x80009021), keeps its id at +8, then with interrupts off: T0_MODE gets mode's bits
// added and 0x300 set (when it was not counting: T0_COUNT = 0 (0x3274F0), T0_COMP = 0xFFFF (0x327510) and 0xC80 too)
// (0x327500), EnableIntc(0xB) (0x321DC0); returns 0
#include "decomp_d.h"
namespace fn_00327520 {
PS2X_DECOMP(0x327520, InitTimer0Alarms, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mode = reg64(ctx, 4);
    const Frame frame(ctx, 0x60);
    const uint32_t state = 0x688590u, slots = 0x72D740u;
    if (static_cast<int32_t>(g.ld32(state + 8)) >= 0)
    {
        ret(ctx, 0x80008001u);
        return;
    }
    g.st64(state, 0);
    g.st32(state + 0x10, 0);
    jal(rdram, ctx, runtime, 0x3124F4u, {slots, 0, 0x2000});
    g.st32(state + 0x14, slots);
    for (int32_t i = 0x7F; i >= 0; --i)
        g.st32(slots + i * 0x40, slots + (i + 1) * 0x40);
    g.st32(slots + 0x1FC0, 0);
    jal(rdram, ctx, runtime, 0x3280D0u);
    jal(rdram, ctx, runtime, 0x321010u, {0xB, 0x327968u, 0, 0});
    const uint64_t handler = reg64(ctx, 2);
    // PS2RECOMP-QUIRK: bgezl on the handler id tests only its low 32 bits here; the real EE tests the whole 64-bit register
    if (static_cast<int32_t>(handler) < 0)
    {
        ret(ctx, 0x80009021u);
        return;
    }
    g.st32(state + 8, static_cast<uint32_t>(handler));
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    uint64_t t0Mode = ((sext(g.ld32(0x10001010u)) & ~3ull) | mode) | 0x300u;
    if ((t0Mode & 0x80u) == 0)
    {
        t0Mode |= 0xC80u;
        jal(rdram, ctx, runtime, 0x3274F0u, {0});
        jal(rdram, ctx, runtime, 0x327510u, {0xFFFF});
    }
    setReg64(ctx, 4, t0Mode);
    jal(rdram, ctx, runtime, 0x327500u);
    jal(rdram, ctx, runtime, 0x321DC0u, {0xB});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, 0);
}
} // namespace fn_00327520

// ===== 0x327680 EnsureTimer0Running (was 00327680_EnsureTimer0Running.cpp) =====
// 0x327680 EnsureTimer0Running (): with interrupts off: when timer 0 counts (T0_MODE bit 7) returns 1; else 0x327500 (the mode with
// bits 10-11 clear and 7 set), 0x327718(0x327C10()) and returns 0; interrupts back on when they were
#include "decomp_d.h"
namespace fn_00327680 {
PS2X_DECOMP(0x327680, EnsureTimer0Running, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t mode = g.ld32(0x10001010u);
    if ((mode & 0x80u) != 0)
    {
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, 1);
        return;
    }
    setReg64(ctx, 4, (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(mode))) & 0xFFFFFFFFFFFFF3FFull) | 0x80u);
    jal(rdram, ctx, runtime, 0x327500u);
    jal(rdram, ctx, runtime, 0x327C10u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x327718u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, 0);
}
} // namespace fn_00327680

// ===== 0x327718 ScheduleTimer0Alarm (was 00327718_ScheduleTimer0Alarm.cpp) =====
// 0x327718 ScheduleTimer0Alarm (now): when the alarm system is on (0x6885AC negative): without alarms (list 0x6885A8) T0_COMP = 0
// (0x327510) and T0_MODE keeps its bits but 11 (0x327500, a tail jump); else the due time (+0x20 + +0x10 - +0x18) of
// the first alarm, moved on to each next one due within 0x7333 ticks of it; when that is within 0x7333 of now,
// T0_COMP = T0_COUNT + (0x7333 >> clock * 4) then T0_MODE; else T0_MODE then T0_COMP = the due time >> clock * 4
#include "decomp_d.h"
namespace fn_00327718 {
PS2X_DECOMP(0x327718, ScheduleTimer0Alarm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t now = reg64(ctx, 4);
    setReg64(ctx, 7, now);
    const uint32_t state = 0x688590u;
    const int32_t on = static_cast<int32_t>(g.ld32(state + 0x1C));
    uint32_t node = g.ld32(state + 0x18);
    setReg(ctx, 6, node);
    if (on >= 0)
    {
        setReg(ctx, 3, on);
        setReg(ctx, 2, state);
        retVoid(ctx);
        return;
    }
    const uint64_t t0Mode = sext(g.ld32(0x10001010u));
    const uint64_t keepMode = t0Mode & 0xFFFFFFFFFFFFF7FFull;
    uint32_t tail;
    uint64_t tailArg;
    {
        const Frame frame(ctx, 0x40);
        if (node == 0)
        {
            jal(rdram, ctx, runtime, 0x327510u, {0});
            tail = 0x327500u;
            tailArg = keepMode;
        }
        else
        {
            auto dueTime = [&](uint32_t n) { return g.ld64(n + 0x20) + g.ld64(n + 0x10) - g.ld64(n + 0x18); };
            uint64_t due = dueTime(node);
            node = g.ld32(node);
            while (node != 0)
            {
                setReg64(ctx, 5, g.ld64(node + 0x18));
                const uint64_t next = dueTime(node);
                if (!(next < due + 0x7333))
                    break;
                due = next;
                node = g.ld32(node);
            }
            setReg(ctx, 6, node);
            const uint32_t clock = static_cast<uint32_t>(t0Mode) & 3;
            if (static_cast<int64_t>(due - now) < 0x7333)
            {
                setReg(ctx, 5, clock << 2);
                const int32_t step = static_cast<int32_t>(0x7333ull >> (clock << 2));
                const uint32_t count = g.ld32(0x10001000u);
                jal(rdram, ctx, runtime, 0x327510u, {count + static_cast<uint32_t>(step)});
                tail = 0x327500u;
                tailArg = keepMode;
            }
            else
            {
                setReg64(ctx, 4, keepMode);
                jal(rdram, ctx, runtime, 0x327500u);
                tail = 0x327510u;
                tailArg = sext(static_cast<uint32_t>(due >> (clock << 2)));
            }
        }
    }
    setReg64(ctx, 4, tailArg);
    tailJump(ctx, tail);
}
} // namespace fn_00327718

// ===== 0x3278A8 InsertByDeadline (was 003278a8_InsertByDeadline.cpp) =====
// 0x3278A8 InsertByDeadline(node): inserts node into the list headed at 0x6885A8 (next +0, prev +4), sorted by
// +0x20 + +0x10 - +0x18 (64-bit, unsigned): before the first node with a later value. v0 is left 0x688590.
#include "ps2x_decomp.h"
namespace fn_003278a8 {
PS2X_DECOMP(0x3278A8, InsertByDeadline, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    auto key = [&](uint32_t n) { return g.ld64(n + 0x20) + g.ld64(n + 0x10) - g.ld64(n + 0x18); };
    const uint64_t k = key(node);
    uint32_t prev = 0, at = g.ld32(0x6885A8u);
    while (at != 0 && !(k < key(at)))
    {
        prev = at;
        at = g.ld32(at);
    }
    g.st32(node + 4, prev);
    g.st32(node, at);
    if (at != 0)
        g.st32(at + 4, node);
    g.st32(prev != 0 ? prev : 0x6885A8u, node);
    ret(ctx, 0x688590u);
}
} // namespace fn_003278a8

// ===== 0x327930 UnlinkNode (was 00327930_UnlinkNode.cpp) =====
// 0x327930 UnlinkNode (node): takes node off a doubly linked list (next at +0, prev at +4; the head pointer at 0x6885A8 when
// node has no prev); clears node->prev; returns next
#include "decomp_d.h"
namespace fn_00327930 {
PS2X_DECOMP(0x327930, UnlinkNode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
    if (prev != 0)
        g.st32(prev, next);
    else
        g.st32(0x6885A8u, next);
    if (next != 0)
        g.st32(next + 4, g.ld32(node + 4));
    g.st32(node + 4, 0);
    ret(ctx, next);
}
} // namespace fn_00327930

// ===== 0x327968 Timer0Interrupt (was 00327968_Timer0Interrupt.cpp) =====
// 0x327968 Timer0Interrupt (cause, .., arg): the timer-0 handler: on a compare match (T0_MODE bit 10) runs every alarm of the list
// (0x6885A8) that is due (+0x20 + +0x10 - +0x18 against the tick count): unlinks it (0x327930), notes it at +0x1C and
// calls its function (+0x28, its gp +0x2C) with (id, time, now + +0x18 - +0x10, +0x30, arg): 0 clears flag 2, -1
// frees the slot (back on the free list +0x14, count +0x10 down), else re-arms it that many ticks on (at least 0x3999,
// 0x3278A8); then +0x1C = -1, the next compare (0x327718 with the tick count), ei; returns 0
#include "decomp_d.h"
namespace fn_00327968 {
PS2X_DECOMP(0x327968, Timer0Interrupt, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t arg2 = reg64(ctx, 6);
    const uint32_t state = 0x688590u;
    const Frame frame(ctx, 0x90);
    auto ticksNow = [&](uint32_t &mode) -> uint64_t { // timer 0's 64-bit count, counting a pending overflow in
        uint32_t count = g.ld32(0x10001000u);
        mode = g.ld32(0x10001010u);
        setReg(ctx, 6, count);
        if ((mode & 0x800u) != 0)
        {
            setReg(ctx, 5, 0x800);
            g.st64(state, g.ld64(state) + 1);
            setReg64(ctx, 4, sext(mode) & 0xFFFFFFFFFFFFFBFFull); // clear OVFF
            jal(rdram, ctx, runtime, 0x327500u);
            count = g.ld32(0x10001000u);
            setReg(ctx, 6, count);
        }
        else
            setReg(ctx, 5, 0);
        return ((g.ld64(state) << 16) | count) << ((mode & 3) << 2);
    };
    uint32_t mode;
    if ((g.ld32(0x10001010u) & 0x400u) != 0)
    {
        uint64_t link = sext(g.ld32(state + 0x18));
        while (link != 0)
        {
            const uint32_t alarm = static_cast<uint32_t>(link);
            const uint64_t due = g.ld64(alarm + 0x20) + g.ld64(alarm + 0x10) - g.ld64(alarm + 0x18);
            const uint64_t now = ticksNow(mode);
            if (now < due)
                break;
            jal(rdram, ctx, runtime, 0x327930u, {alarm});
            const uint64_t next = reg64(ctx, 2);
            const uint32_t tag = alarm << 4;
            g.st32(state + 0x1C, tag | g.ld32(alarm + 8));
            setReg(ctx, 28, g.ld32(alarm + 0x2C));
            setReg(ctx, 4, tag | g.ld32(alarm + 8));
            setReg64(ctx, 5, g.ld64(alarm + 0x20));
            setReg64(ctx, 6, now + g.ld64(alarm + 0x18) - g.ld64(alarm + 0x10));
            setReg(ctx, 7, g.ld32(alarm + 0x30));
            setReg64(ctx, 8, arg2);
            jal(rdram, ctx, runtime, g.ld32(alarm + 0x28));
            uint64_t again = reg64(ctx, 2);
            if (again == 0)
                g.st32(alarm + 0xC, g.ld32(alarm + 0xC) & 0xFFFFFFFDu);
            else if (again == ~0ull)
            {
                g.st32(alarm + 8, 0);
                g.st32(alarm + 0xC, 0);
                g.st32(alarm, g.ld32(state + 0x14));
                g.st32(state + 0x14, alarm);
                g.st32(state + 0x10, g.ld32(state + 0x10) - 1);
            }
            else
            {
                if (!(0x3998u < again))
                    again = 0x3999;
                g.st64(alarm + 0x20, g.ld64(alarm + 0x20) + again);
                setReg64(ctx, 5, again);
                jal(rdram, ctx, runtime, 0x3278A8u, {alarm});
            }
            link = next;
        }
    }
    g.st32(state + 0x1C, 0xFFFFFFFFu);
    {
        uint32_t count = g.ld32(0x10001000u);
        mode = g.ld32(0x10001010u);
        if ((mode & 0x800u) != 0)
        {
            g.st64(state, g.ld64(state) + 1);
            setReg64(ctx, 4, sext(mode) & 0xFFFFFFFFFFFFFBFFull);
            jal(rdram, ctx, runtime, 0x327500u);
            count = g.ld32(0x10001000u);
        }
        setReg64(ctx, 4, ((g.ld64(state) << 16) | count) << ((mode & 3) << 2));
        jal(rdram, ctx, runtime, 0x327718u);
    }
    g.ld32(0x10001000u);
    mode = g.ld32(0x10001010u);
    if ((mode & 0x800u) != 0)
    {
        g.st64(state, g.ld64(state) + 1);
        setReg64(ctx, 4, sext(mode) & 0xFFFFFFFFFFFFFBFFull);
        jal(rdram, ctx, runtime, 0x327500u);
        g.ld32(0x10001000u);
    }
    ctx->cop0_status |= 0x10000u; // sync; ei
    ret(ctx, 0);
}
} // namespace fn_00327968

// ===== 0x327C10 GetTimer0Ticks (was 00327c10_GetTimer0Ticks.cpp) =====
// 0x327C10 GetTimer0Ticks (): the 64-bit tick count of timer 0: (wraps (0x688590, one more when T0_MODE's overflow flag is set and
// the count is read again) << 16 | T0_COUNT) shifted by 0, 4, 8 or 16 for the clock select (T0_MODE & 3)
#include "decomp_d.h"
namespace fn_00327c10 {
PS2X_DECOMP(0x327C10, GetTimer0Ticks, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t count = static_cast<uint32_t>(g.ld32(0x10001000u)); // T0_COUNT (lwu)
    const uint32_t mode = g.ld32(0x10001010u);                     // T0_MODE
    uint64_t wraps = g.ld64(0x688590u);
    if ((mode & 0x800u) != 0) // OVFF: it wrapped while being read
    {
        count = static_cast<uint32_t>(g.ld32(0x10001000u));
        ++wraps;
    }
    const uint32_t clock = mode & 3;
    const uint32_t shift = clock == 0 ? 0 : 2u << clock;
    const uint64_t ticks = (count | (wraps << 16)) << shift;
    setReg64(ctx, 2, ticks);
    retVoid(ctx);
}
} // namespace fn_00327c10

// ===== 0x327C60 GetTimer0TicksSafe (was 00327c60_GetTimer0TicksSafe.cpp) =====
// 0x327C60 GetTimer0TicksSafe (): as 0x327C10 with interrupts off (0x326E90; 0x326EE0 after when they were on)
#include "decomp_d.h"
namespace fn_00327c60 {
PS2X_DECOMP(0x327C60, GetTimer0TicksSafe, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x326E90u);
    const bool wasOn = reg64(ctx, 2) != 0;
    uint64_t count = static_cast<uint32_t>(g.ld32(0x10001000u)); // T0_COUNT (lwu)
    const uint32_t mode = g.ld32(0x10001010u);                     // T0_MODE
    uint64_t wraps = g.ld64(0x688590u);
    if ((mode & 0x800u) != 0) // OVFF: it wrapped while being read
    {
        count = static_cast<uint32_t>(g.ld32(0x10001000u));
        ++wraps;
    }
    const uint32_t clock = mode & 3;
    const uint32_t shift = clock == 0 ? 0 : 2u << clock;
    const uint64_t ticks = (count | (wraps << 16)) << shift;
    if (wasOn)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, ticks);
    retVoid(ctx);
}
} // namespace fn_00327c60

// ===== 0x327CE0 AllocHandle (was 00327ce0_AllocHandle.cpp) =====
// 0x327CE0 AllocHandle(): takes an entry from the free list at 0x6885A4 (next at +0), clears it (+0xC, +0x18 64-bit,
// +0x28), counts 0x6885A0 up and gives it a new serial from 0x68859C: +8 = (serial * 2 & 0x3FE) | 1. Returns
// entry << 4 | +8, or 0x80008005 (sign-extended) if the list is empty.
#include "ps2x_decomp.h"
namespace fn_00327ce0 {
PS2X_DECOMP(0x327CE0, AllocHandle, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = 0x688590u;
    const uint32_t e = g.ld32(base + 0x14);
    if (e == 0)
        return ret(ctx, 0x80008005u);
    const uint32_t count = g.ld32(base + 0x10) + 1;
    const uint32_t next = g.ld32(e);
    g.st32(e + 0x28, 0);
    g.st32(base + 0x10, count);
    g.st32(e + 0xC, 0);
    g.st32(base + 0x14, next);
    const uint32_t serial = g.ld32(base + 0xC) + 1;
    g.st64(e + 0x18, 0);
    g.st32(base + 0xC, serial);
    g.st32(e + 8, ((g.ld32(base + 0xC) << 1) & 0x3FEu) | 1u);
    ret(ctx, (e << 4) | g.ld32(e + 8));
}
} // namespace fn_00327ce0

// ===== 0x327D50 WithInterruptsOff327CE0 (was 00327d50_WithInterruptsOff327CE0.cpp) =====
// 0x327D50 WithInterruptsOff327CE0 (x): was = 0x326E90 (interrupts off, returns whether they were on), r = 0x327CE0(x), then 0x326EE0
// (interrupts on) when they were on; returns r
#include "decomp_d.h"
namespace fn_00327d50 {
PS2X_DECOMP(0x327D50, WithInterruptsOff327CE0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t x = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t r = jal(rdram, ctx, runtime, 0x327CE0u, {x});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, r);
}
} // namespace fn_00327d50

// ===== 0x327DA8 StartTimer (was 00327da8_StartTimer.cpp) =====
// 0x327DA8 StartTimer (id): the timer record at (id >> 10) * 64: 0x80008002 when id is negative or its low 10 bits are not the record's
// +8; 0x80000010 when it is the one at 0x6885AC; 1 when it runs already (bit 0 of +0xC); else +0x10 = now (0x327C10,
// 64-bit), sets bit 0 and, when bit 1 is set, links it in (0x3278A8(record)) and sets the alarm (0x327718(now)); 0
#include "decomp_d.h"
namespace fn_00327da8 {
PS2X_DECOMP(0x327DA8, StartTimer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 4);
    const uint32_t rec = (static_cast<uint32_t>(id) >> 10) << 6;
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0 || (id & 0x3FFu) != sext(g.ld32(rec + 8)))
    {
        ret(ctx, 0x80008002u);
        return;
    }
    if (sext(g.ld32(0x6885ACu)) == id)
    {
        ret(ctx, 0x80000010u);
        return;
    }
    if (g.ld32(rec + 0xC) & 1)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x327C10u);
    const uint64_t now = reg64(ctx, 2);
    const uint32_t flags = g.ld32(rec + 0xC);
    g.st64(rec + 0x10, now);
    g.st32(rec + 0xC, flags | 1);
    if ((flags | 1) & 2)
    {
        jal(rdram, ctx, runtime, 0x3278A8u, {rec});
        setReg64(ctx, 4, now);
        jal(rdram, ctx, runtime, 0x327718u);
    }
    ret(ctx, 0);
}
} // namespace fn_00327da8

// ===== 0x327E58 WithInterruptsOff327DA8 (was 00327e58_WithInterruptsOff327DA8.cpp) =====
// 0x327E58 WithInterruptsOff327DA8 (x): was = 0x326E90 (interrupts off, returns whether they were on), r = 0x327DA8(x), then 0x326EE0
// (interrupts on) when they were on; returns r
#include "decomp_d.h"
namespace fn_00327e58 {
PS2X_DECOMP(0x327E58, WithInterruptsOff327DA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t x = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t r = jal(rdram, ctx, runtime, 0x327DA8u, {x});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, r);
}
} // namespace fn_00327e58

// ===== 0x327ED8 SetTimerHandler (was 00327ed8_SetTimerHandler.cpp) =====
// 0x327ED8 SetTimerHandler (id, time, handler, arg): the timer record at (id >> 10) * 64, checked as StartTimer (0x80008002, 0x80000010 for the one
// at 0x6885AC); when it has a handler queued (bit 1 of +0xC) it is unlinked (0x327930); +0x28 = handler; without one bit 1
// is cleared; with one: +0x20 = time (64-bit), bit 1 set, +0x2C = gp, +0x30 = arg, and when it runs (bit 0) it is linked
// in again (0x3278A8); then the alarm is set for now (0x327718(0x327C10())); 0
#include "decomp_d.h"
namespace fn_00327ed8 {
PS2X_DECOMP(0x327ED8, SetTimerHandler, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t id = reg64(ctx, 4), time = reg64(ctx, 5);
    const uint64_t handler = reg64(ctx, 6);
    const uint32_t argument = arg(ctx, 3);
    const uint32_t rec = (static_cast<uint32_t>(id) >> 10) << 6;
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0 || (id & 0x3FFu) != sext(g.ld32(rec + 8)))
    {
        ret(ctx, 0x80008002u);
        return;
    }
    if (sext(g.ld32(0x6885ACu)) == id)
    {
        ret(ctx, 0x80000010u);
        return;
    }
    uint32_t flags = g.ld32(rec + 0xC);
    if (flags & 2)
    {
        jal(rdram, ctx, runtime, 0x327930u, {rec});
        flags = g.ld32(rec + 0xC);
    }
    g.st32(rec + 0x28, static_cast<uint32_t>(handler));
    if (handler == 0)
        g.st32(rec + 0xC, flags & ~2u);
    else
    {
        g.st64(rec + 0x20, time);
        g.st32(rec + 0xC, flags | 2);
        g.st32(rec + 0x2C, reg(ctx, 28));
        g.st32(rec + 0x30, argument);
        if (g.ld32(rec + 0xC) & 1)
            jal(rdram, ctx, runtime, 0x3278A8u, {rec});
    }
    jal(rdram, ctx, runtime, 0x327C10u);
    setReg64(ctx, 4, reg64(ctx, 2));
    jal(rdram, ctx, runtime, 0x327718u);
    ret(ctx, 0);
}
} // namespace fn_00327ed8

// ===== 0x327FD0 WithInterruptsOff327ED8 (was 00327fd0_WithInterruptsOff327ED8.cpp) =====
// 0x327FD0 WithInterruptsOff327ED8 (a, b, c, d): was = 0x326E90 (interrupts off), r = 0x327ED8(a, b, c, d), 0x326EE0 (interrupts on) when they
// were on; returns r
#include "decomp_d.h"
namespace fn_00327fd0 {
PS2X_DECOMP(0x327FD0, WithInterruptsOff327ED8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t r = jal(rdram, ctx, runtime, 0x327ED8u, {a, b, c, d});
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, r);
}
} // namespace fn_00327fd0

// ===== 0x328050 TimeToCycles (was 00328050_TimeToCycles.cpp) =====
// 0x328050 TimeToCycles (sec, usec): the bus clock count for a time: sec * 147456000 + (usec * 147456000) / 1000000 (64-bit; the division is
// 0x1F6C28, __udivdi3)
#include "decomp_d.h"
namespace fn_00328050 {
PS2X_DECOMP(0x328050, TimeToCycles, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t clock = 0x8CA0000u; // 147,456,000 Hz
    const uint64_t whole = static_cast<uint64_t>(arg(ctx, 0)) * clock;
    const uint64_t part = static_cast<uint64_t>(arg(ctx, 1)) * clock;
    setReg64(ctx, 4, part);
    setReg64(ctx, 5, 1000000);
    setReg64(ctx, 6, whole & 0xFFFFFFFFu);
    jal(rdram, ctx, runtime, 0x1F6C28u);
    setReg64(ctx, 2, whole + reg64(ctx, 2));
    retVoid(ctx);
}
} // namespace fn_00328050

// ===== 0x3280D0 InitFreeList72F740 (was 003280d0_InitFreeList72F740.cpp) =====
// 0x3280D0 InitFreeList72F740 (): makes the 64 16-byte entries at 0x72F740 a free list (each points at the next, the last at 0)
// with its head at 0x72FB40; returns 0
#include "decomp_d.h"
namespace fn_003280d0 {
PS2X_DECOMP(0x3280D0, InitFreeList72F740, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = 0x72F740u;
    g.st32(0x72FB40u, base);
    for (int i = 63; i >= 0; --i)
        g.st32(base + 16 * i, base + 16 * (i + 1));
    g.st32(base + 0x3F0, 0);
    ret(ctx, 0);
}
} // namespace fn_003280d0

// ===== 0x328120 CallAndFreeNode (was 00328120_CallAndFreeNode.cpp) =====
// 0x328120 CallAndFreeNode (a0, a1, a2, node): r = node->fn (+8)((node << 4) | (a0 & 0xFE) | 1, a1, a2, node->+0xC); when r is 0
// puts node back on the free list at 0x72FB40 and returns -1; else r
#include "decomp_d.h"
namespace fn_00328120 {
PS2X_DECOMP(0x328120, CallAndFreeNode, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 3);
    const uint32_t tag = (node << 4) | (arg(ctx, 0) & 0xFEu) | 1u;
    jal(rdram, ctx, runtime, g.ld32(node + 8), {tag, arg(ctx, 1), arg(ctx, 2), g.ld32(node + 0xC)});
    if (reg64(ctx, 2) != 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t head = g.ld32(0x72FB40u);
    g.st32(0x72FB40u, node);
    g.st32(node, head);
    g.st32(node + 4, 0);
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00328120

// ===== 0x328180 AddAlarmLocked (was 00328180_AddAlarmLocked.cpp) =====
// 0x328180 AddAlarmLocked (time, handler, arg): AddAlarm with interrupts held (0x326E90 / 0x326EE0 when it was enabled) and the other timer calls
// (0x327D50 new timer, 0x327FD0 set handler, 0x327E58 start): 0x80000016 without a handler, 0x80008005 when the free list
// at 0x72FB40 is empty, the timer error (record back on the list), else (record << 4) | (id & 0xFE) | 1
#include "decomp_d.h"
namespace fn_00328180 {
PS2X_DECOMP(0x328180, AddAlarmLocked, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint64_t time = reg64(ctx, 4);
    const uint32_t handler = arg(ctx, 1), argument = arg(ctx, 2);
    const uint32_t freeList = 0x72FB40u;
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0x80000016u);
        return;
    }
    jal(rdram, ctx, runtime, 0x326E90u);
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t rec = g.ld32(freeList);
    if (rec != 0)
        g.st32(freeList, g.ld32(rec));
    if (rec == 0)
    {
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        ret(ctx, 0x80008005u);
        return;
    }
    jal(rdram, ctx, runtime, 0x327D50u);
    const uint64_t id = reg64(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0)
    {
        const uint32_t head = g.ld32(freeList);
        g.st32(freeList, rec);
        g.st32(rec, head);
        g.st32(rec + 4, 0);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        setReg64(ctx, 2, id);
        retVoid(ctx);
        return;
    }
    g.st32(rec + 8, handler);
    g.st32(rec + 0xC, argument);
    g.st32(rec + 4, static_cast<uint32_t>(id));
    setReg64(ctx, 4, id);
    setReg64(ctx, 5, time);
    setReg(ctx, 6, 0x328120u);
    setReg(ctx, 7, rec);
    jal(rdram, ctx, runtime, 0x327FD0u);
    setReg64(ctx, 4, id);
    jal(rdram, ctx, runtime, 0x327E58u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    ret(ctx, (rec << 4) | (static_cast<uint32_t>(id) & 0xFE) | 1);
}
} // namespace fn_00328180

// ===== 0x3282B0 AddAlarm (was 003282b0_AddAlarm.cpp) =====
// 0x3282B0 AddAlarm (time, handler, arg): 0x80000016 without a handler; takes a record from the free list at 0x72FB40 (0x80008005 when it
// is empty); id = 0x327CE0() (a new timer); when negative the record goes back on the list and id is returned; else the
// record keeps handler (+8), arg (+0xC) and id (+4), SetTimerHandler (0x327ED8(id, time, 0x328120, record)) and
// StartTimer (0x327DA8(id)); returns (record << 4) | (id & 0xFE) | 1
#include "decomp_d.h"
namespace fn_003282b0 {
PS2X_DECOMP(0x3282B0, AddAlarm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t time = reg64(ctx, 4);
    const uint32_t handler = arg(ctx, 1), argument = arg(ctx, 2);
    const uint32_t freeList = 0x72FB40u;
    if (reg64(ctx, 5) == 0)
    {
        ret(ctx, 0x80000016u);
        return;
    }
    const uint32_t rec = g.ld32(freeList);
    if (rec != 0)
        g.st32(freeList, g.ld32(rec));
    if (rec == 0)
    {
        ret(ctx, 0x80008005u);
        return;
    }
    jal(rdram, ctx, runtime, 0x327CE0u);
    const uint64_t id = reg64(ctx, 2);
    // PS2RECOMP-QUIRK: bltz / bgez on a register test only its low 32 bits here; the real EE tests all 64 bits
    if (static_cast<int32_t>(id) < 0)
    {
        const uint32_t head = g.ld32(freeList);
        g.st32(freeList, rec);
        g.st32(rec, head);
        g.st32(rec + 4, 0);
        retVoid(ctx);
        return;
    }
    g.st32(rec + 8, handler);
    g.st32(rec + 0xC, argument);
    g.st32(rec + 4, static_cast<uint32_t>(id));
    setReg64(ctx, 4, id);
    setReg64(ctx, 5, time);
    setReg(ctx, 6, 0x328120u);
    setReg(ctx, 7, rec);
    jal(rdram, ctx, runtime, 0x327ED8u);
    setReg64(ctx, 4, id);
    jal(rdram, ctx, runtime, 0x327DA8u);
    ret(ctx, (rec << 4) | (static_cast<uint32_t>(id) & 0xFE) | 1);
}
} // namespace fn_003282b0

// ===== 0x3283A0 ClearTable72FB48 (was 003283a0_ClearTable72FB48.cpp) =====
// 0x3283A0 ClearTable72FB48 (): clears the words at 0x6885B0 and 0x6885B4, then memset(0x72FB48, 0, 0x200) as a tail call (0x3124F4)
#include "decomp_d.h"
namespace fn_003283a0 {
PS2X_DECOMP(0x3283A0, ClearTable72FB48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6885B0u, 0);
    g.st32(0x6885B4u, 0);
    setReg(ctx, 4, 0x72FB48u);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x200);
    tailJump(ctx, 0x3124F4u);
}
} // namespace fn_003283a0

// ===== 0x3283D8 RunInitTable (was 003283d8_RunInitTable.cpp) =====
// 0x3283D8 RunInitTable (which, arg): runs the entries of a start-up table (the 0x20 at 0x72FB48 when which is not 0, else the table and
// count at 0x6885B0 / 0x6885B4): for each 16-byte entry with a function (+0) it is called as fn(arg, entry->+4) with gp
// set to the entry's own gp (+8); returns the last gp used and restores its own
#include "decomp_d.h"
namespace fn_003283d8 {
PS2X_DECOMP(0x3283D8, RunInitTable, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint64_t arg64 = reg64(ctx, 5), myGp = reg64(ctx, 28);
    uint32_t table;
    uint64_t count;
    if (reg64(ctx, 4) != 0)
    {
        table = 0x72FB48u;
        count = 0x20;
    }
    else
    {
        table = g.ld32(0x6885B0u);
        count = static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(g.ld32(0x6885B4u))));
    }
    if (static_cast<int32_t>(static_cast<uint32_t>(count)) > 0)
    {
        for (uint32_t e = table; count != 0; count--, e += 0x10)
        {
            const uint32_t fn = g.ld32(e);
            if (fn == 0)
                continue;
            setReg(ctx, 28, g.ld32(e + 8));
            setReg(ctx, 6, fn);
            setReg64(ctx, 4, arg64);
            setReg(ctx, 5, g.ld32(e + 4));
            jal(rdram, ctx, runtime, fn);
        }
    }
    setReg64(ctx, 2, reg64(ctx, 28));
    setReg64(ctx, 28, myGp);
    retVoid(ctx);
}
} // namespace fn_003283d8

// ===== 0x328480 SendRequest1 (was 00328480_SendRequest1.cpp) =====
// 0x328480 SendRequest1 (id, b, c): puts {id & 0xFFFF, b, c, 0x2072FD48 (the buffer 0x72FD48 seen uncached)} in a 0x20-byte stack frame and
// returns 0x321750(1, &those)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00328480 {
PS2X_DECOMP(0x328480, SendRequest1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t id = arg(ctx, 0) & 0xFFFFu, b = arg(ctx, 1), c = arg(ctx, 2);
    g.st32(frame.at(4), b);
    g.st32(frame.at(0), id);
    g.st32(frame.at(8), c);
    g.st32(frame.at(0xC), 0x72FD48u | 0x20000000u);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {1u, frame.at(0)})), retVoid(ctx));
}
} // namespace fn_00328480

// ===== 0x3284D0 Call321750Code3 (was 003284d0_Call321750Code3.cpp) =====
// 0x3284D0 Call321750Code3 (a, b): returns 0x321750(3, &{a, (signed char)b}) with the pair in the 0x20-byte stack frame
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_003284d0 {
PS2X_DECOMP(0x3284D0, Call321750Code3, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    g.st32(frame.at(4), static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(arg(ctx, 1)))));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {3u, frame.at(0)})), retVoid(ctx));
}
} // namespace fn_003284d0

// ===== 0x328500 Call321750Code4 (was 00328500_Call321750Code4.cpp) =====
// 0x328500 Call321750Code4 (value): returns 0x321750(0x4, &value) with value in a word of the 0x20-byte stack frame
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00328500 {
PS2X_DECOMP(0x328500, Call321750Code4, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {0x4u, frame.at(0)})), retVoid(ctx));
}
} // namespace fn_00328500

// ===== 0x328530 SendRequest5 (was 00328530_SendRequest5.cpp) =====
// 0x328530 SendRequest5 (a, b, size): puts {a, b, size & 0xFFFF} in a 0x20-byte stack frame and returns 0x321750(-5, &those)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00328530 {
PS2X_DECOMP(0x328530, SendRequest5, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), size = arg(ctx, 2) & 0xFFFFu;
    g.st32(frame.at(0), a);
    g.st32(frame.at(4), b);
    g.st32(frame.at(8), size);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {0xFFFFFFFBu, frame.at(0)})), retVoid(ctx));
}
} // namespace fn_00328530

// ===== 0x328568 SendRequest6 (was 00328568_SendRequest6.cpp) =====
// 0x328568 SendRequest6 (a, b, size): puts {a, b, size & 0xFFFF} in a 0x20-byte stack frame and returns 0x321750(-6, &those)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_00328568 {
PS2X_DECOMP(0x328568, SendRequest6, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), size = arg(ctx, 2) & 0xFFFFu;
    g.st32(frame.at(0), a);
    g.st32(frame.at(4), b);
    g.st32(frame.at(8), size);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {0xFFFFFFFAu, frame.at(0)})), retVoid(ctx));
}
} // namespace fn_00328568

// ===== 0x3285B0 Call321750Code10 (was 003285b0_Call321750Code10.cpp) =====
// 0x3285B0 Call321750Code10 (value): returns 0x321750(0x10, &value) with value in a word of the 0x20-byte stack frame
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_003285b0 {
PS2X_DECOMP(0x3285B0, Call321750Code10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    g.st32(frame.at(0), arg(ctx, 0));
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321750u, {0x10u, frame.at(0)})), retVoid(ctx));
}
} // namespace fn_003285b0

// ===== 0x3285E0 Copy_3285E0 (was 003285e0_Copy_3285E0.cpp) =====
// 0x3285E0 Copy: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x5A: Copy(dest, src, size): copies memory in kernel mode (kCopy in ps2sdk).
// addiu v1, zero, 0x5A; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_003285e0 {
PS2X_DECOMP(0x3285E0, Copy_3285E0, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x3285E0u, 0x5A);
}
} // namespace fn_003285e0

// ===== 0x3285F0 CopyWords3285F0 (was 003285f0_CopyWords3285F0.cpp) =====
// 0x3285F0 CopyWords3285F0 (dst, src, bytes): copies bytes / 4 words one at a time, front to back; returns 0
#include "decomp_d.h"
namespace fn_003285f0 {
PS2X_DECOMP(0x3285F0, CopyWords3285F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t words = arg(ctx, 2) >> 2;
    for (uint32_t i = 0; i < words; ++i, dst += 4, src += 4)
        g.st32(dst, g.ld32(src));
    ret(ctx, 0);
}
} // namespace fn_003285f0

// ===== 0x328628 GetEntryAddress_328628 (was 00328628_GetEntryAddress_328628.cpp) =====
// 0x328628 GetEntryAddress: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x5B: GetEntryAddress(syscall): the kernel address of a kernel call's handler.
// addiu v1, zero, 0x5B; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00328628 {
PS2X_DECOMP(0x328628, GetEntryAddress_328628, ps2x_decomp::Calls)
{
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x328628u, 0x5B);
}
} // namespace fn_00328628

// ===== 0x328638 SetSyscall_328638 (was 00328638_SetSyscall_328638.cpp) =====
// 0x328638 SetSyscall: a private copy of the libkernel stub (in the code at the kernel patch / start-up code). Kernel call 0x74: SetSyscall(number, address): points a kernel call at new code.
// addiu v1, zero, 0x74; syscall; jr ra. Same as the recompiled stub (kernel_call.h). Tested in the decomp-0900
// kit (its kernel stand-in logs the call number and a0-a3); in the game the call goes to PS2Recomp's kernel.
#include "kernel_call.h"
namespace fn_00328638 {
PS2X_DECOMP(0x328638, SetSyscall_328638, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    ps2x_decomp::kernelCall(rdram, ctx, runtime, 0x328638u, 0x74);
}
} // namespace fn_00328638

// ===== 0x328648 RestoreHandlers688938 (was 00328648_RestoreHandlers688938.cpp) =====
// 0x328648 RestoreHandlers688938 (): 0x328638 for the handler pairs at 0x688938, +8 and +0x10 (copying 0x330 bytes from 0x6885B8 to 0x80075000 with
// 0x3285E0 and flushing the caches (0x3215A0(0), (2)) after the first), then 0x328638(word, 0x328628(word)) for the
// five words at +0x18 (8 apart); finally the word at 0x688930 = 0x328628(3), which is returned
#include "decomp_d.h"
namespace fn_00328648 {
PS2X_DECOMP(0x328648, RestoreHandlers688938, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = 0x688938u;
    jal(rdram, ctx, runtime, 0x328638u, {g.ld32(t), g.ld32(t + 4)});
    jal(rdram, ctx, runtime, 0x3285E0u, {0x80075000u, 0x6885B8u, 0x330u});
    jal(rdram, ctx, runtime, 0x3215A0u, {0u});
    jal(rdram, ctx, runtime, 0x3215A0u, {2u});
    jal(rdram, ctx, runtime, 0x328638u, {g.ld32(t + 8), g.ld32(t + 0xC)});
    jal(rdram, ctx, runtime, 0x328638u, {g.ld32(t + 0x10), g.ld32(t + 0x14)});
    uint32_t entry = t + 0x18;
    for (uint32_t i = 3; i < 8; ++i, entry += 8)
    {
        const uint32_t handler = jal(rdram, ctx, runtime, 0x328628u, {g.ld32(entry)});
        jal(rdram, ctx, runtime, 0x328638u, {g.ld32(entry), handler});
    }
    const uint32_t r = jal(rdram, ctx, runtime, 0x328628u, {3u});
    g.st32(0x688930u, r);
    ret(ctx, r);
}
} // namespace fn_00328648

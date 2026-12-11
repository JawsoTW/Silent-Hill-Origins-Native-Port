// 0x2738E0 FsDeviceOpenFile(device, name, flags, a3, t0): opens a file on a file-system device. With no device the
// error callback (0x7053DC, when set) gets 4 and 0 is returned. Otherwise, under the semaphore gp[-0x7080] (WaitSema
// 0x321360 / SignalSema 0x321340), takes the first of the device's device[4] file slots (device[0x14](device, i))
// whose state +0x38 is 1 (free), marking it 5. None free: the error 8 goes to 0x273A80()[0x10] and the callback,
// and 0 is returned. When flag 0x10 is set or the file has +0x30, and again (adding flag 0x10) when device[0x10] is
// set, the file gets +0x48 = a3, +0x40 = 2, +0x4C = t0. Then device[0x28](device, file, name, flags) opens it: 1
// marks the file +0x34 = 2 and returns it, anything else frees it again (+0x38 = 1) and returns 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x2738E0, FsDeviceOpenFile, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xA0);
    const uint32_t device = arg(ctx, 0), name = arg(ctx, 1), a3 = arg(ctx, 3), t0 = arg(ctx, 4);
    uint32_t flags = arg(ctx, 2);
    constexpr uint32_t kErrorCallback = 0x7053DCu;
    // the game's prologue saves (sq / sd into its frame) and epilogue loads: callees can see and overwrite them
    auto saveRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        g.st64(stackFrame.at(offset), q[0]);
        if (quad)
            g.st64(stackFrame.at(offset) + 8u, q[1]);
    };
    auto loadRegister = [&](uint32_t offset, int n, bool quad) {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[n], 16);
        q[0] = g.ld64(stackFrame.at(offset));
        if (quad)
            q[1] = g.ld64(stackFrame.at(offset) + 8u);
        std::memcpy(&ctx->r[n], q, 16);
    };
    constexpr struct { uint32_t offset; int n; } kSaved[] = {{0x80, 17}, {0x70, 18}, {0x60, 19}, {0x30, 22}, {0x20, 23},
                                                             {0x10, 30}, {0x90, 16}, {0x50, 20}, {0x40, 21}};
    for (const auto &r : kSaved)
        saveRegister(r.offset, r.n, true);
    saveRegister(0x0, 31, false);
    auto finish = [&](uint32_t value) {
        for (const auto &r : kSaved)
            loadRegister(r.offset, r.n, true);
        loadRegister(0x0, 31, false);
        return ret(ctx, value);
    };
    setReg(ctx, 17, device);
    setReg(ctx, 18, 0);
    setReg(ctx, 19, flags);
    setReg(ctx, 22, a3);
    setReg(ctx, 23, t0);
    setReg(ctx, 30, name);

    if (device == 0)
    {
        if (const uint32_t callback = g.ld32(kErrorCallback); callback != 0)
            call(rdram, ctx, runtime, callback, {4});
        return finish(0);
    }
    const uint32_t sema = reg(ctx, 28) - 0x7080u;
    setReg(ctx, 16, 0);
    setReg(ctx, 20, 1);
    setReg(ctx, 21, 5);
    call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
    uint32_t file = 0;
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(g.ld32(device + 4u)); ++i)
    {
        setReg(ctx, 16, i);
        const uint32_t slot = call(rdram, ctx, runtime, g.ld32(device + 0x14u), {device, i});
        if (g.ld32(slot + 0x38u) == 1)
        {
            g.st32(slot + 0x38u, 5);
            file = slot;
            break;
        }
    }
    setReg(ctx, 18, file);
    setReg(ctx, 4, device);
    call(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    if (file == 0)
    {
        const uint32_t error = call(rdram, ctx, runtime, 0x273A80u, {});
        g.st32(error + 0x10u, 8);
        setReg(ctx, 4, 8);
        if (const uint32_t callback = g.ld32(kErrorCallback); callback != 0)
            call(rdram, ctx, runtime, callback, {8});
        return finish(0);
    }

    auto setStream = [&]() {
        g.st32(file + 0x48u, a3);
        g.st32(file + 0x40u, 2);
        g.st32(file + 0x4Cu, t0);
    };
    if ((flags & 0x10u) != 0 || g.ld32(file + 0x30u) != 0)
        setStream();
    if (g.ld32(device + 0x10u) != 0)
    {
        setStream();
        flags |= 0x10u;
        setReg(ctx, 19, flags);
    }
    if (call(rdram, ctx, runtime, g.ld32(device + 0x28u), {device, file, name, flags}) != 1)
    {
        g.st32(file + 0x38u, 1);
        setReg(ctx, 18, 0);
        return finish(0);
    }
    g.st32(file + 0x34u, 2);
    return finish(file);
}

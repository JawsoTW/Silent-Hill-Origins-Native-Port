// 0x273C90 CdStreamRead(file, dest, size): reads from a disc file opened on the buffered CD device (0x2742F8).
//   The file keeps its end +0 and position +0x10 (64-bit; the position is also kept at +0x20 first), direct mode
//   +0x30 (then +0x40 = 5), state +0x38, error +0x3C, the device +0x50 (its functions from +0x28: ready check +0x44,
//   done +0x3C), its semaphore +0x60, id +0x64, the buffer offset +0x6C, buffer +0x70 and its size +0x74.
//   The device's +0x44(file) must give 0, else 0. A read past the end is cut to it (to the end rounded up to a
//   sector when the read reaches past that), and gives what was left before the end; otherwise gives size.
//   Each disc read sends the command at 0x705480 {id, sectors, where} (state = 3) under the device semaphore
//   (gp-0x7074, 0x321360 WaitSema / 0x321340 SignalSema): the file's semaphore is drained first (0x321390 status into
//   the frame, one wait per count) and 0x324BB8 sceSifCallRpc(0x705448, 5, 0, command, 0x10, 0, 0, 0, 0) sends it.
//   Direct mode reads whole sectors straight into dest (it must be 16-aligned and the size a non-zero sector
//   multiple, else error 3 and 0), after 0x321B90 (the data cache over dest). Buffered mode copies what the buffer
//   holds (0x1D7F70 from the buffer's uncached address + offset), then reads whole sectors straight into dest while
//   at least one is left, dest is 16-aligned and the position on a sector start (then the device's +0x3C(file, 1)),
//   and refills the whole buffer for the rest (the offset then the position within its sector).
// a0-a3 are left as the game leaves them at the calls (fake callees in the kit hash them).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x273C90, CdStreamRead, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x120); // the game's stack frame: semaphore status +0x10 / +0x30 / +0x50, the result +0x70
    constexpr uint32_t kClient = 0x705448u, kCommand = 0x705480u;
    const uint32_t file = arg(ctx, 0);
    uint32_t dest = arg(ctx, 1);
    uint64_t n = reg64(ctx, 6); // the size as the register holds it
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    const uint32_t functions = g.ld32(file + 0x50u) + 0x28u;
    const uint32_t sema = gp - 0x7074u;
    g.st64(file + 0x20u, g.ld64(file + 0x10u));
    if (g.ld32(file + 0x30u) != 0)
        g.st32(file + 0x40u, 5);
    if (call(rdram, ctx, runtime, g.ld32(functions + 0x1Cu), {file}) != 0)
        return ret(ctx, 0);

    // cut a read past the end
    {
        const uint64_t pos = g.ld64(file + 0x10u), end = g.ld64(file);
        setReg64(ctx, 5, pos);
        setReg64(ctx, 6, end);
        if (static_cast<int64_t>(end) < static_cast<int64_t>(n + pos))
        {
            const uint64_t rounded = (end + 0x7FFu) & ~uint64_t{0x7FFu};
            setReg64(ctx, 4, rounded);
            const uint64_t cut = static_cast<int64_t>(pos + static_cast<uint32_t>(n)) < static_cast<int64_t>(rounded)
                                     ? end - pos
                                     : rounded - pos;
            n = sext(static_cast<uint32_t>(cut));
            g.st32(at(0x70), static_cast<uint32_t>(end - pos));
        }
        else
            g.st32(at(0x70), static_cast<uint32_t>(n));
    }

    // one command under the device semaphore: drain the file's semaphore (its status at `status`), send, release
    auto send = [&](uint32_t status) {
        call(rdram, ctx, runtime, 0x321390u, {g.ld32(file + 0x60u), at(status)});
        int32_t count = static_cast<int32_t>(g.ld32(at(status)));
        for (;;)
        {
            g.st32(at(status), static_cast<uint32_t>(count - 1));
            if (count <= 0)
                break;
            call(rdram, ctx, runtime, 0x321360u, {g.ld32(file + 0x60u)});
            count = static_cast<int32_t>(g.ld32(at(status)));
        }
        g.st32(at(0), 0);
        call(rdram, ctx, runtime, 0x324BB8u, {kClient, 5, 0, kCommand, 0x10u, 0, 0, 0});
        call(rdram, ctx, runtime, 0x321340u, {g.ld32(sema)});
    };
    // the position's place in its sector (the game's signed remainder)
    auto inSector = [&]() {
        const uint64_t pos = g.ld64(file + 0x10u);
        const uint64_t base = static_cast<int64_t>(pos) >= 0 ? pos : pos + 0x7FFu;
        return static_cast<uint32_t>(pos - ((static_cast<int64_t>(base) >> 11) << 11));
    };

    if (g.ld32(file + 0x30u) != 0)
    {
        // direct: whole sectors into a 16-aligned dest
        if (n == 0 || (n & 0x7FFu) != 0 || (dest & 0xFu) != 0)
        {
            g.st32(file + 0x3Cu, 3);
            return ret(ctx, 0);
        }
        call(rdram, ctx, runtime, 0x321B90u, {dest, dest + static_cast<uint32_t>(n)});
        g.st64(file + 0x10u, g.ld64(file + 0x10u) + static_cast<uint32_t>(n));
        const uint32_t id = g.ld32(file + 0x64u);
        g.st32(kCommand + 8u, dest);
        g.st32(kCommand, id);
        g.st32(kCommand + 4u, static_cast<uint32_t>(n) >> 11);
        g.st32(file + 0x38u, 3);
        setReg(ctx, 8, id);
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema), 0x700000u, kCommand, static_cast<uint32_t>(n) >> 11});
        send(0x10u);
        return ret(ctx, g.ld32(at(0x70)));
    }

    // buffered
    while (n != 0)
    {
        // what the buffer holds
        if (static_cast<int32_t>(g.ld32(file + 0x6Cu)) < static_cast<int32_t>(g.ld32(file + 0x74u)))
        {
            const uint32_t buffer = g.ld32(file + 0x70u) | 0x30000000u;
            if (g.ld32(file + 0x6Cu) == 0)
            {
                setReg(ctx, 6, 0xFFFFFFFFu);
                g.st32(file + 0x6Cu, inSector());
            }
            const uint32_t offset = g.ld32(file + 0x6Cu);
            const uint64_t room = sext(g.ld32(file + 0x74u) - offset);
            uint64_t s0 = n < room ? n : room;
            call(rdram, ctx, runtime, 0x1D7F70u, {dest, buffer + offset, static_cast<uint32_t>(s0)});
            n = sext(static_cast<uint32_t>(n) - static_cast<uint32_t>(s0));
            const uint64_t pos = g.ld64(file + 0x10u), end = g.ld64(file);
            setReg64(ctx, 4, pos);
            if (static_cast<int64_t>(end) < static_cast<int64_t>(s0 + pos))
                s0 = sext(static_cast<uint32_t>(end - pos));
            g.st64(file + 0x10u, s0 + pos);
            dest += static_cast<uint32_t>(s0);
            g.st32(file + 0x6Cu, g.ld32(file + 0x6Cu) + static_cast<uint32_t>(s0));
        }
        else
            setReg(ctx, 4, 0x30000000u);

        // whole sectors straight into dest
        if (n >= 0x800u && (dest & 0xFu) == 0 && (g.ld64(file + 0x10u) & 0x7FFu) == 0)
        {
            const uint32_t sectors = static_cast<uint32_t>(n) >> 11, bytes = sectors << 11;
            call(rdram, ctx, runtime, 0x321B90u, {dest, dest + bytes});
            g.st64(file + 0x10u, sext(bytes) + g.ld64(file + 0x10u));
            g.st32(file + 0x38u, 3);
            g.st32(kCommand, g.ld32(file + 0x64u));
            g.st32(kCommand + 4u, sectors);
            g.st32(kCommand + 8u, dest);
            setReg(ctx, 7, 3);
            call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema)});
            send(0x30u);
            call(rdram, ctx, runtime, g.ld32(functions + 0x14u), {file, 1});
            n = sext(static_cast<uint32_t>(n) - bytes);
            dest += bytes;
        }
        if (n == 0)
            break;

        // refill the buffer
        g.st32(kCommand, g.ld32(file + 0x64u));
        g.st32(file + 0x38u, 3);
        const uint32_t size = g.ld32(file + 0x74u), buffer = g.ld32(file + 0x70u);
        const int32_t rounded = static_cast<int32_t>(size) >= 0 ? static_cast<int32_t>(size)
                                                                : static_cast<int32_t>(size + 0x7FFu);
        g.st32(kCommand + 8u, buffer);
        g.st32(kCommand + 4u, static_cast<uint32_t>(rounded >> 11));
        call(rdram, ctx, runtime, 0x321360u, {g.ld32(sema), size, buffer, 0xFFFFFFFFu});
        send(0x50u);
        call(rdram, ctx, runtime, g.ld32(functions + 0x14u), {file, 1});
        setReg(ctx, 5, 0xFFFFFFFFu);
        g.st32(file + 0x6Cu, inSector());
    }
    return ret(ctx, g.ld32(at(0x70)));
}

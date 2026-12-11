// 0x2742F8 CdDeviceCreate(count, a1 open word, buffers, bufferSize, t0, t1 name, t2 flag, t3 word): makes the
// buffered disc device and binds the IOP module that serves it.
//   A name already known (0x273618) gives 0. The device is 0x5C bytes from RwEngineInstance +0x108 (hint 0x401BE)
//   with its functions +0x14 .. +0x4C (open 0x273A90, close 0x2747C0, read 0x273C90, seek 0x274118, stop 0x2748C8
//   and the rest) and `count` file records of 0x80 bytes from +0x114 (device +0x58): each gets the device +0x50,
//   0 at +0x68, its own slice of the buffers +0x70 and the slice size +0x74 (the game's unrolled store order kept).
//   0x274BB0 DeviceInit(device, count, name, t0) must give 1, else the records and the device are freed (+0x10C)
//   and 0 returned. Then a semaphore (0x321320, parameters in the frame +0x10: initial 1, then max 1) per record
//   (+0x60) and one more for the device (gp-0x7074); gp-0x7078 (the last DMA id) = 0. The SIF: 0x326E90, with the
//   flag 0x323F00(0x705400, 6), the handlers 0x274A80 (4) and 0x274B58 (5) through 0x323F18, 0x326EE0, then
//   0x3249D8 binds the client 0x705448 to server 0x525446 (a delay of 10000 between tries) until its server word
//   (+0x24) is set. The open command at 0x705480 {count, a1, 0x30, 0x10, flag, t3} (t3 also at gp-0x7070) goes
//   through 0x3215A0(0) and 0x324BB8 sceSifCallRpc(client, 1, 0, command, 0x18, 0x705580, 0x20, 0, 0); a reply
//   word of 0 frees the records and the device and gives 0. Returns the device.
// a0-a3 are left as the game leaves them at the calls (fake callees in the kit hash them).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2742F8, CdDeviceCreate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xE0); // the game's stack frame: the semaphore parameters +0x10, a1 / t3 kept at +0x30 / +0x34
    constexpr uint32_t kEngine = 0x730FC8u, kClient = 0x705448u, kCommand = 0x705480u, kReply = 0x705580u;
    const uint32_t count = arg(ctx, 0), buffers = arg(ctx, 2), size = arg(ctx, 3);
    const uint32_t t0 = reg(ctx, 8), name = reg(ctx, 9), flag = reg(ctx, 10);
    const uint32_t gp = reg(ctx, 28);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    g.st32(at(0x30), arg(ctx, 1));
    g.st32(at(0x34), reg(ctx, 11));
    if (call(rdram, ctx, runtime, 0x273618u, {name}) != 0)
        return ret(ctx, 0);

    // the device and its functions
    const uint32_t device = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {0x5Cu, 0x401BEu});
    g.st32(device + 0x18u, 0x2749A8u);
    g.st32(device + 0x1Cu, 0x274998u);
    g.st32(device + 0x14u, 0x274798u);
    g.st32(device + 0x28u, 0x273A90u);
    g.st32(device + 0x2Cu, 0x2747C0u);
    g.st32(device + 0x30u, 0x273C90u);
    g.st32(device + 0x34u, 0x274838u);
    g.st32(device + 0x38u, 0x274118u);
    g.st32(device + 0x3Cu, 0x274848u);
    g.st32(device + 0x40u, 0x2748C8u);
    g.st32(device + 0x44u, 0x275020u);
    g.st32(device + 0x48u, 0x274990u);
    g.st32(device + 0x4Cu, 0x274970u);
    setReg(ctx, 7, 0x273A90u);
    const uint32_t files = call(rdram, ctx, runtime, g.ld32(kEngine + 0x114u), {count, 0x80u, 0x401BEu});
    g.st32(device + 0x58u, files);

    // the file records, in the game's store order: the first count & 3 one at a time, then four at a time
    if (static_cast<int32_t>(count) > 0)
    {
        uint32_t buffer = buffers, left = count, record = files;
        auto one = [&](bool sizeFirst) {
            if (sizeFirst)
                g.st32(record + 0x74u, size);
            g.st32(record + 0x70u, buffer);
            g.st32(record + 0x50u, device);
            buffer += size;
            if (!sizeFirst)
                g.st32(record + 0x74u, size);
            g.st32(record + 0x68u, 0);
            record += 0x80u;
            --left;
        };
        const uint32_t odd = count & 3u;
        for (uint32_t i = 0; i < odd; ++i)
            one(odd == 3u && i == 0);
        for (; left != 0; left -= 4u, record += 0x200u)
        {
            const uint32_t r[4] = {record, record + 0x80u, record + 0x100u, record + 0x180u};
            g.st32(r[0] + 0x74u, size);
            g.st32(r[0] + 0x68u, 0);
            g.st32(r[0] + 0x70u, buffer);
            g.st32(r[1] + 0x74u, size);
            buffer += size;
            g.st32(r[1] + 0x68u, 0);
            g.st32(r[1] + 0x70u, buffer);
            g.st32(r[2] + 0x74u, size);
            buffer += size;
            g.st32(r[2] + 0x70u, buffer);
            g.st32(r[2] + 0x68u, 0);
            buffer += size;
            g.st32(r[3] + 0x74u, size);
            g.st32(r[3] + 0x70u, buffer);
            g.st32(r[0] + 0x50u, device);
            buffer += size;
            g.st32(r[1] + 0x50u, device);
            g.st32(r[2] + 0x50u, device);
            g.st32(r[3] + 0x50u, device);
            g.st32(r[3] + 0x68u, 0);
        }
    }

    // free the records and the device; gives 0
    auto fail = [&]() {
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(device + 0x58u)});
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {device});
        return ret(ctx, 0);
    };
    if (call(rdram, ctx, runtime, 0x274BB0u, {device, count, name, t0}) != 1u)
        return fail();

    // the semaphores
    g.st32(at(0x14), 1);
    const uint32_t records = g.ld32(device + 0x58u);
    g.st32(at(0x18), 0);
    for (uint32_t i = 0; static_cast<int32_t>(i) < static_cast<int32_t>(count); ++i)
        g.st32(records + i * 0x80u + 0x60u, call(rdram, ctx, runtime, 0x321320u, {at(0x10)}));
    g.st32(at(0x18), 1);
    g.st32(gp - 0x7074u, call(rdram, ctx, runtime, 0x321320u, {at(0x10)}));
    g.st32(gp - 0x7078u, 0);

    // the SIF and the server
    call(rdram, ctx, runtime, 0x326E90u, {});
    setReg(ctx, 4, 0x700000u);
    if (flag != 0)
        call(rdram, ctx, runtime, 0x323F00u, {0x705400u, 6});
    call(rdram, ctx, runtime, 0x323F18u, {4, 0x274A80u, device});
    call(rdram, ctx, runtime, 0x323F18u, {5, 0x274B58u, device});
    call(rdram, ctx, runtime, 0x326EE0u, {});
    do
    {
        call(rdram, ctx, runtime, 0x3249D8u, {kClient, 0x525446u, 0});
        setReg(ctx, 3, 0xFFFFFFFFu); // the delay loop's counter
        setReg(ctx, 5, 0x520000u);
    } while (g.ld32(kClient + 0x24u) == 0);

    // the open command
    g.st32(kCommand, count);
    g.st32(kCommand + 0xCu, 0x10u);
    g.st32(kCommand + 4u, g.ld32(at(0x30)));
    g.st32(kCommand + 0x10u, flag);
    g.st32(kCommand + 8u, 0x30u);
    const uint32_t word = g.ld32(at(0x34));
    g.st32(gp - 0x7070u, word);
    g.st32(kCommand + 0x14u, word);
    call(rdram, ctx, runtime, 0x3215A0u, {0});
    g.st32(at(0), 0);
    call(rdram, ctx, runtime, 0x324BB8u, {kClient, 1, 0, kCommand, 0x18u, kReply, 0x20u, 0});
    if (g.ld32(kReply) == 0)
        return fail();
    return ret(ctx, device);
}

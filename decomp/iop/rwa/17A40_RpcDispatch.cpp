// rwa 0x17A40 RpcDispatch(a0, cmd, p, q, r): the commands the EE sends rwa (through the RPC server ModuleStart
// sets up). Most answer with EeRequest(0, 0, 0, answer, 0, ...):
//   0x11 open the SPU2 device (SpuOpen with { p, q }) and p voices (VoiceInit with { i, device }), answer 0x1A
//   0x12 close the device (SpuClose) and every voice (Nop_BB58), answer 0x12
//   0x13 answer 0x1B with the largest free block (QueryMaxFreeMemSize) and g_28178
//   0x14 sync every voice (VoiceSync) and update the device (SpuUpdate)
//   0x15 g_28184 = p, answer 0x1C with the device
//   0x16 / 0x17 OutputOpen(p) / OutputClose
//   0x20 / 0x26 *p = q and wake p[8]; 0x21 / 0x23 / 0x27 / 0x29 wake p[8] (WakeupThread)
//   0x2A make the EE call semaphore (0x27A7C) and its done record (EeCallDone); answer 0x2B with r, p, success
//   0x2C delete it (taken first); answer 0x2D with r, p, q
//   0x30 the file I/O: the old one's +0x20 and the new one's (p) +0x1C are called, g_fileIo = p; answer 0x31
//   0x32 queue a handle of the EE link class for the port 0x1DB3C (EeCallQueue, reply from 0x1EF84 with r, p, q)
//   0x34 queue the release of handle q (kind 2, reply from 0x1EFA4 with r, p, q), without waiting
//   0x36 EeRequest37(*q, p, r); 0x38 EeRequest39(p, q, r); 0x3A EeRequest3B(p, q, r); 0x3C EeFormatQuery(r)
//   0x3F wake thread r
//   0x40 suspend the device (SpuSuspend with { p, q }), take the audio semaphore, SpuSuspend_5214; answer 0x41
//   0x42 resume the device (SpuResume with { p, q }), SpuResume_521C, give the audio semaphore back; answer 0x43
//   0x44 / 0x46 ChannelHold(p) / ChannelRelease(p); answer 0x45 / 0x47
// v0 is the last call's result.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0, SemaphoreCreate = 0x1A8B0, EeCallQueue = 0x178B8;
static constexpr uint32_t SpuOpen = 0xA3F0, SpuClose = 0xA728, SpuUpdate = 0xA8EC, SpuSuspend = 0xB558, SpuResume = 0xB680;
static constexpr uint32_t VoiceInit = 0xBA88, Nop_BB58 = 0xBB58, VoiceSync = 0xBB60;
static constexpr uint32_t OutputOpen = 0xB8E4, OutputClose = 0xB99C, CoreSpuSuspend = 0x5214, CoreSpuResume = 0x521C;
static constexpr uint32_t ChannelHold = 0xD3B8, ChannelRelease = 0xD474;
static constexpr uint32_t EeRequest37 = 0x1632C, EeRequest39 = 0x1636C, EeRequest3B = 0x163B8, EeFormatQuery = 0x16404;
static constexpr uint32_t EeCallDone = 0x177E8;
static constexpr uint32_t g_device = 0x27AF0, g_voiceCount = 0x2817C, g_28178 = 0x28178, g_28184 = 0x28184;
static constexpr uint32_t g_eeCall = 0x27A7C, g_eeCallOpen = 0x27A60, g_handle = 0x27AD4, g_audioSema = 0x27AD8;
static constexpr uint32_t g_commands = 0x27A70, g_commandSema = 0x27A78;
static constexpr uint32_t s_linkGuid = 0x1DC3C, s_port1DB3C = 0x1DB3C, s_makeReply = 0x1EF84, s_releaseReply = 0x1EFA4;

static void Answer(Ctx &c, uint32_t answer, uint32_t w5 = 0, uint32_t w6 = 0, uint32_t w7 = 0)
{
    call(c, mod(c, EeRequest), 0, 0, 0, answer, 0, w5, w6, w7);
}

// a 32-byte reply template copied to the stack, then its last three words replaced by r, p, q
static uint32_t Reply(Ctx &c, uint32_t at, uint32_t from, uint32_t r, uint32_t p, uint32_t q)
{
    for (uint32_t i = 0; i < 0x20; i += 4)
        st32(c, at + i, ld32(c, mod(c, from) + i));
    st32(c, at + 0x14, r);
    st32(c, at + 0x18, p);
    st32(c, at + 0x1C, q);
    return at;
}

IOP_DECOMP(rwa, 0x17A40, RpcDispatch)
{
    const uint32_t a0 = arg(c, 0), cmd = arg(c, 1), p = arg(c, 2), q = arg(c, 3), r = arg(c, 4);
    const uint32_t fr = frame(c, 0x98);
    const uint32_t device = mod(c, g_device);
    switch (cmd)
    {
    case 0x11:
    {
        st32(c, fr + 0x94, q);
        st32(c, fr + 0x90, p);
        call(c, mod(c, SpuOpen), device, fr + 0x90);
        for (uint32_t i = 0; i < p; ++i)
        {
            st32(c, fr + 0x88, i);
            st32(c, fr + 0x8C, device);
            call(c, mod(c, VoiceInit), mod(c, g_voices) + i * kVoiceSize, fr + 0x88);
        }
        Answer(c, 0x1A);
        break;
    }
    case 0x12:
        call(c, mod(c, SpuClose), device);
        for (uint32_t i = 0; i < ld32(c, mod(c, g_voiceCount)); ++i)
            call(c, mod(c, Nop_BB58), mod(c, g_voices) + i * kVoiceSize);
        Answer(c, 0x12);
        break;
    case 0x13:
    {
        const uint32_t free = call(c, mod(c, stub::QueryMaxFreeMemSize));
        Answer(c, 0x1B, 0, free, ld32(c, mod(c, g_28178)));
        break;
    }
    case 0x14:
        for (uint32_t i = 0; i < ld32(c, mod(c, g_voiceCount)); ++i)
            call(c, mod(c, VoiceSync), mod(c, g_voices) + i * kVoiceSize);
        call(c, mod(c, SpuUpdate), device);
        break;
    case 0x15:
        st32(c, mod(c, g_28184), p);
        Answer(c, 0x1C, 0, device, 0);
        break;
    case 0x16:
        call(c, mod(c, OutputOpen), p);
        break;
    case 0x17:
        call(c, mod(c, OutputClose), a0);
        break;
    case 0x20:
    case 0x26:
        st32(c, p, q);
        call(c, mod(c, stub::WakeupThread), ld32(c, p + 8));
        break;
    case 0x21:
    case 0x23:
    case 0x27:
    case 0x29:
        call(c, mod(c, stub::WakeupThread), ld32(c, p + 8));
        break;
    case 0x2A:
    {
        uint32_t ok = 0;
        if (call(c, mod(c, SemaphoreCreate), mod(c, g_eeCall), 1, 1) != 0)
        {
            st32(c, mod(c, g_eeCall + 0xC), 0);
            st32(c, mod(c, g_eeCall + 0x1C), mod(c, EeCallDone));
            st32(c, mod(c, g_eeCall + 0x20), mod(c, g_eeCall));
            ok = 1;
        }
        if (ok)
            st32(c, mod(c, g_eeCallOpen), 1);
        Answer(c, 0x2B, r, p, ok);
        break;
    }
    case 0x2C:
        SemaphoreWait(c, mod(c, g_eeCall));
        call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_eeCall)));
        st32(c, mod(c, g_eeCallOpen), 0);
        Answer(c, 0x2D, r, p, q);
        break;
    case 0x30:
    {
        // the two callbacks get the registers as they stand (a0-a3 as at entry; after the first call, whatever it
        // left: taken to be the same here)
        if (const uint32_t old = ld32(c, mod(c, g_fileIo)); old != 0)
        {
            c.v0 = ld32(c, old + 0x20);
            call(c, c.v0, a0, cmd, p, q);
        }
        st32(c, mod(c, g_fileIo), p);
        if (p != 0)
        {
            c.v0 = ld32(c, p + 0x1C);
            call(c, c.v0, a0, cmd, p, q);
        }
        Answer(c, 0x31, r, 0, 0);
        break;
    }
    case 0x32:
        call(c, mod(c, EeCallQueue), mod(c, g_eeCall), mod(c, g_handle), mod(c, s_linkGuid), 0, 0,
             mod(c, s_port1DB3C), 0, Reply(c, fr + 0x68, s_makeReply, r, p, q));
        break;
    case 0x36:
        call(c, mod(c, EeRequest37), ld32(c, q), p, r);
        break;
    case 0x34:
    {
        const uint32_t reply = Reply(c, fr + 0x48, s_releaseReply, r, p, q);
        st32(c, mod(c, g_handle), q);
        const uint32_t result = fr + 0x34;
        st32(c, result, q);
        SemaphoreWait(c, mod(c, g_eeCall));
        st32(c, mod(c, g_eeCall + 0x10), 0);
        st32(c, mod(c, g_eeCall + 0xC), 2);
        st32(c, mod(c, g_eeCall + 0x18), result);
        st32(c, mod(c, g_eeCall + 0x14), mod(c, g_eeCall + 0x1C));
        call(c, mod(c, stub::memcpy), mod(c, g_eeCall + 0x24), reply, 0x20);
        SemaphoreWait(c, mod(c, g_commandSema));
        const uint32_t head = mod(c, g_commands), node = mod(c, g_eeCall + 4), first = ld32(c, head + link::next);
        st32(c, node + link::prev, head);
        st32(c, node + link::next, first);
        st32(c, first + link::prev, node);
        st32(c, head + link::next, node);
        SemaphoreSignal(c, mod(c, g_commandSema));
        break;
    }
    case 0x38:
        call(c, mod(c, EeRequest39), p, q, r);
        break;
    case 0x3A:
        call(c, mod(c, EeRequest3B), p, q, r);
        break;
    case 0x3C:
        call(c, mod(c, EeFormatQuery), r);
        break;
    case 0x3F:
        call(c, mod(c, stub::WakeupThread), r);
        break;
    case 0x40:
    {
        const uint32_t s = fr + 0x40;
        for (uint32_t i = 0; i < 8; ++i)
            st8(c, s + i, 0);
        st32(c, s + 0, p);
        st32(c, s + 4, q);
        call(c, mod(c, SpuSuspend), device, s);
        SemaphoreWait(c, mod(c, g_audioSema));
        call(c, mod(c, CoreSpuSuspend));
        Answer(c, 0x41, r, 0, 0);
        break;
    }
    case 0x42:
    {
        const uint32_t s = fr + 0x38;
        for (uint32_t i = 0; i < 8; ++i)
            st8(c, s + i, 0);
        st32(c, s + 0, p);
        st32(c, s + 4, q);
        call(c, mod(c, SpuResume), device, s);
        call(c, mod(c, CoreSpuResume));
        SemaphoreSignal(c, mod(c, g_audioSema));
        Answer(c, 0x43, r, 0, 0);
        break;
    }
    case 0x44:
        call(c, mod(c, ChannelHold), p);
        Answer(c, 0x45, r, 0, 0);
        break;
    case 0x46:
        call(c, mod(c, ChannelRelease), p);
        Answer(c, 0x47, r, 0, 0);
        break;
    default:
        break;
    }
}

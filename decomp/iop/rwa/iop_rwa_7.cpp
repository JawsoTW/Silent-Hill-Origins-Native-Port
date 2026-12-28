// IOP module rwa, part 7 of 7 (70 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   18B54_ReturnSelf_18B54
//   18B5C_DemuxDefaults
//   18BA8_DemuxNextBlock
//   18DA4_DemuxFlush
//   18EB4_DemuxBlockDone
//   18FD0_DemuxModeSetter
//   19008_DemuxBlockGetter
//   19060_DemuxStateGetter
//   19098_DemuxBufferGetter
//   190C4_DemuxFlushSetter
//   190F0_SpuOutClassCreate
//   191C4_SpuOutClassSetup
//   194B0_SpuOutInit
//   197E8_SpuOutDestroy
//   198D8_SpuOutBlockDone
//   19C38_SpuOutUpdate
//   1A354_SpuOutRetire
//   1A478_SpuOutDefaults
//   1A4D8_SpuOutPauseSetter
//   1A514_SpuOutCommand
//   1A5D8_SpuOutFlush
//   1A740_ReturnSelf
//   1A748_SpuOutWord80Getter
//   1A758_SpuOutPauseInput
//   1A794_SpuOutBufferGetter
//   1A7A4_SpuOutFlushSetter
//   1A7D0_AudioSuspend
//   1A7F8_AudioResume
//   1A820_AtomicStore
//   1A868_AtomicLoadMinus
//   1A8B0_SemaphoreCreate
//   1A904_ThreadEntry
//   1A96C_ThreadCreate
//   1A9DC_ThreadStart
//   1AA1C_ThreadTerminate
//   1AA54_StreamGetOutput
//   1AA9C_StreamInit
//   1ABC0_StreamDone
//   1AC40_Jump1AD5C
//   1AC48_ChildFindDemux
//   1AD28_StreamDropChild
//   1AD5C_StreamDropAll
//   1AE48_StreamChildrenState
//   1B004_StreamStatus
//   1B190_StreamQuery
//   1B260_StreamUpdate
//   1B51C_ChildSetInput2
//   1B530_StreamSeek
//   1B610_StreamSetVolumes
//   1B6E0_StreamChildAt
//   1B748_ChildSetInput0
//   1B75C_StreamSetMode
//   1B7F0_StreamSetPitch
//   1B818_StreamSetFormats
//   1B8C0_StreamOpen
//   1BCCC_ClassFindForFormat
//   1BE18_ChainFind
//   1C1FC_StreamPlanTracks
//   1C5A8_StreamBuild
//   1CF50_StreamSetChildRates
//   1D07C_StreamPrepare
//   1D334_StreamRelease
//   1D394_NodeCreate
//   1D474_NodeFree
//   1D4A8_NodeListFree
//   1D518_NodeFind
//   1D558_StreamPosReset
//   1D57C_VolumeTableFill
//   1D688_StreamInfo
//   1D790_RateScale

// ===== 18B54_ReturnSelf_18B54 (was 18B54_ReturnSelf_18B54.cpp) =====
// rwa 0x18B54 Object *ReturnSelf_18B54(Object *o): returns o (the demultiplexer's resume).
#include "rwa.h"
namespace fn_rwa_18B54_ReturnSelf_18B54 {
using namespace rwa;

IOP_DECOMP(rwa, 0x18B54, ReturnSelf_18B54)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_18B54_ReturnSelf_18B54

// ===== 18B5C_DemuxDefaults (was 18B5C_DemuxDefaults.cpp) =====
// rwa 0x18B5C void *DemuxDefaults(a0, DemuxSettings *s): the player defaults (PlayerDefaults), then +0 = 1, +4 = 1
// and the allocator 0x1E0A0 (+0x1C). Returns a0.
#include "rwa.h"
namespace fn_rwa_18B5C_DemuxDefaults {
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x18B5C, DemuxDefaults)
{
    const uint32_t a0 = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, PlayerDefaults), a0, s);
    st32(c, s + 0, 1);
    st32(c, s + 4, 1);
    st32(c, s + 0x1C, mod(c, s_defaultAllocator));
    ret(c, a0);
}
} // namespace fn_rwa_18B5C_DemuxDefaults

// ===== 18BA8_DemuxNextBlock (was 18BA8_DemuxNextBlock.cpp) =====
// rwa 0x18BA8 Block *DemuxNextBlock(Object *o, uint32_t ch): the next block of channel ch, or 0. Not in state 3:
// the channel's read index i (p[0x74][ch]) picks a request slot; an empty slot is filled from the source
// (CallbackCall on o + 0x50; none: the stream ran dry, p[0x68] = 1, returns 0) and marked unread by every channel
// (flags -1). When channel ch hasn't read slot i yet (flag bit ch) the block (p[0x7C], (ch * n + i) * 20) gets the
// request's header word, its +0xC, the channel's format word (+0x20 of its 40-byte entry at p[0x50]) and data
// address (that entry's +0x24 + the request's data), and the index moves on (wrapping at n). Returns the block.
#include "rwa.h"
namespace fn_rwa_18BA8_DemuxNextBlock {
using namespace rwa;

static constexpr uint32_t CallbackCall = 0x9BF0;

IOP_DECOMP(rwa, 0x18BA8, DemuxNextBlock)
{
    const uint32_t o = arg(c, 0), ch = arg(c, 1);
    frame(c, 0x20);
    const uint32_t p = o + 0x40;
    if (ld32(c, o + 0x68) == 3)
    {
        ret(c, 0);
        return;
    }
    const uint32_t index = ld32(c, p + 0x74) + ch * 4;
    if (ld32(c, ld32(c, p + 0x70) + ld32(c, index) * 4) == 0)
    {
        const uint32_t r = call(c, mod(c, CallbackCall), o + 0x50);
        st32(c, ld32(c, p + 0x70) + ld32(c, index) * 4, r);
        const uint32_t i = ld32(c, index);
        if (ld32(c, ld32(c, p + 0x70) + i * 4) == 0)
        {
            st32(c, p + 0x68, 1);
            ret(c, 0);
            return;
        }
        st32(c, ld32(c, p + 0x6C) + i * 4, 0xFFFFFFFFu);
        st32(c, p + 0x68, 0);
    }
    const uint32_t i = ld32(c, index);
    if (((1u << (ch & 31)) & ld32(c, ld32(c, p + 0x6C) + i * 4)) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t entry = ch * 40;
    const uint32_t b = ld32(c, p + 0x7C) + (i + ch * ld32(c, p + 0x64)) * 20;
    st32(c, b + 0, ld32(c, ld32(c, ld32(c, p + 0x70) + i * 4)));
    st32(c, b + 0xC, ld32(c, ld32(c, ld32(c, p + 0x70) + ld32(c, index) * 4) + 0xC));
    st32(c, b + 8, ld32(c, entry + ld32(c, p + 0x50) + 0x20));
    {
        const uint32_t fmt = entry + ld32(c, p + 0x50);
        const uint32_t r = ld32(c, ld32(c, p + 0x70) + ld32(c, index) * 4);
        st32(c, b + 4, ld32(c, fmt + 0x24) + ld32(c, r + 4));
    }
    st32(c, index, ld32(c, index) + 1);
    if (ld32(c, index) >= ld32(c, p + 0x64))
        st32(c, index, 0);
    ret(c, b);
}
} // namespace fn_rwa_18BA8_DemuxNextBlock

// ===== 18DA4_DemuxFlush (was 18DA4_DemuxFlush.cpp) =====
// rwa 0x18DA4 DemuxFlush(Object *o, int all): with all set, every filled request slot is given back (its flags
// cleared, then its done callback r[0x10] called as cb[0](r, cb[4]) with interrupts off) and emptied, and every
// channel's read index and count go back to 0. v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_18DA4_DemuxFlush {
using namespace rwa;

IOP_DECOMP(rwa, 0x18DA4, DemuxFlush)
{
    const uint32_t o = arg(c, 0), all = arg(c, 1);
    const uint32_t fr = frame(c, 0x28);
    const uint32_t p = o + 0x40;
    if (all == 0)
        return;
    const uint32_t state = fr + 0x24;
    for (uint32_t i = 0; i < ld32(c, p + 0x64); ++i)
    {
        if (ld32(c, ld32(c, p + 0x70) + i * 4) == 0)
            continue;
        st32(c, ld32(c, p + 0x6C) + i * 4, 0);
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = ld32(c, ld32(c, p + 0x70) + i * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        st32(c, ld32(c, p + 0x70) + i * 4, 0);
    }
    for (uint32_t ch = 0; ch < ld32(c, p + 0x4C); ++ch)
    {
        st32(c, ld32(c, p + 0x74) + ch * 4, 0);
        st32(c, ld32(c, p + 0x78) + ch * 4, 0);
    }
}
} // namespace fn_rwa_18DA4_DemuxFlush

// ===== 18EB4_DemuxBlockDone (was 18EB4_DemuxBlockDone.cpp) =====
// rwa 0x18EB4 DemuxBlockDone(Block *b, const DemuxCookie *k): a channel finished its block. k = { p, channel }:
// the channel's count i (p[0x78][ch]) picks the request slot; the channel's flag bit is cleared and, once no
// channel (of p[0x4C]) still needs the slot, its request is given back (done callback r[0x10], cb[0](r, cb[4]),
// with interrupts off) and the slot emptied. The count moves on, wrapping at n (p[0x64]). v0 is left as it was,
// or the last call's result.
#include "rwa.h"
namespace fn_rwa_18EB4_DemuxBlockDone {
using namespace rwa;

IOP_DECOMP(rwa, 0x18EB4, DemuxBlockDone)
{
    const uint32_t k = arg(c, 1);
    const uint32_t fr = frame(c, 0x28);
    const uint32_t p = ld32(c, k + 0), ch = ld32(c, k + 4);
    const uint32_t count = ld32(c, p + 0x78) + ch * 4;
    {
        const uint32_t flags = ld32(c, p + 0x6C) + ld32(c, count) * 4;
        st32(c, flags, ld32(c, flags) & ~(1u << (ch & 31)));
    }
    const uint32_t all = (1u << (ld32(c, p + 0x4C) & 31)) - 1;
    if ((all & ld32(c, ld32(c, p + 0x6C) + ld32(c, count) * 4)) == 0)
    {
        const uint32_t state = fr + 0x24;
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = ld32(c, ld32(c, p + 0x70) + ld32(c, count) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        st32(c, ld32(c, p + 0x70) + ld32(c, count) * 4, 0);
    }
    st32(c, count, ld32(c, count) + 1);
    if (ld32(c, count) >= ld32(c, p + 0x64))
        st32(c, count, 0);
}
} // namespace fn_rwa_18EB4_DemuxBlockDone

// ===== 18FD0_DemuxModeSetter (was 18FD0_DemuxModeSetter.cpp) =====
// rwa 0x18FD0 Object *DemuxModeSetter(Object *o, index, const int *mode): the "mode" input: a copy of *mode goes
// to PlayerSetMode(o, 0, &copy). Returns o.
#include "rwa.h"
namespace fn_rwa_18FD0_DemuxModeSetter {
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74;

IOP_DECOMP(rwa, 0x18FD0, DemuxModeSetter)
{
    const uint32_t o = arg(c, 0), mode = arg(c, 2);
    const uint32_t fr = frame(c, 0x20);
    st32(c, fr + 0x1C, ld32(c, mode));
    call(c, mod(c, PlayerSetMode), o, 0, fr + 0x1C);
    ret(c, o);
}
} // namespace fn_rwa_18FD0_DemuxModeSetter

// ===== 19008_DemuxBlockGetter (was 19008_DemuxBlockGetter.cpp) =====
// rwa 0x19008 Object *DemuxBlockGetter(Object *o, index, Request *r): the "blocks" output: r->out (r+4) gets the
// callback record PlayerFinishGetter makes, then its +8 = r->arg (r+0) and its function = DemuxNextBlock.
// Returns o.
#include "rwa.h"
namespace fn_rwa_19008_DemuxBlockGetter {
using namespace rwa;

static constexpr uint32_t PlayerFinishGetter = 0x9B54, DemuxNextBlock = 0x18BA8;

IOP_DECOMP(rwa, 0x19008, DemuxBlockGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, PlayerFinishGetter), o, 0, r);
    st32(c, ld32(c, r + 4) + 8, ld32(c, r + 0));
    st32(c, ld32(c, r + 4) + 4, mod(c, DemuxNextBlock));
    ret(c, o);
}
} // namespace fn_rwa_19008_DemuxBlockGetter

// ===== 19060_DemuxStateGetter (was 19060_DemuxStateGetter.cpp) =====
// rwa 0x19060 Object *DemuxStateGetter(Object *o, index, int *out): *out = the play state (PlayerGetState).
// Returns o.
#include "rwa.h"
namespace fn_rwa_19060_DemuxStateGetter {
using namespace rwa;

static constexpr uint32_t PlayerGetState = 0x9A38;

IOP_DECOMP(rwa, 0x19060, DemuxStateGetter)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), out = arg(c, 2);
    frame(c, 0x20);
    st32(c, out, call(c, mod(c, PlayerGetState), o, a1, out));
    ret(c, o);
}
} // namespace fn_rwa_19060_DemuxStateGetter

// ===== 19098_DemuxBufferGetter (was 19098_DemuxBufferGetter.cpp) =====
// rwa 0x19098 Object *DemuxBufferGetter(Object *o, index, Request *r): PlayerBufferGetter(o, 0, r). Returns o.
#include "rwa.h"
namespace fn_rwa_19098_DemuxBufferGetter {
using namespace rwa;

static constexpr uint32_t PlayerBufferGetter = 0x9B84;

IOP_DECOMP(rwa, 0x19098, DemuxBufferGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, PlayerBufferGetter), o, 0, r);
    ret(c, o);
}
} // namespace fn_rwa_19098_DemuxBufferGetter

// ===== 190C4_DemuxFlushSetter (was 190C4_DemuxFlushSetter.cpp) =====
// rwa 0x190C4 Object *DemuxFlushSetter(Object *o, index, const int *all): DemuxFlush(o, *all). Returns o.
#include "rwa.h"
namespace fn_rwa_190C4_DemuxFlushSetter {
using namespace rwa;

static constexpr uint32_t DemuxFlush = 0x18DA4;

IOP_DECOMP(rwa, 0x190C4, DemuxFlushSetter)
{
    const uint32_t o = arg(c, 0), all = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, DemuxFlush), o, ld32(c, all), all);
    ret(c, o);
}
} // namespace fn_rwa_190C4_DemuxFlushSetter

// ===== 190F0_SpuOutClassCreate (was 190F0_SpuOutClassCreate.cpp) =====
// rwa 0x190F0 Class *SpuOutClassCreate(void): makes the second SPU output class (it streams through two SPU buffer
// rings, like AutoDMA's) under the class with GUID 0x1DC3C (fn_3E98 with 12 and the statics 0x2870C / 0x286F4 /
// 0x286EC, hint 0x3080B), sets it up (SpuOutClassSetup) and gives it its ports (fn_4ACC: 5 outputs at 0x1F05C, 4
// inputs at 0x1F0D4; on failure the class is dropped with fn_426C and 0 returned); its default port is the player
// port (GUID 0x1DAEC). Returns the class, or 0.
#include "rwa.h"
namespace fn_rwa_190F0_SpuOutClassCreate {
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t SpuOutClassSetup = 0x191C4, PortFind = 0x7264, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t s_parentGuid = 0x1DC3C, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t g_spuOutA = 0x2870C, g_spuOutB = 0x286F4, g_spuOutC = 0x286EC;
static constexpr uint32_t s_spuOutOutputs = 0x1F05C, s_spuOutInputs = 0x1F0D4;

IOP_DECOMP(rwa, 0x190F0, SpuOutClassCreate)
{
    frame(c, 0x20);
    const uint32_t parent = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_parentGuid), 0);
    const uint32_t cls = call(c, mod(c, ClassCreate), parent, 0xC, mod(c, g_spuOutA), mod(c, g_spuOutB), mod(c, g_spuOutC),
                              0x3080B);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, SpuOutClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_spuOutOutputs), 5, mod(c, s_spuOutInputs), 4) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, call(c, mod(c, PortFind), mod(c, s_playerPortGuid)));
    ret(c, cls);
}
} // namespace fn_rwa_190F0_SpuOutClassCreate

// ===== 191C4_SpuOutClassSetup (was 191C4_SpuOutClassSetup.cpp) =====
// rwa 0x191C4 SpuOutClassSetup(Class *cls): fills in the second SPU output class: its GUID (0x1DC74), one pool
// slot, data 0x240 bytes aligned to 0x40, init SpuOutInit, suspend SpuOutUpdate, no resume, destroy SpuOutDestroy,
// defaults SpuOutDefaults, 0x30 bytes of settings, and +0x54 = 0x1F048. v0 is left as LowestSetBit's result.
#include "rwa.h"
namespace fn_rwa_191C4_SpuOutClassSetup {
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t SpuOutInit = 0x194B0, SpuOutDestroy = 0x197E8, SpuOutUpdate = 0x19C38, SpuOutDefaults = 0x1A478;
static constexpr uint32_t s_spuOutGuid = 0x1DC74, s_spuOutInfo = 0x1F048;

IOP_DECOMP(rwa, 0x191C4, SpuOutClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_spuOutGuid), 0);
    st16(c, cls + rwclass::poolCount, 1);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x240);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, SpuOutInit));
    st32(c, cls + rwclass::destroy, mod(c, SpuOutDestroy));
    st32(c, cls + rwclass::suspend, mod(c, SpuOutUpdate));
    st32(c, cls + rwclass::resume, 0);
    st32(c, cls + rwclass::defaults, mod(c, SpuOutDefaults));
    st16(c, cls + rwclass::settingsSize, 0x30);
    st32(c, cls + 0x54, mod(c, s_spuOutInfo));
}
} // namespace fn_rwa_191C4_SpuOutClassSetup

// ===== 194B0_SpuOutInit (was 194B0_SpuOutInit.cpp) =====
// rwa 0x194B0 Object *SpuOutInit(Object *o, parent, const SpuOutSettings *s, a3, arg4): the play state
// (PlayerInit), a binding of the player port (GUID 0x1DAEC) to o's class at o + 0x70 (with s[0x14] and s[0x18]),
// then at p = o + 0x40: the allocator s[0x20] (+0x34), s[0x2C] (+0x3C), n = s[0xC] request slots (+0x58), the
// format's +0x1A (+0x5C) and +0x1C (+0x68) half-words, the done callback s[0x24] / s[0x28] (+0x20C / +0x210), the
// format's first word (+0x40), both volumes 0x7FFF (+0x1F8 / +0x1FA), the core's attributes (sceSdGetCoreAttr(10),
// +0x202; bit 0 picks flag 0x100, else 0x200, in the flags at +0x200) and the states +0x6C..+0x78 = 0, 3, 0, 2.
// The block rate (+0x7C) is the 64-bit product's low half of (0xFFFFFFFF / lo(0xAEC3 * rate)) and twice the rate
// (MulTo64, as the original computes it), +0x208 = rate / (+0x7C >> 9). One allocation of 0x200 + 4n bytes (none:
// returns 0) holds a 0x200-byte bounce buffer (+0x38) and the request slots (+0x44, cleared). Then two buffer rings:
// slot 3 at +0x80 (blocks at +0x118, done callback SpuOutBlockDone with o at +0x8C / +0x90) and slot 4 at +0xCC
// (blocks at +0x188); +0x204 = the shared play buffer (+0x128). The pause flag is set (SpuOutPauseSetter with 1),
// the pass starts (PlayerFinished) and o is taken off the list it was linked into at +0x14. Returns o.
#include <initializer_list>
#include "rwa.h"
namespace fn_rwa_194B0_SpuOutInit {
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t MulTo64 = 0x59F4, BufferRingInit = 0xE028, SpuOutBlockDone = 0x198D8;
static constexpr uint32_t SpuOutPauseSetter = 0x1A4D8, s_playerPortGuid = 0x1DAEC;

IOP_DECOMP(rwa, 0x194B0, SpuOutInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t fr = frame(c, 0x40);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), ld32(c, s + 0x14), ld32(c, s + 0x18)));
    st32(c, p + 0x34, ld32(c, s + 0x20));
    st32(c, p + 0x3C, ld32(c, s + 0x2C));
    st32(c, p + 0x58, ld32(c, s + 0xC));
    st32(c, p + 0x5C, ld16(c, ld32(c, s + 0x1C) + 0x1A));
    st32(c, p + 0x68, ld16(c, ld32(c, s + 0x1C) + 0x1C));
    st32(c, p + 0x20C, ld32(c, s + 0x24));
    st32(c, p + 0x210, ld32(c, s + 0x28));
    for (uint32_t off : {0x4Cu, 0x50u, 0x54u, 0x48u, 0x60u, 0x64u})
        st32(c, p + off, 0);
    st16(c, p + 0x200, 0);
    st32(c, p + 0x40, ld32(c, ld32(c, ld32(c, s + 0x1C) + 0x14)));
    st16(c, p + 0x1F8, 0x7FFF);
    st16(c, p + 0x1FA, 0x7FFF);
    st16(c, p + 0x202, call(c, mod(c, stub::sceSdGetCoreAttr), 0xA));
    const uint32_t flag = (ld16(c, p + 0x202) & 1) ? 0x100 : 0x200;
    st16(c, p + 0x200, ld16(c, p + 0x200) | flag);
    st32(c, p + 0x6C, 0);
    st32(c, p + 0x70, 3);
    st32(c, p + 0x74, 0);
    st32(c, p + 0x78, 2);
    const uint32_t hi = fr + 0x34, lo = fr + 0x38, lo2 = fr + 0x3C;
    call(c, mod(c, MulTo64), ld32(c, ld32(c, ld32(c, s + 0x1C) + 0x14)), 0xAEC3, hi, lo);
    {
        const uint32_t q = divu(0xFFFFFFFFu, ld32(c, lo));
        const uint32_t twice = ld32(c, ld32(c, s + 0x1C) + 0xC) << 1;
        st32(c, lo2, twice);
        call(c, mod(c, MulTo64), q, twice, hi, lo2);
    }
    st32(c, p + 0x7C, ld32(c, lo2));
    st32(c, p + 0x208, divu(ld32(c, ld32(c, s + 0x1C) + 0xC), ld32(c, lo2) >> 9));
    {
        const uint32_t alloc = ld32(c, p + 0x34);
        const uint32_t bytes = ld32(c, p + 0x58) * 4 + 0x200;
        c.v0 = ld32(c, alloc + 0);
        st32(c, p + 0x38, call(c, c.v0, bytes, ld32(c, alloc + 8)));
    }
    if (ld32(c, p + 0x38) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0x44, ld32(c, p + 0x38) + 0x200);
    const uint32_t i = fr + 0x34;
    for (st32(c, i, 0); ld32(c, i) < ld32(c, p + 0x58); st32(c, i, ld32(c, i) + 1))
        st32(c, ld32(c, p + 0x44) + ld32(c, i) * 4, 0);
    call(c, mod(c, BufferRingInit), p + 0x80, 3, 0x200, 0x200, 2, p + 0x118);
    st32(c, p + 0x8C, mod(c, SpuOutBlockDone));
    st32(c, p + 0x90, o);
    call(c, mod(c, BufferRingInit), p + 0xCC, 4, 0x200, 0x200, 2, p + 0x188);
    st32(c, p + 0x204, ld32(c, p + 0x128));
    {
        const uint32_t args = fr + 0x28;
        st32(c, args + 8, 1);
        st32(c, args + 0, 0);
        st32(c, args + 4, 0);
        call(c, mod(c, SpuOutPauseSetter), o, args);
    }
    call(c, mod(c, PlayerFinished), o);
    if (const uint32_t next = ld32(c, o + 0x14))
    {
        st32(c, ld32(c, o + 0x18), next);
        st32(c, ld32(c, o + 0x14) + 4, ld32(c, o + 0x18));
        st32(c, o + 0x18, 0);
        st32(c, o + 0x14, 0);
    }
    ret(c, o);
}
} // namespace fn_rwa_194B0_SpuOutInit

// ===== 197E8_SpuOutDestroy (was 197E8_SpuOutDestroy.cpp) =====
// rwa 0x197E8 SpuOutDestroy(Object *o, a1, a2): flushes (SpuOutFlush(o, 1)), sets mode 1 (PlayerSetMode),
// clears the pause flag, then keeps updating (SpuOutUpdate, then DelayThread(0x413C)) until the output has
// stopped (flag 0x200 at +0x240) and the play state is 3. Gives the allocation (p + 0x38) back to the allocator and
// releases the binding (PlayerReleaseBinding(o, a1, a2), whose result it returns).
#include "rwa.h"
namespace fn_rwa_197E8_SpuOutDestroy {
using namespace rwa;

static constexpr uint32_t SpuOutFlush = 0x1A5D8, PlayerSetMode = 0x9A74, SpuOutPauseSetter = 0x1A4D8;
static constexpr uint32_t SpuOutUpdate = 0x19C38, PlayerGetState = 0x9A38, PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x197E8, SpuOutDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    const uint32_t fr = frame(c, 0x38);
    const uint32_t p = o + 0x40;
    call(c, mod(c, SpuOutFlush), o, 1);
    st32(c, fr + 0x34, 1);
    call(c, mod(c, PlayerSetMode), o, 0, fr + 0x34);
    st32(c, fr + 0x30, 0);
    st32(c, fr + 0x2C, 0);
    st32(c, fr + 0x28, 0);
    call(c, mod(c, SpuOutPauseSetter), o, fr + 0x28);
    for (;;)
    {
        if ((ld16(c, o + 0x240) & 0x200) && call(c, mod(c, PlayerGetState), o) == 3)
            break;
        call(c, mod(c, SpuOutUpdate), o);
        call(c, mod(c, stub::DelayThread), 0x413C);
    }
    const uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x38), ld32(c, alloc + 8));
    call(c, mod(c, PlayerReleaseBinding), o, a1, a2);
}
} // namespace fn_rwa_197E8_SpuOutDestroy

// ===== 198D8_SpuOutBlockDone (was 198D8_SpuOutBlockDone.cpp) =====
// rwa 0x198D8 SpuOutBlockDone(a0, a1, Object *o): ring 1 (p + 0x80) finished a block; queues the next one. With p =
// o + 0x40: when stopping (flag 8 at +0x240), flushing (0x800) or in play state 4 or 5, the silent shared buffer
// (+0x204) goes to ring 1, and when stopping to ring 2 as well (counted at +0x23C). In states 6 and 7 (state 6
// first moves the play position +0x74 on by +0x208): while the request's data isn't used up (+0x64 below the
// length +0x5C, or the block budget +0x7C below +0x64 + 0x200) the current request (slot +0x4C of +0x44) must be
// filled (bit 31; else +0x64 = 0 and the silent buffer is queued). Its block (+0x4 base + length * +0x48 + offset
// +0x60) is queued as is when 16-byte aligned, else copied to the bounce buffer +0x38; a block past the budget or
// the request's end is cut and padded with zeroes there. At a request's end the next loop (+0x48, of +0x68)
// starts, and after the last one the request's 16-byte trailer (+0xC) is copied to +0x6C, its bit 31 cleared and
// the slot index moves on (wrapping at +0x58). v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_198D8_SpuOutBlockDone {
using namespace rwa;

static constexpr uint32_t BufferRingSubmit = 0xE5B8;

IOP_DECOMP(rwa, 0x198D8, SpuOutBlockDone)
{
    const uint32_t o = arg(c, 2);
    frame(c, 0x28);
    const uint32_t p = o + 0x40;
    const uint32_t flags = ld16(c, o + 0x240);
    uint32_t state = 0;
    if ((flags & 8) || (flags & 0x800) || (state = ld32(c, o + 0x68)) == 4 || state == 5)
    {
        call(c, mod(c, BufferRingSubmit), p + 0x80, ld32(c, p + 0x204));
        if (ld16(c, o + 0x240) & 8)
        {
            call(c, mod(c, BufferRingSubmit), p + 0xCC, ld32(c, p + 0x204));
            st16(c, o + 0x23C, ld16(c, o + 0x23C) + 1);
        }
        return;
    }
    if (state != 6 && state != 7)
        return;
    uint32_t used = ld32(c, p + 0x64) + 0x200;
    uint32_t block = ld32(c, p + 0x204);
    if (state == 6)
        st32(c, p + 0x74, ld32(c, p + 0x74) + ld32(c, p + 0x208));
    const uint32_t length = ld32(c, p + 0x5C);
    if (ld32(c, p + 0x64) < length || ld32(c, p + 0x7C) < used)
    {
        const uint32_t r = ld32(c, ld32(c, p + 0x44) + ld32(c, p + 0x4C) * 4);
        if ((ld32(c, r) & 0x80000000u) == 0)
        {
            st32(c, p + 0x64, 0);
            call(c, mod(c, BufferRingSubmit), p + 0x80, ld32(c, p + 0x204));
            return;
        }
        const uint32_t offset = ld32(c, p + 0x60);
        block = ld32(c, r + 4) + length * ld32(c, p + 0x48) + offset;
        st32(c, p + 0x60, offset + 0x200);
        const uint32_t budget = ld32(c, p + 0x7C);
        if (budget < used)
        {
            const uint32_t tail = used - budget, head = 0x200 - tail;
            used = 0x200;
            if (tail == 0)
                block = ld32(c, p + 0x204);
            else if (head != 0)
            {
                call(c, mod(c, stub::memset), ld32(c, p + 0x38), 0, head);
                call(c, mod(c, stub::memcpy), ld32(c, p + 0x38) + head, block, tail);
                block = ld32(c, p + 0x38);
                st32(c, p + 0x60, tail);
            }
        }
        else if (ld32(c, p + 0x5C) < ld32(c, p + 0x60))
        {
            const uint32_t over = ld32(c, p + 0x60) - ld32(c, p + 0x5C), keep = 0x200 - over;
            if (keep == 0)
                block = ld32(c, p + 0x204);
            else
            {
                call(c, mod(c, stub::memcpy), ld32(c, p + 0x38), block, keep);
                call(c, mod(c, stub::memset), ld32(c, p + 0x38) + keep, 0, over);
                block = ld32(c, p + 0x38);
            }
            st32(c, p + 0x48, ld32(c, p + 0x48) + 1);
            st32(c, p + 0x60, 0);
            if (ld32(c, p + 0x48) == ld32(c, p + 0x68))
            {
                st32(c, p + 0x48, 0);
                const uint32_t slot = ld32(c, p + 0x44) + ld32(c, p + 0x4C) * 4;
                call(c, mod(c, stub::memcpy), p + 0x6C, ld32(c, ld32(c, slot) + 0xC), 0x10);
                const uint32_t done = ld32(c, ld32(c, p + 0x44) + ld32(c, p + 0x4C) * 4);
                st32(c, done, ld32(c, done) & 0x7FFFFFFFu);
                st32(c, p + 0x4C, ld32(c, p + 0x4C) + 1);
                if (ld32(c, p + 0x4C) == ld32(c, p + 0x58))
                    st32(c, p + 0x4C, 0);
            }
        }
        else if (block & 0xF)
        {
            call(c, mod(c, stub::memcpy), ld32(c, p + 0x38), block, 0x200);
            block = ld32(c, p + 0x38);
        }
    }
    st32(c, p + 0x64, used);
    call(c, mod(c, BufferRingSubmit), p + 0x80, block);
}
} // namespace fn_rwa_198D8_SpuOutBlockDone

// ===== 19C38_SpuOutUpdate (was 19C38_SpuOutUpdate.cpp) =====
// rwa 0x19C38 Object *SpuOutUpdate(Object *o): one tick of the second SPU output, driven by the flags F at +0x240
// and a tick counter (+0x23C, u16) against a limit (+0x23E). With p = o + 0x40:
//   0x40 (fading in): at tick 0 saves both core volumes (sceSdGetParam 0x981 / 0xA81 to +0x238 / +0x23A), sets them
//        to 0xA002 and the limit to 15; at the limit clears 0x40, sets 4 and zeroes params 0x1080 and 0xF80.
//   0x80 (fading out): at tick 0 sets both volumes to 0x9002 and the limit to 15; at the limit clears 0x80, 2 and
//        0x100, sets 0x200 (stopped) and, with interrupts off, core attribute 10 = 0x80 when +0x7C is 2, else 0,
//        and ChannelsSetMode(1).
//   4 (start the rings): counter 0, clears 4 and 0x10, sets 8; a running ring 1 (0x400) is stopped first; both
//        rings' two blocks point at the silent buffer (+0x204); both rings start (interrupts off); sets 0x400.
//   8 (starting) for 6 or more ticks: clears 8, sets 0x10, stops both rings, clears 0x400; then flag 1 sets core
//        attribute 10 = 1 (| 0x80 when +0x7C is 2) and ChannelsSetMode(2), counter 0, sets 0x20; else flag 2 sets
//        0x80 and counter 0.
//   0x20: at tick 3 clears 0x20, 0x10 and 1 and sets 0x100 (running); the counter always counts on.
// Then by the mode +0x60: mode 1 with pause (0x1000) while running stops (SpuOutCommand 2); in state 8 with none of
// 1 / 2 set, 0x10 flushes (SpuOutFlush(o, 1), PlayerStop) and clears 0x10, else, not starting (8) and running,
// sets 4. Mode 2: running without ring 1 on and a request waiting starts ring 1 (sets 0x400, interrupts off) and
// stops the player (PlayerStop); then SpuOutRetire. Modes 2 and 3: paused while stopped starts (SpuOutCommand 1);
// state 7 with requests queued (+0x94 != +0x8C) goes to 4 (mode 3) or 6; state 4 with a request waiting stops the
// player; an empty write slot (+0x94 of +0x84) is filled from the source (CallbackCall(o + 0x50)), marked busy
// (bit 31) and the index moves on (wrapping at +0x98); when nothing is queued in mode 2 the state goes to 7.
// Returns o.
#include "rwa.h"
namespace fn_rwa_19C38_SpuOutUpdate {
using namespace rwa;

static constexpr uint32_t BufferRingStop = 0xE3D8, BufferRingStart = 0xE304, ChannelsSetMode = 0xCE24;
static constexpr uint32_t PlayerStop = 0x9968, CallbackCall = 0x9BF0;
static constexpr uint32_t SpuOutRetire = 0x1A354, SpuOutCommand = 0x1A514, SpuOutFlush = 0x1A5D8;

IOP_DECOMP(rwa, 0x19C38, SpuOutUpdate)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x30);
    const uint32_t p = o + 0x40, F = o + 0x240, tick = o + 0x23C, limit = o + 0x23E, state = fr + 0x2C;
    auto setF = [&](uint32_t v) { st16(c, F, v); };
    auto attrBits = [&] { return ld32(c, p + 0x3C) == 2 ? 0x80u : 0u; };
    auto slot = [&](uint32_t index) { return ld32(c, p + 0x44) + ld32(c, p + index) * 4; };

    if (ld16(c, F) & 0x40)
    {
        if (ld16(c, tick) == 0)
        {
            st16(c, p + 0x1F8, call(c, mod(c, stub::sceSdGetParam), 0x981));
            st16(c, p + 0x1FA, call(c, mod(c, stub::sceSdGetParam), 0xA81));
            call(c, mod(c, stub::sceSdSetParam), 0x981, 0xA002);
            call(c, mod(c, stub::sceSdSetParam), 0xA81, 0xA002);
            st16(c, limit, 0xF);
        }
        if (ld16(c, tick) == ld16(c, limit))
        {
            setF(ld16(c, F) & 0xFFBF);
            setF(ld16(c, F) | 4);
            call(c, mod(c, stub::sceSdSetParam), 0x1080, 0);
            call(c, mod(c, stub::sceSdSetParam), 0xF80, 0);
        }
        st16(c, tick, ld16(c, tick) + 1);
    }
    if (ld16(c, F) & 0x80)
    {
        if (ld16(c, tick) == 0)
        {
            call(c, mod(c, stub::sceSdSetParam), 0x981, 0x9002);
            call(c, mod(c, stub::sceSdSetParam), 0xA81, 0x9002);
            st16(c, limit, 0xF);
        }
        if (ld16(c, tick) == ld16(c, limit))
        {
            setF(ld16(c, F) & 0xFF7F);
            setF(ld16(c, F) & 0xFFFD);
            setF(ld16(c, F) & 0xFEFF);
            setF(ld16(c, F) | 0x200);
            call(c, mod(c, stub::CpuSuspendIntr), state);
            call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, attrBits());
            call(c, mod(c, ChannelsSetMode), 1);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        }
        st16(c, tick, ld16(c, tick) + 1);
    }
    if (ld16(c, F) & 4)
    {
        st16(c, tick, 0);
        setF(ld16(c, F) & 0xFFFB);
        setF(ld16(c, F) & 0xFFEF);
        setF(ld16(c, F) | 8);
        if (ld16(c, F) & 0x400)
        {
            call(c, mod(c, BufferRingStop), p + 0x80);
            setF(ld16(c, F) & 0xFBFF);
        }
        for (uint32_t i = 0; i < 2; ++i)
        {
            st32(c, p + i * 0x38 + 0x128, ld32(c, p + 0x204));
            st32(c, p + i * 0x38 + 0x198, ld32(c, p + 0x204));
        }
        call(c, mod(c, stub::CpuSuspendIntr), state);
        call(c, mod(c, BufferRingStart), p + 0x80);
        call(c, mod(c, BufferRingStart), p + 0xCC);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        setF(ld16(c, F) | 0x400);
    }
    if ((ld16(c, F) & 8) && ld16(c, tick) >= 6)
    {
        setF(ld16(c, F) & 0xFFF7);
        setF(ld16(c, F) | 0x10);
        call(c, mod(c, BufferRingStop), p + 0xCC);
        call(c, mod(c, BufferRingStop), p + 0x80);
        setF(ld16(c, F) & 0xFBFF);
        const uint32_t f = ld16(c, F);
        if (f & 1)
        {
            const uint32_t attr = attrBits() | 1;
            call(c, mod(c, stub::CpuSuspendIntr), state);
            call(c, mod(c, stub::sceSdSetCoreAttr), 0xA, attr);
            call(c, mod(c, ChannelsSetMode), 2);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            st16(c, tick, 0);
            setF(ld16(c, F) | 0x20);
        }
        else if (f & 2)
        {
            setF(f | 0x80);
            st16(c, tick, 0);
        }
    }
    if (ld16(c, F) & 0x20)
    {
        if (ld16(c, tick) == 3)
        {
            setF(ld16(c, F) & 0xFFDF);
            setF(ld16(c, F) & 0xFFEF);
            setF(ld16(c, F) & 0xFFFE);
            setF(ld16(c, F) | 0x100);
        }
        st16(c, tick, ld16(c, tick) + 1);
    }

    const uint32_t mode = ld32(c, o + 0x60);
    if (mode == 1)
    {
        uint32_t f = ld16(c, F);
        if ((f & 0x1000) && (f & 0x100))
            call(c, mod(c, SpuOutCommand), o, 2);
        if (ld32(c, o + 0x68) != 8)
        {
            ret(c, o);
            return;
        }
        f = ld16(c, F);
        if ((f & 1) || (f & 2))
            ;
        else if (f & 0x10)
        {
            call(c, mod(c, SpuOutFlush), o, 1);
            call(c, mod(c, PlayerStop), o);
            setF(ld16(c, F) & 0xFFEF);
        }
        else if (!(f & 8) && (f & 0x100))
            setF(f | 4);
        ret(c, o);
        return;
    }
    if (mode != 2 && mode != 3)
    {
        ret(c, o);
        return;
    }
    if (mode == 2)
    {
        const uint32_t f = ld16(c, F);
        if (!(f & 0x400) && (f & 0x100) && ld32(c, slot(0x54)) != 0)
        {
            call(c, mod(c, stub::CpuSuspendIntr), state);
            call(c, mod(c, BufferRingStart), p + 0x80);
            setF(ld16(c, F) | 0x400);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            call(c, mod(c, PlayerStop), o);
        }
        call(c, mod(c, SpuOutRetire), o);
    }
    {
        const uint32_t f = ld16(c, F);
        if ((f & 0x1000) && (f & 0x200))
            call(c, mod(c, SpuOutCommand), o, 1);
    }
    const uint32_t st = ld32(c, o + 0x68);
    if (st == 7)
    {
        if (ld32(c, p + 0x54) != ld32(c, p + 0x4C))
            st32(c, o + 0x68, ld32(c, o + 0x60) == 3 ? 4 : 6);
    }
    else if (st == 4)
    {
        if (ld32(c, slot(0x54)) != 0)
            call(c, mod(c, PlayerStop), o);
    }
    if (ld32(c, slot(0x54)) == 0)
    {
        const uint32_t r = call(c, mod(c, CallbackCall), o + 0x50);
        st32(c, slot(0x54), r);
        if (ld32(c, slot(0x54)) != 0)
        {
            const uint32_t req = ld32(c, slot(0x54));
            st32(c, req, ld32(c, req) | 0x80000000u);
            st32(c, p + 0x54, ld32(c, p + 0x54) + 1);
            if (ld32(c, p + 0x54) == ld32(c, p + 0x58))
                st32(c, p + 0x54, 0);
        }
    }
    if (ld32(c, p + 0x54) == ld32(c, p + 0x4C) && ld32(c, slot(0x4C)) == 0 && ld32(c, o + 0x60) == 2)
        st32(c, o + 0x68, 7);
    ret(c, o);
}
} // namespace fn_rwa_19C38_SpuOutUpdate

// ===== 1A354_SpuOutRetire (was 1A354_SpuOutRetire.cpp) =====
// rwa 0x1A354 SpuOutRetire(Object *o): gives back the oldest request (slot +0x90 of the slots at +0x84) once it is
// no longer busy (bit 31 of its first word clear): when it was the last one (flag 8) the mode goes to 1
// (PlayerSetMode); then its done callback r[0x10] (cb[0](r, cb[4])) runs with interrupts off, the slot is emptied
// and the index moves on, wrapping at n (+0x98). After a last request the finished callback +0x24C runs (if set) as
// fn(o, +0x250). v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_1A354_SpuOutRetire {
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74;

IOP_DECOMP(rwa, 0x1A354, SpuOutRetire)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x30);
    const uint32_t p = o + 0x40;
    const uint32_t r = ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x90) * 4);
    if (r == 0 || (ld32(c, r) & 0x80000000u))
        return;
    bool last = false;
    if (ld32(c, r) & 8)
    {
        st32(c, fr + 0x2C, 1);
        call(c, mod(c, PlayerSetMode), o, 0, fr + 0x2C);
        last = true;
    }
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x28);
    const uint32_t cb = ld32(c, r + 0x10);
    c.v0 = ld32(c, cb + 0);
    call(c, c.v0, r, ld32(c, cb + 4));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x28));
    st32(c, ld32(c, p + 0x44) + ld32(c, p + 0x50) * 4, 0);
    st32(c, p + 0x50, ld32(c, p + 0x50) + 1);
    if (ld32(c, p + 0x50) == ld32(c, p + 0x58))
        st32(c, p + 0x50, 0);
    if (last && ld32(c, p + 0x20C) != 0)
    {
        c.v0 = ld32(c, p + 0x20C);
        call(c, c.v0, o, ld32(c, p + 0x210));
    }
}
} // namespace fn_rwa_1A354_SpuOutRetire

// ===== 1A478_SpuOutDefaults (was 1A478_SpuOutDefaults.cpp) =====
// rwa 0x1A478 Object *SpuOutDefaults(Object *o, SpuOutSettings *s): the player defaults (PlayerDefaults), then no
// format, the default allocator (0x1E0A0), no done callback, s[4] = 0, s[0] = 1 and 2 request slots. Returns o.
#include "rwa.h"
namespace fn_rwa_1A478_SpuOutDefaults {
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x1A478, SpuOutDefaults)
{
    const uint32_t o = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    call(c, mod(c, PlayerDefaults), o, s);
    st32(c, s + 0x1C, 0);
    st32(c, s + 0x20, mod(c, s_defaultAllocator));
    st32(c, s + 0x24, 0);
    st32(c, s + 0x28, 0);
    st32(c, s + 4, 0);
    st32(c, s + 0, 1);
    st32(c, s + 0xC, 2);
    ret(c, o);
}
} // namespace fn_rwa_1A478_SpuOutDefaults

// ===== 1A4D8_SpuOutPauseSetter (was 1A4D8_SpuOutPauseSetter.cpp) =====
// rwa 0x1A4D8 SpuOutPauseSetter(Object *o, const int *args): the "pause" input: args[2] sets flag 0x1000 at +0x240,
// 0 clears it. v0 is left as it was.
#include "rwa.h"
namespace fn_rwa_1A4D8_SpuOutPauseSetter {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A4D8, SpuOutPauseSetter)
{
    const uint32_t flags = arg(c, 0) + 0x240, args = arg(c, 1);
    if (ld32(c, args + 8) == 0)
        st16(c, flags, ld16(c, flags) & 0xEFFF);
    else
        st16(c, flags, ld16(c, flags) | 0x1000);
}
} // namespace fn_rwa_1A4D8_SpuOutPauseSetter

// ===== 1A514_SpuOutCommand (was 1A514_SpuOutCommand.cpp) =====
// rwa 0x1A514 SpuOutCommand(Object *o, int cmd): with the flags at +0x240: cmd 1 (stopped, flag 0x200, and not yet
// starting, flag 1) starts: sets 1 and 0x40, clears 0x200; cmd 2 (running, flag 0x100, and not yet stopping, flag
// 2) stops: sets 2 and 4, clears 0x100. Either clears the counter at +0x23C. v0 is left as it was.
#include "rwa.h"
namespace fn_rwa_1A514_SpuOutCommand {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A514, SpuOutCommand)
{
    const uint32_t o = arg(c, 0), cmd = arg(c, 1);
    const uint32_t flags = o + 0x240;
    if (cmd == 1)
    {
        const uint32_t f = ld16(c, flags);
        if (!(f & 0x200) || (f & 1))
            return;
        st16(c, flags, f | 1);
        st16(c, flags, ld16(c, flags) | 0x40);
        st16(c, flags, ld16(c, flags) & 0xFDFF);
        st16(c, o + 0x23C, 0);
    }
    else if (cmd == 2)
    {
        const uint32_t f = ld16(c, flags);
        if (!(f & 0x100) || (f & 2))
            return;
        st16(c, flags, f | 2);
        st16(c, flags, ld16(c, flags) | 4);
        st16(c, flags, ld16(c, flags) & 0xFEFF);
        st16(c, o + 0x23C, 0);
    }
}
} // namespace fn_rwa_1A514_SpuOutCommand

// ===== 1A5D8_SpuOutFlush (was 1A5D8_SpuOutFlush.cpp) =====
// rwa 0x1A5D8 SpuOutFlush(Object *o, int all): with all set: marks the output flushing (flag 0x800 at +0x240, with
// interrupts off), retires what it can (SpuOutRetire), then gives back every request still in a slot from the
// read index +0x8C on (its busy bit 31 cleared first, then its done callback r[0x10], cb[0](r, cb[4]), with
// interrupts off), emptying each and wrapping at n (+0x98). Then the indexes and counts +0x88..+0xA4 go to 0 and
// the flushing flag is cleared. v0 is left as the last call's result.
#include <initializer_list>
#include "rwa.h"
namespace fn_rwa_1A5D8_SpuOutFlush {
using namespace rwa;

static constexpr uint32_t SpuOutRetire = 0x1A354;

IOP_DECOMP(rwa, 0x1A5D8, SpuOutFlush)
{
    const uint32_t o = arg(c, 0), all = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    if (all == 0)
        return;
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x1C);
    st16(c, o + 0x240, ld16(c, o + 0x240) | 0x800);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x1C));
    call(c, mod(c, SpuOutRetire), o);
    while (ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4) != 0)
    {
        const uint32_t busy = ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4);
        st32(c, busy, ld32(c, busy) & 0x7FFFFFFFu);
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x18);
        const uint32_t r = ld32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x18));
        st32(c, ld32(c, o + 0x84) + ld32(c, o + 0x8C) * 4, 0);
        st32(c, o + 0x8C, ld32(c, o + 0x8C) + 1);
        if (ld32(c, o + 0x8C) == ld32(c, o + 0x98))
            st32(c, o + 0x8C, 0);
    }
    for (uint32_t off : {0xA0u, 0xA4u, 0x8Cu, 0x94u, 0x88u, 0x90u})
        st32(c, o + off, 0);
    st16(c, o + 0x240, ld16(c, o + 0x240) & 0xF7FF);
}
} // namespace fn_rwa_1A5D8_SpuOutFlush

// ===== 1A740_ReturnSelf (was 1A740_ReturnSelf.cpp) =====
// rwa 0x1A740 ReturnSelf(object): returns object. Used as a do-nothing entry in handler tables.
#include "rwa.h"
namespace fn_rwa_1A740_ReturnSelf {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A740, ReturnSelf)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_1A740_ReturnSelf

// ===== 1A748_SpuOutWord80Getter (was 1A748_SpuOutWord80Getter.cpp) =====
// rwa 0x1A748 Object *SpuOutWord80Getter(Object *o, index, uint32_t *out): *out = o[0x80]. Returns o.
#include "rwa.h"
namespace fn_rwa_1A748_SpuOutWord80Getter {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A748, SpuOutWord80Getter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x80));
    ret(c, o);
}
} // namespace fn_rwa_1A748_SpuOutWord80Getter

// ===== 1A758_SpuOutPauseInput (was 1A758_SpuOutPauseInput.cpp) =====
// rwa 0x1A758 Object *SpuOutPauseInput(Object *o, index, const int *args): the "pause" input: args[2] sets flag
// 0x1000 at +0x240, 0 clears it (as SpuOutPauseSetter). Returns o.
#include "rwa.h"
namespace fn_rwa_1A758_SpuOutPauseInput {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A758, SpuOutPauseInput)
{
    const uint32_t o = arg(c, 0), args = arg(c, 2);
    const uint32_t flags = o + 0x240;
    if (ld32(c, args + 8) == 0)
        st16(c, flags, ld16(c, flags) & 0xEFFF);
    else
        st16(c, flags, ld16(c, flags) | 0x1000);
    ret(c, o);
}
} // namespace fn_rwa_1A758_SpuOutPauseInput

// ===== 1A794_SpuOutBufferGetter (was 1A794_SpuOutBufferGetter.cpp) =====
// rwa 0x1A794 Object *SpuOutBufferGetter(Object *o, index, uint32_t *out): *out = o + 0xAC (the trailer copy).
// Returns o.
#include "rwa.h"
namespace fn_rwa_1A794_SpuOutBufferGetter {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A794, SpuOutBufferGetter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, o + 0xAC);
    ret(c, o);
}
} // namespace fn_rwa_1A794_SpuOutBufferGetter

// ===== 1A7A4_SpuOutFlushSetter (was 1A7A4_SpuOutFlushSetter.cpp) =====
// rwa 0x1A7A4 Object *SpuOutFlushSetter(Object *o, index, const int *all): SpuOutFlush(o, *all). Returns o.
#include "rwa.h"
namespace fn_rwa_1A7A4_SpuOutFlushSetter {
using namespace rwa;

static constexpr uint32_t SpuOutFlush = 0x1A5D8;

IOP_DECOMP(rwa, 0x1A7A4, SpuOutFlushSetter)
{
    const uint32_t o = arg(c, 0), all = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, SpuOutFlush), o, ld32(c, all), all);
    ret(c, o);
}
} // namespace fn_rwa_1A7A4_SpuOutFlushSetter

// ===== 1A7D0_AudioSuspend (was 1A7D0_AudioSuspend.cpp) =====
// rwa 0x1A7D0 AudioSuspend(): gives the SPU2 interrupt back (Spu2IrqRestore) and parks the DMA channels
// (ChannelsFlush). v0 is left as ChannelsFlush's result.
#include "rwa.h"
namespace fn_rwa_1A7D0_AudioSuspend {
using namespace rwa;

static constexpr uint32_t Spu2IrqRestore = 0xECA8, ChannelsFlush = 0xD2A8;

IOP_DECOMP(rwa, 0x1A7D0, AudioSuspend)
{
    frame(c, 0x18);
    call(c, mod(c, Spu2IrqRestore));
    call(c, mod(c, ChannelsFlush));
}
} // namespace fn_rwa_1A7D0_AudioSuspend

// ===== 1A7F8_AudioResume (was 1A7F8_AudioResume.cpp) =====
// rwa 0x1A7F8 AudioResume(): the other half of AudioSuspend: the DMA channels go back (ChannelsUnflush) and the
// SPU2 interrupt is taken again (Spu2IrqHook). v0 is left as Spu2IrqHook's result.
#include "rwa.h"
namespace fn_rwa_1A7F8_AudioResume {
using namespace rwa;

static constexpr uint32_t ChannelsUnflush = 0xD334, Spu2IrqHook = 0xED64;

IOP_DECOMP(rwa, 0x1A7F8, AudioResume)
{
    frame(c, 0x18);
    call(c, mod(c, ChannelsUnflush));
    call(c, mod(c, Spu2IrqHook));
}
} // namespace fn_rwa_1A7F8_AudioResume

// ===== 1A820_AtomicStore (was 1A820_AtomicStore.cpp) =====
// rwa 0x1A820 AtomicStore(int *word, value): *word = value with interrupts held off. Returns word.
#include "rwa.h"
namespace fn_rwa_1A820_AtomicStore {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A820, AtomicStore)
{
    const uint32_t word = arg(c, 0), value = arg(c, 1);
    const uint32_t oldState = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    st32(c, word, value);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, oldState));
    ret(c, word);
}
} // namespace fn_rwa_1A820_AtomicStore

// ===== 1A868_AtomicLoadMinus (was 1A868_AtomicLoadMinus.cpp) =====
// rwa 0x1A868 AtomicLoadMinus(const int *word, amount): reads *word with interrupts held off and returns it minus
// amount.
#include "rwa.h"
namespace fn_rwa_1A868_AtomicLoadMinus {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A868, AtomicLoadMinus)
{
    const uint32_t word = arg(c, 0), amount = arg(c, 1);
    const uint32_t oldState = frame(c, 0x28) + 0x24;
    call(c, mod(c, stub::CpuSuspendIntr), oldState);
    const uint32_t restore = ld32(c, oldState);
    const uint32_t value = ld32(c, word);
    call(c, mod(c, stub::CpuResumeIntr), restore);
    ret(c, value - amount);
}
} // namespace fn_rwa_1A868_AtomicLoadMinus

// ===== 1A8B0_SemaphoreCreate (was 1A8B0_SemaphoreCreate.cpp) =====
// rwa 0x1A8B0 SemaphoreCreate(RwaSemaphore *sema, initial, max): makes an IOP semaphore (attr 1) into sema->id.
// Returns sema, or 0 when CreateSema failed. The parameter block's option word is left as whatever was on the stack.
#include "rwa.h"
namespace fn_rwa_1A8B0_SemaphoreCreate {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A8B0, SemaphoreCreate)
{
    const uint32_t sema = arg(c, 0);
    const uint32_t params = frame(c, 0x28) + 0x18; // iop_sema_t: attr, option, initial, max
    st32(c, params + 0x8, arg(c, 1));
    st32(c, params + 0xC, arg(c, 2));
    st32(c, params + 0x0, 1);
    st32(c, sema, call(c, mod(c, stub::CreateSema), params));
    ret(c, static_cast<int32_t>(ld32(c, sema)) > 0 ? sema : 0);
}
} // namespace fn_rwa_1A8B0_SemaphoreCreate

// ===== 1A904_ThreadEntry (was 1A904_ThreadEntry.cpp) =====
// rwa 0x1A904 ThreadEntry(RwaThread *thread): every rwa thread starts here and runs thread->func(thread->param).
// When that returns a semaphore it signals it (kernel mode 2 only) and sleeps; when it returns 0 the thread exits.
// Returns SleepThread's or ExitThread's result if either ever comes back.
#include "rwa.h"
namespace fn_rwa_1A904_ThreadEntry {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A904, ThreadEntry)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    // a1-a3 reach the thread function unchanged; v0 holds its address (jalr v0)
    c.v0 = ld32(c, thread + rwthread::func);
    const uint32_t done = call(c, ld32(c, thread + rwthread::func), ld32(c, thread + rwthread::param), arg(c, 1),
                               arg(c, 2), arg(c, 3));
    if (done == 0)
    {
        call(c, mod(c, stub::ExitThread));
        return;
    }
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, done));
    call(c, mod(c, stub::SleepThread));
}
} // namespace fn_rwa_1A904_ThreadEntry

// ===== 1A96C_ThreadCreate (was 1A96C_ThreadCreate.cpp) =====
// rwa 0x1A96C ThreadCreate(RwaThread *thread, func, priority, stackSize): creates an IOP thread (attr TH_C) that
// will run func through ThreadEntry. Returns thread, or 0 when CreateThread failed (handle <= 0). The option word
// is left as whatever was on the stack.
#include "rwa.h"
namespace fn_rwa_1A96C_ThreadCreate {
using namespace rwa;

static constexpr uint32_t ThreadEntry = 0x1A904;

IOP_DECOMP(rwa, 0x1A96C, ThreadCreate)
{
    const uint32_t thread = arg(c, 0), func = arg(c, 1), priority = arg(c, 2), stackSize = arg(c, 3);
    const uint32_t params = frame(c, 0x38) + 0x24; // iop_thread_t: attr, option, thread, stacksize, priority
    st32(c, params + 0x00, 0x02000000);
    st32(c, params + 0x10, priority);
    st32(c, params + 0x0C, stackSize);
    st32(c, params + 0x08, mod(c, ThreadEntry));
    st32(c, thread + rwthread::handle, call(c, mod(c, stub::CreateThread), params));
    st32(c, thread + rwthread::func, func);
    ret(c, static_cast<int32_t>(ld32(c, thread + rwthread::handle)) > 0 ? thread : 0);
}
} // namespace fn_rwa_1A96C_ThreadCreate

// ===== 1A9DC_ThreadStart (was 1A9DC_ThreadStart.cpp) =====
// rwa 0x1A9DC ThreadStart(RwaThread *thread, param): stores param and starts the thread with the RwaThread as its
// argument. Returns thread, or 0 when StartThread failed.
#include "rwa.h"
namespace fn_rwa_1A9DC_ThreadStart {
using namespace rwa;

IOP_DECOMP(rwa, 0x1A9DC, ThreadStart)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    st32(c, thread + rwthread::param, arg(c, 1));
    const uint32_t failed = call(c, mod(c, stub::StartThread), ld32(c, thread + rwthread::handle), thread);
    ret(c, failed == 0 ? thread : 0);
}
} // namespace fn_rwa_1A9DC_ThreadStart

// ===== 1AA1C_ThreadTerminate (was 1AA1C_ThreadTerminate.cpp) =====
// rwa 0x1AA1C ThreadTerminate(RwaThread *thread): terminates and deletes the IOP thread. Returns nothing (v0 is
// DeleteThread's result).
#include "rwa.h"
namespace fn_rwa_1AA1C_ThreadTerminate {
using namespace rwa;

IOP_DECOMP(rwa, 0x1AA1C, ThreadTerminate)
{
    const uint32_t thread = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, stub::TerminateThread), ld32(c, thread + rwthread::handle));
    call(c, mod(c, stub::DeleteThread), ld32(c, thread + rwthread::handle));
}
} // namespace fn_rwa_1AA1C_ThreadTerminate

// ===== 1AA54_StreamGetOutput (was 1AA54_StreamGetOutput.cpp) =====
// rwa 0x1AA54 uint32_t StreamGetOutput(Stream *st, a1): for a stream in state 5 only (st[8]), the object fn_1B6E0
// (st, a1, 0) gives; returns output 1 of that object's binding (+0x70) (BindingGetOutput). Otherwise 0.
#include "rwa.h"
namespace fn_rwa_1AA54_StreamGetOutput {
using namespace rwa;

static constexpr uint32_t StreamObject = 0x1B6E0, BindingGetOutput = 0x9C54;

IOP_DECOMP(rwa, 0x1AA54, StreamGetOutput)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1);
    frame(c, 0x18);
    if (ld32(c, st + 8) != 5)
    {
        ret(c, 0);
        return;
    }
    const uint32_t o = call(c, mod(c, StreamObject), st, a1, 0);
    call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 1);
}
} // namespace fn_rwa_1AA54_StreamGetOutput

// ===== 1AA9C_StreamInit (was 1AA9C_StreamInit.cpp) =====
// rwa 0x1AA9C Stream *StreamInit(Stream *st, uint32_t *counts, a2, a3, arg4, arg5, arg6, arg7): clears the three
// shared words st[0], st[4] and st[0x3C] (AtomicStore; a 0 result returns 0), zeroes counts[0..2], runs fn_1D558
// (a2), then sets up the stream: two empty lists (+0x18, +0x20), a done record (+0x28 = StreamDone, +0x2C = st),
// +0x38 = 1, +0x30 = 0, +0x34 = 0x10000, state 6 (+8), +0xC / +0x14 / +0x10 / +0x40 = 0, +0x44 = 0x20, +0x48 = a3
// and +0x4C..+0x58 = arg4..arg7. Returns st.
#include <initializer_list>
#include "rwa.h"
namespace fn_rwa_1AA9C_StreamInit {
using namespace rwa;

static constexpr uint32_t AtomicStore = 0x1A820, Fn1D558 = 0x1D558, StreamDone = 0x1ABC0;

IOP_DECOMP(rwa, 0x1AA9C, StreamInit)
{
    const uint32_t st = arg(c, 0), counts = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    frame(c, 0x28);
    for (uint32_t off : {0x0u, 0x4u, 0x3Cu})
        if (call(c, mod(c, AtomicStore), st + off, 0) == 0)
        {
            ret(c, 0);
            return;
        }
    st32(c, counts + 0, 0);
    st32(c, counts + 8, 0);
    st32(c, counts + 4, 0);
    call(c, mod(c, Fn1D558), a2);
    st32(c, st + 0x18, st + 0x18);
    st32(c, st + 0x1C, st + 0x18);
    st32(c, st + 0x20, st + 0x20);
    st32(c, st + 0x24, st + 0x20);
    st32(c, st + 0x28, mod(c, StreamDone));
    st32(c, st + 0x2C, st);
    st32(c, st + 0x38, 1);
    st32(c, st + 0x30, 0);
    st32(c, st + 0x34, 0x10000);
    st32(c, st + 8, 6);
    st32(c, st + 0xC, 0);
    st32(c, st + 0x14, 0);
    st32(c, st + 0x48, a3);
    st32(c, st + 0x40, 0);
    st32(c, st + 0x44, 0x20);
    st32(c, st + 0x10, 0);
    for (int i = 4; i < 8; ++i)
        st32(c, st + 0x4C + 4 * (i - 4), arg(c, i));
    ret(c, st);
}
} // namespace fn_rwa_1AA9C_StreamInit

// ===== 1ABC0_StreamDone (was 1ABC0_StreamDone.cpp) =====
// rwa 0x1ABC0 StreamDone(Object *o, uint32_t *counts): a request came back: when output 0 of o's binding (+0x40,
// BindingGetOutput2) is 1 counts[0] goes up; counts[1] always goes down (each with interrupts off). v0 is left as
// the last call's result.
#include "rwa.h"
namespace fn_rwa_1ABC0_StreamDone {
using namespace rwa;

static constexpr uint32_t BindingGetOutput2 = 0x9D08;

IOP_DECOMP(rwa, 0x1ABC0, StreamDone)
{
    const uint32_t o = arg(c, 0), counts = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    if (call(c, mod(c, BindingGetOutput2), o, ld32(c, o + 0x40), 0) == 1)
    {
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x1C);
        st32(c, counts + 0, ld32(c, counts + 0) + 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x1C));
    }
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x18);
    st32(c, counts + 4, ld32(c, counts + 4) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x18));
}
} // namespace fn_rwa_1ABC0_StreamDone

// ===== 1AC40_Jump1AD5C (was 1AC40_Jump1AD5C.cpp) =====
// rwa 0x1AC40 Jump1AD5C(a0, a1, a2, a3): jumps straight to fn_1AD5C (same arguments, its result).
#include "rwa.h"
namespace fn_rwa_1AC40_Jump1AD5C {
using namespace rwa;

IOP_DECOMP(rwa, 0x1AC40, Jump1AD5C)
{
    call(c, mod(c, 0x1AD5C), arg(c, 0), arg(c, 1), arg(c, 2), arg(c, 3));
}
} // namespace fn_rwa_1AC40_Jump1AD5C

// ===== 1AC48_ChildFindDemux (was 1AC48_ChildFindDemux.cpp) =====
// rwa 0x1AC48 Object *ChildFindDemux(Object *o, void (*fn)(Object *, arg), arg): walks o's children (list at +0x20,
// each entry 0x44 into its object) and, through each one's chain (+0x50), looks for o's current child (+0x14) or a
// demultiplexer (class GUID 0x1DC4C, GuidCompare); objects before the match are passed to fn when there is one.
// Without fn it stops after the first child's chain; with fn it goes through all children, keeping the last match.
// Returns the match, or 0.
#include "rwa.h"
namespace fn_rwa_1AC48_ChildFindDemux {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C, s_demuxGuid = 0x1DC4C;

IOP_DECOMP(rwa, 0x1AC48, ChildFindDemux)
{
    const uint32_t o = arg(c, 0), fn = arg(c, 1), fnArg = arg(c, 2);
    frame(c, 0x38);
    uint32_t found = 0;
    for (uint32_t link = ld32(c, o + 0x20); link != o + 0x20;)
    {
        uint32_t x = link - 0x44;
        link = ld32(c, link);
        for (;;)
        {
            const uint32_t next = ld32(c, x + 0x50), cls = ld32(c, x);
            if (ld32(c, o + 0x14) == x || call(c, mod(c, GuidCompare), ld32(c, cls), mod(c, s_demuxGuid)) == 0)
            {
                found = x;
                break;
            }
            if (fn != 0)
            {
                c.v0 = fn;
                call(c, fn, x, fnArg);
            }
            if (next == 0)
                break;
            x = next;
        }
        if (fn == 0)
            break;
    }
    ret(c, found);
}
} // namespace fn_rwa_1AC48_ChildFindDemux

// ===== 1AD28_StreamDropChild (was 1AD28_StreamDropChild.cpp) =====
// rwa 0x1AD28 StreamDropChild(Object *x, Stream *st): takes x off the list it is on (link at +0x44 / +0x48) and
// destroys it (a tail call to ObjectDestroy(x, st[0x54], st[0x58])).
#include "rwa.h"
namespace fn_rwa_1AD28_StreamDropChild {
using namespace rwa;

static constexpr uint32_t ObjectDestroy = 0x6318;

IOP_DECOMP(rwa, 0x1AD28, StreamDropChild)
{
    const uint32_t x = arg(c, 0), st = arg(c, 1);
    st32(c, ld32(c, x + 0x48), ld32(c, x + 0x44));
    st32(c, ld32(c, x + 0x44) + 4, ld32(c, x + 0x48));
    call(c, mod(c, ObjectDestroy), x, ld32(c, st + 0x54), ld32(c, st + 0x58));
}
} // namespace fn_rwa_1AD28_StreamDropChild

// ===== 1AD5C_StreamDropAll (was 1AD5C_StreamDropAll.cpp) =====
// rwa 0x1AD5C StreamDropAll(Stream *st): drops (unlinks and destroys, as StreamDropChild) every child of st:
// ChildFindDemux(st, StreamDropChild, st) drops the ones before the match, then the match and its chain (+0x50),
// then every object on the list at +0x18. v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_1AD5C_StreamDropAll {
using namespace rwa;

static constexpr uint32_t ChildFindDemux = 0x1AC48, StreamDropChild = 0x1AD28, ObjectDestroy = 0x6318;

IOP_DECOMP(rwa, 0x1AD5C, StreamDropAll)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x20);
    auto drop = [&](uint32_t x) {
        st32(c, ld32(c, x + 0x48), ld32(c, x + 0x44));
        st32(c, ld32(c, x + 0x44) + 4, ld32(c, x + 0x48));
        call(c, mod(c, ObjectDestroy), x, ld32(c, st + 0x54), ld32(c, st + 0x58));
    };
    for (uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, StreamDropChild), st); x != 0;)
    {
        const uint32_t next = ld32(c, x + 0x50);
        drop(x);
        x = next;
    }
    for (uint32_t link = ld32(c, st + 0x18); link != st + 0x18;)
    {
        const uint32_t x = link - 0x44;
        link = ld32(c, link);
        drop(x);
    }
}
} // namespace fn_rwa_1AD5C_StreamDropAll

// ===== 1AE48_StreamChildrenState (was 1AE48_StreamChildrenState.cpp) =====
// rwa 0x1AE48 int StreamChildrenState(Stream *st): what the children (list at +0x20; output 0 of each one's
// binding +0x40, BindingGetOutput2) add up to. States 2-4 give 2, state 6 and others 0. In state 5, by the mode
// +0x38: 1 (play): 3 when every child says 3, else 8; 2: 7 as soon as one says 7, else 3 when all say 3, else 6;
// 3: 5 when every child says 5, else 4; other modes 0.
#include "rwa.h"
namespace fn_rwa_1AE48_StreamChildrenState {
using namespace rwa;

static constexpr uint32_t BindingGetOutput2 = 0x9D08;

IOP_DECOMP(rwa, 0x1AE48, StreamChildrenState)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x28);
    const uint32_t state = ld32(c, st + 8);
    if (state != 5)
    {
        ret(c, state == 2 || state == 3 || state == 4 ? 2 : 0);
        return;
    }
    const uint32_t head = st + 0x20;
    auto out = [&](uint32_t link) { return call(c, mod(c, BindingGetOutput2), link - 0x44, ld32(c, link - 4), 0); };
    switch (ld32(c, st + 0x38))
    {
    case 1:
        for (uint32_t link = ld32(c, head); link != head; link = ld32(c, link))
            if (out(link) != 3)
            {
                ret(c, 8);
                return;
            }
        ret(c, 3);
        return;
    case 2:
    {
        uint32_t result = 6, all3 = 1;
        for (uint32_t link = ld32(c, head); link != head; link = ld32(c, link))
        {
            const uint32_t v = out(link);
            if (v == 7)
            {
                result = 7;
                break;
            }
            if (v != 3)
                all3 = 0;
        }
        ret(c, result == 6 && all3 == 1 ? 3 : result);
        return;
    }
    case 3:
        for (uint32_t link = ld32(c, head); link != head; link = ld32(c, link))
            if (out(link) != 5)
            {
                ret(c, 4);
                return;
            }
        ret(c, 5);
        return;
    default:
        ret(c, 0);
    }
}
} // namespace fn_rwa_1AE48_StreamChildrenState

// ===== 1B004_StreamStatus (was 1B004_StreamStatus.cpp) =====
// rwa 0x1B004 int StreamStatus(Stream *st): the stream's state as the EE sees it: state 6 gives 9, states 2-4
// give 2, others 0. In state 5 it combines StreamChildrenState s with the source's output 3 v (the object at +0x14,
// its binding +0x70) by the mode +0x38: 1: 3 when both are 3, else 8; 2: s; 3: 5 when s is 5 and v is 5 or 3,
// else 4; other modes 0.
#include "rwa.h"
namespace fn_rwa_1B004_StreamStatus {
using namespace rwa;

static constexpr uint32_t StreamChildrenState = 0x1AE48, BindingGetOutput2 = 0x9D08;

IOP_DECOMP(rwa, 0x1B004, StreamStatus)
{
    const uint32_t st = arg(c, 0);
    frame(c, 0x20);
    const uint32_t state = ld32(c, st + 8);
    if (state != 5)
    {
        ret(c, state == 6 ? 9 : state == 2 || state == 3 || state == 4 ? 2 : 0);
        return;
    }
    const uint32_t s = call(c, mod(c, StreamChildrenState), st);
    uint32_t v = 0;
    const uint32_t now = ld32(c, st + 8);
    if (now == 5 || now == 4 || now == 3)
    {
        const uint32_t src = ld32(c, st + 0x14);
        v = call(c, mod(c, BindingGetOutput2), src, ld32(c, src + 0x70), 3);
    }
    switch (ld32(c, st + 0x38))
    {
    case 1:
        ret(c, v == 3 && s == 3 ? 3 : 8);
        return;
    case 2:
        ret(c, s);
        return;
    case 3:
        ret(c, (v == 5 || v == 3) && s == 5 ? 5 : 4);
        return;
    default:
        ret(c, 0);
    }
}
} // namespace fn_rwa_1B004_StreamStatus

// ===== 1B190_StreamQuery (was 1B190_StreamQuery.cpp) =====
// rwa 0x1B190 StreamQuery(Stream *st, a1, uint32_t *out): out[0] = StreamStatus, out[1] = the source's output 3 (the
// object at +0x14, its binding +0x70; 0 unless in states 3-5), out[2] = StreamChildrenState; then fn_1D688(st, a1,
// out), whose result v0 keeps.
#include "rwa.h"
namespace fn_rwa_1B190_StreamQuery {
using namespace rwa;

static constexpr uint32_t StreamStatus = 0x1B004, StreamChildrenState = 0x1AE48, BindingGetOutput2 = 0x9D08;
static constexpr uint32_t Fn1D688 = 0x1D688;

IOP_DECOMP(rwa, 0x1B190, StreamQuery)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1), out = arg(c, 2);
    frame(c, 0x20);
    st32(c, out + 0, call(c, mod(c, StreamStatus), st));
    uint32_t v = 0;
    const uint32_t state = ld32(c, st + 8);
    if (state == 5 || state == 4 || state == 3)
    {
        const uint32_t src = ld32(c, st + 0x14);
        v = call(c, mod(c, BindingGetOutput2), src, ld32(c, src + 0x70), 3);
    }
    st32(c, out + 4, v);
    st32(c, out + 8, call(c, mod(c, StreamChildrenState), st));
    call(c, mod(c, Fn1D688), st, a1, out);
}
} // namespace fn_rwa_1B190_StreamQuery

// ===== 1B260_StreamUpdate (was 1B260_StreamUpdate.cpp) =====
// rwa 0x1B260 int StreamUpdate(Stream *st, StreamDesc *d, StreamCommand *cmd): carries out a command's flags
// (cmd[0]): 4 (close) once nobody holds the stream (st[4], AtomicLoadMinus) drops every child (as StreamDropAll)
// and sets state 2. A stream not yet open (state below 5) is prepared (fn_1D07C); returns 0 while it stays below
// 5, else 1. State 6 returns there. Then 8 (StreamSeek), 0x20 (StreamSetFormats), 0x10 (StreamSetVolumes on
// cmd + 0x18), 0x40 (StreamSetPitch) and 0x80 (a new mode cmd[4] goes to StreamSetMode and +0x38) each run once
// and are cleared. Returns 1 when it was just opened, else 0.
#include "rwa.h"
namespace fn_rwa_1B260_StreamUpdate {
using namespace rwa;

static constexpr uint32_t AtomicLoadMinus = 0x1A868, ChildFindDemux = 0x1AC48, StreamDropChild = 0x1AD28;
static constexpr uint32_t ObjectDestroy = 0x6318, StreamPrepare = 0x1D07C, StreamSeek = 0x1B530;
static constexpr uint32_t StreamSetFormats = 0x1B818, StreamSetVolumes = 0x1B610, StreamSetPitch = 0x1B7F0;
static constexpr uint32_t StreamSetMode = 0x1B75C;

IOP_DECOMP(rwa, 0x1B260, StreamUpdate)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), cmd = arg(c, 2);
    frame(c, 0x30);
    uint32_t opened = 0;
    auto clear = [&](uint32_t bit) { st32(c, cmd, ld32(c, cmd) & ~bit); };
    if ((ld32(c, cmd) & 4) && call(c, mod(c, AtomicLoadMinus), st + 4, 0) == 0)
    {
        auto drop = [&](uint32_t x) {
            st32(c, ld32(c, x + 0x48), ld32(c, x + 0x44));
            st32(c, ld32(c, x + 0x44) + 4, ld32(c, x + 0x48));
            call(c, mod(c, ObjectDestroy), x, ld32(c, st + 0x54), ld32(c, st + 0x58));
        };
        for (uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, StreamDropChild), st); x != 0;)
        {
            const uint32_t next = ld32(c, x + 0x50);
            drop(x);
            x = next;
        }
        for (uint32_t link = ld32(c, st + 0x18); link != st + 0x18;)
        {
            const uint32_t x = link - 0x44;
            link = ld32(c, link);
            drop(x);
        }
        st32(c, st + 8, 2);
        clear(4);
    }
    if (ld32(c, st + 8) < 5)
    {
        call(c, mod(c, StreamPrepare), st, d, cmd);
        if (ld32(c, st + 8) < 5)
        {
            ret(c, 0);
            return;
        }
        opened = 1;
    }
    if (ld32(c, st + 8) == 6)
    {
        ret(c, opened);
        return;
    }
    if (ld32(c, cmd) & 8)
    {
        call(c, mod(c, StreamSeek), st, d, cmd);
        clear(8);
    }
    if (ld32(c, cmd) & 0x20)
    {
        call(c, mod(c, StreamSetFormats), st, d, cmd);
        clear(0x20);
    }
    if (ld32(c, cmd) & 0x10)
    {
        call(c, mod(c, StreamSetVolumes), st, d, cmd + 0x18);
        clear(0x10);
    }
    if (ld32(c, cmd) & 0x40)
    {
        call(c, mod(c, StreamSetPitch), st, cmd);
        clear(0x40);
    }
    if (ld32(c, cmd) & 0x80)
    {
        if (ld32(c, st + 0x38) != ld32(c, cmd + 4))
        {
            call(c, mod(c, StreamSetMode), st, d, ld32(c, cmd + 4));
            st32(c, st + 0x38, ld32(c, cmd + 4));
        }
        clear(0x80);
    }
    ret(c, opened);
}
} // namespace fn_rwa_1B260_StreamUpdate

// ===== 1B51C_ChildSetInput2 (was 1B51C_ChildSetInput2.cpp) =====
// rwa 0x1B51C ChildSetInput2(Object *x, value): input 2 of x's binding (+0x40) = value (a tail call to
// BindingSetInput).
#include "rwa.h"
namespace fn_rwa_1B51C_ChildSetInput2 {
using namespace rwa;

static constexpr uint32_t BindingSetInput = 0x9C90;

IOP_DECOMP(rwa, 0x1B51C, ChildSetInput2)
{
    const uint32_t x = arg(c, 0), value = arg(c, 1);
    call(c, mod(c, BindingSetInput), x, ld32(c, x + 0x40), 2, value);
}
} // namespace fn_rwa_1B51C_ChildSetInput2

// ===== 1B530_StreamSeek (was 1B530_StreamSeek.cpp) =====
// rwa 0x1B530 StreamSeek(Stream *st, StreamDesc *d, StreamCommand *cmd): with a position (cmd[0xC][4]; position 0
// is skipped in mode 1) every child gets it as input 2: ChildFindDemux(st, ChildSetInput2, position) for the ones
// before the match, then the match and its chain (+0x50; the match is used without a 0 check). Then the mode is
// set again (StreamSetMode with +0x38), the position cleared and the request cmd[0xC] goes to input 0 of the
// source (+0x14, its binding +0x70; BindingCallInput), whose result v0 keeps.
#include "rwa.h"
namespace fn_rwa_1B530_StreamSeek {
using namespace rwa;

static constexpr uint32_t ChildFindDemux = 0x1AC48, ChildSetInput2 = 0x1B51C, BindingSetInput = 0x9C90;
static constexpr uint32_t StreamSetMode = 0x1B75C, BindingCallInput = 0x9C0C;

IOP_DECOMP(rwa, 0x1B530, StreamSeek)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), cmd = arg(c, 2);
    frame(c, 0x28);
    const uint32_t position = ld32(c, ld32(c, cmd + 0xC) + 4);
    if (position != 0 || ld32(c, st + 0x38) != 1)
    {
        uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, ChildSetInput2), position);
        const uint32_t value = ld32(c, ld32(c, cmd + 0xC) + 4);
        do
        {
            const uint32_t next = ld32(c, x + 0x50);
            call(c, mod(c, BindingSetInput), x, ld32(c, x + 0x40), 2, value);
            x = next;
        } while (x != 0);
    }
    call(c, mod(c, StreamSetMode), st, d, ld32(c, st + 0x38));
    st32(c, ld32(c, cmd + 0xC) + 4, 0);
    const uint32_t src = ld32(c, st + 0x14);
    call(c, mod(c, BindingCallInput), src, ld32(c, src + 0x70), 0, ld32(c, cmd + 0xC));
}
} // namespace fn_rwa_1B530_StreamSeek

// ===== 1B610_StreamSetVolumes (was 1B610_StreamSetVolumes.cpp) =====
// rwa 0x1B610 StreamSetVolumes(Stream *st, StreamDesc *d, VolumeEntry *e): for each of the d[4] entries (16 bytes)
// with bit 31 set: clears the bit and hands the entry's +4 to input 1 of child e[0] (StreamChildAt; the binding
// comes from a second StreamChildAt call, BindingCallInput). v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_1B610_StreamSetVolumes {
using namespace rwa;

static constexpr uint32_t StreamChildAt = 0x1B6E0, BindingCallInput = 0x9C0C;

IOP_DECOMP(rwa, 0x1B610, StreamSetVolumes)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), entries = arg(c, 2);
    frame(c, 0x30);
    for (uint32_t i = 0; i < ld32(c, d + 4); ++i)
    {
        const uint32_t e = entries + i * 16;
        if ((ld32(c, e) & 0x80000000u) == 0)
            continue;
        st32(c, e, ld32(c, e) & 0x7FFFFFFFu);
        const uint32_t x = call(c, mod(c, StreamChildAt), st, d, ld32(c, e));
        const uint32_t y = call(c, mod(c, StreamChildAt), st, d, ld32(c, e));
        call(c, mod(c, BindingCallInput), x, ld32(c, y + 0x70), 1, e + 4);
    }
}
} // namespace fn_rwa_1B610_StreamSetVolumes

// ===== 1B6E0_StreamChildAt (was 1B6E0_StreamChildAt.cpp) =====
// rwa 0x1B6E0 Object *StreamChildAt(Stream *st, const StreamDesc *d, uint32_t index): child index of st's list at
// +0x20 (d[8] children): walked from the front when index is in the first half, else from the back.
#include "rwa.h"
namespace fn_rwa_1B6E0_StreamChildAt {
using namespace rwa;

IOP_DECOMP(rwa, 0x1B6E0, StreamChildAt)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), index = arg(c, 2);
    const uint32_t n = ld32(c, d + 8);
    uint32_t link;
    if (index < n >> 1)
    {
        link = ld32(c, st + 0x20);
        for (uint32_t i = 0; i != index; ++i)
            link = ld32(c, link);
    }
    else
    {
        link = ld32(c, st + 0x24);
        for (uint32_t i = n - 1; i != index; --i)
            link = ld32(c, link + 4);
    }
    ret(c, link - 0x44);
}
} // namespace fn_rwa_1B6E0_StreamChildAt

// ===== 1B748_ChildSetInput0 (was 1B748_ChildSetInput0.cpp) =====
// rwa 0x1B748 ChildSetInput0(Object *x, value): input 0 of x's binding (+0x40) = value (a tail call to
// BindingSetInput2).
#include "rwa.h"
namespace fn_rwa_1B748_ChildSetInput0 {
using namespace rwa;

static constexpr uint32_t BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1B748, ChildSetInput0)
{
    const uint32_t x = arg(c, 0), value = arg(c, 1);
    call(c, mod(c, BindingSetInput2), x, ld32(c, x + 0x40), 0, value);
}
} // namespace fn_rwa_1B748_ChildSetInput0

// ===== 1B75C_StreamSetMode (was 1B75C_StreamSetMode.cpp) =====
// rwa 0x1B75C StreamSetMode(Stream *st, const StreamDesc *d, mode): mode 2 first takes d[8] as +0x3C (with
// interrupts off). Every child gets mode as input 0: ChildFindDemux(st, ChildSetInput0, mode) for the ones before
// the match, then the match and its chain (+0x50; the match is used without a 0 check). v0 is left as the last
// call's result.
#include "rwa.h"
namespace fn_rwa_1B75C_StreamSetMode {
using namespace rwa;

static constexpr uint32_t ChildFindDemux = 0x1AC48, ChildSetInput0 = 0x1B748, BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1B75C, StreamSetMode)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), mode = arg(c, 2);
    const uint32_t fr = frame(c, 0x28);
    if (mode == 2)
    {
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x24);
        st32(c, st + 0x3C, ld32(c, d + 8));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x24));
    }
    uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, ChildSetInput0), mode);
    do
    {
        const uint32_t next = ld32(c, x + 0x50);
        call(c, mod(c, BindingSetInput2), x, ld32(c, x + 0x40), 0, mode);
        x = next;
    } while (x != 0);
}
} // namespace fn_rwa_1B75C_StreamSetMode

// ===== 1B7F0_StreamSetPitch (was 1B7F0_StreamSetPitch.cpp) =====
// rwa 0x1B7F0 StreamSetPitch(Stream *st, const StreamCommand *cmd): st[0x30] = cmd[0x14], which also goes to input
// 1 of the source (+0x14, its binding +0x70; a tail call to BindingSetInput).
#include "rwa.h"
namespace fn_rwa_1B7F0_StreamSetPitch {
using namespace rwa;

static constexpr uint32_t BindingSetInput = 0x9C90;

IOP_DECOMP(rwa, 0x1B7F0, StreamSetPitch)
{
    const uint32_t st = arg(c, 0), cmd = arg(c, 1);
    st32(c, st + 0x30, ld32(c, cmd + 0x14));
    const uint32_t src = ld32(c, st + 0x14);
    call(c, mod(c, BindingSetInput), src, ld32(c, src + 0x70), 1, ld32(c, cmd + 0x14));
}
} // namespace fn_rwa_1B7F0_StreamSetPitch

// ===== 1B818_StreamSetFormats (was 1B818_StreamSetFormats.cpp) =====
// rwa 0x1B818 StreamSetFormats(Stream *st, d, const StreamCommand *cmd): st[0x34] = cmd[0x10]; then child i (list
// at +0x20) gets as input 0 (its binding at +0x70, BindingSetInput2) what fn_1D790(st, *entry.format) gives for
// the i-th 40-byte entry of the stream header's table (st[0xC][0x18], format pointer at +0x14). v0 is left as the
// last call's result.
#include "rwa.h"
namespace fn_rwa_1B818_StreamSetFormats {
using namespace rwa;

static constexpr uint32_t Fn1D790 = 0x1D790, BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1B818, StreamSetFormats)
{
    const uint32_t st = arg(c, 0), cmd = arg(c, 2);
    frame(c, 0x28);
    st32(c, st + 0x34, ld32(c, cmd + 0x10));
    const uint32_t table = ld32(c, ld32(c, st + 0xC) + 0x18);
    uint32_t i = 0;
    for (uint32_t link = ld32(c, st + 0x20); link != st + 0x20; link = ld32(c, link))
    {
        const uint32_t v = call(c, mod(c, Fn1D790), st, ld32(c, ld32(c, table + i * 40 + 0x14)));
        ++i;
        call(c, mod(c, BindingSetInput2), link - 0x44, ld32(c, link + 0x2C), 0, v);
    }
}
} // namespace fn_rwa_1B818_StreamSetFormats

// ===== 1B8C0_StreamOpen (was 1B8C0_StreamOpen.cpp) =====
// rwa 0x1B8C0 int StreamOpen(Stream *st, const StreamDesc *d): finds the source class for d by its kind d[4]: 1 (a
// file) the reader class whose extension list (class +0x54: +4 names, +8 count) has one that d[0]'s extension
// (FileExtension) starts with (NameCompare over the listed name's strlen, called through g_stringFns); 2 (a
// format) the last class whose format descriptions (+0xC, count +0x10) take d[8] (FormatMatchesDesc); 3 the class
// with GUID 0x1DA84. Classes come from ClassCollectForPort with the reader port (GUID 0x1D7D0) into a list in the
// frame, cleared after. Then the class's settings (MemAlloc of its settings size, ClassGetDefaults) are filled from
// d: +0x10 = st + 0x28, d[0] / d[4] / d[8] / d[0xC] / d[0x10] / d[0x18] / d[0x14] at +0x2C / +0x30 / +0x28 /
// +0x34 / +0x38 / +0x40 / +0x44, d[0x1C] (st[0x10], and +0x4C when d[0x20] is set), the rest 0 / 1; an object is
// made (ObjectCreate with st's allocator +0x50 / +0x58), becomes the source (+0x14) and goes on st's list at
// +0x18. The settings are freed. Returns 1, or 0 when any step fails.
#include "rwa.h"
namespace fn_rwa_1B8C0_StreamOpen {
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, PortFind = 0x7264, ClassCollectForPort = 0x47E4;
static constexpr uint32_t FileExtension = 0x53FC, PtrListClear = 0x34D8, NameCompare = 0x828C;
static constexpr uint32_t FormatMatchesDesc = 0x8584, MemAlloc = 0x5AFC, MemFree = 0x5B74;
static constexpr uint32_t ClassGetDefaults = 0x4510, ObjectCreate = 0x5CB4;
static constexpr uint32_t s_readerPortGuid = 0x1D7D0, s_rawSourceGuid = 0x1DA84, g_strlenFn = 0x1F838;

IOP_DECOMP(rwa, 0x1B8C0, StreamOpen)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1);
    const uint32_t fr = frame(c, 0x60);
    uint32_t cls = 0;
    switch (ld32(c, d + 4))
    {
    case 1:
    {
        const uint32_t list = fr + 0x50;
        st32(c, list, list);
        st32(c, list + 4, list);
        st32(c, list + 8, 0);
        if (call(c, mod(c, ClassCollectForPort), 0, call(c, mod(c, PortFind), mod(c, s_readerPortGuid)), list) == 0)
        {
            ret(c, 0);
            return;
        }
        const uint32_t name = ld32(c, d);
        const uint32_t ext = call(c, mod(c, FileExtension), name);
        if (ext == name)
        {
            call(c, mod(c, PtrListClear), list);
            ret(c, 0);
            return;
        }
        st32(c, fr + 0x40, mod(c, g_strlenFn));
        for (uint32_t node = ld32(c, list + 4); node != list && cls == 0; node = ld32(c, node + 4))
        {
            const uint32_t k = ld32(c, node + 8), names = ld32(c, k + 0x54);
            for (uint32_t i = 0; i < ld32(c, names + 8); ++i)
            {
                c.v0 = ld32(c, ld32(c, fr + 0x40));
                const uint32_t n = call(c, c.v0, ld32(c, ld32(c, names + 4) + i * 4));
                if (call(c, mod(c, NameCompare), ld32(c, ld32(c, names + 4) + i * 4), ext, n) == 0)
                {
                    cls = k;
                    break;
                }
            }
        }
        call(c, mod(c, PtrListClear), list);
        break;
    }
    case 2:
    {
        if (ld32(c, d + 8) == 0)
            break;
        const uint32_t list = fr + 0x44;
        st32(c, list, list);
        st32(c, list + 4, list);
        st32(c, list + 8, 0);
        if (call(c, mod(c, ClassCollectForPort), 0, call(c, mod(c, PortFind), mod(c, s_readerPortGuid)), list) == 0)
        {
            ret(c, 0);
            return;
        }
        for (uint32_t node = ld32(c, list + 4); node != list; node = ld32(c, node + 4))
        {
            const uint32_t k = ld32(c, node + 8), descs = ld32(c, k + 0x54);
            for (uint32_t i = 0; i < ld32(c, descs + 0x10); ++i)
                if (call(c, mod(c, FormatMatchesDesc), ld32(c, ld32(c, descs + 0xC) + i * 4), ld32(c, d + 8)) != 0)
                {
                    cls = k;
                    break;
                }
        }
        call(c, mod(c, PtrListClear), list);
        break;
    }
    case 3:
        cls = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_rawSourceGuid), fr + 0x5C);
        break;
    }
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t set = call(c, mod(c, MemAlloc), ld16(c, cls + rwclass::settingsSize), 0x1080E);
    if (set == 0)
    {
        ret(c, 0);
        return;
    }
    if (call(c, mod(c, ClassGetDefaults), cls, set) == 0)
    {
        call(c, mod(c, MemFree), set);
        ret(c, 0);
        return;
    }
    st32(c, set + 0, 0);
    st32(c, set + 4, 1);
    st32(c, set + 8, 0);
    st32(c, set + 0x10, st + 0x28);
    st32(c, set + 0x2C, ld32(c, d + 0));
    st32(c, set + 0x30, ld32(c, d + 4));
    st32(c, set + 0x28, ld32(c, d + 8));
    st32(c, set + 0x34, ld32(c, d + 0xC));
    st32(c, set + 0x38, ld32(c, d + 0x10));
    st32(c, set + 0x40, ld32(c, d + 0x18));
    st32(c, set + 0x44, ld32(c, d + 0x14));
    st32(c, st + 0x10, ld32(c, d + 0x1C));
    st32(c, set + 0x4C, ld32(c, d + 0x20) != 0 ? ld32(c, d + 0x1C) : 0);
    st32(c, set + 0x3C, 0);
    st32(c, set + 0x48, 0);
    st32(c, set + 0x54, 0);
    st32(c, set + 0x50, 0);
    const uint32_t x = call(c, mod(c, ObjectCreate), cls, 0, 0, set, ld32(c, st + 0x50), ld32(c, st + 0x58));
    if (x == 0)
    {
        call(c, mod(c, MemFree), set);
        ret(c, 0);
        return;
    }
    st32(c, x + 0x44, ld32(c, st + 0x18));
    st32(c, x + 0x48, st + 0x18);
    st32(c, ld32(c, st + 0x18) + 4, x + 0x44);
    st32(c, st + 0x18, x + 0x44);
    st32(c, st + 0x14, x);
    call(c, mod(c, MemFree), set);
    ret(c, 1);
}
} // namespace fn_rwa_1B8C0_StreamOpen

// ===== 1BCCC_ClassFindForFormat (was 1BCCC_ClassFindForFormat.cpp) =====
// rwa 0x1BCCC Class *ClassFindForFormat(PtrList *list, const WaveFormat *f): the first class on list (nodes: +4
// next, +8 class) with a format description (class +0x54: +4 table, +8 count) that matches f: same type GUID
// (GuidCompare of f[4] and d[0]), channels (byte +0xC / d +4), flag bit 0 (f +0x18 / d +0x10), bits (+0xD / d
// +5) and a rate f[0] within [d[8], d[0xC]]. Returns 0 when none does.
#include "rwa.h"
namespace fn_rwa_1BCCC_ClassFindForFormat {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C;

IOP_DECOMP(rwa, 0x1BCCC, ClassFindForFormat)
{
    const uint32_t list = arg(c, 0), f = arg(c, 1);
    frame(c, 0x38);
    for (uint32_t node = ld32(c, list + 4); node != list; node = ld32(c, node + 4))
    {
        const uint32_t cls = ld32(c, node + 8), table = ld32(c, cls + 0x54);
        for (uint32_t i = 0; i < ld32(c, table + 8); ++i)
        {
            const uint32_t d = ld32(c, ld32(c, table + 4) + i * 4);
            const bool fFlag = (ld8(c, f + 0x18) & 1) != 0, dFlag = (ld8(c, d + 0x10) & 1) != 0;
            if (call(c, mod(c, GuidCompare), ld32(c, f + 4), ld32(c, d)) != 0)
                continue;
            if (ld8(c, f + 0xC) != ld8(c, d + 4) || dFlag != fFlag || ld8(c, f + 0xD) != ld8(c, d + 5))
                continue;
            const uint32_t rate = ld32(c, f);
            if (ld32(c, d + 0xC) < rate || rate < ld32(c, d + 8))
                continue;
            ret(c, cls);
            return;
        }
    }
    ret(c, 0);
}
} // namespace fn_rwa_1BCCC_ClassFindForFormat

// ===== 1BE18_ChainFind (was 1BE18_ChainFind.cpp) =====
// rwa 0x1BE18 int ChainFind(const WaveFormat *in, const WaveFormat *out, track, a3, PtrList *classes, Link *nodes,
// Stream *st, Node **made): finds a class chain that turns format in into out for a track, recording each step as
// a node (NodeCreate on nodes: class, a3, in, out, track, the next step). Classes already used for this track are
// skipped. A class without conversions (+0x54, +4 0) is tried by making and destroying an object of it
// (ObjectCreate with its defaults at frame + 0x58: the header st[0xC], st[0x10] and the track's +0x20, the two
// formats; then ObjectDestroy) and ends the chain. A class with conversions (pairs at +4, count +8) whose input side
// matches in either outputs out directly or, through a middle format made from its output side (frame + 0xB8,
// FormatFromDesc), continues with ChainFind (into frame + 0xD4); when the node for it can't be made every node of
// the track is freed. Stores the node at *made (when given) and returns 1, or returns 0.
#include "rwa.h"
namespace fn_rwa_1BE18_ChainFind {
using namespace rwa;

static constexpr uint32_t ClassGetDefaults = 0x4510, ObjectCreate = 0x5CB4, ObjectDestroy = 0x6318;
static constexpr uint32_t NodeCreate = 0x1D394, NodeFree = 0x1D474, FormatMatchesDesc = 0x8584;
static constexpr uint32_t FormatFromDesc = 0x84E0, ChainFindReturn = 0x1C100;

IOP_DECOMP(rwa, 0x1BE18, ChainFind)
{
    const uint32_t in = arg(c, 0), out = arg(c, 1), track = arg(c, 2), a3 = arg(c, 3);
    const uint32_t classes = arg(c, 4), nodes = arg(c, 5), st = arg(c, 6), made = arg(c, 7);
    const uint32_t fr = frame(c, 0xD8);
    st32(c, fr + 0x50, track * 40);
    for (uint32_t pn = ld32(c, classes + 4); pn != classes; pn = ld32(c, pn + 4))
    {
        const uint32_t cls = ld32(c, pn + 8), desc = ld32(c, cls + 0x54);
        bool used = false;
        for (uint32_t link = ld32(c, nodes); link != nodes; link = ld32(c, link))
            if (ld32(c, link - 0x48) == cls && ld32(c, link - 0x4C + 0x48) == track)
            {
                used = true;
                break;
            }
        if (used)
            continue;
        if (ld32(c, desc + 4) == 0)
        {
            const uint32_t set = fr + 0x58;
            call(c, mod(c, ClassGetDefaults), cls, set);
            st32(c, fr + 0x60, ld32(c, st + 0xC));
            st32(c, fr + 0xB0, ld32(c, st + 0x10));
            st32(c, fr + 0xAC, ld32(c, ld32(c, fr + 0x50) + ld32(c, ld32(c, st + 0xC) + 0x18) + 0x20));
            call(c, mod(c, stub::memcpy), fr + 0x74, in, 0x1C);
            call(c, mod(c, stub::memcpy), fr + 0x90, out, 0x1C);
            const uint32_t o = call(c, mod(c, ObjectCreate), cls, 0, 4, set, ld32(c, st + 0x50), ld32(c, st + 0x58));
            if (o == 0)
                continue;
            call(c, mod(c, ObjectDestroy), o, ld32(c, st + 0x54), ld32(c, st + 0x58));
            ret(c, call(c, mod(c, NodeCreate), nodes, cls, a3, in, out, track, 0) != 0);
            return;
        }
        const uint32_t i = fr + 0x54;
        for (st32(c, i, 0); ld32(c, i) < ld32(c, desc + 8); st32(c, i, ld32(c, i) + 1))
        {
            st32(c, fr + 0x4C, ld32(c, i) * 4);
            auto pair = [&] { return ld32(c, ld32(c, desc + 4) + ld32(c, fr + 0x4C)); };
            if (call(c, mod(c, FormatMatchesDesc), ld32(c, pair()), in) == 0)
                continue;
            if (call(c, mod(c, FormatMatchesDesc), ld32(c, pair() + 4), out) != 0)
            {
                const uint32_t n = call(c, mod(c, NodeCreate), nodes, cls, a3, in, out, track, 0);
                if (n == 0)
                {
                    ret(c, 0);
                    return;
                }
                if (made != 0)
                    st32(c, made, n);
                ret(c, 1);
                return;
            }
            const uint32_t mid = fr + 0xB8;
            st32(c, mid + 0, 0);
            st32(c, mid + 4, 0);
            st32(c, mid + 8, 0);
            st8(c, mid + 0xC, 0);
            st8(c, mid + 0xD, 0);
            st8(c, mid + 0x18, 0);
            st8(c, mid + 0x19, 0);
            st32(c, mid + 0x10, 0);
            st32(c, mid + 0x14, 0);
            st32(c, mid, ld32(c, in));
            call(c, mod(c, FormatFromDesc), ld32(c, pair() + 4), mid, 1);
            // the recursion runs this C function itself (on the original's frame layout, arguments 4-7 at
            // frame + 0x10), so the calls it makes are compared as the original's are
            st32(c, fr + 0x10, classes);
            st32(c, fr + 0x14, nodes);
            st32(c, fr + 0x18, st);
            st32(c, fr + 0x1C, fr + 0xD4);
            iop_decomp::Ctx inner{c.m, c.base, c.gp, {mid, out, track, a3}, fr, fr, c.v0, mod(c, ChainFindReturn)};
            ChainFind(inner);
            c.v0 = inner.v0;
            if (c.v0 == 0)
                continue;
            const uint32_t n = call(c, mod(c, NodeCreate), nodes, cls, a3, in, out, track, ld32(c, fr + 0xD4));
            if (n != 0)
            {
                if (made != 0)
                    st32(c, made, n);
                ret(c, 1);
                return;
            }
            for (uint32_t link = ld32(c, nodes); link != nodes;)
            {
                const uint32_t node = link - 0x4C;
                const uint32_t t = ld32(c, node + 0x48);
                link = ld32(c, link);
                if (track == t)
                    call(c, mod(c, NodeFree), node);
            }
            ret(c, 0);
            return;
        }
    }
    ret(c, 0);
}
} // namespace fn_rwa_1BE18_ChainFind

// ===== 1C1FC_StreamPlanTracks (was 1C1FC_StreamPlanTracks.cpp) =====
// rwa 0x1C1FC int StreamPlanTracks(Stream *st, a1, Port *port, a3, Link *nodes, PtrList *classes): plans a class
// chain for every track of the header st[0xC] (count +0x14, 40-byte entries at +0x18, format +0x14) that nodes has
// none for yet. Needs a port (else 0) and, once, the classes the port accepts (ClassCollectForPort into frame +
// 0x74; none: 0). For a track it picks among classes the last one whose level (+0x54, +0x10) is at least the
// level reached so far (the original compares the best level, not each class's, so the last one wins) and tries
// each of its output formats (FormatFromDesc into frame + 0x58) as the start of a chain to the track's format
// (ChainFind into a temporary list at frame + 0x50), raising the level past it; no class left: frees the class
// list and returns 0. The chain's first node gets +0x44 = a3 and a head node (NodeCreate: the class, a1, the
// chosen format, track, the chain's last node) is added; failing frees both lists and returns 0. The chain's nodes
// then move to the front of nodes. Returns 1 when every track has one (the class list is kept).
#include "rwa.h"
namespace fn_rwa_1C1FC_StreamPlanTracks {
using namespace rwa;

static constexpr uint32_t ClassCollectForPort = 0x47E4, FormatFromDesc = 0x84E0, ChainFind = 0x1BE18;
static constexpr uint32_t PtrListClear = 0x34D8, NodeCreate = 0x1D394, NodeListFree = 0x1D4A8;

IOP_DECOMP(rwa, 0x1C1FC, StreamPlanTracks)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1), port = arg(c, 2), a3 = arg(c, 3);
    const uint32_t nodes = arg(c, 4), classes = arg(c, 5);
    const uint32_t fr = frame(c, 0x80);
    const uint32_t list = fr + 0x74, chain = fr + 0x50, mid = fr + 0x58;
    st32(c, fr + 0x84, a1);
    st32(c, fr + 0x8C, a3);
    st32(c, fr + 0x4C, 0);
    for (uint32_t track = 0; track < ld32(c, ld32(c, st + 0xC) + 0x14); ++track)
    {
        bool planned = false;
        for (uint32_t link = ld32(c, nodes); link != nodes; link = ld32(c, link))
            if (ld32(c, link - 4) == track)
            {
                planned = true;
                break;
            }
        if (planned)
            continue;
        if (port == 0)
        {
            ret(c, 0);
            return;
        }
        if (ld32(c, fr + 0x4C) == 0)
        {
            st32(c, list, list);
            st32(c, list + 4, list);
            st32(c, list + 8, 0);
            if (call(c, mod(c, ClassCollectForPort), 0, port, list) == 0)
            {
                ret(c, 0);
                return;
            }
            st32(c, fr + 0x4C, 1);
        }
        st32(c, chain, chain);
        st32(c, chain + 4, chain);
        st32(c, fr + 0x48, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + track * 40 + 0x14));
        uint32_t level = 0, best;
        bool done = false;
        do
        {
            best = 0;
            uint32_t bestLevel = 0xFFFFFFFFu;
            for (uint32_t pn = ld32(c, classes + 4); pn != classes; pn = ld32(c, pn + 4))
            {
                const uint32_t cls = ld32(c, pn + 8), lvl = ld32(c, ld32(c, cls + 0x54) + 0x10);
                if (lvl < level || bestLevel < level)
                    continue;
                best = cls;
                bestLevel = lvl;
            }
            if (best == 0)
                break;
            const uint32_t desc = ld32(c, best + 0x54);
            level = ld32(c, desc + 0x10) + 1;
            for (uint32_t i = 0; i < ld32(c, desc + 8); ++i)
            {
                st32(c, mid + 0, 0);
                st32(c, mid + 4, 0);
                st32(c, mid + 8, 0);
                st8(c, mid + 0xC, 0);
                st8(c, mid + 0xD, 0);
                st8(c, mid + 0x18, 0);
                st8(c, mid + 0x19, 0);
                st32(c, mid + 0x10, 0);
                st32(c, mid + 0x14, 0);
                st32(c, mid, ld32(c, ld32(c, fr + 0x48)));
                call(c, mod(c, FormatFromDesc), ld32(c, ld32(c, desc + 4) + i * 4), mid, 0);
                if (call(c, mod(c, ChainFind), ld32(c, fr + 0x48), mid, track, port, list, chain, st, 0) != 0)
                {
                    done = true;
                    break;
                }
            }
        } while (!done);
        if (!done)
        {
            call(c, mod(c, PtrListClear), list);
            ret(c, 0);
            return;
        }
        st32(c, ld32(c, chain) - 8, ld32(c, fr + 0x8C));
        if (call(c, mod(c, NodeCreate), chain, best, ld32(c, fr + 0x84), mid, 0, track,
                 ld32(c, chain + 4) - 0x4C) == 0)
        {
            call(c, mod(c, PtrListClear), list);
            call(c, mod(c, NodeListFree), chain);
            ret(c, 0);
            return;
        }
        for (uint32_t link = ld32(c, chain); link != chain;)
        {
            const uint32_t next = ld32(c, link), n = link - 0x4C;
            st32(c, ld32(c, link + 4), next);
            st32(c, ld32(c, link) + 4, ld32(c, link + 4));
            st32(c, n + 0x50, 0);
            st32(c, n + 0x4C, 0);
            st32(c, n + 0x4C, ld32(c, nodes));
            st32(c, n + 0x50, nodes);
            st32(c, ld32(c, nodes) + 4, link);
            st32(c, nodes, link);
            link = next;
        }
    }
    ret(c, 1);
}
} // namespace fn_rwa_1C1FC_StreamPlanTracks

// ===== 1C5A8_StreamBuild (was 1C5A8_StreamBuild.cpp) =====
// rwa 0x1C5A8 int StreamBuild(Stream *st, StreamDesc *d): makes the objects that play the stream's tracks. With
// the header h = st[0xC] (none: 0), d[8] = its track count; several tracks start at a demultiplexer node (class
// GUID 0x1DC4C, the stream port, track -1), one track at a node kept in the frame (+0xC0) for the source object
// st[0x14]. Every track whose format some class on the player port takes directly (ClassFindForFormat) gets a node
// for it; the others get class chains (StreamPlanTracks, which fails without a port here). Over the nodes it then
// works out the output rate +0x40 (the highest track rate), the smallest step +0x44 (class +0x54, +0xC) and flags in
// d[0] (1: a player class with no step, 3: tracks at different rates), and allocates one settings buffer as big as
// the largest class settings (MemAlloc). A demultiplexer node's object is made first (ObjectCreate with the class
// defaults, the header and st[0x10]; one more holder of st[4]) and joined to the source (BindingExchange). Then for
// each player-port node (NodeFind) its chain is made from the source end back: player classes get the track's
// format (for a direct node the chosen format at node +0xC stands in for the track's while the object is made),
// st[0x48] as parent, a release callback StreamRelease(st) with one more holder, and go on st's children (+0x20,
// kept sorted by track at child +0x64); converters are made with their in / out formats (node +0xC / +0x28) and go
// on the list at +0x18. Each is joined to the next (BindingExchange; the track number only towards the demuxer),
// and the chain's nodes are freed. Finally every child's +0x64 becomes 1, the buffer and nodes are freed and it
// returns 1; any failure frees them (where the original does) and returns 0. The chain walk starts from the
// previous chain's last node (fp), which the kit enters as 0.
#include <initializer_list>
#include "rwa.h"
namespace fn_rwa_1C5A8_StreamBuild {
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, PortFind = 0x7264, NodeCreate = 0x1D394, NodeListFree = 0x1D4A8;
static constexpr uint32_t ClassCollectForPort = 0x47E4, ClassFindForFormat = 0x1BCCC, PtrListClear = 0x34D8;
static constexpr uint32_t StreamPlanTracks = 0x1C1FC, MemAlloc = 0x5AFC, MemFree = 0x5B74, ClassGetDefaults = 0x4510;
static constexpr uint32_t ObjectCreate = 0x5CB4, BindingExchange = 0x9B94, NodeFind = 0x1D518, NodeFree = 0x1D474;
static constexpr uint32_t FormatBlockSamples = 0x8A04, FormatBlockSize = 0x836C, StreamRelease = 0x1D334;
static constexpr uint32_t s_demuxGuid = 0x1DC4C, s_streamPortGuid = 0x1D9C0, s_readerPortGuid = 0x1D7D0;
static constexpr uint32_t s_playerPortGuid = 0x1DAEC;

IOP_DECOMP(rwa, 0x1C5A8, StreamBuild)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1);
    const uint32_t fr = frame(c, 0x128);
    const uint32_t nodes = fr + 0x120, classes = fr + 0x114, local = fr + 0xC0;
    st32(c, st + 0x40, 0);
    st32(c, st + 0x44, 0x20);
    const uint32_t h = ld32(c, st + 0xC);
    if (h == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, d + 8, ld32(c, h + 0x14));
    st32(c, nodes, nodes);
    st32(c, nodes + 4, nodes);
    uint32_t step = 0xFFFFFFFFu, first;
    if (ld32(c, d + 8) >= 2)
    {
        const uint32_t demux = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_demuxGuid), 0);
        const uint32_t port = call(c, mod(c, PortFind), mod(c, s_streamPortGuid));
        first = call(c, mod(c, NodeCreate), nodes, demux, port, 0, 0, 0xFFFFFFFFu, 0);
        if (first == 0)
        {
            ret(c, 0);
            return;
        }
    }
    else
    {
        st32(c, fr + 0x104, 0);
        st32(c, fr + 0xC8, call(c, mod(c, PortFind), mod(c, s_readerPortGuid)));
        first = local;
        st32(c, local + 0, ld32(c, st + 0x14));
        st32(c, local + 4, ld32(c, ld32(c, st + 0x14)));
        st32(c, fr + 0x108, 0xFFFFFFFFu);
        for (uint32_t off : {0xCCu, 0xD0u, 0xD4u})
            st32(c, fr + off, 0);
        for (uint32_t off : {0xD8u, 0xD9u, 0xE4u, 0xE5u})
            st8(c, fr + off, 0);
        for (uint32_t off : {0xDCu, 0xE0u, 0xE8u, 0xECu, 0xF0u})
            st32(c, fr + off, 0);
        for (uint32_t off : {0xF4u, 0xF5u, 0x100u, 0x101u})
            st8(c, fr + off, 0);
        for (uint32_t off : {0xF8u, 0xFCu, 0x110u, 0x10Cu})
            st32(c, fr + off, 0);
    }
    const uint32_t player = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, classes, classes);
    st32(c, classes + 4, classes);
    st32(c, classes + 8, 0);
    if (call(c, mod(c, ClassCollectForPort), 0, player, classes) == 0)
    {
        ret(c, 0);
        return;
    }
    for (uint32_t t = 0; t < ld32(c, ld32(c, st + 0xC) + 0x14); ++t)
    {
        const uint32_t f = ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + t * 40 + 0x14);
        const uint32_t cls = call(c, mod(c, ClassFindForFormat), classes, f);
        if (cls != 0 && call(c, mod(c, NodeCreate), nodes, cls, player, f, 0, t, first) == 0)
        {
            call(c, mod(c, NodeListFree), nodes);
            call(c, mod(c, PtrListClear), classes);
            ret(c, 0);
            return;
        }
    }
    if (call(c, mod(c, StreamPlanTracks), st, player, 0, first, nodes, classes) == 0)
    {
        call(c, mod(c, NodeListFree), nodes);
        call(c, mod(c, PtrListClear), classes);
        ret(c, 0);
        return;
    }
    call(c, mod(c, PtrListClear), classes);
    uint32_t biggest = 0;
    {
        const uint32_t tracks = ld32(c, ld32(c, st + 0xC) + 0x18);
        uint32_t rate = 0, last = 0;
        for (uint32_t link = ld32(c, nodes); link != nodes; link = ld32(c, link))
        {
            const uint32_t n = link - 0x4C;
            if (ld32(c, link - 0x44) == player)
            {
                const uint32_t s = ld32(c, ld32(c, ld32(c, n + 4) + 0x54) + 0xC);
                auto trackRate = [&] { return ld32(c, ld32(c, tracks + ld32(c, n + 0x48) * 40 + 0x14)); };
                if (s == 0)
                    st32(c, d, ld32(c, d) | 1);
                else
                {
                    if (rate < trackRate())
                        rate = trackRate();
                    if (s < step)
                        step = s;
                }
                if (last < trackRate())
                {
                    if (last != 0)
                        st32(c, d, ld32(c, d) | 3);
                    last = ld32(c, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + ld32(c, n + 0x48) * 40 + 0x14));
                }
            }
            const uint32_t size = ld16(c, ld32(c, n + 4) + rwclass::settingsSize);
            if (biggest < size)
                biggest = size;
        }
        st32(c, st + 0x44, step);
        st32(c, st + 0x40, rate);
    }
    const uint32_t set = call(c, mod(c, MemAlloc), biggest, 0x1080E);
    auto fail = [&](bool freeSet) {
        if (freeSet)
            call(c, mod(c, MemFree), set);
        call(c, mod(c, NodeListFree), nodes);
        ret(c, 0);
    };
    if (set == 0)
        return fail(false);
    if (first != local)
    {
        if (call(c, mod(c, ClassGetDefaults), ld32(c, first + 4), set) == 0)
            return fail(true);
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0xBC);
        st32(c, st + 4, ld32(c, st + 4) + 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0xBC));
        st32(c, set + 8, ld32(c, st + 0xC));
        st32(c, set + 0xC, ld32(c, st + 0x10));
        st32(c, set + 0x10, st + 0x28);
        st32(c, first, call(c, mod(c, ObjectCreate), ld32(c, first + 4), 0, 4, set, ld32(c, st + 0x50),
                             ld32(c, st + 0x58)));
        if (ld32(c, first) == 0)
            return fail(true);
        const uint32_t x = ld32(c, first);
        st32(c, x + 0x44, ld32(c, st + 0x18));
        st32(c, ld32(c, first) + 0x48, st + 0x18);
        st32(c, ld32(c, st + 0x18) + 4, ld32(c, first) + 0x44);
        st32(c, st + 0x18, ld32(c, first) + 0x44);
        call(c, mod(c, BindingExchange), ld32(c, st + 0x14), 0, ld32(c, first), 0);
    }
    uint32_t prev = 0; // fp
    for (uint32_t head; (head = call(c, mod(c, NodeFind), nodes, player)) != 0;)
    {
        uint32_t n;
        do
        {
            n = head;
            while (n != 0)
            {
                if (ld32(c, n) != 0)
                {
                    n = prev;
                    break;
                }
                prev = n;
                n = ld32(c, n + 0x44);
            }
            if (call(c, mod(c, ClassGetDefaults), ld32(c, n + 4), set) == 0)
                return fail(true);
            st32(c, set + 8, ld32(c, st + 0xC));
            st32(c, set + 0x10, st + 0x28);
            if (ld32(c, n + 8) == player)
            {
                uint32_t after = 0;
                const uint32_t tr = ld32(c, ld32(c, st + 0xC) + 0x18) + ld32(c, n + 0x48) * 40;
                const bool direct = ld32(c, ld32(c, n + 0x44) + 8) == 0;
                if (direct)
                {
                    st32(c, fr + 0x54, ld32(c, tr + 0x14));
                    st32(c, fr + 0x50, ld32(c, tr + 0xC));
                    st32(c, fr + 0x4C, ld16(c, tr + 0x1A));
                    st32(c, tr + 0x14, n + 0xC);
                    st32(c, tr + 0xC, call(c, mod(c, FormatBlockSamples), ld32(c, tr + 0x14)));
                    st16(c, tr + 0x1A, call(c, mod(c, FormatBlockSize), ld32(c, tr + 0x14)));
                }
                st32(c, set + 0x1C, tr);
                st32(c, set + 0xC, ld32(c, st + 0x10));
                st32(c, set + 0x28, st);
                st32(c, set + 0x24, mod(c, StreamRelease));
                call(c, mod(c, stub::CpuSuspendIntr), fr + 0xB8);
                st32(c, st + 4, ld32(c, st + 4) + 1);
                call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0xB8));
                st32(c, n, call(c, mod(c, ObjectCreate), ld32(c, n + 4), ld32(c, st + 0x48), 4, set,
                                ld32(c, st + 0x50), ld32(c, st + 0x58)));
                if (ld32(c, ld32(c, n + 0x44) + 8) == 0)
                {
                    st32(c, tr + 0x14, ld32(c, fr + 0x54));
                    st16(c, tr + 0x1A, ld32(c, fr + 0x4C));
                    st32(c, tr + 0xC, ld32(c, fr + 0x50));
                }
                const uint32_t x = ld32(c, n);
                if (x == 0)
                    return fail(true);
                st32(c, x + 0x64, ld32(c, n + 0x48));
                const uint32_t kids = st + 0x20, front = ld32(c, kids);
                for (uint32_t link = front; link != kids; link = ld32(c, link))
                {
                    if (ld32(c, n + 0x48) < ld32(c, link + 0x20))
                        break;
                    after = link;
                }
                const uint32_t at = after != 0 ? after : kids;
                st32(c, ld32(c, n) + 0x44, after != 0 ? ld32(c, after) : front);
                st32(c, ld32(c, n) + 0x48, at);
                st32(c, ld32(c, at) + 4, ld32(c, n) + 0x44);
                st32(c, at, ld32(c, n) + 0x44);
            }
            else
            {
                const uint32_t cls = ld32(c, n + 4), t = ld32(c, n + 0x48);
                call(c, mod(c, ClassGetDefaults), cls, fr + 0x58);
                st32(c, fr + 0x60, ld32(c, st + 0xC));
                st32(c, fr + 0xB0, ld32(c, st + 0x10));
                st32(c, fr + 0xAC, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + t * 40 + 0x20));
                call(c, mod(c, stub::memcpy), fr + 0x74, n + 0xC, 0x1C);
                call(c, mod(c, stub::memcpy), fr + 0x90, n + 0x28, 0x1C);
                st32(c, n, call(c, mod(c, ObjectCreate), cls, 0, 4, fr + 0x58, ld32(c, st + 0x50),
                                ld32(c, st + 0x58)));
                const uint32_t x = ld32(c, n);
                if (x == 0)
                    return fail(true);
                st32(c, x + 0x44, ld32(c, st + 0x18));
                st32(c, ld32(c, n) + 0x48, st + 0x18);
                st32(c, ld32(c, st + 0x18) + 4, ld32(c, n) + 0x44);
                st32(c, st + 0x18, ld32(c, n) + 0x44);
            }
            const uint32_t next = ld32(c, n + 0x44);
            const uint32_t value = next == first ? ld32(c, n + 0x48) : 0;
            call(c, mod(c, BindingExchange), ld32(c, next), value, ld32(c, n), 0);
        } while (n != head);
        for (uint32_t k = head; k != first;)
        {
            prev = k;
            k = ld32(c, k + 0x44);
            call(c, mod(c, NodeFree), prev);
        }
    }
    for (uint32_t link = ld32(c, st + 0x20); link != st + 0x20; link = ld32(c, link))
        st32(c, link + 0x20, 1);
    call(c, mod(c, MemFree), set);
    call(c, mod(c, NodeListFree), nodes);
    ret(c, 1);
}
} // namespace fn_rwa_1C5A8_StreamBuild

// ===== 1CF50_StreamSetChildRates (was 1CF50_StreamSetChildRates.cpp) =====
// rwa 0x1CF50 StreamSetChildRates(Stream *st, const StreamDesc *d): child i (list at +0x20) whose class takes a
// rate (class +0x54, +0xC set) gets track i's rate (the first word of the header's track table entry format,
// st[0xC][0x18] + 40i + 0x14) as input 0 (its binding at +0x70, BindingSetInput2). With d[0] bit 1 and a shift
// st[0x44] below 32 the rate is first rounded down to a multiple of st[0x4C] at that shift, less up to 2 when it
// equals st[0x40] (halved each step while still equal and not 0). v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_1CF50_StreamSetChildRates {
using namespace rwa;

static constexpr uint32_t BindingSetInput2 = 0x9CCC;

IOP_DECOMP(rwa, 0x1CF50, StreamSetChildRates)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1);
    frame(c, 0x28);
    uint32_t i = 0;
    for (uint32_t link = ld32(c, st + 0x20); link != st + 0x20; link = ld32(c, link), ++i)
    {
        const uint32_t x = link - 0x44;
        if (ld32(c, ld32(c, ld32(c, x) + 0x54) + 0xC) == 0)
            continue;
        uint32_t rate = ld32(c, ld32(c, ld32(c, ld32(c, st + 0xC) + 0x18) + i * 40 + 0x14));
        if ((ld32(c, d) & 2) && ld32(c, st + 0x44) < 0x20)
        {
            uint32_t v = ld32(c, st + 0x40), less = 2;
            while (rate == v && v != 0)
            {
                --less;
                v >>= 1;
            }
            const uint32_t shift = (ld32(c, st + 0x44) - less) & 31, step = ld32(c, st + 0x4C);
            rate = (step * divu(rate << shift, step)) >> shift;
        }
        call(c, mod(c, BindingSetInput2), x, ld32(c, x + 0x70), 0, rate);
    }
}
} // namespace fn_rwa_1CF50_StreamSetChildRates

// ===== 1D07C_StreamPrepare (was 1D07C_StreamPrepare.cpp) =====
// rwa 0x1D07C StreamPrepare(Stream *st, StreamDesc *d, StreamCommand *cmd): moves a stream towards open, by its
// state +8: 2 (closed): with a name (cmd[8]) clears the shared words st[0] (0) and st[4] (1, both with interrupts
// off), mode 1, and opens it (StreamOpen): state 3, or failure; without one, state 6. 3 (opening): waits while
// st[0] or st[4] is held (st[0] held is a failure); then the header (output 2 of the source +0x14, binding +0x70)
// goes to +0xC and the children are made (StreamBuild; failure) and it is state 4. 4: st[0] held sets state 6
// (failure); waits while st[4] is held; the volume table (VolumeTableFill into cmd + 0x18, 0xC0 entries' room) to
// d[4] (none is a failure), the children's rates (StreamSetChildRates) and state 5. Any other state (5 and 6
// included) counts as a failure. A failure drops every child (as StreamDropAll) and sets state 6. v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_1D07C_StreamPrepare {
using namespace rwa;

static constexpr uint32_t AtomicLoadMinus = 0x1A868, StreamOpen = 0x1B8C0, BindingGetOutput = 0x9C54;
static constexpr uint32_t StreamBuild = 0x1C5A8, VolumeTableFill = 0x1D57C, StreamSetChildRates = 0x1CF50;
static constexpr uint32_t ChildFindDemux = 0x1AC48, StreamDropChild = 0x1AD28, ObjectDestroy = 0x6318;

IOP_DECOMP(rwa, 0x1D07C, StreamPrepare)
{
    const uint32_t st = arg(c, 0), d = arg(c, 1), cmd = arg(c, 2);
    const uint32_t fr = frame(c, 0x30);
    auto held = [&](uint32_t word) {
        return static_cast<int32_t>(call(c, mod(c, AtomicLoadMinus), word, 0)) > 0;
    };
    bool failed = false;
    switch (ld32(c, st + 8))
    {
    default:
        failed = true;
        break;
    case 2:
        if (ld32(c, cmd + 8) == 0)
        {
            st32(c, st + 8, 6);
            break;
        }
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x2C);
        st32(c, st + 0, 0);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x2C));
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x28);
        st32(c, st + 4, 1);
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x28));
        st32(c, st + 0x38, 1);
        if (call(c, mod(c, StreamOpen), st, ld32(c, cmd + 8)) != 0)
            st32(c, st + 8, 3);
        else
            failed = true;
        break;
    case 3:
        if (held(st))
        {
            failed = true;
            break;
        }
        if (held(st + 4))
            break;
        {
            const uint32_t src = ld32(c, st + 0x14);
            st32(c, st + 0xC, call(c, mod(c, BindingGetOutput), src, ld32(c, src + 0x70), 2));
        }
        if (call(c, mod(c, StreamBuild), st, d) == 0)
        {
            failed = true;
            break;
        }
        st32(c, st + 8, 4);
        [[fallthrough]];
    case 4:
        if (held(st))
        {
            st32(c, st + 8, 6);
            failed = true;
        }
        if (held(st + 4))
            break;
        st32(c, d + 4, call(c, mod(c, VolumeTableFill), cmd + 0x18, 0xC0, ld32(c, st + 0xC)));
        if (ld32(c, d + 4) == 0)
        {
            failed = true;
            break;
        }
        call(c, mod(c, StreamSetChildRates), st, d);
        st32(c, st + 8, 5);
        break;
    }
    if (!failed)
        return;
    auto drop = [&](uint32_t x) {
        st32(c, ld32(c, x + 0x48), ld32(c, x + 0x44));
        st32(c, ld32(c, x + 0x44) + 4, ld32(c, x + 0x48));
        call(c, mod(c, ObjectDestroy), x, ld32(c, st + 0x54), ld32(c, st + 0x58));
    };
    for (uint32_t x = call(c, mod(c, ChildFindDemux), st, mod(c, StreamDropChild), st); x != 0;)
    {
        const uint32_t next = ld32(c, x + 0x50);
        drop(x);
        x = next;
    }
    for (uint32_t link = ld32(c, st + 0x18); link != st + 0x18;)
    {
        const uint32_t x = link - 0x44;
        link = ld32(c, link);
        drop(x);
    }
    st32(c, st + 8, 6);
}
} // namespace fn_rwa_1D07C_StreamPrepare

// ===== 1D334_StreamRelease (was 1D334_StreamRelease.cpp) =====
// rwa 0x1D334 StreamRelease(a0, Stream *st): one holder less (st[0x3C], with interrupts off); when none are left
// (AtomicLoadMinus) the mode +0x38 goes back to 1. v0 is left as AtomicLoadMinus's result.
#include "rwa.h"
namespace fn_rwa_1D334_StreamRelease {
using namespace rwa;

static constexpr uint32_t AtomicLoadMinus = 0x1A868;

IOP_DECOMP(rwa, 0x1D334, StreamRelease)
{
    const uint32_t st = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    call(c, mod(c, stub::CpuSuspendIntr), fr + 0x1C);
    st32(c, st + 0x3C, ld32(c, st + 0x3C) - 1);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x1C));
    if (call(c, mod(c, AtomicLoadMinus), st + 0x3C, 0) == 0)
        st32(c, st + 0x38, 1);
}
} // namespace fn_rwa_1D334_StreamRelease

// ===== 1D394_NodeCreate (was 1D394_NodeCreate.cpp) =====
// rwa 0x1D394 Node *NodeCreate(Link *list, a1, a2, const void *descA, const void *descB, arg5, arg6): a 0x54-byte
// node (MemAlloc, hint 0x3080E; none: returns 0) put at the front of list (link at +0x4C); +4 = a1, +8 = a2, the
// 28-byte descA at +0xC and descB at +0x28 (each when given), +0x48 = arg5, +0x44 = arg6, +0 = 0. Returns it.
#include "rwa.h"
namespace fn_rwa_1D394_NodeCreate {
using namespace rwa;

static constexpr uint32_t MemAlloc = 0x5AFC;

IOP_DECOMP(rwa, 0x1D394, NodeCreate)
{
    const uint32_t list = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2), descA = arg(c, 3), descB = arg(c, 4);
    const uint32_t arg5 = arg(c, 5), arg6 = arg(c, 6);
    frame(c, 0x28);
    const uint32_t n = call(c, mod(c, MemAlloc), 0x54, 0x3080E);
    if (n == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, n + 0x4C, ld32(c, list));
    st32(c, n + 0x50, list);
    st32(c, ld32(c, list) + 4, n + 0x4C);
    st32(c, list, n + 0x4C);
    if (descA != 0)
        call(c, mod(c, stub::memcpy), n + 0xC, descA, 0x1C);
    if (descB != 0)
        call(c, mod(c, stub::memcpy), n + 0x28, descB, 0x1C);
    st32(c, n + 4, a1);
    st32(c, n + 8, a2);
    st32(c, n + 0x48, arg5);
    st32(c, n + 0x44, arg6);
    st32(c, n + 0, 0);
    ret(c, n);
}
} // namespace fn_rwa_1D394_NodeCreate

// ===== 1D474_NodeFree (was 1D474_NodeFree.cpp) =====
// rwa 0x1D474 NodeFree(Node *n): takes n off its list (when linked, +0x4C / +0x50) and frees it (a tail call to
// MemFree).
#include "rwa.h"
namespace fn_rwa_1D474_NodeFree {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x1D474, NodeFree)
{
    const uint32_t n = arg(c, 0);
    if (const uint32_t next = ld32(c, n + 0x4C))
    {
        st32(c, ld32(c, n + 0x50), next);
        st32(c, ld32(c, n + 0x4C) + 4, ld32(c, n + 0x50));
    }
    call(c, mod(c, MemFree), n, arg(c, 1), arg(c, 2), arg(c, 3));
}
} // namespace fn_rwa_1D474_NodeFree

// ===== 1D4A8_NodeListFree (was 1D4A8_NodeListFree.cpp) =====
// rwa 0x1D4A8 NodeListFree(Link *list): frees every node on list (as NodeFree), from the front. v0 is left as the
// last call's result.
#include "rwa.h"
namespace fn_rwa_1D4A8_NodeListFree {
using namespace rwa;

static constexpr uint32_t MemFree = 0x5B74;

IOP_DECOMP(rwa, 0x1D4A8, NodeListFree)
{
    const uint32_t list = arg(c, 0);
    frame(c, 0x18);
    for (uint32_t link = ld32(c, list); link != list; link = ld32(c, list))
    {
        const uint32_t n = link - 0x4C, next = ld32(c, link);
        if (next != 0)
        {
            st32(c, ld32(c, n + 0x50), next);
            st32(c, ld32(c, n + 0x4C) + 4, ld32(c, n + 0x50));
        }
        call(c, mod(c, MemFree), n);
    }
}
} // namespace fn_rwa_1D4A8_NodeListFree

// ===== 1D518_NodeFind (was 1D518_NodeFind.cpp) =====
// rwa 0x1D518 Node *NodeFind(Link *list, key): the first node on list whose +8 is key, or 0.
#include "rwa.h"
namespace fn_rwa_1D518_NodeFind {
using namespace rwa;

IOP_DECOMP(rwa, 0x1D518, NodeFind)
{
    const uint32_t list = arg(c, 0), key = arg(c, 1);
    for (uint32_t link = ld32(c, list); link != list; link = ld32(c, link))
        if (ld32(c, link - 0x44) == key)
        {
            ret(c, link - 0x4C);
            return;
        }
    ret(c, 0);
}
} // namespace fn_rwa_1D518_NodeFind

// ===== 1D558_StreamPosReset (was 1D558_StreamPosReset.cpp) =====
// rwa 0x1D558 StreamPosReset(StreamPos *p): p = { 0, 1, 0, 0, 0x10000, 0 }. v0 is left as it was.
#include "rwa.h"
namespace fn_rwa_1D558_StreamPosReset {
using namespace rwa;

IOP_DECOMP(rwa, 0x1D558, StreamPosReset)
{
    const uint32_t p = arg(c, 0);
    st32(c, p + 0, 0);
    st32(c, p + 4, 1);
    st32(c, p + 8, 0);
    st32(c, p + 0xC, 0);
    st32(c, p + 0x10, 0x10000);
    st32(c, p + 0x14, 0);
}
} // namespace fn_rwa_1D558_StreamPosReset

// ===== 1D57C_VolumeTableFill (was 1D57C_VolumeTableFill.cpp) =====
// rwa 0x1D57C uint32_t VolumeTableFill(VolumeEntry *out, uint32_t room, const StreamHeader *h): one 16-byte entry
// { track, channel, speaker 0-3, 0x1000000 } for every speaker of every channel of every track (h[0x14] tracks of
// 40 bytes at h[0x18], channels = the byte at +0xD of each one's format +0x14). When room is below 4 * (all the
// channels) it writes nothing and returns 0; else returns the number of entries.
#include "rwa.h"
namespace fn_rwa_1D57C_VolumeTableFill {
using namespace rwa;

IOP_DECOMP(rwa, 0x1D57C, VolumeTableFill)
{
    const uint32_t out = arg(c, 0), room = arg(c, 1), h = arg(c, 2);
    const uint32_t tracks = ld32(c, h + 0x14);
    auto channels = [&](uint32_t t) { return ld8(c, ld32(c, ld32(c, h + 0x18) + t * 40 + 0x14) + 0xD); };
    uint32_t total = 0;
    for (uint32_t t = 0; t < tracks; ++t)
        total += channels(t);
    if (room < total * 4)
    {
        ret(c, 0);
        return;
    }
    uint32_t k = 0;
    for (uint32_t t = 0; t < ld32(c, h + 0x14); ++t)
        for (uint32_t ch = 0; ch < channels(t); ++ch, ++k)
            for (uint32_t sp = 0; sp < 4; ++sp)
            {
                const uint32_t e = out + (sp + k * 4) * 16;
                st32(c, e + 0, t);
                st32(c, e + 4, ch);
                st32(c, e + 8, sp);
                st32(c, e + 0xC, 0x1000000);
            }
    ret(c, k * 4);
}
} // namespace fn_rwa_1D57C_VolumeTableFill

// ===== 1D688_StreamInfo (was 1D688_StreamInfo.cpp) =====
// rwa 0x1D688 StreamInfo(Stream *st, a1, StreamInfoOut *out): out[0x10] = the rate st[0x34]; with a current entry
// (StreamGetOutput) and the header it belongs to (output 2 of the source +0x14, binding +0x70): the entry's 16
// bytes at +0x14, the header's first format word at +0xC, the entry's name (header +0x10, 32-byte records, +4)
// at +0x24 (strncpy of strlen bytes, cut to 0x7F only above 0x80, then a zero) and its 16-byte key (+0) at +0xA4.
// v0 is left as the last call's result.
#include "rwa.h"
namespace fn_rwa_1D688_StreamInfo {
using namespace rwa;

static constexpr uint32_t StreamGetOutput = 0x1AA54, BindingGetOutput = 0x9C54;

IOP_DECOMP(rwa, 0x1D688, StreamInfo)
{
    const uint32_t st = arg(c, 0), a1 = arg(c, 1), out = arg(c, 2);
    frame(c, 0x28);
    st32(c, out + 0x10, ld32(c, st + 0x34));
    const uint32_t entry = call(c, mod(c, StreamGetOutput), st, a1, out);
    if (entry == 0)
        return;
    const uint32_t src = ld32(c, st + 0x14);
    const uint32_t h = call(c, mod(c, BindingGetOutput), src, ld32(c, src + 0x70), 2);
    call(c, mod(c, stub::memcpy), out + 0x14, entry, 0x10);
    st32(c, out + 0xC, ld32(c, ld32(c, ld32(c, h + 0x18) + 0x14)));
    const uint32_t name = ld32(c, ld32(c, h + 0x10) + ld32(c, entry) * 32 + 4);
    uint32_t n = call(c, mod(c, stub::strlen), name);
    if (n >= 0x81)
        n = 0x7F;
    call(c, mod(c, stub::strncpy), out + 0x24, name, n);
    st8(c, n + out + 0x24, 0);
    call(c, mod(c, stub::memcpy), out + 0xA4, ld32(c, ld32(c, h + 0x10) + ld32(c, entry) * 32), 0x10);
}
} // namespace fn_rwa_1D688_StreamInfo

// ===== 1D790_RateScale (was 1D790_RateScale.cpp) =====
// rwa 0x1D790 uint32_t RateScale(Stream *st, uint32_t b): the middle 32 bits of the 64-bit product st[0x34] * b
// (MulTo64; hi << 16 | lo >> 16), a 16.16 scale.
#include "rwa.h"
namespace fn_rwa_1D790_RateScale {
using namespace rwa;

static constexpr uint32_t MulTo64 = 0x59F4;

IOP_DECOMP(rwa, 0x1D790, RateScale)
{
    const uint32_t st = arg(c, 0), b = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    call(c, mod(c, MulTo64), ld32(c, st + 0x34), b, fr + 0x1C, fr + 0x18);
    ret(c, ld32(c, fr + 0x1C) << 16 | ld32(c, fr + 0x18) >> 16);
}
} // namespace fn_rwa_1D790_RateScale

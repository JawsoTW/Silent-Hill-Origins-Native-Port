// IOP module rwa, part 6 of 7 (75 functions), in offset order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   13E40_StreamPlayerSeek
//   13FC4_StreamPlayerStop
//   13FE8_StreamCmdSeek
//   14014_SourceInfoGetter
//   140F0_Flag4000Setter
//   1412C_Flag4000Getter
//   14140_Word18CGetter
//   14150_FinishGetter13D28
//   141A4_Trigger2C54Setter
//   14588_ClassDescRelocate
//   14AF0_AdmaClassCreate
//   14BC4_AdmaClassSetup
//   14EA8_AdmaInit
//   153E0_AdmaDestroy
//   15510_AdmaUpdate
//   1576C_AdmaDefaults
//   157D4_AdmaSetRate
//   157DC_AdmaSetChannelVolume
//   159F0_AdmaFlush
//   15AE0_ReturnSelf_15AE0
//   15AE8_AdmaWord78Getter
//   15AF8_AdmaVolumeSetter
//   15B24_AdmaQueueGetter
//   15B34_AdmaFlushSetter
//   15C38_AdmaTopUp
//   15C88_AdmaStopRings
//   15CC8_AdmaHold
//   15CDC_AdmaRelease
//   15D4C_AdmaFill
//   1601C_AdmaQueueRequest
//   160C4_AdmaRetire
//   16234_PlayerPortCreate
//   162B0_Port27870Create
//   1632C_EeRequest37
//   1636C_EeRequest39
//   163B8_EeRequest3B
//   16404_EeFormatQuery
//   16738_EeSettingsExchange
//   16868_Nop_16868
//   16870_EeLinkClassCreate
//   1691C_EeLinkClassSetup
//   16BEC_EeLinkInit
//   16C60_EeLinkDestroy
//   16C6C_EeLinkSuspend
//   16C98_EeLinkResume
//   16DE8_ReturnSelf_16DE8
//   16DF0_ReturnSelf_16DF0
//   16DF8_ReturnSelf_16DF8
//   16E00_ReturnSelf_16E00
//   16E08_ReturnSelf_16E08
//   16E10_ZeroGetter_16E10
//   16E1C_ZeroGetter_16E1C
//   16E28_ZeroGetter_16E28
//   16E34_ReturnSelf_16E34
//   16E3C_ZeroGetter_16E3C
//   16E48_ReturnSelf_16E48
//   16E50_ZeroGetter_16E50
//   16E5C_ZeroGetter_16E5C
//   16E68_ReturnSelf_16E68
//   16E70_ReturnSelf_16E70
//   16E78_ModuleStart
//   16F04_CommandsRun
//   17160_RwaOpen
//   17360_EndxInit
//   1737C_EndxCollect
//   1744C_AudioThread
//   1774C_RwaClose
//   177E8_EeCallDone
//   178B8_EeCallQueue
//   17A40_RpcDispatch
//   18388_DemuxClassCreate
//   18434_DemuxClassSetup
//   18714_DemuxInit
//   189CC_DemuxDestroy
//   18A44_DemuxUpdate

// ===== 13E40_StreamPlayerSeek (was 13E40_StreamPlayerSeek.cpp) =====
// rwa 0x13E40 StreamPlayerSeek(Object *o, const SeekRequest *r): moves the stream (at o+0x74). r = { target *t,
// stop first }; t = { block, kind (+4: 1, 2 or 3), position (+8), unit (+0xC: 1 = 1/1024 seconds, else bytes) }.
// When asked the stream is stopped first (fn_2C54). A time is turned into bytes (by the format's sample rate,
// rounded up to whole blocks). Kind 1 and 2 seek by block (fn_12A4 / fn_1268); kind 3 sets the stream's read
// address to the block's (data start + block * 32). Then the stream is refilled from there (fn_28D4) with the
// position in whole blocks times block samples times channels. v0 is fn_28D4's.
#include "rwa.h"
namespace fn_rwa_13E40_StreamPlayerSeek {
using namespace rwa;

static constexpr uint32_t StreamStop = 0x2C54, StreamSeekBlockA = 0x12A4, StreamSeekBlockB = 0x1268,
                          StreamRefill = 0x28D4;

IOP_DECOMP(rwa, 0x13E40, StreamPlayerSeek)
{
    const uint32_t o = arg(c, 0), r = arg(c, 1), st = o + 0x74;
    frame(c, 0x20);
    if (ld32(c, r + 4) != 0)
        call(c, mod(c, StreamStop), st, r);
    const uint32_t t = ld32(c, r + 0);
    const uint32_t data = ld32(c, st + 0x118), format = ld32(c, data + 0x18);
    uint32_t bytes;
    if (ld32(c, t + 0xC) == 1)
    {
        const uint32_t when = ld32(c, t + 8), rate = ld32(c, ld32(c, format + 0x14)), align = ld32(c, format + 0xC);
        const uint32_t n = (when >> 10) * rate + (((when & 0x3FF) * rate) >> 10);
        bytes = align * divu(n + align - 1, align);
    }
    else
        bytes = ld32(c, t + 8);
    const uint32_t samples = ld16(c, format + 0x1A) * ld8(c, ld32(c, format + 0x14) + 0xD);
    const uint32_t blocks = divu(bytes, ld32(c, format + 0xC));
    const uint32_t kind = ld32(c, t + 4);
    if (kind == 3)
        st32(c, st + 0x140, ld32(c, data + 0x10) + (ld32(c, t + 0) << 5));
    else if (kind == 2)
        call(c, mod(c, StreamSeekBlockB), st, ld32(c, t + 0));
    else if (kind == 1)
        call(c, mod(c, StreamSeekBlockA), st, ld32(c, t + 0));
    ret(c, call(c, mod(c, StreamRefill), st, 0, blocks * samples));
}
} // namespace fn_rwa_13E40_StreamPlayerSeek

// ===== 13FC4_StreamPlayerStop (was 13FC4_StreamPlayerStop.cpp) =====
// rwa 0x13FC4 StreamPlayerStop(Object *o, int stop): when stop is set, stops the stream at o+0x74 (fn_2C54, a1
// passed on; its v0). Otherwise v0 is untouched.
#include "rwa.h"
namespace fn_rwa_13FC4_StreamPlayerStop {
using namespace rwa;

static constexpr uint32_t StreamStop = 0x2C54;

IOP_DECOMP(rwa, 0x13FC4, StreamPlayerStop)
{
    const uint32_t o = arg(c, 0), stop = arg(c, 1);
    frame(c, 0x18);
    if (stop != 0)
        ret(c, call(c, mod(c, StreamStop), o + 0x74, stop, arg(c, 2), arg(c, 3)));
}
} // namespace fn_rwa_13FC4_StreamPlayerStop

// ===== 13FE8_StreamCmdSeek (was 13FE8_StreamCmdSeek.cpp) =====
// rwa 0x13FE8 Object *StreamCmdSeek(Object *o, a1, const SeekRequest *r): the "seek" port entry:
// StreamPlayerSeek(o, r). Returns o.
#include "rwa.h"
namespace fn_rwa_13FE8_StreamCmdSeek {
using namespace rwa;

static constexpr uint32_t StreamPlayerSeek = 0x13E40;

IOP_DECOMP(rwa, 0x13FE8, StreamCmdSeek)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, StreamPlayerSeek), o, arg(c, 2), arg(c, 2), arg(c, 3));
    ret(c, o);
}
} // namespace fn_rwa_13FE8_StreamCmdSeek

// ===== 14014_SourceInfoGetter (was 14014_SourceInfoGetter.cpp) =====
// rwa 0x14014 Object *SourceInfoGetter(Object *o, index, Request *r): reports on the current source entry
// e = o[0x1BC] + o[0x1C4] * 20 by what r[1] asks for: 1 -> r[0] = e->first[1], 2 -> r[0] = e->first[0], anything
// else -> r[1] = 3 and r[0] = (e->first - o[0x18C]->base (+0x10)) / 32. Then r[3] = 2 and r[2] = fn_2E4C(o + 0x74,
// e, 0). Returns o. (A port output of a class whose other functions are below 0x14000.)
#include "rwa.h"
namespace fn_rwa_14014_SourceInfoGetter {
using namespace rwa;

static constexpr uint32_t fn_2E4C = 0x2E4C;

IOP_DECOMP(rwa, 0x14014, SourceInfoGetter)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x20);
    const uint32_t what = ld32(c, r + 4);
    const uint32_t index = ld32(c, o + 0x1C4);
    const uint32_t e = ld32(c, o + 0x1BC) + index * 20;
    if (what == 1)
        st32(c, r, ld32(c, ld32(c, e) + 4));
    else if (what == 2)
        st32(c, r, ld32(c, ld32(c, e)));
    else
    {
        st32(c, r + 4, 3);
        const uint32_t base = ld32(c, ld32(c, o + 0x18C) + 0x10);
        st32(c, r, (ld32(c, e) - base) >> 5);
    }
    st32(c, r + 0xC, 2);
    st32(c, r + 8, call(c, mod(c, fn_2E4C), o + 0x74, e, 0, index));
    ret(c, o);
}
} // namespace fn_rwa_14014_SourceInfoGetter

// ===== 140F0_Flag4000Setter (was 140F0_Flag4000Setter.cpp) =====
// rwa 0x140F0 Object *Flag4000Setter(Object *o, index, const int *value): sets bit 0x4000 of o[0x1FC] when *value
// is non-zero, else clears it. Returns o.
#include "rwa.h"
namespace fn_rwa_140F0_Flag4000Setter {
using namespace rwa;

IOP_DECOMP(rwa, 0x140F0, Flag4000Setter)
{
    const uint32_t o = arg(c, 0), value = arg(c, 2);
    if (ld32(c, value) != 0)
        st32(c, o + 0x1FC, ld32(c, o + 0x1FC) | 0x4000);
    else
        st32(c, o + 0x1FC, ld32(c, o + 0x1FC) & ~0x4000u);
    ret(c, o);
}
} // namespace fn_rwa_140F0_Flag4000Setter

// ===== 1412C_Flag4000Getter (was 1412C_Flag4000Getter.cpp) =====
// rwa 0x1412C Object *Flag4000Getter(Object *o, index, int *out): *out = o[0x1FC] & 0x4000. Returns o.
#include "rwa.h"
namespace fn_rwa_1412C_Flag4000Getter {
using namespace rwa;

IOP_DECOMP(rwa, 0x1412C, Flag4000Getter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x1FC) & 0x4000);
    ret(c, o);
}
} // namespace fn_rwa_1412C_Flag4000Getter

// ===== 14140_Word18CGetter (was 14140_Word18CGetter.cpp) =====
// rwa 0x14140 Object *Word18CGetter(Object *o, index, uint32_t *out): *out = o[0x18C]. Returns o.
#include "rwa.h"
namespace fn_rwa_14140_Word18CGetter {
using namespace rwa;

IOP_DECOMP(rwa, 0x14140, Word18CGetter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x18C));
    ret(c, o);
}
} // namespace fn_rwa_14140_Word18CGetter

// ===== 14150_FinishGetter13D28 (was 14150_FinishGetter13D28.cpp) =====
// rwa 0x14150 Object *FinishGetter13D28(Object *o, index, Request *r): PlayerFinishGetter(o, 0, r), then the
// callback record r->out (r+4) gets fn 0x13D28 and argument o: { o, 0x13D28, o }. Returns o.
#include "rwa.h"
namespace fn_rwa_14150_FinishGetter13D28 {
using namespace rwa;

static constexpr uint32_t PlayerFinishGetter = 0x9B54, fn_13D28 = 0x13D28;

IOP_DECOMP(rwa, 0x14150, FinishGetter13D28)
{
    const uint32_t o = arg(c, 0), r = arg(c, 2);
    frame(c, 0x20);
    call(c, mod(c, PlayerFinishGetter), o, 0, r);
    st32(c, ld32(c, r + 4) + 4, mod(c, fn_13D28));
    st32(c, ld32(c, r + 4) + 8, o);
    ret(c, o);
}
} // namespace fn_rwa_14150_FinishGetter13D28

// ===== 141A4_Trigger2C54Setter (was 141A4_Trigger2C54Setter.cpp) =====
// rwa 0x141A4 Object *Trigger2C54Setter(Object *o, index, const int *value): when *value is non-zero, calls
// fn_2C54(o + 0x74). Returns o.
#include "rwa.h"
namespace fn_rwa_141A4_Trigger2C54Setter {
using namespace rwa;

static constexpr uint32_t fn_2C54 = 0x2C54;

IOP_DECOMP(rwa, 0x141A4, Trigger2C54Setter)
{
    const uint32_t o = arg(c, 0), value = arg(c, 2);
    frame(c, 0x18);
    if (ld32(c, value) != 0)
        call(c, mod(c, fn_2C54), o + 0x74);
    ret(c, o);
}
} // namespace fn_rwa_141A4_Trigger2C54Setter

// ===== 14588_ClassDescRelocate (was 14588_ClassDescRelocate.cpp) =====
// rwa 0x14588 Desc *ClassDescRelocate(Desc *d): points everything in a class description that was read back as one
// flat block at its place in that block, which starts at d + 0x2C: d's own GUID (16 bytes) and name (its length + 1,
// rounded up to g_minWorkSize), the 32-byte entries (d[0x10], d[0xC] of them) with each entry's word table
// (d[0x14] words, when e[0xC] is set), each entry's GUID and name, each entry's 20-byte items (e[0x14], e[0x10] of
// them) and their GUIDs and names; then the 40-byte formats (d[0x18], d[0x14] of them), each one's WaveFormat read
// back (FormatSerialise; a failure returns 0) and rounded up; an ADPCM first format with 2 channels gets the fixed
// values 0x40 / 0x24 / 4; then the formats' GUIDs and names. Returns d.
#include "rwa.h"
namespace fn_rwa_14588_ClassDescRelocate {
using namespace rwa;

static constexpr uint32_t IdentitySetName = 0x8054, IdentitySetGuid = 0x809C, GuidCompare = 0x7F9C;
static constexpr uint32_t FormatSerialise = 0x8688, FormatSize = 0x8650;
static constexpr uint32_t g_strlen = g_stringFns + 0x30;

// a name at the cursor: the identity points at it, and the cursor moves past it (rounded up to g_minWorkSize)
static uint32_t PlaceName(Ctx &c, uint32_t id, uint32_t cur)
{
    call(c, mod(c, IdentitySetName), id, cur);
    const uint32_t mask = ld32(c, mod(c, g_minWorkSize)) - 1;
    c.v0 = ld32(c, mod(c, g_strlen));
    const uint32_t len = call(c, c.v0, cur) + 1;
    return cur + ((mask + len) & ~mask);
}

IOP_DECOMP(rwa, 0x14588, ClassDescRelocate)
{
    const uint32_t d = arg(c, 0);
    frame(c, 0x30);
    uint32_t cur = d + 0x2C;
    if (ld32(c, d + 0) != 0)
    {
        call(c, mod(c, IdentitySetGuid), d, cur);
        cur += 0x10;
    }
    if (ld32(c, d + 4) != 0)
        cur = PlaceName(c, d, cur);

    // the entries
    st32(c, d + 0x10, cur);
    cur += ld32(c, d + 0xC) * 32;
    const uint32_t tableBytes = ld32(c, d + 0x14) * 4;
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 0xC) != 0)
        {
            st32(c, e + 0xC, cur);
            cur += tableBytes;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 0) != 0)
        {
            call(c, mod(c, IdentitySetGuid), e, cur);
            cur += 0x10;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 4) != 0)
            cur = PlaceName(c, e, cur);
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        if (ld32(c, e + 0x14) != 0)
        {
            st32(c, e + 0x14, cur);
            cur += ld32(c, e + 0x10) * 20;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        for (uint32_t j = 0; j < ld32(c, e + 0x10); ++j)
        {
            const uint32_t item = ld32(c, e + 0x14) + j * 20;
            if (ld32(c, item + 0) != 0)
            {
                call(c, mod(c, IdentitySetGuid), item, cur);
                cur += 0x10;
            }
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0xC); ++i)
    {
        const uint32_t e = ld32(c, d + 0x10) + i * 32;
        for (uint32_t j = 0; j < ld32(c, e + 0x10); ++j)
        {
            const uint32_t item = ld32(c, e + 0x14) + j * 20;
            if (ld32(c, item + 4) != 0)
                cur = PlaceName(c, item, cur);
        }
    }

    // the formats
    st32(c, d + 0x18, cur);
    cur += ld32(c, d + 0x14) * 40;
    for (uint32_t i = 0; i < ld32(c, d + 0x14); ++i)
    {
        const uint32_t f = ld32(c, d + 0x18) + i * 40;
        if (ld32(c, f + 0x14) != 0)
        {
            st32(c, f + 0x14, cur);
            if (call(c, mod(c, FormatSerialise), cur, cur, 0, 0) == 0)
            {
                ret(c, 0);
                return;
            }
            const uint32_t mask = ld32(c, mod(c, g_minWorkSize)) - 1;
            cur += (mask + call(c, mod(c, FormatSize), cur)) & ~mask;
        }
    }
    const uint32_t type = ld32(c, ld32(c, ld32(c, d + 0x18) + 0x14) + wfmt::dataType);
    if (call(c, mod(c, GuidCompare), type, mod(c, s_guidAdpcmA)) == 0 ||
        call(c, mod(c, GuidCompare), ld32(c, ld32(c, ld32(c, d + 0x18) + 0x14) + wfmt::dataType),
             mod(c, s_guidAdpcmB)) == 0)
    {
        const uint32_t f = ld32(c, d + 0x18);
        if (ld8(c, ld32(c, f + 0x14) + wfmt::channels) == 2)
        {
            st32(c, f + 0xC, 0x40);
            st16(c, ld32(c, d + 0x18) + 0x1A, 0x24);
            st16(c, ld32(c, d + 0x18) + 0x18, 4);
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0x14); ++i)
    {
        const uint32_t f = ld32(c, d + 0x18) + i * 40;
        if (ld32(c, f + 0) != 0)
        {
            call(c, mod(c, IdentitySetGuid), f, cur);
            cur += 0x10;
        }
    }
    for (uint32_t i = 0; i < ld32(c, d + 0x14); ++i)
    {
        const uint32_t f = ld32(c, d + 0x18) + i * 40;
        if (ld32(c, f + 4) != 0)
            cur = PlaceName(c, f, cur);
    }
    ret(c, d);
}
} // namespace fn_rwa_14588_ClassDescRelocate

// ===== 14AF0_AdmaClassCreate (was 14AF0_AdmaClassCreate.cpp) =====
// rwa 0x14AF0 Class *AdmaClassCreate(void): makes the AutoDMA stream output class under the class with GUID
// 0x1DC3C (fn_3E98 with 12 and the statics 0x277EC / 0x277D4 / 0x277CC, hint 0x3080B), sets it up (AdmaClassSetup)
// and gives it its ports (fn_4ACC: 5 outputs at 0x1EB40, 4 inputs at 0x1EBB8; on failure the class is dropped with
// fn_426C and 0 returned); its default port is the player port (GUID 0x1DAEC). Returns the class, or 0.
#include "rwa.h"
namespace fn_rwa_14AF0_AdmaClassCreate {
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t AdmaClassSetup = 0x14BC4, PortFind = 0x7264, ClassSetDefaultPort = 0x4474;
static constexpr uint32_t s_parentGuid = 0x1DC3C, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t g_admaA = 0x277EC, g_admaB = 0x277D4, g_admaC = 0x277CC;
static constexpr uint32_t s_admaOutputs = 0x1EB40, s_admaInputs = 0x1EBB8;

IOP_DECOMP(rwa, 0x14AF0, AdmaClassCreate)
{
    frame(c, 0x20);
    const uint32_t parent = call(c, mod(c, ClassFindByGuid), 0, mod(c, s_parentGuid), 0);
    const uint32_t cls = call(c, mod(c, ClassCreate), parent, 0xC, mod(c, g_admaA), mod(c, g_admaB), mod(c, g_admaC),
                              0x3080B);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, AdmaClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_admaOutputs), 5, mod(c, s_admaInputs), 4) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    call(c, mod(c, ClassSetDefaultPort), cls, call(c, mod(c, PortFind), mod(c, s_playerPortGuid)));
    ret(c, cls);
}
} // namespace fn_rwa_14AF0_AdmaClassCreate

// ===== 14BC4_AdmaClassSetup (was 14BC4_AdmaClassSetup.cpp) =====
// rwa 0x14BC4 AdmaClassSetup(Class *cls): fills in the AutoDMA stream output class: its GUID (0x1DA94), data
// 0x280 bytes aligned to 0x40, init AdmaInit, suspend AdmaSuspend, no resume, destroy AdmaDestroy, defaults
// AdmaDefaults, 0x30 bytes of settings, and +0x54 = 0x1EB2C. v0 is left as
// LowestSetBit's result.
#include "rwa.h"
namespace fn_rwa_14BC4_AdmaClassSetup {
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t AdmaInit = 0x14EA8, AdmaDestroy = 0x153E0, AdmaSuspend = 0x15510, AdmaDefaults = 0x1576C;
static constexpr uint32_t s_admaGuid = 0x1DA94, s_admaInfo = 0x1EB2C;

IOP_DECOMP(rwa, 0x14BC4, AdmaClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_admaGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x280);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, AdmaInit));
    st32(c, cls + rwclass::destroy, mod(c, AdmaDestroy));
    st32(c, cls + rwclass::suspend, mod(c, AdmaSuspend));
    st32(c, cls + rwclass::resume, 0);
    st32(c, cls + rwclass::defaults, mod(c, AdmaDefaults));
    st16(c, cls + rwclass::settingsSize, 0x30);
    st32(c, cls + 0x54, mod(c, s_admaInfo));
}
} // namespace fn_rwa_14BC4_AdmaClassSetup

// ===== 14EA8_AdmaInit (was 14EA8_AdmaInit.cpp) =====
// rwa 0x14EA8 Object *AdmaInit(Object *o, parent, const AdmaSettings *s, a3, arg4): the AutoDMA stream output's
// init. The play state (PlayerInit) first, then the state at p = o + 0x40: a binding of the player port (GUID
// 0x1DAEC) to o's class at +0x30; counts and sizes from s (entries s[0xC], the format s[0x1C]: channels and bytes
// per block, the allocator s[0x20] { alloc, free, param }, s[0x24], s[0x28]); a 16-byte-per-channel buffer and a
// word table (s[0xC] words, cleared), both from the allocator (a failure frees what was got and returns 0). Then it
// asks the EE side which core to use (fn_10EA0 command 0x24, then 0x25 to core 0 when s[0x2C] & 2 and to core 1
// when s[0x2C] & 1, sleeping until each answer; p[0x40] = the core), clears the buffer, sets the rate (0xBB80) and
// makes the two buffer rings (slots 3/4 on core 0, 5/6 on core 1, 0x200 bytes each, 2 blocks); the second ring's
// filler is fn_15D4C. Finally the core's input volume is set to full (BVOLL / BVOLR 0x7FFF) and its MMIX gets the
// sound data input bits (0xC0, 0x30 cleared) with interrupts held off, and the pass starts (PlayerFinished).
// Returns o, or 0.
#include "rwa.h"
#include <initializer_list>
namespace fn_rwa_14EA8_AdmaInit {
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t EeRequest = 0x10EA0, AdmaSetRate = 0x157D4, BufferRingInit = 0xE028, AdmaFill = 0x15D4C;
static constexpr uint32_t s_playerPortGuid = 0x1DAEC;

IOP_DECOMP(rwa, 0x14EA8, AdmaInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    const uint32_t fr = frame(c, 0x38);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_playerPortGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), 0, 0));
    for (uint32_t off : {0x34u, 0x3Cu, 0x40u, 0x44u, 0x48u, 0x4Cu, 0x50u, 0x54u, 0x58u, 0x84u, 0x88u, 0x8Cu, 0x90u,
                         0x94u, 0xA4u, 0xA0u, 0x9Cu, 0x98u, 0xACu, 0xB0u, 0xB4u, 0xB8u, 0xBCu, 0x248u, 0xC0u, 0xC4u,
                         0xC8u})
        st32(c, p + off, 0);
    st32(c, p + 0xA8, 3);
    st32(c, p + 0x38, 0xBB80);
    st32(c, p + 0xCC, 0);
    st32(c, p + 0x84, ld32(c, s + 0xC));
    st32(c, p + 0x88, ld8(c, ld32(c, ld32(c, s + 0x1C) + 0x14) + wfmt::channels));
    st32(c, p + 0x8C, ld32(c, ld32(c, s + 0x1C) + 0x20));
    st32(c, p + 0x34, ld32(c, s + 0x20));
    st32(c, p + 0xBC, ld32(c, ld32(c, s + 0x1C) + 0x14));
    st32(c, p + 0x24C, ld32(c, s + 0x24));
    st32(c, p + 0x250, ld32(c, s + 0x28));
    st32(c, p + 0x90, divu(ld32(c, p + 0x8C), ld32(c, p + 0x88)));
    st32(c, p + 0xC4, ld32(c, p + 0x8C) >> 9);
    st32(c, p + 0xC4, divu(ld32(c, p + 0xC4), ld32(c, p + 0x88)));
    st32(c, p + 0xA4, 2);
    st32(c, p + 0xA0, 0);
    st32(c, p + 0x9C, 3);
    st32(c, p + 0x98, 0);

    // the buffers, from the allocator { alloc(size, param), free(ptr, param), param }
    uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x3C, call(c, c.v0, ld32(c, p + 0x88) << 4, ld32(c, alloc + 8)));
    if (ld32(c, p + 0x3C) == 0)
    {
        ret(c, 0);
        return;
    }
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x94, call(c, c.v0, ld32(c, p + 0x84) << 2, ld32(c, alloc + 8)));
    auto dropBuffer = [&]() {
        const uint32_t a = ld32(c, p + 0x34);
        c.v0 = ld32(c, a + 4);
        call(c, c.v0, ld32(c, p + 0x3C), ld32(c, a + 8));
        st32(c, p + 0x3C, 0);
        ret(c, 0);
    };
    if (ld32(c, p + 0x94) == 0)
    {
        dropBuffer();
        return;
    }
    for (uint32_t i = 0; i < ld32(c, p + 0x84); ++i)
        st32(c, ld32(c, p + 0x94) + i * 4, 0);

    // which core: ask the EE side and sleep until it answers
    st32(c, p + 0x44, 0);
    st32(c, p + 0x48, p + 0x44);
    st32(c, p + 0x4C, call(c, mod(c, stub::GetThreadId)));
    st32(c, p + 0x50, ld8(c, ld32(c, ld32(c, s + 0x1C) + 0x14) + wfmt::channels));
    st32(c, p + 0x58, 0);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x24, 0, 0, ld32(c, p + 0x48), 0);
    call(c, mod(c, stub::SleepThread));
    st32(c, p + 0x54, 0xC);
    if (ld32(c, s + 0x2C) & 2)
    {
        call(c, mod(c, EeRequest), ld32(c, p + 0x44), ld32(c, p + 0x48), 0x40, 0x25, 0, 0, 0, 0);
        call(c, mod(c, stub::SleepThread));
        if (ld32(c, p + 0x54) == ld32(c, p + 0x58))
            st32(c, p + 0x40, 1);
    }
    if (ld32(c, p + 0x54) != ld32(c, p + 0x58) && (ld32(c, s + 0x2C) & 1))
    {
        st32(c, p + 0x54, 3);
        call(c, mod(c, EeRequest), ld32(c, p + 0x44), ld32(c, p + 0x48), 0x40, 0x25, 0, 0, 0, 0);
        call(c, mod(c, stub::SleepThread));
        if (ld32(c, p + 0x54) == ld32(c, p + 0x58))
            st32(c, p + 0x40, 0);
    }
    if (ld32(c, p + 0x54) != ld32(c, p + 0x58))
    {
        dropBuffer();
        return;
    }

    call(c, mod(c, stub::memset), ld32(c, p + 0x3C), 0, ld32(c, p + 0x88) << 4);
    call(c, mod(c, AdmaSetRate), o, 0xBB80);
    const bool core1 = ld32(c, p + 0x40) != 0;
    call(c, mod(c, BufferRingInit), p + 0xD0, core1 ? 5 : 3, 0x200, 0x200, 2, p + 0x168);
    call(c, mod(c, BufferRingInit), p + 0x11C, core1 ? 6 : 4, 0x200, 0x200, 2, p + 0x1D8);
    st32(c, p + 0x124, 2);
    st32(c, p + 0x128, mod(c, AdmaFill));
    st32(c, p + 0x12C, p);
    st32(c, p + 0xC0, ld32(c, p + 0x178));
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0xF80) & 0xFFFF, 0x7FFF);  // BVOLL
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0x1080) & 0xFFFF, 0x7FFF); // BVOLR
    const uint32_t state = fr + 0x34;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    const uint32_t mmix = call(c, mod(c, stub::sceSdGetParam), (ld32(c, p + 0x40) | 0x800) & 0xFFFF);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0x800) & 0xFFFF, ((mmix & 0xFFCF) | 0xC0) & 0xFFFF);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    call(c, mod(c, PlayerFinished), o);
    ret(c, o);
}
} // namespace fn_rwa_14EA8_AdmaInit

// ===== 153E0_AdmaDestroy (was 153E0_AdmaDestroy.cpp) =====
// rwa 0x153E0 AdmaDestroy(Object *o, a1, a2): the AutoDMA stream output's destroy: the core's input volume to 0
// (BVOLL / BVOLR), fn_15C88 when p[0x248] & 0x80, both buffer slots cleared (SpuSlotClear core * 2 + 3 and + 4),
// AdmaFlush(o, 1), the word table and the buffer given back to the allocator, the EE told (EeRequest command 0x28,
// sleeping until it answers), and the binding released (PlayerReleaseBinding(o, a1, a2), whose result it returns).
#include "rwa.h"
namespace fn_rwa_153E0_AdmaDestroy {
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0, SpuSlotClear = 0xE508, AdmaFlush = 0x159F0, fn_15C88 = 0x15C88;
static constexpr uint32_t PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x153E0, AdmaDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x38);
    const uint32_t p = o + 0x40;
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0xF80) & 0xFFFF, 0);
    call(c, mod(c, stub::sceSdSetParam), (ld32(c, p + 0x40) | 0x1080) & 0xFFFF, 0);
    if (ld32(c, p + 0x248) & 0x80)
        call(c, mod(c, fn_15C88), o);
    call(c, mod(c, SpuSlotClear), ld32(c, p + 0x40) * 2 + 3);
    call(c, mod(c, SpuSlotClear), ld32(c, p + 0x40) * 2 + 4);
    call(c, mod(c, AdmaFlush), o, 1);
    uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x94), ld32(c, alloc + 8));
    alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x3C), ld32(c, alloc + 8));
    call(c, mod(c, EeRequest), ld32(c, p + 0x44), ld32(c, p + 0x48), 0x40, 0x28, 0, 0, 0, 0);
    call(c, mod(c, stub::SleepThread));
    call(c, mod(c, PlayerReleaseBinding), o, a1, a2);
}
} // namespace fn_rwa_153E0_AdmaDestroy

// ===== 15510_AdmaUpdate (was 15510_AdmaUpdate.cpp) =====
// rwa 0x15510 Object *AdmaUpdate(Object *o): the AutoDMA stream output's per-update step (the class's suspend
// slot), by its mode (o[0x60]) and play state (o[0x68], also copied to o[0xE8]):
//   mode 1: state 7 -> 8; state 8: fn_15CC8, AdmaFlush(o, 1) unless p[0x248] & 0x30, and when p[0x248] & 0x40
//           PlayerStop and that bit cleared.
//   mode 2: state 3: fn_15C38, then fn_15CDC + PlayerStop when it gave non-zero, else state 7; state 5: the same
//           but nothing when it gave 0; state 6: fn_160C4, fn_15C38; state 7: fn_15C38, and when non-zero fn_15CDC
//           and state 6.
//   mode 3: state 4: fn_15CC8, PlayerStop; state 5: fn_15C38; state 7: fn_15C38, and when non-zero state 4.
// Then with p[0x248] & 0x100 in mode 2 the state becomes 7. Returns o.
#include "rwa.h"
namespace fn_rwa_15510_AdmaUpdate {
using namespace rwa;

static constexpr uint32_t PlayerStop = 0x9968, AdmaFlush = 0x159F0;
static constexpr uint32_t fn_15C38 = 0x15C38, fn_15CC8 = 0x15CC8, fn_15CDC = 0x15CDC, fn_160C4 = 0x160C4;

IOP_DECOMP(rwa, 0x15510, AdmaUpdate)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x20);
    const uint32_t p = o + 0x40;
    const uint32_t mode = ld32(c, o + 0x60), state = ld32(c, o + 0x68);
    st32(c, o + 0xE8, state);
    if (mode == 3)
    {
        if (state == 4)
        {
            call(c, mod(c, fn_15CC8), o);
            call(c, mod(c, PlayerStop), o);
        }
        else if (state == 5)
            call(c, mod(c, fn_15C38), o);
        else if (state == 7)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
                st32(c, o + 0x68, 4);
        }
    }
    else if (mode == 2)
    {
        if (state == 3)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
            {
                call(c, mod(c, fn_15CDC), o);
                call(c, mod(c, PlayerStop), o);
            }
            else
                st32(c, o + 0x68, 7);
        }
        else if (state == 5)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
            {
                call(c, mod(c, fn_15CDC), o);
                call(c, mod(c, PlayerStop), o);
            }
        }
        else if (state == 6)
        {
            call(c, mod(c, fn_160C4), o);
            call(c, mod(c, fn_15C38), o);
        }
        else if (state == 7)
        {
            if (call(c, mod(c, fn_15C38), o) != 0)
            {
                call(c, mod(c, fn_15CDC), o);
                st32(c, o + 0x68, 6);
            }
        }
    }
    else if (mode == 1)
    {
        if (state == 7)
            st32(c, o + 0x68, 8);
        else if (state == 8)
        {
            call(c, mod(c, fn_15CC8), o);
            if ((ld32(c, p + 0x248) & 0x30) == 0)
                call(c, mod(c, AdmaFlush), o, 1);
            if (ld32(c, p + 0x248) & 0x40)
            {
                call(c, mod(c, PlayerStop), o);
                st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x40u);
            }
        }
    }
    if ((ld32(c, p + 0x248) & 0x100) && ld32(c, o + 0x60) == 2)
        st32(c, o + 0x68, 7);
    ret(c, o);
}
} // namespace fn_rwa_15510_AdmaUpdate

// ===== 1576C_AdmaDefaults (was 1576C_AdmaDefaults.cpp) =====
// rwa 0x1576C void *AdmaDefaults(a0, AdmaSettings *s): the default settings: no format (+0x1C), the allocator
// 0x1E0A0 (+0x20), +0x24 / +0x28 = 0, both cores allowed (+0x2C = 3), the player defaults (PlayerDefaults), then
// +4 = 0, +0 = 1 and 4 entries (+0xC). Returns a0.
#include "rwa.h"
namespace fn_rwa_1576C_AdmaDefaults {
using namespace rwa;

static constexpr uint32_t PlayerDefaults = 0x99F4, s_defaultAllocator = 0x1E0A0;

IOP_DECOMP(rwa, 0x1576C, AdmaDefaults)
{
    const uint32_t a0 = arg(c, 0), s = arg(c, 1);
    frame(c, 0x20);
    st32(c, s + 0x1C, 0);
    st32(c, s + 0x20, mod(c, s_defaultAllocator));
    st32(c, s + 0x24, 0);
    st32(c, s + 0x28, 0);
    st32(c, s + 0x2C, 3);
    call(c, mod(c, PlayerDefaults), a0, s);
    st32(c, s + 4, 0);
    st32(c, s + 0, 1);
    st32(c, s + 0xC, 4);
    ret(c, a0);
}
} // namespace fn_rwa_1576C_AdmaDefaults

// ===== 157D4_AdmaSetRate (was 157D4_AdmaSetRate.cpp) =====
// rwa 0x157D4 AdmaSetRate(Object *o, rate): does nothing (jr ra); v0 untouched.
#include "rwa.h"
namespace fn_rwa_157D4_AdmaSetRate {
using namespace rwa;

IOP_DECOMP(rwa, 0x157D4, AdmaSetRate)
{
}
} // namespace fn_rwa_157D4_AdmaSetRate

// ===== 157DC_AdmaSetChannelVolume (was 157DC_AdmaSetChannelVolume.cpp) =====
// rwa 0x157DC AdmaSetChannelVolume(Object *o, const int v[3]): stores v[2] as entry v[1] of channel v[0] in the
// volume table o[0x7C] (4 words per channel), then sets the core's input volume for that side (odd channel: BVOLR,
// even: BVOLL) to the channel's dry level (entry v[1] & 1) or, with none, its wet level (entry + 2), as
// level / 512 - 1 (0 stays 0), and its MMIX sound data input bits (odd: dry 0x40 / wet 0x10, even: 0x80 / 0x20)
// from which of the two levels are set. v0 is the last sceSdSetParam's result.
#include "rwa.h"
namespace fn_rwa_157DC_AdmaSetChannelVolume {
using namespace rwa;

IOP_DECOMP(rwa, 0x157DC, AdmaSetChannelVolume)
{
    const uint32_t o = arg(c, 0), v = arg(c, 1);
    frame(c, 0x30);
    const uint32_t channel = ld32(c, v + 0), entry = ld32(c, v + 4), value = ld32(c, v + 8);
    st32(c, ld32(c, o + 0x7C) + (channel * 4 + entry) * 4, value);
    const uint32_t at = ld32(c, o + 0x7C) + (channel * 4 + (entry & 1)) * 4;
    const uint32_t dry = ld32(c, at), wet = ld32(c, at + 8);
    const bool hasDry = dry != 0, hasWet = wet != 0;
    const uint32_t level = hasDry ? dry : wet;
    uint32_t volume = level >> 9;
    if (volume != 0)
        volume -= 1;
    const uint32_t core = ld32(c, o + 0x40 + 0x40);
    const uint32_t mmixParam = core | 0x800;
    uint32_t mmix = call(c, mod(c, stub::sceSdGetParam), mmixParam & 0xFFFF) & 0xFFFF;
    if (channel & 1)
    {
        mmix = (mmix & 0xFFAF) | (hasWet ? 0x10 : 0) | (hasDry ? 0x40 : 0);
        call(c, mod(c, stub::sceSdSetParam), (core | 0x1080) & 0xFFFF, volume & 0xFFFF);
    }
    else
    {
        mmix = (mmix & 0xFF5F) | (hasWet ? 0x20 : 0) | (hasDry ? 0x80 : 0);
        call(c, mod(c, stub::sceSdSetParam), (core | 0xF80) & 0xFFFF, volume & 0xFFFF);
    }
    call(c, mod(c, stub::sceSdSetParam), mmixParam & 0xFFFF, mmix);
}
} // namespace fn_rwa_157DC_AdmaSetChannelVolume

// ===== 159F0_AdmaFlush (was 159F0_AdmaFlush.cpp) =====
// rwa 0x159F0 AdmaFlush(Object *o, int all): with all non-zero, marks the stream flushing (p[0x248] |= 0x10) and
// finishes every queued request in the word table p[0x94] from the read index p[0xB4] on (wrapping at p[0x84]):
// with interrupts held off each request r gets its done callback (r->cb = r[0x10]: cb[0](r), argument cb[1] in
// a1), then its slot is cleared; then the counters 0xC8, 0xB8, 0xAC, 0xB0 and the index are zeroed. With all = 0
// it does nothing.
#include "rwa.h"
namespace fn_rwa_159F0_AdmaFlush {
using namespace rwa;

IOP_DECOMP(rwa, 0x159F0, AdmaFlush)
{
    const uint32_t o = arg(c, 0), all = arg(c, 1);
    const uint32_t fr = frame(c, 0x20);
    const uint32_t p = o + 0x40;
    if (all == 0)
        return;
    st32(c, p + 0x248, ld32(c, p + 0x248) | 0x10);
    const uint32_t state = fr + 0x1C;
    while (ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4) != 0)
    {
        call(c, mod(c, stub::CpuSuspendIntr), state);
        const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
        st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4, 0);
        st32(c, p + 0xB4, ld32(c, p + 0xB4) + 1);
        if (ld32(c, p + 0xB4) == ld32(c, p + 0x84))
            st32(c, p + 0xB4, 0);
    }
    st32(c, p + 0xC8, 0);
    st32(c, p + 0xB8, 0);
    st32(c, p + 0xAC, 0);
    st32(c, p + 0xB0, 0);
    st32(c, p + 0xB4, 0);
}
} // namespace fn_rwa_159F0_AdmaFlush

// ===== 15AE0_ReturnSelf_15AE0 (was 15AE0_ReturnSelf_15AE0.cpp) =====
// rwa 0x15AE0 Object *ReturnSelf_15AE0(Object *o): returns o (an AutoDMA port entry that does nothing).
#include "rwa.h"
namespace fn_rwa_15AE0_ReturnSelf_15AE0 {
using namespace rwa;

IOP_DECOMP(rwa, 0x15AE0, ReturnSelf_15AE0)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_15AE0_ReturnSelf_15AE0

// ===== 15AE8_AdmaWord78Getter (was 15AE8_AdmaWord78Getter.cpp) =====
// rwa 0x15AE8 Object *AdmaWord78Getter(Object *o, index, uint32_t *out): *out = o[0x78]. Returns o.
#include "rwa.h"
namespace fn_rwa_15AE8_AdmaWord78Getter {
using namespace rwa;

IOP_DECOMP(rwa, 0x15AE8, AdmaWord78Getter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, ld32(c, o + 0x78));
    ret(c, o);
}
} // namespace fn_rwa_15AE8_AdmaWord78Getter

// ===== 15AF8_AdmaVolumeSetter (was 15AF8_AdmaVolumeSetter.cpp) =====
// rwa 0x15AF8 Object *AdmaVolumeSetter(Object *o, index, const int v[3]): AdmaSetChannelVolume(o, v). Returns o.
#include "rwa.h"
namespace fn_rwa_15AF8_AdmaVolumeSetter {
using namespace rwa;

static constexpr uint32_t AdmaSetChannelVolume = 0x157DC;

IOP_DECOMP(rwa, 0x15AF8, AdmaVolumeSetter)
{
    const uint32_t o = arg(c, 0), v = arg(c, 2);
    frame(c, 0x18);
    call(c, mod(c, AdmaSetChannelVolume), o, v);
    ret(c, o);
}
} // namespace fn_rwa_15AF8_AdmaVolumeSetter

// ===== 15B24_AdmaQueueGetter (was 15B24_AdmaQueueGetter.cpp) =====
// rwa 0x15B24 Object *AdmaQueueGetter(Object *o, index, uint32_t *out): *out = o + 0xD8. Returns o.
#include "rwa.h"
namespace fn_rwa_15B24_AdmaQueueGetter {
using namespace rwa;

IOP_DECOMP(rwa, 0x15B24, AdmaQueueGetter)
{
    const uint32_t o = arg(c, 0), out = arg(c, 2);
    st32(c, out, o + 0xD8);
    ret(c, o);
}
} // namespace fn_rwa_15B24_AdmaQueueGetter

// ===== 15B34_AdmaFlushSetter (was 15B34_AdmaFlushSetter.cpp) =====
// rwa 0x15B34 Object *AdmaFlushSetter(Object *o, index, const int *value): the "flush" input: when *value is
// non-zero, the same as AdmaFlush(o, 1) written out again (every queued request finished from the read index on,
// then the counters zeroed). Returns o.
#include "rwa.h"
namespace fn_rwa_15B34_AdmaFlushSetter {
using namespace rwa;

IOP_DECOMP(rwa, 0x15B34, AdmaFlushSetter)
{
    const uint32_t o = arg(c, 0), value = arg(c, 2);
    const uint32_t fr = frame(c, 0x28);
    const uint32_t p = o + 0x40;
    if (ld32(c, value) != 0)
    {
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x10);
        const uint32_t state = fr + 0x24;
        while (ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4) != 0)
        {
            call(c, mod(c, stub::CpuSuspendIntr), state);
            const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4);
            const uint32_t cb = ld32(c, r + 0x10);
            c.v0 = ld32(c, cb + 0);
            call(c, c.v0, r, ld32(c, cb + 4));
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
            st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4, 0);
            st32(c, p + 0xB4, ld32(c, p + 0xB4) + 1);
            if (ld32(c, p + 0xB4) == ld32(c, p + 0x84))
                st32(c, p + 0xB4, 0);
        }
        st32(c, p + 0xC8, 0);
        st32(c, p + 0xB8, 0);
        st32(c, p + 0xAC, 0);
        st32(c, p + 0xB0, 0);
        st32(c, p + 0xB4, 0);
    }
    ret(c, o);
}
} // namespace fn_rwa_15B34_AdmaFlushSetter

// ===== 15C38_AdmaTopUp (was 15C38_AdmaTopUp.cpp) =====
// rwa 0x15C38 int AdmaTopUp(Object *o): queues one more request (AdmaQueueRequest) while fewer than p[0x84] - 1 are
// queued; returns 1 when p[0x84] - 1 are queued (after it), else 0.
#include "rwa.h"
namespace fn_rwa_15C38_AdmaTopUp {
using namespace rwa;

static constexpr uint32_t AdmaQueueRequest = 0x1601C;

IOP_DECOMP(rwa, 0x15C38, AdmaTopUp)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    const uint32_t p = o + 0x40;
    if (ld32(c, p + 0xB8) < ld32(c, p + 0x84) - 1)
        call(c, mod(c, AdmaQueueRequest), o);
    ret(c, ld32(c, p + 0xB8) == ld32(c, p + 0x84) - 1 ? 1 : 0);
}
} // namespace fn_rwa_15C38_AdmaTopUp

// ===== 15C88_AdmaStopRings (was 15C88_AdmaStopRings.cpp) =====
// rwa 0x15C88 AdmaStopRings(Object *o): stops both buffer rings (BufferRingStop) and clears p[0x248] bit 0x80.
// v0 is the second BufferRingStop's result.
#include "rwa.h"
namespace fn_rwa_15C88_AdmaStopRings {
using namespace rwa;

static constexpr uint32_t BufferRingStop = 0xE3D8;

IOP_DECOMP(rwa, 0x15C88, AdmaStopRings)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    const uint32_t p = o + 0x40;
    call(c, mod(c, BufferRingStop), p + 0xD0);
    call(c, mod(c, BufferRingStop), p + 0x11C);
    st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x80u);
}
} // namespace fn_rwa_15C88_AdmaStopRings

// ===== 15CC8_AdmaHold (was 15CC8_AdmaHold.cpp) =====
// rwa 0x15CC8 AdmaHold(Object *o): sets p[0x248] bit 0x200 (the stream is held). v0 untouched.
#include "rwa.h"
namespace fn_rwa_15CC8_AdmaHold {
using namespace rwa;

IOP_DECOMP(rwa, 0x15CC8, AdmaHold)
{
    const uint32_t o = arg(c, 0);
    st32(c, o + 0x288, ld32(c, o + 0x288) | 0x200);
}
} // namespace fn_rwa_15CC8_AdmaHold

// ===== 15CDC_AdmaRelease (was 15CDC_AdmaRelease.cpp) =====
// rwa 0x15CDC AdmaRelease(Object *o): clears the hold bit (p[0x248] 0x200); when the rings aren't running yet
// (bit 0x80 clear) it marks them running and starts both (BufferRingStart) with interrupts held off. v0: the flags
// with 0x80 set, then CpuResumeIntr's result; untouched when they were already running.
#include "rwa.h"
namespace fn_rwa_15CDC_AdmaRelease {
using namespace rwa;

static constexpr uint32_t BufferRingStart = 0xE304;

IOP_DECOMP(rwa, 0x15CDC, AdmaRelease)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x20);
    const uint32_t p = o + 0x40;
    st32(c, o + 0x288, ld32(c, o + 0x288) & ~0x200u);
    const uint32_t flags = ld32(c, o + 0x288);
    if (flags & 0x80)
        return;
    c.v0 = flags | 0x80;
    st32(c, p + 0x248, flags | 0x80);
    const uint32_t state = fr + 0x1C;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    call(c, mod(c, BufferRingStart), p + 0xD0);
    call(c, mod(c, BufferRingStart), p + 0x11C);
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
}
} // namespace fn_rwa_15CDC_AdmaRelease

// ===== 15D4C_AdmaFill (was 15D4C_AdmaFill.cpp) =====
// rwa 0x15D4C AdmaFill(ring, a1, Adma *p): the second ring's filler: picks the next 0x200-byte half of each
// channel to send. From the flags at p[0x248] (0x200 held, 0x100 run dry (set here when no request is queued:
// read index p[0xB0] == write index p[0xAC], with 0x200), 0x20 -> 0x40, 0x10 -> 0x20, 2 -> cleared, 1 -> 2, and
// 0x80 not set) it decides whether to send from the current request, the silent buffer p[0xC0], or nothing.
// From a request r (p[0x94][p[0xB0]]): left = r[4] + p[0xC8] * 0x200, right = left + p[0x8C] / 2; the first piece
// copies r's 16-byte header to p + 0x98, the others add 0x100 to p[0xA0]; after p[0xC4] pieces the next request.
// Then both rings get their piece (BufferRingSubmit). v0 is the last call's result.
#include "rwa.h"
namespace fn_rwa_15D4C_AdmaFill {
using namespace rwa;

static constexpr uint32_t BufferRingSubmit = 0xE5B8;

IOP_DECOMP(rwa, 0x15D4C, AdmaFill)
{
    const uint32_t p = arg(c, 2);
    frame(c, 0x30);
    uint32_t left = 0, right = 0;
    bool fromRequest = true, advance = true, submit = true, silence = false;
    auto none = [&](bool send) { silence = true; fromRequest = false; advance = false; submit = send; };

    if (ld32(c, p + 0xB0) == ld32(c, p + 0xAC))
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x300);
    else
        st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x100u);
    uint32_t f = ld32(c, p + 0x248);
    if (f & 0x200)
        none(true);
    if (f & 0x100)
        none(true);
    if (f & 0x20)
    {
        none(true);
        st32(c, p + 0x248, ld32(c, p + 0x248) & ~0x20u);
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x40);
    }
    f = ld32(c, p + 0x248);
    if (f & 0x10)
    {
        st32(c, p + 0x248, f & ~0x10u);
        none(true);
        st32(c, p + 0x248, ld32(c, p + 0x248) | 0x20);
    }
    f = ld32(c, p + 0x248);
    if (f & 2)
    {
        st32(c, p + 0x248, f & ~2u);
        none(false);
    }
    f = ld32(c, p + 0x248);
    if (f & 1)
    {
        st32(c, p + 0x248, f & ~1u);
        none(true);
        st32(c, p + 0x248, ld32(c, p + 0x248) | 2);
    }
    if ((ld32(c, p + 0x248) & 0x80) == 0)
        none(false);

    if (fromRequest)
    {
        const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB0) * 4);
        const uint32_t piece = ld32(c, p + 0xC8);
        const uint32_t offset = (piece << 10) >> 1;
        const uint32_t data = ld32(c, r + 4);
        right = data + (ld32(c, p + 0x8C) >> 1) + offset;
        left = data + offset;
        if (piece == 0)
            call(c, mod(c, stub::memcpy), p + 0x98, ld32(c, r + 0xC), 0x10);
        else
            st32(c, p + 0xA0, ld32(c, p + 0xA0) + 0x100);
        st32(c, p + 0xC8, ld32(c, p + 0xC8) + 1);
        if (ld32(c, p + 0xC8) == ld32(c, p + 0xC4))
        {
            st32(c, p + 0xC8, 0);
            if (advance)
            {
                st32(c, p + 0xB0, ld32(c, p + 0xB0) + 1);
                if (ld32(c, p + 0xB0) == ld32(c, p + 0x84))
                    st32(c, p + 0xB0, 0);
            }
        }
    }
    if (silence)
    {
        left = ld32(c, p + 0xC0);
        right = left;
    }
    if (submit)
    {
        call(c, mod(c, BufferRingSubmit), p + 0xD0, left);
        call(c, mod(c, BufferRingSubmit), p + 0x11C, right);
    }
}
} // namespace fn_rwa_15D4C_AdmaFill

// ===== 1601C_AdmaQueueRequest (was 1601C_AdmaQueueRequest.cpp) =====
// rwa 0x1601C int AdmaQueueRequest(Object *o): asks the source for its next request (CallbackCall on the binding
// at o + 0x50) and stores it at the write index p[0xAC] of the word table; when there was one, the queued count
// p[0xB8] and the write index (wrapping at p[0x84]) go up and it returns 1, else 0.
#include "rwa.h"
namespace fn_rwa_1601C_AdmaQueueRequest {
using namespace rwa;

static constexpr uint32_t CallbackCall = 0x9BF0;

IOP_DECOMP(rwa, 0x1601C, AdmaQueueRequest)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x20);
    const uint32_t p = o + 0x40;
    const uint32_t r = call(c, mod(c, CallbackCall), o + 0x50);
    st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xAC) * 4, r);
    if (ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xAC) * 4) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0xB8, ld32(c, p + 0xB8) + 1);
    st32(c, p + 0xAC, ld32(c, p + 0xAC) + 1);
    if (ld32(c, p + 0xAC) == ld32(c, p + 0x84))
        st32(c, p + 0xAC, 0);
    ret(c, 1);
}
} // namespace fn_rwa_1601C_AdmaQueueRequest

// ===== 160C4_AdmaRetire (was 160C4_AdmaRetire.cpp) =====
// rwa 0x160C4 int AdmaRetire(Object *o): finishes every sent request (read index p[0xB4] up to p[0xB0]): a request
// marked last (r[0] & 8) first switches the player to mode 1 (PlayerSetMode, interrupts held off) and clears
// p[0x248] bit 1; each request gets its done callback (r[0x10]: cb[0](r), cb[1] in a1, interrupts held off), its
// slot is cleared, the index moves on (wrapping at p[0x84]) and the queued count p[0xB8] goes down; once a last
// request was seen, the end callback p[0x24C](o, p[0x250]) runs (when set) after each. Returns 1.
#include "rwa.h"
namespace fn_rwa_160C4_AdmaRetire {
using namespace rwa;

static constexpr uint32_t PlayerSetMode = 0x9A74;

IOP_DECOMP(rwa, 0x160C4, AdmaRetire)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x30);
    const uint32_t p = o + 0x40;
    bool ended = false;
    while (ld32(c, p + 0xB4) != ld32(c, p + 0xB0))
    {
        if (ld32(c, ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4)) & 8)
        {
            call(c, mod(c, stub::CpuSuspendIntr), fr + 0x2C);
            st32(c, fr + 0x28, 1);
            call(c, mod(c, PlayerSetMode), o, 0, fr + 0x28);
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x2C));
            st32(c, p + 0x248, ld32(c, p + 0x248) & ~1u);
            ended = true;
        }
        call(c, mod(c, stub::CpuSuspendIntr), fr + 0x24);
        const uint32_t r = ld32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4);
        const uint32_t cb = ld32(c, r + 0x10);
        c.v0 = ld32(c, cb + 0);
        call(c, c.v0, r, ld32(c, cb + 4));
        call(c, mod(c, stub::CpuResumeIntr), ld32(c, fr + 0x24));
        st32(c, ld32(c, p + 0x94) + ld32(c, p + 0xB4) * 4, 0);
        st32(c, p + 0xB4, ld32(c, p + 0xB4) + 1);
        if (ld32(c, p + 0xB4) == ld32(c, p + 0x84))
            st32(c, p + 0xB4, 0);
        st32(c, p + 0xB8, ld32(c, p + 0xB8) - 1);
        if (ended)
        {
            c.v0 = ld32(c, p + 0x24C);
            if (c.v0 != 0)
                call(c, c.v0, o, ld32(c, p + 0x250));
        }
    }
    ret(c, 1);
}
} // namespace fn_rwa_160C4_AdmaRetire

// ===== 16234_PlayerPortCreate (was 16234_PlayerPortCreate.cpp) =====
// rwa 0x16234 Port *PlayerPortCreate(void): makes the player port in its static space 0x27848 (PortCreate), with
// GUID 0x1DAEC and no name, 5 outputs (0x1EC18) and 4 inputs (0x1EC7C). Returns the port, or 0.
#include "rwa.h"
namespace fn_rwa_16234_PlayerPortCreate {
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;
static constexpr uint32_t g_playerPort = 0x27848, s_playerPortGuid = 0x1DAEC;
static constexpr uint32_t s_playerOutputs = 0x1EC18, s_playerInputs = 0x1EC7C;

IOP_DECOMP(rwa, 0x16234, PlayerPortCreate)
{
    frame(c, 0x20);
    if (call(c, mod(c, PortCreate), mod(c, g_playerPort)) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), mod(c, g_playerPort), mod(c, s_playerPortGuid), 0);
    call(c, mod(c, PortSetEntries), mod(c, g_playerPort), mod(c, s_playerOutputs), 5, mod(c, s_playerInputs), 4);
    ret(c, mod(c, g_playerPort));
}
} // namespace fn_rwa_16234_PlayerPortCreate

// ===== 162B0_Port27870Create (was 162B0_Port27870Create.cpp) =====
// rwa 0x162B0 Port *Port27870Create(void): makes the port in static space 0x27870 (PortCreate), with GUID 0x1DB3C
// and no name, 6 outputs (0x1ECCC) and 9 inputs (0x1ED44). Returns the port, or 0.
#include "rwa.h"
namespace fn_rwa_162B0_Port27870Create {
using namespace rwa;

static constexpr uint32_t PortCreate = 0x7084, IdentitySetGuidName = 0x7044, PortSetEntries = 0x6E80;
static constexpr uint32_t g_port = 0x27870, s_portGuid = 0x1DB3C, s_outputs = 0x1ECCC, s_inputs = 0x1ED44;

IOP_DECOMP(rwa, 0x162B0, Port27870Create)
{
    frame(c, 0x20);
    if (call(c, mod(c, PortCreate), mod(c, g_port)) == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, IdentitySetGuidName), mod(c, g_port), mod(c, s_portGuid), 0);
    call(c, mod(c, PortSetEntries), mod(c, g_port), mod(c, s_outputs), 6, mod(c, s_inputs), 9);
    ret(c, mod(c, g_port));
}
} // namespace fn_rwa_162B0_Port27870Create

// ===== 1632C_EeRequest37 (was 1632C_EeRequest37.cpp) =====
// rwa 0x1632C EeRequest37(a0, a1, a2): sends the EE command 0x37 (EeRequest(0, 0, 0, 0x37, 0, a2, a1, a0 + 0xB0))
// and returns its result.
#include "rwa.h"
namespace fn_rwa_1632C_EeRequest37 {
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0;

IOP_DECOMP(rwa, 0x1632C, EeRequest37)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x37, 0, a2, a1, a0 + 0xB0);
}
} // namespace fn_rwa_1632C_EeRequest37

// ===== 1636C_EeRequest39 (was 1636C_EeRequest39.cpp) =====
// rwa 0x1636C EeRequest39(a0, a1, a2): g_27898 = a1, then the EE command 0x39 (EeRequest(0, 0, 0, 0x39, 0, a2, a0,
// 0x2799C)); returns its result.
#include "rwa.h"
namespace fn_rwa_1636C_EeRequest39 {
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0, g_27898 = 0x27898, g_2799C = 0x2799C;

IOP_DECOMP(rwa, 0x1636C, EeRequest39)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    st32(c, mod(c, g_27898), a1);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x39, 0, a2, a0, mod(c, g_2799C));
}
} // namespace fn_rwa_1636C_EeRequest39

// ===== 163B8_EeRequest3B (was 163B8_EeRequest3B.cpp) =====
// rwa 0x163B8 EeRequest3B(a0, a1, a2): g_2789C = a1, then the EE command 0x3B (EeRequest(0, 0, 0, 0x3B, 0, a2, a0,
// 0x2791C)); returns its result.
#include "rwa.h"
namespace fn_rwa_163B8_EeRequest3B {
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0, g_2789C = 0x2789C, g_2791C = 0x2791C;

IOP_DECOMP(rwa, 0x163B8, EeRequest3B)
{
    const uint32_t a0 = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    st32(c, mod(c, g_2789C), a1);
    call(c, mod(c, EeRequest), 0, 0, 0, 0x3B, 0, a2, a0, mod(c, g_2791C));
}
} // namespace fn_rwa_163B8_EeRequest3B

// ===== 16404_EeFormatQuery (was 16404_EeFormatQuery.cpp) =====
// rwa 0x16404 EeFormatQuery(a0): answers an EE question about a player's output (the request block g_eeQuery
// 0x2799C: +0 -> the object pointer, +4 the question, +8.. the answer words) and sends the block back (EeRequest
// command 0x3D, 0xC0 bytes, to g_27898, with a0). The object o is (*block[0])[0x44]; its output binding is
// BindingGetOutput(o, o[0x70], 2):
//   1: g_279A4 = binding[0xC];
//   2: the format: entry index by the stage at g_27A24 (3: g_279A4 as it is, 2: fn_12E0(o + 0x74, &g_279A4),
//      1: fn_1374(o + 0x74, &g_279A4), others: s3 as the caller left it (the kit enters with 0)); with a usable entry
//      the answer is the item table (g_27A28), bytes per channel block (g_27A2C = entry's first word / the format's
//      block samples * its block bytes / channels (1 for a packed format)), the sample rate (g_27A30), stage 3;
//      otherwise those and the stage are cleared;
//   3: g_279A8 = the channel count of format g_279A4 (1 when packed, 0 when there is no such format);
//   4: copies g_279A4..g_279AC to the object's +0x90..+0x98.
// Returns EeRequest's result.
#include "rwa.h"
namespace fn_rwa_16404_EeFormatQuery {
using namespace rwa;

static constexpr uint32_t BindingGetOutput = 0x9C54, EeRequest = 0x10EA0, fn_12E0 = 0x12E0, fn_1374 = 0x1374;
static constexpr uint32_t g_27898 = 0x27898, g_eeQuery = 0x2799C, g_question = 0x279A0;
static constexpr uint32_t g_answer0 = 0x279A4, g_answer1 = 0x279A8, g_answer2 = 0x279AC;
static constexpr uint32_t g_stage = 0x27A24, g_items = 0x27A28, g_blockBytes = 0x27A2C, g_rate = 0x27A30;

// a WaveFormat's channel count, 1 when its flags say packed (bit 4)
static uint32_t Channels(Ctx &c, uint32_t w)
{
    return (ld8(c, w + 0x18) & 4) ? 1 : ld8(c, w + wfmt::channels);
}

IOP_DECOMP(rwa, 0x16404, EeFormatQuery)
{
    const uint32_t a0 = arg(c, 0);
    frame(c, 0x38);
    const uint32_t q = ld32(c, ld32(c, mod(c, g_eeQuery))) + 0x30;
    const uint32_t question = ld32(c, mod(c, g_question));
    if (question == 3)
    {
        const uint32_t o = ld32(c, q + 0x14);
        const uint32_t b = call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 2);
        const uint32_t i = ld32(c, mod(c, g_answer0));
        uint32_t f = 0;
        if (i < ld32(c, b + 0x14))
            f = ld32(c, b + 0x18) + i * 40;
        st32(c, mod(c, g_answer1), f != 0 ? Channels(c, ld32(c, f + 0x14)) : 0);
    }
    else if (question == 2)
    {
        const uint32_t o = ld32(c, q + 0x14);
        bool ok = true;
        const uint32_t b = call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 2);
        if (b == 0)
            ok = false;
        else
        {
            uint32_t index = 0; // s3: the caller's when the stage is none of 1-3
            const uint32_t stage = ld32(c, mod(c, g_stage));
            if (stage == 3)
                index = ld32(c, mod(c, g_answer0));
            else if (stage == 2)
                index = call(c, mod(c, fn_12E0), o + 0x74, mod(c, g_answer0));
            else if (stage == 1)
                index = call(c, mod(c, fn_1374), o + 0x74, mod(c, g_answer0));
            const uint32_t e = ld32(c, b + 0x10) + index * 32;
            if (index == 0xFFFFFFFFu || e == 0 || ld32(c, b + 0x14) == 0)
                ok = false;
            else
            {
                st32(c, mod(c, g_items), ld32(c, b + 0x14));
                const uint32_t fmt = ld32(c, b + 0x18);
                const uint32_t samples = divu(ld32(c, ld32(c, e + 0xC)), ld16(c, fmt + 0x1A));
                const uint32_t bytes = ld32(c, fmt + 0xC) * samples;
                st32(c, mod(c, g_blockBytes), divu(bytes, Channels(c, ld32(c, fmt + 0x14))));
                st32(c, mod(c, g_rate), ld32(c, ld32(c, ld32(c, b + 0x18) + 0x14)));
                st32(c, mod(c, g_stage), 3);
                st32(c, mod(c, g_answer0), index);
            }
        }
        if (!ok)
        {
            st32(c, mod(c, g_items), 0);
            st32(c, mod(c, g_blockBytes), 0);
            st32(c, mod(c, g_stage), 0);
        }
    }
    else if (question == 1)
    {
        const uint32_t o = ld32(c, q + 0x14);
        const uint32_t b = call(c, mod(c, BindingGetOutput), o, ld32(c, o + 0x70), 2);
        st32(c, mod(c, g_answer0), ld32(c, b + 0xC));
    }
    else if (question == 4)
    {
        st32(c, q + 0x60, ld32(c, mod(c, g_answer0)));
        st32(c, q + 0x64, ld32(c, mod(c, g_answer1)));
        st32(c, q + 0x68, ld32(c, mod(c, g_answer2)));
    }
    call(c, mod(c, EeRequest), ld32(c, mod(c, g_27898)), mod(c, g_eeQuery), 0xC0, 0x3D, 0, a0, 0, 0);
}
} // namespace fn_rwa_16404_EeFormatQuery

// ===== 16738_EeSettingsExchange (was 16738_EeSettingsExchange.cpp) =====
// rwa 0x16738 int EeSettingsExchange(const Guid **cls, Object *o, Settings *s): when o[0x90] is set and the
// class is one of the two with an EE side (GUID 0x1DA44 or 0x1DA94), sends the EE a settings record for a new
// object (command 0x3E, 0x80 bytes, block 0x2791C: kind 5, the class GUID, o's +0x90 and +0x98 words and the first
// settings word at s + 0x2C) and sleeps until it answers, then copies the answered word back. Returns 0.
#include "rwa.h"
namespace fn_rwa_16738_EeSettingsExchange {
using namespace rwa;

static constexpr uint32_t GuidCompare = 0x7F9C, EeRequest = 0x10EA0;
static constexpr uint32_t s_guid1DA44 = 0x1DA44, s_guid1DA94 = 0x1DA94;
static constexpr uint32_t g_2789C = 0x2789C, g_block = 0x2791C;

IOP_DECOMP(rwa, 0x16738, EeSettingsExchange)
{
    const uint32_t cls = arg(c, 0), o = arg(c, 1), s = arg(c, 2);
    frame(c, 0x38);
    const uint32_t q = o + 0x30;
    if (ld32(c, o + 0x90) != 0)
    {
        uint32_t word = 0; // for the two classes that have it: the settings word at s + 0x2C
        if (call(c, mod(c, GuidCompare), ld32(c, cls), mod(c, s_guid1DA44)) == 0 ||
            call(c, mod(c, GuidCompare), ld32(c, cls), mod(c, s_guid1DA94)) == 0)
            word = s + 0x2C;
        if (word != 0)
        {
            st32(c, mod(c, g_block + 0x4), 5);
            call(c, mod(c, stub::memcpy), mod(c, g_block + 0x8), ld32(c, cls), 0x10);
            st32(c, mod(c, g_block + 0x18), ld32(c, q + 0x60));
            st32(c, mod(c, g_block + 0x1C), ld32(c, q + 0x68));
            call(c, mod(c, stub::memcpy), mod(c, g_block + 0x20), word, 4);
            const uint32_t tid = call(c, mod(c, stub::GetThreadId));
            call(c, mod(c, EeRequest), ld32(c, mod(c, g_2789C)), mod(c, g_block), 0x80, 0x3E, 0, tid, 0, 0);
            call(c, mod(c, stub::SleepThread));
            call(c, mod(c, stub::memcpy), word, mod(c, g_block + 0x20), 4);
        }
    }
    ret(c, 0);
}
} // namespace fn_rwa_16738_EeSettingsExchange

// ===== 16868_Nop_16868 (was 16868_Nop_16868.cpp) =====
// rwa 0x16868 Nop_16868(): does nothing (jr ra); v0 untouched.
#include "rwa.h"
namespace fn_rwa_16868_Nop_16868 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16868, Nop_16868)
{
}
} // namespace fn_rwa_16868_Nop_16868

// ===== 16870_EeLinkClassCreate (was 16870_EeLinkClassCreate.cpp) =====
// rwa 0x16870 Class *EeLinkClassCreate(void): makes the EE link device class (GUID 0x1DC3C) under the root class
// (fn_3E98 with 12 and the statics 0x278C0 / 0x278A8 / 0x278A0, hint 0x3080E), sets it up (EeLinkClassSetup)
// and gives it its ports (fn_4ACC: 6 outputs at 0x1EDF8, 9 inputs at 0x1EE88; on failure the class is dropped
// with fn_426C and 0 returned). Returns the class, or 0.
#include "rwa.h"
namespace fn_rwa_16870_EeLinkClassCreate {
using namespace rwa;

static constexpr uint32_t ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C;
static constexpr uint32_t EeLinkClassSetup = 0x1691C;
static constexpr uint32_t g_linkA = 0x278C0, g_linkB = 0x278A8, g_linkC = 0x278A0;
static constexpr uint32_t s_linkOutputs = 0x1EDF8, s_linkInputs = 0x1EE88;

IOP_DECOMP(rwa, 0x16870, EeLinkClassCreate)
{
    frame(c, 0x20);
    const uint32_t cls = call(c, mod(c, ClassCreate), ld32(c, mod(c, g_rootClass)), 0xC, mod(c, g_linkA),
                              mod(c, g_linkB), mod(c, g_linkC), 0x3080E);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, EeLinkClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_linkOutputs), 6, mod(c, s_linkInputs), 9) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    ret(c, cls);
}
} // namespace fn_rwa_16870_EeLinkClassCreate

// ===== 1691C_EeLinkClassSetup (was 1691C_EeLinkClassSetup.cpp) =====
// rwa 0x1691C EeLinkClassSetup(Class *cls): fills in the EE link device class: its GUID (0x1DC3C), data 0x1F40
// bytes aligned to 0x30's lowest bit (16), init EeLinkInit, suspend EeLinkSuspend, resume EeLinkResume, destroy
// EeLinkDestroy, no settings. v0 is left as LowestSetBit's result.
#include "rwa.h"
namespace fn_rwa_1691C_EeLinkClassSetup {
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t EeLinkInit = 0x16BEC, EeLinkDestroy = 0x16C60, EeLinkSuspend = 0x16C6C, EeLinkResume = 0x16C98;
static constexpr uint32_t s_linkGuid = 0x1DC3C;

IOP_DECOMP(rwa, 0x1691C, EeLinkClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_linkGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0x1F40);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x30));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, EeLinkInit));
    st32(c, cls + rwclass::destroy, mod(c, EeLinkDestroy));
    st32(c, cls + rwclass::suspend, mod(c, EeLinkSuspend));
    st32(c, cls + rwclass::resume, mod(c, EeLinkResume));
    st16(c, cls + rwclass::settingsSize, 0);
}
} // namespace fn_rwa_1691C_EeLinkClassSetup

// ===== 16BEC_EeLinkInit (was 16BEC_EeLinkInit.cpp) =====
// rwa 0x16BEC Object *EeLinkInit(Object *o): sets up the EE link at o + 0x30 (fn_1AA9C with its two buffers at
// +0x1E00 and +0x11C0, rate 0xBB80, the settings exchange EeSettingsExchange and Nop_16868 as callbacks, o as
// their argument), and marks both last-seen counters (+0xF18, +0x1F08) as none (-1). Returns o.
#include "rwa.h"
namespace fn_rwa_16BEC_EeLinkInit {
using namespace rwa;

static constexpr uint32_t LinkInit = 0x1AA9C, EeSettingsExchange = 0x16738, Nop_16868 = 0x16868;

IOP_DECOMP(rwa, 0x16BEC, EeLinkInit)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x30);
    const uint32_t l = o + 0x30;
    call(c, mod(c, LinkInit), l, l + 0x1E00, l + 0x11C0, o, 0xBB80, mod(c, EeSettingsExchange), mod(c, Nop_16868), o);
    st32(c, l + 0xF18, 0xFFFFFFFFu);
    st32(c, l + 0x1F08, 0xFFFFFFFFu);
    ret(c, o);
}
} // namespace fn_rwa_16BEC_EeLinkInit

// ===== 16C60_EeLinkDestroy (was 16C60_EeLinkDestroy.cpp) =====
// rwa 0x16C60 EeLinkDestroy(Object *o): tail call fn_1AC40(o + 0x30, o + 0x1E30); returns its result.
#include "rwa.h"
namespace fn_rwa_16C60_EeLinkDestroy {
using namespace rwa;

static constexpr uint32_t LinkClose = 0x1AC40;

IOP_DECOMP(rwa, 0x16C60, EeLinkDestroy)
{
    const uint32_t o = arg(c, 0);
    call(c, mod(c, LinkClose), o + 0x30, o + 0x30 + 0x1E00);
}
} // namespace fn_rwa_16C60_EeLinkDestroy

// ===== 16C6C_EeLinkSuspend (was 16C6C_EeLinkSuspend.cpp) =====
// rwa 0x16C6C Object *EeLinkSuspend(Object *o): ObjectSuspend(o, 1). Returns o.
#include "rwa.h"
namespace fn_rwa_16C6C_EeLinkSuspend {
using namespace rwa;

static constexpr uint32_t ObjectSuspend = 0x6428;

IOP_DECOMP(rwa, 0x16C6C, EeLinkSuspend)
{
    const uint32_t o = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, ObjectSuspend), o, 1);
    ret(c, o);
}
} // namespace fn_rwa_16C6C_EeLinkSuspend

// ===== 16C98_EeLinkResume (was 16C98_EeLinkResume.cpp) =====
// rwa 0x16C98 Object *EeLinkResume(Object *o): resumes o (ObjectResume(o, 1)), then looks at the block the EE
// writes at l + 0x80 (read uncached, l = o + 0x30): when its counter (+0xE98) moved since last time, copies the
// 0xEC0 bytes to l + 0xF40 and lets fn_1B260 apply them; when that changed the graph (non-zero) the link state is
// 2 and o is suspended and resumed again to pick it up, else 1. Then fn_1B190 writes the answer block (l + 0x1E40)
// and, with interrupts held off, it is sent to the EE: in state 2 the whole 0x1000 bytes from l + 0xF40 to
// l[0x5C] - 0xF00, otherwise 0x100 bytes from l + 0x1E40 to l[0x5C] (sceSifSetDma). Returns o.
#include "rwa.h"
namespace fn_rwa_16C98_EeLinkResume {
using namespace rwa;

static constexpr uint32_t ObjectSuspend = 0x6428, ObjectResume = 0x64E8, LinkApply = 0x1B260, LinkAnswer = 0x1B190;

IOP_DECOMP(rwa, 0x16C98, EeLinkResume)
{
    const uint32_t o = arg(c, 0);
    const uint32_t fr = frame(c, 0x48);
    const uint32_t l = o + 0x30;
    call(c, mod(c, ObjectResume), o, 1);
    const uint32_t ee = (l + 0x80) | 0xA0000000u;
    if (ld32(c, ee + 0xE98) == ld32(c, l + 0x1F08))
    {
        ret(c, o);
        return;
    }
    call(c, mod(c, stub::memcpy), l + 0xF40, ee, 0xEC0);
    if (call(c, mod(c, LinkApply), l, l + 0x1E00, l + 0x11C0) != 0)
    {
        st32(c, l + 0x1F04, 2);
        call(c, mod(c, ObjectSuspend), o, 1);
        call(c, mod(c, ObjectResume), o, 1);
    }
    else
        st32(c, l + 0x1F04, 1);
    call(c, mod(c, LinkAnswer), l, l + 0x1E00, l + 0x1E40);
    st32(c, l + 0x1F08, ld32(c, ee + 0xE98));
    const uint32_t state = fr + 0x44;
    call(c, mod(c, stub::CpuSuspendIntr), state);
    if (ld32(c, l + 0x1F04) == 2)
    {
        const uint32_t dma = fr + 0x34;
        st32(c, dma + 0, l + 0xF40);
        st32(c, dma + 8, 0x1000);
        st32(c, dma + 4, ld32(c, l + 0x5C) - 0xF00);
        st32(c, dma + 0xC, 0);
        call(c, mod(c, stub::sceSifSetDma), dma, 1);
    }
    else
    {
        const uint32_t dma = fr + 0x24;
        st32(c, dma + 0, l + 0x1E40);
        st32(c, dma + 4, ld32(c, l + 0x5C));
        st32(c, dma + 8, 0x100);
        st32(c, dma + 0xC, 0);
        call(c, mod(c, stub::sceSifSetDma), dma, 1);
    }
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, state));
    ret(c, o);
}
} // namespace fn_rwa_16C98_EeLinkResume

// ===== 16DE8_ReturnSelf_16DE8 (was 16DE8_ReturnSelf_16DE8.cpp) =====
// rwa 0x16DE8 Object *ReturnSelf_16DE8(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16DE8_ReturnSelf_16DE8 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16DE8, ReturnSelf_16DE8)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16DE8_ReturnSelf_16DE8

// ===== 16DF0_ReturnSelf_16DF0 (was 16DF0_ReturnSelf_16DF0.cpp) =====
// rwa 0x16DF0 Object *ReturnSelf_16DF0(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16DF0_ReturnSelf_16DF0 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16DF0, ReturnSelf_16DF0)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16DF0_ReturnSelf_16DF0

// ===== 16DF8_ReturnSelf_16DF8 (was 16DF8_ReturnSelf_16DF8.cpp) =====
// rwa 0x16DF8 Object *ReturnSelf_16DF8(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16DF8_ReturnSelf_16DF8 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16DF8, ReturnSelf_16DF8)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16DF8_ReturnSelf_16DF8

// ===== 16E00_ReturnSelf_16E00 (was 16E00_ReturnSelf_16E00.cpp) =====
// rwa 0x16E00 Object *ReturnSelf_16E00(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16E00_ReturnSelf_16E00 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E00, ReturnSelf_16E00)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16E00_ReturnSelf_16E00

// ===== 16E08_ReturnSelf_16E08 (was 16E08_ReturnSelf_16E08.cpp) =====
// rwa 0x16E08 Object *ReturnSelf_16E08(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16E08_ReturnSelf_16E08 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E08, ReturnSelf_16E08)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16E08_ReturnSelf_16E08

// ===== 16E10_ZeroGetter_16E10 (was 16E10_ZeroGetter_16E10.cpp) =====
// rwa 0x16E10 Object *ZeroGetter_16E10(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
namespace fn_rwa_16E10_ZeroGetter_16E10 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E10, ZeroGetter_16E10)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
} // namespace fn_rwa_16E10_ZeroGetter_16E10

// ===== 16E1C_ZeroGetter_16E1C (was 16E1C_ZeroGetter_16E1C.cpp) =====
// rwa 0x16E1C Object *ZeroGetter_16E1C(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
namespace fn_rwa_16E1C_ZeroGetter_16E1C {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E1C, ZeroGetter_16E1C)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
} // namespace fn_rwa_16E1C_ZeroGetter_16E1C

// ===== 16E28_ZeroGetter_16E28 (was 16E28_ZeroGetter_16E28.cpp) =====
// rwa 0x16E28 Object *ZeroGetter_16E28(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
namespace fn_rwa_16E28_ZeroGetter_16E28 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E28, ZeroGetter_16E28)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
} // namespace fn_rwa_16E28_ZeroGetter_16E28

// ===== 16E34_ReturnSelf_16E34 (was 16E34_ReturnSelf_16E34.cpp) =====
// rwa 0x16E34 Object *ReturnSelf_16E34(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16E34_ReturnSelf_16E34 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E34, ReturnSelf_16E34)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16E34_ReturnSelf_16E34

// ===== 16E3C_ZeroGetter_16E3C (was 16E3C_ZeroGetter_16E3C.cpp) =====
// rwa 0x16E3C Object *ZeroGetter_16E3C(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
namespace fn_rwa_16E3C_ZeroGetter_16E3C {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E3C, ZeroGetter_16E3C)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
} // namespace fn_rwa_16E3C_ZeroGetter_16E3C

// ===== 16E48_ReturnSelf_16E48 (was 16E48_ReturnSelf_16E48.cpp) =====
// rwa 0x16E48 Object *ReturnSelf_16E48(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16E48_ReturnSelf_16E48 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E48, ReturnSelf_16E48)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16E48_ReturnSelf_16E48

// ===== 16E50_ZeroGetter_16E50 (was 16E50_ZeroGetter_16E50.cpp) =====
// rwa 0x16E50 Object *ZeroGetter_16E50(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
namespace fn_rwa_16E50_ZeroGetter_16E50 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E50, ZeroGetter_16E50)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
} // namespace fn_rwa_16E50_ZeroGetter_16E50

// ===== 16E5C_ZeroGetter_16E5C (was 16E5C_ZeroGetter_16E5C.cpp) =====
// rwa 0x16E5C Object *ZeroGetter_16E5C(Object *o, index, uint32_t *out): *out = 0. Returns o (an EE link output).
#include "rwa.h"
namespace fn_rwa_16E5C_ZeroGetter_16E5C {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E5C, ZeroGetter_16E5C)
{
    const uint32_t o = arg(c, 0);
    st32(c, arg(c, 2), 0);
    ret(c, o);
}
} // namespace fn_rwa_16E5C_ZeroGetter_16E5C

// ===== 16E68_ReturnSelf_16E68 (was 16E68_ReturnSelf_16E68.cpp) =====
// rwa 0x16E68 Object *ReturnSelf_16E68(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16E68_ReturnSelf_16E68 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E68, ReturnSelf_16E68)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16E68_ReturnSelf_16E68

// ===== 16E70_ReturnSelf_16E70 (was 16E70_ReturnSelf_16E70.cpp) =====
// rwa 0x16E70 Object *ReturnSelf_16E70(Object *o): returns o (a port entry of the EE link that does nothing).
#include "rwa.h"
namespace fn_rwa_16E70_ReturnSelf_16E70 {
using namespace rwa;

IOP_DECOMP(rwa, 0x16E70, ReturnSelf_16E70)
{
    ret(c, arg(c, 0));
}
} // namespace fn_rwa_16E70_ReturnSelf_16E70

// ===== 16E78_ModuleStart (was 16E78_ModuleStart.cpp) =====
// rwa 0x16E78 int ModuleStart(int argc): the module's entry. argc < 0 (unload): RwaClose, fn_1067C, returns 1
// (NO_RESIDENT_END). Otherwise opens rwa (RwaOpen; failing returns 1), starts the EE RPC server (fn_10328 with
// 0x17A40, the space 0x27AF0 and 0x72; failing closes again and returns 1) and the key-off semaphore (EndxInit);
// returns 2 (REMOVABLE_RESIDENT_END).
#include "rwa.h"
namespace fn_rwa_16E78_ModuleStart {
using namespace rwa;

static constexpr uint32_t RwaOpen = 0x17160, RwaClose = 0x1774C, RpcStart = 0x10328, RpcStop = 0x1067C;
static constexpr uint32_t EndxInit = 0x17360, RpcServer = 0x17A40, g_rpcSpace = 0x27AF0;

IOP_DECOMP(rwa, 0x16E78, ModuleStart)
{
    const int32_t argc = static_cast<int32_t>(arg(c, 0));
    frame(c, 0x18);
    if (argc < 0)
    {
        call(c, mod(c, RwaClose));
        call(c, mod(c, RpcStop));
        ret(c, 1);
        return;
    }
    if (call(c, mod(c, RwaOpen), static_cast<uint32_t>(argc)) == 0)
    {
        ret(c, 1);
        return;
    }
    if (call(c, mod(c, RpcStart), mod(c, RpcServer), mod(c, g_rpcSpace), 0x72) == 0)
    {
        call(c, mod(c, RwaClose));
        ret(c, 1);
        return;
    }
    call(c, mod(c, EndxInit));
    ret(c, 2);
}
} // namespace fn_rwa_16E78_ModuleStart

// ===== 16F04_CommandsRun (was 16F04_CommandsRun.cpp) =====
// rwa 0x16F04 CommandsRun(void): runs every command queued for the audio thread (list g_commands 0x27A70, taken
// from the tail under the semaphore g_commandSema 0x27A78). A command { link, kind (+8), args (+0xC), done (+0x10),
// result (+0x14) }: kind 1 makes a handle (HandleCreate with the class found by GUID args[0], args[1], args[2], the
// port found by GUID args[3], args[4]; *result = it, status 2 when that failed), kind 2 releases the handle
// g_27AD4 (HandleRelease(h, 0)); then the done callback { fn, arg } is called as fn(command, status, arg), status 1
// for success. v0 is the last call's result.
#include "rwa.h"
namespace fn_rwa_16F04_CommandsRun {
using namespace rwa;

static constexpr uint32_t ClassFindByGuid = 0x4868, PortFind = 0x7264, HandleCreate = 0x552C, HandleRelease = 0x57C8;
static constexpr uint32_t g_commands = 0x27A70, g_commandSema = 0x27A78, g_27AD4 = 0x27AD4;

// the next command from the tail of the list (0 when it is empty), under the semaphore
static uint32_t TakeCommand(Ctx &c)
{
    uint32_t cmd = 0;
    SemaphoreWait(c, mod(c, g_commandSema));
    const uint32_t head = mod(c, g_commands);
    if (ld32(c, head + link::next) != head)
    {
        cmd = ld32(c, head + link::prev);
        st32(c, ld32(c, cmd + link::prev) + link::next, ld32(c, cmd + link::next));
        st32(c, ld32(c, cmd + link::next) + link::prev, ld32(c, cmd + link::prev));
    }
    SemaphoreSignal(c, mod(c, g_commandSema));
    return cmd;
}

IOP_DECOMP(rwa, 0x16F04, CommandsRun)
{
    frame(c, 0x30);
    for (uint32_t cmd = TakeCommand(c); cmd != 0; cmd = TakeCommand(c))
    {
        uint32_t status = 1;
        const uint32_t kind = ld32(c, cmd + 8);
        if (kind == 2)
            call(c, mod(c, HandleRelease), ld32(c, mod(c, g_27AD4)), 0);
        else if (kind == 1)
        {
            const uint32_t a = ld32(c, cmd + 0xC);
            const uint32_t cls = call(c, mod(c, ClassFindByGuid), 0, ld32(c, a + 0), 0);
            const uint32_t port = call(c, mod(c, PortFind), ld32(c, a + 0xC));
            st32(c, ld32(c, cmd + 0x14),
                 call(c, mod(c, HandleCreate), cls, ld32(c, a + 4), ld32(c, a + 8), port, ld32(c, a + 0x10)));
            if (ld32(c, ld32(c, cmd + 0x14)) == 0)
                status = 2;
        }
        const uint32_t done = ld32(c, cmd + 0x10);
        if (done != 0)
        {
            c.v0 = ld32(c, done + 0);
            if (c.v0 != 0)
                call(c, c.v0, cmd, status, ld32(c, done + 4));
        }
    }
}
} // namespace fn_rwa_16F04_CommandsRun

// ===== 17160_RwaOpen (was 17160_RwaOpen.cpp) =====
// rwa 0x17160 int RwaOpen(void): opens the RenderWare Audio core (1 at once when it is already open): the core
// (fn_50EC(0, 0), kept in g_1DDC0; failing returns 0), the ports and classes (StreamPortCreate, fn_13344,
// fn_18388, PlayerPortCreate, Port27870Create, EeLinkClassCreate, fn_11FB8, AdmaClassCreate, fn_190F0), the
// semaphores 0x27AE8 (open), 0x27A78 (commands, with the empty command list 0x27A70) and 0x27AD8 (audio), and the
// audio thread 0x27ADC (AudioThread, priority 0x73, 16 KB stack), which it starts holding 0x27AE8. On a failure
// what was made is deleted again (the command semaphore taken first) and the core closed; returns 0. Returns 1.
#include "rwa.h"
namespace fn_rwa_17160_RwaOpen {
using namespace rwa;

static constexpr uint32_t CoreIsOpen = 0x5180, CoreOpen = 0x50EC, CoreClose = 0x5190;
static constexpr uint32_t SemaphoreCreate = 0x1A8B0, ThreadCreate = 0x1A96C, ThreadStart = 0x1A9DC;
static constexpr uint32_t AudioThread = 0x1744C;
static constexpr uint32_t g_core = 0x1DDC0, g_openSema = 0x27AE8, g_commands = 0x27A70, g_commandSema = 0x27A78;
static constexpr uint32_t g_audioSema = 0x27AD8, g_audioThread = 0x27ADC;
static constexpr uint32_t makers[] = {0x9DF8, 0x13344, 0x18388, 0x16234, 0x162B0, 0x16870, 0x11FB8, 0x14AF0, 0x190F0};

IOP_DECOMP(rwa, 0x17160, RwaOpen)
{
    frame(c, 0x18);
    if (call(c, mod(c, CoreIsOpen)) != 0)
    {
        ret(c, 1);
        return;
    }
    st32(c, mod(c, g_core), call(c, mod(c, CoreOpen), 0, 0));
    if (ld32(c, mod(c, g_core)) == 0)
    {
        ret(c, 0);
        return;
    }
    for (uint32_t m : makers)
        call(c, mod(c, m));
    auto fail = [&](int stage) {
        if (stage >= 3)
            call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_audioSema)));
        if (stage >= 2)
        {
            SemaphoreWait(c, mod(c, g_commandSema));
            call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_commandSema)));
        }
        if (stage >= 1)
            call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_openSema)));
        call(c, mod(c, CoreClose));
        ret(c, 0);
    };
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_openSema), 1, 1) == 0)
        return fail(0);
    st32(c, mod(c, g_commands) + link::next, mod(c, g_commands));
    st32(c, mod(c, g_commands) + link::prev, mod(c, g_commands));
    call(c, mod(c, SemaphoreCreate), mod(c, g_commandSema), 1, 1);
    if (static_cast<int32_t>(ld32(c, mod(c, g_commandSema))) <= 0)
        return fail(1);
    if (call(c, mod(c, SemaphoreCreate), mod(c, g_audioSema), 1, 1) == 0)
        return fail(2);
    if (call(c, mod(c, ThreadCreate), mod(c, g_audioThread), mod(c, AudioThread), 0x73, 0x4000) == 0)
        return fail(3);
    SemaphoreWait(c, mod(c, g_openSema));
    call(c, mod(c, ThreadStart), mod(c, g_audioThread), 0);
    ret(c, 1);
}
} // namespace fn_rwa_17160_RwaOpen

// ===== 17360_EndxInit (was 17360_EndxInit.cpp) =====
// rwa 0x17360 EndxInit(void): clears g_endxPending (0x27A6C) and tail-calls SemaphoreCreate(0x27A68, 0, 1);
// returns its result.
#include "rwa.h"
namespace fn_rwa_17360_EndxInit {
using namespace rwa;

static constexpr uint32_t SemaphoreCreate = 0x1A8B0, g_endxSema = 0x27A68, g_endxPending = 0x27A6C;

IOP_DECOMP(rwa, 0x17360, EndxInit)
{
    st32(c, mod(c, g_endxPending), 0);
    call(c, mod(c, SemaphoreCreate), mod(c, g_endxSema), 0, 1);
}
} // namespace fn_rwa_17360_EndxInit

// ===== 1737C_EndxCollect (was 1737C_EndxCollect.cpp) =====
// rwa 0x1737C EndxCollect(void): (from the SPU2 interrupt) when the audio thread waits for it (g_endxPending), adds
// each core's ENDX bits (sceSdGetSwitch 0x1700 / 0x1701) to g_endx (0x2760C / 0x27610), clears ENDX
// (sceSdSetSwitch(.., 1)), then drops the voices keyed on this frame (g_27540 / g_27544) from g_endx and wakes the
// audio thread (iSignalSema(g_endxSema)). Otherwise nothing; v0 untouched then.
#include "rwa.h"
namespace fn_rwa_1737C_EndxCollect {
using namespace rwa;

static constexpr uint32_t g_endxSema = 0x27A68, g_endxPending = 0x27A6C;
static constexpr uint32_t g_endx0 = 0x2760C, g_endx1 = 0x27610, g_keyed0 = 0x27540, g_keyed1 = 0x27544;

IOP_DECOMP(rwa, 0x1737C, EndxCollect)
{
    frame(c, 0x18);
    if (ld32(c, mod(c, g_endxPending)) == 0)
        return;
    const uint32_t e0 = call(c, mod(c, stub::sceSdGetSwitch), 0x1700);
    st32(c, mod(c, g_endx0), ld32(c, mod(c, g_endx0)) | e0);
    call(c, mod(c, stub::sceSdSetSwitch), 0x1700, 1);
    const uint32_t e1 = call(c, mod(c, stub::sceSdGetSwitch), 0x1701);
    st32(c, mod(c, g_endx1), ld32(c, mod(c, g_endx1)) | e1);
    call(c, mod(c, stub::sceSdSetSwitch), 0x1701, 1);
    st32(c, mod(c, g_endxPending), 0);
    st32(c, mod(c, g_endx0), ld32(c, mod(c, g_endx0)) & ~ld32(c, mod(c, g_keyed0)));
    st32(c, mod(c, g_endx1), ld32(c, mod(c, g_endx1)) & ~ld32(c, mod(c, g_keyed1)));
    call(c, mod(c, stub::iSignalSema), ld32(c, mod(c, g_endxSema)));
}
} // namespace fn_rwa_1737C_EndxCollect

// ===== 1744C_AudioThread (was 1744C_AudioThread.cpp) =====
// rwa 0x1744C int AudioThread(void): the audio thread. Holding the audio semaphore (0x27AD8) it repeats, while
// g_running (0x1EF80) is set: suspend the core (CoreSuspend), let go of the semaphore for a frame (DelayThread
// 16700 us), take it again, run the queued commands (CommandsRun), then with interrupts held off update both cores'
// keys (SpuSetKeys 0x1600 with 0x27530 / 0x27534, fn_11B94, SpuSetKeys 0x1500 with 0x27538 / 0x2753C), wait for
// the SPU2 to report the voices that ended (g_endxPending = 1, wait on g_endxSema), forget this frame's key-ons,
// fn_11B08, and resume the core. When stopped it does the commands / keys / wait part once more, closes the core,
// deletes the command semaphore (taken first) and signals the audio and open semaphores. Returns 0.
#include "rwa.h"
namespace fn_rwa_1744C_AudioThread {
using namespace rwa;

static constexpr uint32_t CoreSuspend = 0x5224, CoreResume = 0x5258, CoreClose = 0x5190, CommandsRun = 0x16F04;
static constexpr uint32_t SpuSetKeys = 0xA7CC, fn_11B94 = 0x11B94, fn_11B08 = 0x11B08;
static constexpr uint32_t g_audioSema = 0x27AD8, g_commandSema = 0x27A78, g_openSema = 0x27AE8;
static constexpr uint32_t g_intrState = 0x27A64, g_endxSema = 0x27A68, g_endxPending = 0x27A6C;
static constexpr uint32_t g_keyed0 = 0x27540, g_keyed1 = 0x27544, g_running = 0x1EF80;

// commands, keys, and the wait for the SPU2's end report
static void Frame(Ctx &c)
{
    call(c, mod(c, CommandsRun));
    call(c, mod(c, stub::CpuSuspendIntr), mod(c, g_intrState));
    call(c, mod(c, SpuSetKeys), 0x1600, mod(c, 0x27530), mod(c, 0x27534));
    call(c, mod(c, fn_11B94));
    call(c, mod(c, SpuSetKeys), 0x1500, mod(c, 0x27538), mod(c, 0x2753C));
    call(c, mod(c, stub::CpuResumeIntr), ld32(c, mod(c, g_intrState)));
    st32(c, mod(c, g_endxPending), 1);
    SemaphoreWait(c, mod(c, g_endxSema));
    st32(c, mod(c, g_keyed0), 0);
    st32(c, mod(c, g_keyed1), 0);
    call(c, mod(c, fn_11B08));
}

IOP_DECOMP(rwa, 0x1744C, AudioThread)
{
    frame(c, 0x18);
    SemaphoreWait(c, mod(c, g_audioSema));
    do
    {
        call(c, mod(c, CoreSuspend));
        SemaphoreSignal(c, mod(c, g_audioSema));
        call(c, mod(c, stub::DelayThread), 0x413C);
        SemaphoreWait(c, mod(c, g_audioSema));
        Frame(c);
        call(c, mod(c, CoreResume));
    } while (ld32(c, mod(c, g_running)) != 0);
    Frame(c);
    call(c, mod(c, CoreClose));
    SemaphoreWait(c, mod(c, g_commandSema));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_commandSema)));
    SemaphoreSignal(c, mod(c, g_audioSema));
    SemaphoreSignal(c, mod(c, g_openSema));
    ret(c, 0);
}
} // namespace fn_rwa_1744C_AudioThread

// ===== 1774C_RwaClose (was 1774C_RwaClose.cpp) =====
// rwa 0x1774C RwaClose(void): when the core is open: stops the audio thread's loop (g_running = 0), takes the open
// semaphore (held until the thread lets it go), terminates the thread and deletes the open and audio semaphores.
// v0 is the last call's result.
#include "rwa.h"
namespace fn_rwa_1774C_RwaClose {
using namespace rwa;

static constexpr uint32_t CoreIsOpen = 0x5180, ThreadTerminate = 0x1AA1C;
static constexpr uint32_t g_running = 0x1EF80, g_openSema = 0x27AE8, g_audioThread = 0x27ADC, g_audioSema = 0x27AD8;

IOP_DECOMP(rwa, 0x1774C, RwaClose)
{
    frame(c, 0x18);
    if (call(c, mod(c, CoreIsOpen)) == 0)
        return;
    st32(c, mod(c, g_running), 0);
    SemaphoreWait(c, mod(c, g_openSema));
    call(c, mod(c, ThreadTerminate), mod(c, g_audioThread));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_openSema)));
    call(c, mod(c, stub::DeleteSema), ld32(c, mod(c, g_audioSema)));
}
} // namespace fn_rwa_1774C_RwaClose

// ===== 177E8_EeCallDone (was 177E8_EeCallDone.cpp) =====
// rwa 0x177E8 EeCallDone(const Command *cmd, status, EeCall *e): the done callback of a command the EE asked for:
// for a kind-1 command (a handle was made) the handle is written to the reply slot (*(e[0x58]))[0x8C] = e[0x40] and
// e[0x40] = e[0x58]; then, when e[0x30] (the reply command) is set, the reply is sent (EeRequest with e[0x24..0x40])
// and the waiting semaphore e[0] signalled (kernel mode 2). v0 is the last call's result.
#include "rwa.h"
namespace fn_rwa_177E8_EeCallDone {
using namespace rwa;

static constexpr uint32_t EeRequest = 0x10EA0;

IOP_DECOMP(rwa, 0x177E8, EeCallDone)
{
    const uint32_t cmd = arg(c, 0), e = arg(c, 2);
    frame(c, 0x28);
    if (ld32(c, cmd + 8) == 1)
    {
        if (const uint32_t slot = ld32(c, e + 0x58); slot != 0)
            st32(c, ld32(c, slot) + 0x8C, ld32(c, e + 0x40));
        st32(c, e + 0x40, ld32(c, e + 0x58));
    }
    if (ld32(c, e + 0x30) != 0)
        call(c, mod(c, EeRequest), ld32(c, e + 0x24), ld32(c, e + 0x28), ld32(c, e + 0x2C), ld32(c, e + 0x30),
             ld32(c, e + 0x34), ld32(c, e + 0x38), ld32(c, e + 0x3C), ld32(c, e + 0x40));
    if (ld32(c, mod(c, g_kernelMode)) == 2)
        call(c, mod(c, stub::SignalSema), ld32(c, e + 0));
}
} // namespace fn_rwa_177E8_EeCallDone

// ===== 178B8_EeCallQueue (was 178B8_EeCallQueue.cpp) =====
// rwa 0x178B8 EeCallQueue(EeCall *e, uint32_t *out, a2, a3, a4, a5, a6, const void *reply): queues a "make a
// handle" command for the audio thread on behalf of the EE. Takes e's semaphore (e[0], given back by EeCallDone),
// clears *out, keeps the arguments (e + 0x44: a2..a6) and the reply (32 bytes at e + 0x24, or no reply: e[0x30] = 0),
// and puts the command at e + 4 { kind 1, args e + 0x44, done record e + 0x1C, result out } at the head of the
// command list under its semaphore. v0 is the last call's result.
#include "rwa.h"
namespace fn_rwa_178B8_EeCallQueue {
using namespace rwa;

static constexpr uint32_t g_commands = 0x27A70, g_commandSema = 0x27A78;

IOP_DECOMP(rwa, 0x178B8, EeCallQueue)
{
    const uint32_t e = arg(c, 0), out = arg(c, 1), a2 = arg(c, 2), a3 = arg(c, 3);
    const uint32_t a4 = arg(c, 4), a5 = arg(c, 5), a6 = arg(c, 6), reply = arg(c, 7);
    frame(c, 0x28);
    SemaphoreWait(c, e);
    st32(c, out, 0);
    st32(c, e + 0x44, a2);
    st32(c, e + 0x48, a3);
    st32(c, e + 0x4C, a4);
    st32(c, e + 0x50, a5);
    st32(c, e + 0x54, a6);
    if (reply != 0)
        call(c, mod(c, stub::memcpy), e + 0x24, reply, 0x20);
    else
        st32(c, e + 0x30, 0);
    st32(c, e + 0xC, 1);
    st32(c, e + 0x18, out);
    st32(c, e + 0x14, e + 0x1C);
    st32(c, e + 0x10, e + 0x44);
    SemaphoreWait(c, mod(c, g_commandSema));
    const uint32_t head = mod(c, g_commands), cmd = e + 4;
    st32(c, cmd + link::next, ld32(c, head + link::next));
    st32(c, cmd + link::prev, head);
    st32(c, ld32(c, head + link::next) + link::prev, cmd);
    st32(c, head + link::next, cmd);
    SemaphoreSignal(c, mod(c, g_commandSema));
}
} // namespace fn_rwa_178B8_EeCallQueue

// ===== 17A40_RpcDispatch (was 17A40_RpcDispatch.cpp) =====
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
namespace fn_rwa_17A40_RpcDispatch {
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
} // namespace fn_rwa_17A40_RpcDispatch

// ===== 18388_DemuxClassCreate (was 18388_DemuxClassCreate.cpp) =====
// rwa 0x18388 Class *DemuxClassCreate(void): makes the demultiplexer class (one multi-channel input stream handed
// out channel by channel) under the root class (fn_3E98 with 12 and the statics 0x28690 / 0x28678 / 0x28670, hint
// 0x3080E), sets it up (DemuxClassSetup) and gives it its ports (fn_4ACC: 3 outputs at 0x1EFC8, 2 inputs at
// 0x1F010; on failure the class is dropped with fn_426C and 0 returned). Returns the class, or 0.
#include "rwa.h"
namespace fn_rwa_18388_DemuxClassCreate {
using namespace rwa;

static constexpr uint32_t ClassCreate = 0x3E98, ClassSetPorts = 0x4ACC, ClassDrop = 0x426C, DemuxClassSetup = 0x18434;
static constexpr uint32_t g_demuxA = 0x28690, g_demuxB = 0x28678, g_demuxC = 0x28670;
static constexpr uint32_t s_demuxOutputs = 0x1EFC8, s_demuxInputs = 0x1F010;

IOP_DECOMP(rwa, 0x18388, DemuxClassCreate)
{
    frame(c, 0x20);
    const uint32_t cls = call(c, mod(c, ClassCreate), ld32(c, mod(c, g_rootClass)), 0xC, mod(c, g_demuxA),
                              mod(c, g_demuxB), mod(c, g_demuxC), 0x3080E);
    if (cls == 0)
    {
        ret(c, 0);
        return;
    }
    call(c, mod(c, DemuxClassSetup), cls);
    if (call(c, mod(c, ClassSetPorts), cls, mod(c, s_demuxOutputs), 3, mod(c, s_demuxInputs), 2) == 0)
    {
        call(c, mod(c, ClassDrop), cls);
        ret(c, 0);
        return;
    }
    ret(c, cls);
}
} // namespace fn_rwa_18388_DemuxClassCreate

// ===== 18434_DemuxClassSetup (was 18434_DemuxClassSetup.cpp) =====
// rwa 0x18434 DemuxClassSetup(Class *cls): fills in the demultiplexer class: its GUID (0x1DC4C), data 0xC0 bytes
// aligned to 0x40, init DemuxInit, suspend DemuxUpdate, resume ReturnSelf_18B54, destroy DemuxDestroy, defaults
// DemuxDefaults, 0x20 bytes of settings. v0 is left as LowestSetBit's result.
#include "rwa.h"
namespace fn_rwa_18434_DemuxClassSetup {
using namespace rwa;

static constexpr uint32_t IdentityInitNamed = 0x44CC;
static constexpr uint32_t DemuxInit = 0x18714, DemuxDestroy = 0x189CC, DemuxUpdate = 0x18A44, ReturnSelf_18B54 = 0x18B54;
static constexpr uint32_t DemuxDefaults = 0x18B5C, s_demuxGuid = 0x1DC4C;

IOP_DECOMP(rwa, 0x18434, DemuxClassSetup)
{
    const uint32_t cls = arg(c, 0);
    frame(c, 0x18);
    call(c, mod(c, IdentityInitNamed), cls, mod(c, s_demuxGuid), 0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0xF0000000u);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | 0xC0);
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) & 0x0FFFFFFFu);
    const uint32_t log2 = TableLog2(c, LowestBit16(c, 0x40));
    st32(c, cls + rwclass::layout, ld32(c, cls + rwclass::layout) | log2 << 28);
    st32(c, cls + rwclass::init, mod(c, DemuxInit));
    st32(c, cls + rwclass::destroy, mod(c, DemuxDestroy));
    st32(c, cls + rwclass::suspend, mod(c, DemuxUpdate));
    st32(c, cls + rwclass::resume, mod(c, ReturnSelf_18B54));
    st32(c, cls + rwclass::defaults, mod(c, DemuxDefaults));
    st16(c, cls + rwclass::settingsSize, 0x20);
}
} // namespace fn_rwa_18434_DemuxClassSetup

// ===== 18714_DemuxInit (was 18714_DemuxInit.cpp) =====
// rwa 0x18714 Object *DemuxInit(Object *o, parent, const DemuxSettings *s, a3, arg4): the play state (PlayerInit),
// a binding of the stream port (GUID 0x1D9C0) to o's class at o + 0x70, then at p = o + 0x40: the allocator s[0x1C]
// (+0x34), the stream's 0x2C-byte format copy s[8] (+0x38; its +0x14 = channels), n = s[0xC] request slots (+0x64)
// and one allocation (from the allocator, 24n + channels * (20n + 24) bytes; failing returns 0) cut into: request
// flags (+0x6C, n words), requests (+0x70, n), per-channel read indexes (+0x74) and counts (+0x78), per-channel
// blocks (+0x7C, n each, 20 bytes), per-channel done records (+0x80, { DemuxBlockDone, &cookie }) and cookies (+0x84,
// { p, channel }). Each block's +0x10 points at its channel's done record. Then the run-dry flag is cleared and the
// pass starts (PlayerFinished). Returns o.
#include "rwa.h"
namespace fn_rwa_18714_DemuxInit {
using namespace rwa;

static constexpr uint32_t PlayerInit = 0x97FC, PlayerFinished = 0x98BC, PortFind = 0x7264, PortConnect = 0x6940;
static constexpr uint32_t DemuxBlockDone = 0x18EB4;

IOP_DECOMP(rwa, 0x18714, DemuxInit)
{
    const uint32_t o = arg(c, 0), parent = arg(c, 1), s = arg(c, 2), a3 = arg(c, 3), arg4 = arg(c, 4);
    frame(c, 0x30);
    const uint32_t p = o + 0x40;
    if (call(c, mod(c, PlayerInit), o, parent, s, a3, arg4) == 0)
    {
        ret(c, 0);
        return;
    }
    const uint32_t port = call(c, mod(c, PortFind), mod(c, s_streamGuid));
    st32(c, o + 0x70, call(c, mod(c, PortConnect), port, ld32(c, o + 0), 0, 0));
    const uint32_t channels = ld32(c, ld32(c, s + 8) + 0x14);
    st32(c, p + 0x34, ld32(c, s + 0x1C));
    call(c, mod(c, stub::memcpy), p + 0x38, ld32(c, s + 8), 0x2C);
    st32(c, p + 0x64, ld32(c, s + 0xC));
    const uint32_t n = ld32(c, p + 0x64);
    const uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 0);
    st32(c, p + 0x6C, call(c, c.v0, 24 * n + channels * (20 * n + 24), ld32(c, alloc + 8)));
    if (ld32(c, p + 0x6C) == 0)
    {
        ret(c, 0);
        return;
    }
    st32(c, p + 0x70, ld32(c, p + 0x6C) + ld32(c, p + 0x64) * 4);
    st32(c, p + 0x74, ld32(c, p + 0x70) + ld32(c, p + 0x64) * 4);
    st32(c, p + 0x78, ld32(c, p + 0x74) + channels * 4);
    st32(c, p + 0x7C, ld32(c, p + 0x78) + channels * 4);
    st32(c, p + 0x80, ld32(c, p + 0x7C) + ld32(c, p + 0x64) * channels * 20);
    st32(c, p + 0x84, ld32(c, p + 0x80) + channels * 8);
    for (uint32_t i = 0; i < ld32(c, p + 0x64); ++i)
    {
        st32(c, ld32(c, p + 0x70) + i * 4, 0);
        st32(c, ld32(c, p + 0x6C) + i * 4, 0);
    }
    for (uint32_t ch = 0; ch < ld32(c, ld32(c, s + 8) + 0x14); ++ch)
    {
        st32(c, ld32(c, p + 0x74) + ch * 4, 0);
        st32(c, ld32(c, p + 0x78) + ch * 4, 0);
        st32(c, ld32(c, p + 0x84) + ch * 8, p);
        st32(c, ld32(c, p + 0x84) + ch * 8 + 4, ch);
        st32(c, ld32(c, p + 0x80) + ch * 8, mod(c, DemuxBlockDone));
        st32(c, ld32(c, p + 0x80) + ch * 8 + 4, ld32(c, p + 0x84) + ch * 8);
        for (uint32_t j = 0; j < ld32(c, p + 0x64); ++j)
        {
            const uint32_t done = ld32(c, p + 0x80) + ch * 8;
            st32(c, ld32(c, p + 0x7C) + (j + ch * ld32(c, p + 0x64)) * 20 + 0x10, done);
        }
    }
    st32(c, p + 0x68, 0);
    call(c, mod(c, PlayerFinished), o);
    ret(c, o);
}
} // namespace fn_rwa_18714_DemuxInit

// ===== 189CC_DemuxDestroy (was 189CC_DemuxDestroy.cpp) =====
// rwa 0x189CC DemuxDestroy(Object *o, a1, a2): finishes everything (fn_18DA4(o, 1)), gives the allocation back to
// the allocator and releases the binding (PlayerReleaseBinding(o, a1, a2), whose result it returns).
#include "rwa.h"
namespace fn_rwa_189CC_DemuxDestroy {
using namespace rwa;

static constexpr uint32_t DemuxFlush = 0x18DA4, PlayerReleaseBinding = 0x9A20;

IOP_DECOMP(rwa, 0x189CC, DemuxDestroy)
{
    const uint32_t o = arg(c, 0), a1 = arg(c, 1), a2 = arg(c, 2);
    frame(c, 0x28);
    const uint32_t p = o + 0x40;
    call(c, mod(c, DemuxFlush), o, 1);
    const uint32_t alloc = ld32(c, p + 0x34);
    c.v0 = ld32(c, alloc + 4);
    call(c, c.v0, ld32(c, p + 0x6C), ld32(c, alloc + 8));
    call(c, mod(c, PlayerReleaseBinding), o, a1, a2);
}
} // namespace fn_rwa_189CC_DemuxDestroy

// ===== 18A44_DemuxUpdate (was 18A44_DemuxUpdate.cpp) =====
// rwa 0x18A44 Object *DemuxUpdate(Object *o): with request slots (o[0x64] > 0), moves the play state o[0x68] by the
// mode o[0x60]: state 3 -> 4 in modes 2 and 3; states 4-6 -> 7 when the stream ran dry (p[0x68]), then -> 4 in
// mode 3 or -> 3 in mode 1; state 7 -> 6 in mode 2 unless it ran dry, then -> 4 in mode 3, -> 3 in mode 1;
// state 8 -> 3. Returns o.
#include "rwa.h"
namespace fn_rwa_18A44_DemuxUpdate {
using namespace rwa;

IOP_DECOMP(rwa, 0x18A44, DemuxUpdate)
{
    const uint32_t o = arg(c, 0);
    const uint32_t p = o + 0x40;
    ret(c, o);
    if (static_cast<int32_t>(ld32(c, o + 0x64)) <= 0)
        return;
    const uint32_t state = ld32(c, o + 0x68), mode = ld32(c, o + 0x60);
    switch (state)
    {
    case 3:
        if (mode == 3 || mode == 2)
            st32(c, o + 0x68, 4);
        break;
    case 4:
    case 5:
    case 6:
        if (ld32(c, p + 0x68) != 0)
            st32(c, o + 0x68, 7);
        if (mode == 3)
            st32(c, o + 0x68, 4);
        else if (mode == 1)
            st32(c, o + 0x68, 3);
        break;
    case 7:
        if (ld32(c, p + 0x68) == 0 && mode == 2)
            st32(c, o + 0x68, 6);
        if (mode == 3)
            st32(c, o + 0x68, 4);
        if (mode == 1)
            st32(c, o + 0x68, 3);
        break;
    case 8:
        st32(c, o + 0x68, 3);
        break;
    }
}
} // namespace fn_rwa_18A44_DemuxUpdate

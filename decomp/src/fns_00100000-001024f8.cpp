// Hand-written game functions 0x100000 to 0x1024F8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x100000 Construct_100000
//   0x100340 Destruct_100340
//   0x1004C8 ReadRecords_1004C8
//   0x100698 AddEntry_100698
//   0x100880 SetupAnims_100880
//   0x100A10 PlayAnim_100A10
//   0x100E50 PlayAnimation_100E50
//   0x101008 UpdateMotion_101008
//   0x101200 TakeRootMotion_101200
//   0x1015B8 ApplyRootMotion_1015B8
//   0x1016E0 FileStatics_1016E0
//   0x101718 DoNothing_101718
//   0x101720 DoNothing_101720
//   0x101728 Return0_101728
//   0x101730 Return1_101730
//   0x101738 Return1_101738
//   0x101740 Return0_101740
//   0x101748 Return1_101748
//   0x101750 Return0_101750
//   0x101758 Return0_101758
//   0x101760 Return1_101760
//   0x101768 Return0_101768
//   0x101770 Return0_101770
//   0x101778 Return0_101778
//   0x101780 Return0_101780
//   0x101788 Return0_101788
//   0x101790 Return0_101790
//   0x101798 Return0_101798
//   0x1017A0 ReturnFloat0_1017A0
//   0x1017B0 DoNothing_1017B0
//   0x1017B8 Return0_1017B8
//   0x1017C0 DoNothing_1017C0
//   0x1017C8 DoNothing_1017C8
//   0x1017D0 DoNothing_1017D0
//   0x1017D8 DoNothing_1017D8
//   0x1017E0 DoNothing_1017E0
//   0x1017E8 DoNothing_1017E8
//   0x1017F0 Return0_1017F0
//   0x1017F8 Return0_1017F8
//   0x101800 Return1_101800
//   0x101808 DoNothing_101808
//   0x101810 Return1_101810
//   0x101818 DoNothing_101818
//   0x101820 DoNothing_101820
//   0x101880 DoNothing_101880
//   0x101890 FlipBuffersDC
//   0x1018D8 SetFlag4000
//   0x101908 HandleMessage_101908
//   0x101960 Use_101960
//   0x1019C0 Call13B510_1019C0
//   0x1019E0 SetFlag1C8
//   0x1019F0 ClearFields1C8To208
//   0x101A20 CallFindIndex16_101A20
//   0x101A40 CallFindIndex16_101A40
//   0x101A60 Entry64AtEC
//   0x101AA8 Entry64AtF0
//   0x101AF0 GetRecord64
//   0x101BA0 FindEntry60ByName
//   0x101C50 FindByName_101C50
//   0x101CF8 GetRecord60Word24
//   0x101D28 SetField1E0
//   0x101D38 StartMotion_101D38
//   0x101F38 SetAnim_101F38
//   0x102008 SetField1E4
//   0x102020 CallWithField198_102020
//   0x102040 BlendMotions_102040
//   0x102120 CallIfField2A4_102120
//   0x102148 Apply_102148
//   0x1021E8 Start_1021E8
//   0x102258 StartAnim_102258
//   0x102330 Apply_102330
//   0x1023E0 ReturnArg
//   0x1023E8 Attach_1023E8
//   0x1024A8 Start_1024A8
//   0x1024F8 ClearCurrentSlot198

// ===== 0x100000 Construct_100000 (was 00100000_Construct_100000.cpp) =====
// 0x100000 Construct_100000(obj, clump): the animated object's constructor: the base (Construct_13B6A8
// (0x13B6A8)), the vtables (+0x3C 0x689548, +0x48 0x689330, +0x84 0x689508, +0x34 0x689450), a short busy loop, then
// the
// fields: +0x1C0 / +0x1C4 = 1, +0x290 = +0xDC = +0xE0 = 1, +0x1A0 .. +0x1AC and +0x260 = -1, +0x218 = clump, the rest
// 0.
// The clump's hierarchy (Query2266F0_206F90 (0x206F90)(+0xC4), kept in +0xEC; Call255168_206FC0 (0x206FE8)) gets two
// animation players (CreateElementArray_276380 (0x276380), SetFields18_276450 (0x276450) with the callback 0x1023E8)
// in
// the blocks +0x100 / +0x140 (their words cleared, +0x188 / +0x18C = 0), SetFlag4000_1018D8 (0x1018D8)(obj, 0) before
// and
// FlipBuffersDC_101890 (0x101890) after; the hierarchy's own player gets 0x1023E0; every bone matrix is reset to the
// identity (+0xC |= 0x20003). +0x26C / +0x270 are the first two entries of the table at 0x338658
// (GetTable338658Entry44_1620A8
// (0x1620A8)), +0x214 a new record (NewRecord_108298 (0x108298)(+0xC4)), +0x1D0 = 1, +0x198 the hierarchy's player
// (with
// 0x1023E8 again), +0x2B0 = 0, +0x300 = 1. Returns obj.
#include "ps2x_decomp.h"
namespace fn_00100000 {
PS2X_DECOMP(0x100000, Construct_100000, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), clump = arg(ctx, 1);
    const Frame frame(ctx, 0x60);
    call(rdram, ctx, runtime, 0x13B6A8u, {obj, clump});
    g.st32(obj + 0x3C, 0x689548u);
    g.st32(obj + 0x48, 0x689330u);
    g.st32(obj + 0x84, 0x689508u);
    g.st32(obj + 0x34, 0x689450u);
    g.st32(obj + 0xD8, 0);
    // (the game spins in an empty loop twice here; it touches nothing)
    const float one = 1.0f;
    g.stf(obj + 0x1C4, one);
    g.st32(obj + 0x290, 1);
    g.stf(obj + 0x1C0, one);
    g.st32(obj + 0x1AC, 0xFFFFFFFFu);
    g.st32(obj + 0x218, clump);
    for (uint32_t o : {0x260u, 0x1A0u, 0x1A4u, 0x1A8u})
        g.st32(obj + o, 0xFFFFFFFFu);
    for (uint32_t o : {0x25Cu, 0x264u, 0x268u, 0x26Cu, 0x28Cu, 0x2ACu, 0xE4u, 0x1C8u, 0x1CCu, 0x1E0u, 0x1E4u, 0x1D8u,
                       0x1DCu, 0x29Cu, 0x210u, 0x1F4u, 0x1F8u, 0x1F0u, 0x204u, 0x208u, 0x200u, 0x1B4u, 0x1B0u, 0x1BCu,
                       0x1B8u, 0x2A4u, 0x2A0u, 0xF0u, 0x2A8u, 0x294u, 0x298u})
        g.st32(obj + o, 0);
    g.st32(obj + 0xE0, 1);
    g.st32(obj + 0xDC, 1);
    // a1 / a2: the store base and the loop's end mark, still in their registers
    setReg(ctx, 5, obj + 0x200);
    setReg(ctx, 6, 0xFFFFFFFFu);
    const uint32_t tree = call(rdram, ctx, runtime, 0x206F90u, {g.ld32(obj + 0xC4)});
    g.st32(obj + 0xEC, tree);
    call(rdram, ctx, runtime, 0x206FE8u, {g.ld32(obj + 0xC4), tree});
    call(rdram, ctx, runtime, 0x1018D8u, {obj, 0});
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t block = obj + 0x110 + 0x40 * k;
        const uint32_t hierarchy = g.ld32(obj + 0xEC);
        const uint32_t players = call(rdram, ctx, runtime, 0x276380u,
                                      {g.ld32(hierarchy + 4), g.ld32(g.ld32(hierarchy + 0x20) + 0x20)});
        g.st32(block + 0x18, players);
        call(rdram, ctx, runtime, 0x276450u, {players, 0x1023E8u, obj});
        for (int32_t o : {-8, -0xC, -0x10, 8, 4, 0, 0x10, 0x14, 0x1C, 0x20, 0x24})
            g.st32(block + o, 0);
        g.st32(obj + 0x188 + 4 * k, 0);
    }
    call(rdram, ctx, runtime, 0x101890u, {obj});
    call(rdram, ctx, runtime, 0x276450u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), 0x1023E0u, obj});
    int32_t i = 0;
    for (; i < static_cast<int32_t>(g.ld32(g.ld32(obj + 0xEC) + 4)); ++i)
    {
        auto bone = [&]() { return g.ld32(g.ld32(obj + 0xEC) + 8) + 0x40 * i; };
        uint32_t m = bone();
        g.stf(m + 0, one);
        g.stf(m + 0x28, one);
        g.stf(m + 0x14, one);
        m = bone();
        for (uint32_t o : {4u, 0x10u, 8u})
            g.stf(m + o, 0.0f);
        m = bone();
        for (uint32_t o : {0x18u, 0x24u, 0x20u})
            g.stf(m + o, 0.0f);
        m = bone();
        for (uint32_t o : {0x30u, 0x38u, 0x34u})
            g.stf(m + o, 0.0f);
        m = bone();
        g.st32(m + 0xC, g.ld32(m + 0xC) | 0x20003u);
        // a1 / a3: the bone and the flags, left in their registers
        setReg(ctx, 5, m);
        setReg(ctx, 7, 0x20003u);
    }
    setReg(ctx, 6, static_cast<uint32_t>(i)); // a2: the loop count
    g.st32(obj + 0x26C, call(rdram, ctx, runtime, 0x1620A8u, {0}));
    g.st32(obj + 0x270, call(rdram, ctx, runtime, 0x1620A8u, {1}));
    g.st32(obj + 0x214, call(rdram, ctx, runtime, 0x108298u, {g.ld32(obj + 0xC4)}));
    g.st32(obj + 0x1D0, 1);
    const uint32_t player = g.ld32(g.ld32(obj + 0xEC) + 0x20);
    g.st32(obj + 0x198, player);
    call(rdram, ctx, runtime, 0x276450u, {player, 0x1023E8u, obj});
    ctx->f[0] = one;
    g.st32(obj + 0x2B0, 0);
    g.stf(obj + 0x300, ctx->f[0]);
    ret(ctx, obj);
}
} // namespace fn_00100000

// ===== 0x100340 Destruct_100340 (was 00100340_Destruct_100340.cpp) =====
// 0x100340 Destruct_100340(obj, x): the destructor body: the vtables 0x689548 (+0x3C), 0x689330 (+0x48), 0x689508
// (+0x84) and 0x689450 (+0x34) go back in, a child at +0x214 is released (func_1081F0 (0x1081F0)(it, 3)) and cleared,
// func_103540 (0x103540)(obj), StopSounds_1035B8(obj, 1), func_102E60 (0x102E60)(*0x338280, obj), +0x25C = 0, the
// +0xE4 entries (0x60 bytes at +0xD8) with +0x24 set get +0x24 and +0x58 cleared and the count goes to 0; the two
// anims
// +0x128/+0x168 and +0x188/+0x18C are freed with func_276428 (0x276428), +0xF0 with func_2503D0 (0x2503D0), +0xD8
// with
// func_202350 (0x202350), +0x218 = 0, then the base destructor func_13B858 (0x13B858)(obj, x)
#include "ps2x_decomp.h"
namespace fn_00100340 {
PS2X_DECOMP(0x100340, Destruct_100340, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t child = g.ld32(obj + 0x214);
    g.st32(obj + 0x3C, 0x689548u);
    g.st32(obj + 0x48, 0x689330u);
    g.st32(obj + 0x84, 0x689508u);
    g.st32(obj + 0x34, 0x689450u);
    setReg(ctx, 7, child);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x1081F0u, {child, 3});
        g.st32(obj + 0x214, 0);
    }
    call(rdram, ctx, runtime, 0x103540u, {obj});
    call(rdram, ctx, runtime, 0x1035B8u, {obj, 1});
    call(rdram, ctx, runtime, 0x102E60u, {g.ld32(0x338280u), obj});
    g.st32(obj + 0x25C, 0);
    uint32_t i = 0;
    for (; i < g.ld32(obj + 0xE4); ++i)
    {
        const uint32_t e = g.ld32(obj + 0xD8) + i * 0x60;
        if (g.ld32(e + 0x24) == 0)
            continue;
        g.st32(e + 0x24, 0);
        g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x58, 0);
    }
    g.st32(obj + 0xE4, 0);
    setReg(ctx, 5, i);
    setReg(ctx, 6, obj + 0x188);
    for (uint32_t k = 0; k < 2; ++k)
    {
        call(rdram, ctx, runtime, 0x276428u, {g.ld32(obj + k * 0x40 + 0x128)});
        const uint32_t other = g.ld32(obj + 0x188 + k * 4);
        if (other != 0)
        {
            call(rdram, ctx, runtime, 0x276428u, {other});
            g.st32(obj + 0x188 + k * 4, 0);
        }
        g.st32(obj + k * 0x40 + 0x128, 0);
    }
    if (g.ld32(obj + 0xF0) != 0)
    {
        call(rdram, ctx, runtime, 0x2503D0u, {g.ld32(obj + 0xF0)});
        g.st32(obj + 0xF0, 0);
    }
    if (g.ld32(obj + 0xD8) != 0)
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 0xD8)});
    g.st32(obj + 0xD8, 0);
    g.st32(obj + 0x218, 0);
    call(rdram, ctx, runtime, 0x13B858u, {obj, x});
    retVoid(ctx);
}
} // namespace fn_00100340

// ===== 0x1004C8 ReadRecords_1004C8 (was 001004c8_ReadRecords_1004C8.cpp) =====
// 0x1004C8 ReadRecords_1004C8(obj, x): the base reader func_13B438 (0x13B438)(obj, x); without a table at
// +0xD8 one is made: +0xE8 = 0xC0 entries when +0x44 is 1, else 0x30, of 0x60 bytes each (func_202490 (0x202490)(n *
// 0x60, 2)), each with its byte +0 and words +0x20, +0x24, +0x58, +0x5C cleared; then for each record r of kind 0
// that
// func_1FC700 (0x1FC700)(&cursor, x, *0x701A68) finds: func_100698 (0x100698)(obj, r + 8); while still looking, the
// name is split (func_2018F0 (0x2018F0)) and the search stops at the first key func_197160 (0x197160)(0x6892E0, key)
// does not know; after that, each name is split again and the target func_1654F8 (0x1654F8)(*0x338668, r + 8) with
// +0x660 set goes to func_102600 (0x102600)(obj, target)
#include "ps2x_decomp.h"
namespace fn_001004c8 {
PS2X_DECOMP(0x1004C8, ReadRecords_1004C8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    const Frame frame(ctx, 0x80);
    const uint32_t cursor = frame.at(0);
    call(rdram, ctx, runtime, 0x13B438u, {obj, x});
    if (g.ld32(obj + 0xD8) == 0)
    {
        const uint32_t n = g.ld32(obj + 0x44) == 1 ? 0xC0u : 0x30u;
        g.st32(obj + 0xE8, n);
        setReg(ctx, 6, 0xC0); // a2 holds the larger count from the selection
        g.st32(obj + 0xD8, call(rdram, ctx, runtime, 0x202490u, {n * 0x60, 2}));
        for (uint32_t i = 0; i < g.ld32(obj + 0xE8); ++i)
        {
            g.st8(g.ld32(obj + 0xD8) + i * 0x60, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x20, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x24, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x58, 0);
            g.st32(g.ld32(obj + 0xD8) + i * 0x60 + 0x5C, 0);
        }
    }
    call(rdram, ctx, runtime, 0x1FC700u, {cursor, x, g.ld32(0x701A68u)});
    uint32_t looking = 1;
    uint32_t v0 = 0;
    if (g.ld32(g.ld32(cursor)) != 0)
    {
        do
        {
            const uint32_t r = g.ld32(cursor);
            if (g.ld32(r + 4) == 0)
            {
                call(rdram, ctx, runtime, 0x100698u, {obj, r + 8});
                if (looking != 0)
                {
                    call(rdram, ctx, runtime, 0x2018F0u, {r + 8, frame.at(0x10), 0, frame.at(0x14)});
                    if (call(rdram, ctx, runtime, 0x197160u, {0x6892E0u, g.ld32(frame.at(0x10))}) == 0)
                        --looking;
                }
                else
                {
                    call(rdram, ctx, runtime, 0x2018F0u, {r + 8, frame.at(0x18), 0, frame.at(0x1C)});
                    const uint32_t target = call(rdram, ctx, runtime, 0x1654F8u, {g.ld32(0x338668u), r + 8});
                    if (target != 0 && g.ld32(target + 0x660) != 0)
                        call(rdram, ctx, runtime, 0x102600u, {obj, target});
                }
            }
            g.st32(cursor, r + g.ld32(r));
            call(rdram, ctx, runtime, 0x1FC320u, {cursor, 1});
        } while (g.ld32(g.ld32(cursor)) != 0);
        v0 = g.ld32(cursor);
    }
    ret(ctx, v0);
}
} // namespace fn_001004c8

// ===== 0x100698 AddEntry_100698 (was 00100698_AddEntry_100698.cpp) =====
// 0x100698 AddEntry_100698(obj, name): the name is split (func_2018F0 (0x2018F0)(name, &key, 0, &label)); a
// known key (func_197160 (0x197160)(0x6892E8, key)) whose id e->+0x18 is not yet among the +0xE4 entries (0x60 bytes
// each at +0xD8, id at +0x24) is added: {+0x20 = -1, +0x24 = id}; with a label, the label is copied in (func_312FA8
// (0x312FA8)(entry, label, 0x20)), +0x20 = func_197100 (0x197100)(label, 0x20), and a label that func_317470
// (0x317470)
// finds 0x689300, 0x689310 or 0x689320 in marks +0x5C = 1 and obj +0x2A0 = 1; +0x58 = 0 and the count goes up. Then,
// with +0x1A0 = -1 and entries present, func_101D38 (0x101D38)(obj, 0, 1, 0, 0, 0, 0) picks one
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
namespace fn_00100698 {
PS2X_DECOMP(0x100698, AddEntry_100698, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    const uint32_t key = frame.at(0), label = frame.at(4);
    const auto finish = [&]()
    {
        if (g.ld32(obj + 0x1A0) != 0xFFFFFFFFu)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (g.ld32(obj + 0xE4) == 0)
        {
            ret(ctx, 0);
            return;
        }
        (static_cast<void>(call(rdram, ctx, runtime, 0x101D38u, {obj, 0, 1, 0, 0, 0, 0})), retVoid(ctx));
    };
    const uint32_t entry = call(rdram, ctx, runtime, 0x2018F0u, {name, key, 0, label});
    if (entry == 0 || call(rdram, ctx, runtime, 0x197160u, {0x6892E8u, g.ld32(key)}) == 0)
    {
        finish();
        return;
    }
    const uint32_t id = g.ld32(entry + 0x18);
    for (uint32_t i = 0; i < g.ld32(obj + 0xE4); ++i)
    {
        if (g.ld32(g.ld32(obj + 0xD8) + 0x24 + i * 0x60) == id)
        {
            ret(ctx, 1);
            return;
        }
    }
    const auto slot = [&]() { return g.ld32(obj + 0xD8) + g.ld32(obj + 0xE4) * 0x60; };
    g.st32(slot() + 0x24, id);
    g.st32(slot() + 0x20, 0xFFFFFFFFu);
    if (g.ld32(label) != 0)
    {
        call(rdram, ctx, runtime, 0x312FA8u, {slot(), g.ld32(label), 0x20});
        const uint32_t hash = call(rdram, ctx, runtime, 0x197100u, {g.ld32(label), 0x20});
        g.st32(slot() + 0x20, hash);
        if (call(rdram, ctx, runtime, 0x317470u, {g.ld32(label), 0x689300u}) != 0 ||
            call(rdram, ctx, runtime, 0x317470u, {g.ld32(label), 0x689310u}) != 0 ||
            call(rdram, ctx, runtime, 0x317470u, {g.ld32(label), 0x689320u}) != 0)
        {
            g.st32(slot() + 0x5C, 1);
            g.st32(obj + 0x2A0, 1);
        }
    }
    g.st32(slot() + 0x58, 0);
    g.st32(obj + 0xE4, g.ld32(obj + 0xE4) + 1);
    finish();
}
} // namespace fn_00100698

// ===== 0x100880 SetupAnims_100880 (was 00100880_SetupAnims_100880.cpp) =====
// 0x100880 SetupAnims_100880(obj): func_13B928 (0x13B928)(obj); when +0x2A0 is set: with the skeleton s =
// func_101A20 (0x101A20)(obj, 1), +0xF0 = func_250480 (0x250480)(obj->+0xEC, s, obj->+0xEC->+0, -1), the two anims
// +0x188/+0x18C = func_276590 (0x276590)(+0x128 / +0x168, s, +0xF0->+4, -1) each get the callback 0x1024A8
// (func_276450
// (0x276450)(it, 0x1024A8, obj)), so does +0x19C = +0xF0->+0x20; the slot +0xE0 flips, +0x194 / +0x190 get the old
// and new
// slot's anim (+0x19C too when +0x1D4 is 0); the first of the +0xE4 entries (0x60 bytes at +0xD8) with +0x5C set is
// started (func_275570 (0x275570)(+0xF0->+0x20, entry->+0x24), func_276498 (0x276498) with 0.0f, +0x1A8 = its index);
// +0x1D4 = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_00100880 {
PS2X_DECOMP(0x100880, SetupAnims_100880, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x13B928u, {obj});
    setReg(ctx, 2, g.ld32(obj + 0x2A0));
    if (g.ld32(obj + 0x2A0) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t skeleton = call(rdram, ctx, runtime, 0x101A20u, {obj, 1});
    const uint32_t source = g.ld32(obj + 0xEC);
    g.st32(obj + 0xF0, call(rdram, ctx, runtime, 0x250480u, {source, skeleton, g.ld32(source), 0xFFFFFFFFu}));
    for (uint32_t k = 0; k < 2; ++k)
    {
        const uint32_t from = g.ld32(obj + 0x128 + k * 0x40);
        const uint32_t base = g.ld32(g.ld32(obj + 0xF0) + 4);
        const uint32_t anim = call(rdram, ctx, runtime, 0x276590u, {from, skeleton, base, 0xFFFFFFFFu});
        g.st32(obj + 0x188 + k * 4, anim);
        call(rdram, ctx, runtime, 0x276450u, {anim, 0x1024A8u, obj});
    }
    const uint32_t clump = g.ld32(g.ld32(obj + 0xF0) + 0x20);
    g.st32(obj + 0x19C, clump);
    call(rdram, ctx, runtime, 0x276450u, {clump, 0x1024A8u, obj});
    const uint32_t slot = g.ld32(obj + 0xE0);
    const uint32_t started = g.ld32(obj + 0x1D4);
    g.st32(obj + 0xE0, slot ^ 1);
    g.st32(obj + 0x194, g.ld32(obj + 0x188 + slot * 4));
    const uint32_t next = g.ld32(obj + 0x188 + (slot ^ 1) * 4);
    g.st32(obj + 0x190, next);
    if (started == 0)
        g.st32(obj + 0x19C, next);
    const uint32_t count = g.ld32(obj + 0xE4);
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t e = g.ld32(obj + 0xD8) + i * 0x60;
        if (g.ld32(e + 0x5C) == 0)
            continue;
        call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(e + 0x24)});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
        g.st32(obj + 0x1A8, i);
        break;
    }
    g.st32(obj + 0x1D4, 1);
    ret(ctx, 1);
}
} // namespace fn_00100880

// ===== 0x100A10 PlayAnim_100A10 (was 00100a10_PlayAnim_100A10.cpp) =====
// 0x100A10 PlayAnim_100A10(obj, anim, a2 = +0x1E0 value, a3 = slot +0x2C, t0 = slot +0x30, t1 = keep +0x2A4,
// t2 = slot +0x34 and keep the frame matrix, f12 = blend time): starts animation anim (records of 0x60 bytes at
// +0xD8)
// on obj's two animation slots (+0x100 + 0x40 * i; +0xDC the current one, +0x180 / +0x184 the new / old slot). After
// ApplyRootMotion_1015B8 (0x1015B8) when +0x29C is set: a blend time under 1/60 switches at once (+0x1A0 = anim,
// +0x1A4 =
// -1, +0x1B4 = 0, the new slot's pose is the main one: _275570 (0x275570), StepTowards_276498 (0x276498)); otherwise
// the pending anim (+0x1A4) becomes the current (or StartAnim_102258 (0x102258) when there is none), the old pose is
// copied into the new slot (CopyImagePixels_276460 (0x276460), the second image's rows too with MemCopy1D7F70_1D7F70
// (0x1D7F70) when +0x2A4 is set), +0x1A4 = anim and +0x1B0 / +0x1B4 = blend time. Either way the new slot is cleared
// and takes a3 / t0 / t2, the frame matrix (+0x40) is kept at +0x2C0 when t2 is set, +0x1C8 = +0x2A8 = 1 and +0x2A4 =
// 0
// unless t1. Returns 1.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00100a10 {
PS2X_DECOMP(0x100A10, PlayAnim_100A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1), value = arg(ctx, 2), slotWord = arg(ctx, 3);
    const uint32_t slotTime = arg(ctx, 4), keepCopy = arg(ctx, 5), slotLink = arg(ctx, 6);
    const float blend = ctx->f[12];
    const Frame frame(ctx, 0x90);
    const uint32_t kNoAnim = 0xFFFFFFFFu;
    const bool instant = setCC(ctx, FPU_C_LT_S(blend, asFloat(0x3C888889u))); // 1/60
    if (g.ld32(obj + 0x29C) != 0)
        call(rdram, ctx, runtime, 0x1015B8u, {obj});
    if (!instant)
    {
        const uint32_t pending = g.ld32(obj + 0x1A4);
        if (pending == kNoAnim)
        {
            call(rdram, ctx, runtime, 0x102258u, {obj});
        }
        else
        {
            g.st32(obj + 0x1A0, pending);
            if (g.ld32(obj + 0x2A4) != 0)
            {
                const uint32_t newPose = g.ld32(g.ld32(obj + 0x180) + 0x28);
                call(rdram, ctx, runtime, 0x276460u, {newPose, g.ld32(g.ld32(obj + 0xEC) + 0x20)});
                const uint32_t dst = g.ld32(g.ld32(obj + 0x180) + 0x28), src = g.ld32(g.ld32(obj + 0xF0) + 0x20);
                const uint32_t dstPitch = g.ld32(dst + 0x24);
                setReg(ctx, 7, dst); // a3 / t0: left
                setReg(ctx, 8, dstPitch);
                const uint32_t at = g.ld32(src + 0x34) * dstPitch + dst + 0x4C;
                call(rdram, ctx, runtime, 0x1D7F70u, {at, src + 0x4C, g.ld32(src + 0x24) * g.ld32(src + 0x2C)});
            }
            else
            {
                const uint32_t newPose = g.ld32(g.ld32(obj + 0x180) + 0x28);
                call(rdram, ctx, runtime, 0x276460u, {newPose, g.ld32(g.ld32(obj + 0x184) + 0x28)});
            }
        }
    }
    // switch slots: the current becomes the old one
    const uint32_t current = g.ld32(obj + 0xDC), other = current ^ 1;
    const uint32_t oldMain = g.ld32(obj + 0x1D0);
    if (instant)
    {
        g.st32(obj + 0x1A0, anim);
        g.st32(obj + 0x1A4, kNoAnim);
        g.st32(obj + 0x1B4, 0);
    }
    else
    {
        g.st32(obj + 0x1A4, anim);
        g.stf(obj + 0x1B4, blend);
        g.stf(obj + 0x1B0, blend);
    }
    g.st32(obj + 0x184, obj + 0x100 + (current << 6));
    g.st32(obj + 0xDC, other);
    const uint32_t slot = obj + 0x100 + (other << 6);
    g.st32(obj + 0x180, slot);
    if (oldMain == 0)
        g.st32(obj + 0x198, g.ld32(slot + 0x28));
    if (instant)
        setReg(ctx, 6, oldMain); // a2: left
    g.st32(g.ld32(obj + 0x180) + 0x2C, slotWord);
    for (uint32_t o : {0x0u, 0x8u, 0x4u, 0x14u, 0x18u, 0x10u, 0x20u, 0x24u})
        g.st32(g.ld32(obj + 0x180) + o, 0);
    g.st32(g.ld32(obj + 0x180) + 0x30, slotTime);
    g.st32(g.ld32(obj + 0x180) + 0x34, slotLink);
    if (slotLink != 0)
    {
        const uint32_t matrix = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t o = 0; o < 0x40; o += 4)
            g.st32(obj + 0x2C0 + o, g.ld32(matrix + o));
        setReg64(ctx, 6, g.ld64(matrix + 0x38)); // a2: left by the copy
    }
    // the new slot's pose gets the animation
    const uint32_t pose = instant ? g.ld32(g.ld32(obj + 0xEC) + 0x20) : g.ld32(g.ld32(obj + 0x180) + 0x28);
    const uint32_t started = instant ? g.ld32(obj + 0x1A0) : g.ld32(obj + 0x1A4);
    call(rdram, ctx, runtime, 0x275570u, {pose, g.ld32(g.ld32(obj + 0xD8) + started * 0x60 + 0x24)});
    ctx->f[12] = 0.0f;
    const uint32_t poseNow = instant ? g.ld32(g.ld32(obj + 0xEC) + 0x20) : g.ld32(g.ld32(obj + 0x180) + 0x28);
    call(rdram, ctx, runtime, 0x276498u, {poseNow});
    if (instant)
    {
        g.st32(obj + 0x1D0, 1);
        g.st32(obj + 0x198, g.ld32(g.ld32(obj + 0xEC) + 0x20));
    }
    g.st32(obj + 0x1E0, value);
    g.st32(obj + 0x2A8, 1);
    g.st32(obj + 0x1C8, 1);
    if (keepCopy == 0)
        g.st32(obj + 0x2A4, 0);
    ret(ctx, 1);
}
} // namespace fn_00100a10

// ===== 0x100E50 PlayAnimation_100E50 (was 00100e50_PlayAnimation_100E50.cpp) =====
// 0x100E50 PlayAnimation_100E50(obj, anim, flag, f12 blend): swaps the two motion slots (+0x188[+0xE0]: the old
// one to +0x194, the new one to +0x190, and to +0x19C when nothing played, +0x1D4) and starts anim's motion ((+0xD8 +
// anim * 0x60)->+0x24, func_275570 (0x275570), then func_276498 (0x276498)(.., 0)). Under 1/60 s of blend it plays on
// the model's own slot ((+0xF0)->+0x20) with no blend (+0x1AC = -1, +0x1A8 = anim); otherwise the old motion is kept
// (func_276460 (0x276460) or func_102330 (0x102330)) and blended over +0x1B8 / +0x1BC. Sets +0x1CC, +0x1E4 = flag,
// +0x2A4. Returns 1.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00100e50 {
PS2X_DECOMP(0x100E50, PlayAnimation_100E50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1), flag = arg(ctx, 2);
    const float blend = ctx->f[12];
    const uint32_t slots = obj + 0x188;
    auto swapSlots = [&]() {
        const uint32_t side = g.ld32(obj + 0xE0);
        const uint32_t old = g.ld32(slots + (side << 2));
        g.st32(obj + 0xE0, side ^ 1);
        g.st32(obj + 0x194, old);
        const uint32_t fresh = g.ld32(slots + ((side ^ 1) << 2));
        g.st32(obj + 0x190, fresh);
        if (g.ld32(obj + 0x1D4) == 0)
            g.st32(obj + 0x19C, fresh);
    };
    auto motionOf = [&](uint32_t index) { return g.ld32(index * 0x60 + g.ld32(obj + 0xD8) + 0x24); };
    if (setCC(ctx, FPU_C_OLT_S(blend, asFloat(0x3C888889u)))) // 1/60
    {
        g.st32(obj + 0x1A8, anim);
        g.st32(obj + 0x1AC, 0xFFFFFFFFu);
        swapSlots();
        call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), motionOf(anim)});
        ctx->f[12] = 0.0f;
        call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
        const uint32_t model = g.ld32(obj + 0xF0);
        setReg(ctx, 5, model);
        setReg(ctx, 4, g.ld32(model + 0x20));
        g.st32(obj + 0x1CC, 1);
        g.st32(obj + 0x19C, g.ld32(model + 0x20));
        g.st32(obj + 0x1E4, flag);
        g.st32(obj + 0x1D4, 1);
        g.st32(obj + 0x2A4, 1);
        setReg(ctx, 3, 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t last = g.ld32(obj + 0x1AC);
    if (last != 0xFFFFFFFFu)
    {
        g.st32(obj + 0x1A8, last);
        call(rdram, ctx, runtime, 0x276460u, {g.ld32(obj + 0x190), g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    }
    else
        call(rdram, ctx, runtime, 0x102330u, {obj, anim});
    g.st32(obj + 0x1AC, anim);
    g.stf(obj + 0x1BC, blend);
    g.stf(obj + 0x1B8, blend);
    swapSlots();
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x190), motionOf(g.ld32(obj + 0x1AC))});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + 0x190)});
    g.st32(obj + 0x1E4, flag);
    g.st32(obj + 0x1CC, 1);
    g.st32(obj + 0x2A4, 1);
    setReg(ctx, 3, 1);
    ret(ctx, 1);
}
} // namespace fn_00100e50

// ===== 0x101008 UpdateMotion_101008 (was 00101008_UpdateMotion_101008.cpp) =====
// 0x101008 UpdateMotion_101008(obj, f12 dt): when func_203480 (0x203480)(obj) allows it, the two motion steps
// are dt * +0x1C0 * +0x300 and dt * +0x1C4 * +0x300. With the main motion on (+0x1C8 == 1) it advances (func_275930
// (0x275930)(+0x198), func_101200 (0x101200)), and the two blends (+0x1B4 over +0x1B0 between the motions +0x180 /
// +0x184 of the model +0xEC; +0x1BC over +0x1B8 between +0x190 / +0x194 of +0xF0) run down with func_2764E0
// (0x2764E0),
// ending with func_102148 (0x102148) / func_1021E8 (0x1021E8); then func_250BC8 (0x250BC8)(+0xEC). The second motion
// (+0x2A4, +0x1CC) advances the same way (+0x19C, func_250BC8(+0xF0)); with either on, func_102B50 (0x102B50)(obj)
// and
// func_107F58 (0x107F58)(+0x214) when set. Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00101008 {
PS2X_DECOMP(0x101008, UpdateMotion_101008, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    if (call(rdram, ctx, runtime, 0x203480u, {obj}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[2] = g.ldf(obj + 0x300);
    ctx->f[0] = FPU_MUL_S(g.ldf(obj + 0x1C0), ctx->f[2]);
    ctx->f[1] = FPU_MUL_S(g.ldf(obj + 0x1C4), ctx->f[2]);
    const float step = FPU_MUL_S(dt, ctx->f[0]);
    const float step2 = FPU_MUL_S(dt, ctx->f[1]);
    const float zero = 0.0f;
    if (g.ld32(obj + 0x1C8) == 1)
    {
        ctx->f[12] = step;
        g.st32(obj + 0x1D8, 0);
        call(rdram, ctx, runtime, 0x275930u, {g.ld32(obj + 0x198)});
        call(rdram, ctx, runtime, 0x101200u, {obj});
        ctx->f[0] = g.ldf(obj + 0x1B4);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])) && g.ld32(obj + 0x1A4) != 0xFFFFFFFFu)
        {
            ctx->f[12] = divide(ctx->f[0], g.ldf(obj + 0x1B0));
            const uint32_t model = g.ld32(obj + 0xEC);
            call(rdram, ctx, runtime, 0x2764E0u,
                 {g.ld32(model + 0x20), g.ld32(g.ld32(obj + 0x180) + 0x28), g.ld32(g.ld32(obj + 0x184) + 0x28)});
            ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1B4), step);
            g.stf(obj + 0x1B4, ctx->f[0]);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                const uint32_t was = g.ld32(obj + 0x1A4);
                g.st32(obj + 0x1A4, 0xFFFFFFFFu);
                g.st32(obj + 0x1A0, was);
                call(rdram, ctx, runtime, 0x102148u, {obj});
            }
        }
        ctx->f[0] = g.ldf(obj + 0x1BC);
        if (setCC(ctx, FPU_C_OLT_S(zero, ctx->f[0])) && g.ld32(obj + 0x1AC) != 0xFFFFFFFFu)
        {
            ctx->f[12] = divide(ctx->f[0], g.ldf(obj + 0x1B8));
            const uint32_t model = g.ld32(obj + 0xF0);
            call(rdram, ctx, runtime, 0x2764E0u, {g.ld32(model + 0x20), g.ld32(obj + 0x190), g.ld32(obj + 0x194)});
            ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0x1BC), step);
            g.stf(obj + 0x1BC, ctx->f[0]);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], zero)))
            {
                const uint32_t was = g.ld32(obj + 0x1AC);
                g.st32(obj + 0x1AC, 0xFFFFFFFFu);
                g.st32(obj + 0x1A8, was);
                call(rdram, ctx, runtime, 0x1021E8u, {obj});
            }
        }
        g.st32(obj + 0x2A8, 0);
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xEC)});
    }
    if (g.ld32(obj + 0x2A4) != 0)
    {
        ctx->f[12] = step2;
        if (g.ld32(obj + 0x1CC) == 1)
        {
            g.st32(obj + 0x1DC, 0);
            call(rdram, ctx, runtime, 0x275930u, {g.ld32(obj + 0x19C)});
        }
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xF0)});
    }
    setReg(ctx, 3, 1);
    if (g.ld32(obj + 0x1C8) != 1)
    {
        const uint32_t second = g.ld32(obj + 0x1CC);
        if (second != 1)
        {
            ret(ctx, second);
            return;
        }
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x102B50u, {obj});
    const uint32_t extra = g.ld32(obj + 0x214);
    if (extra != 0)
        v0 = call(rdram, ctx, runtime, 0x107F58u, {extra});
    else
        setReg(ctx, 4, 0);
    ret(ctx, v0);
}
} // namespace fn_00101008

// ===== 0x101200 TakeRootMotion_101200 (was 00101200_TakeRootMotion_101200.cpp) =====
// 0x101200 TakeRootMotion_101200(obj): takes the root bone's motion out of the animation for this frame. The move
// (+0x1F0) and the turn move (+0x200) are cleared; then by the root-motion block (+0x180) mode: +0x2C moves (the root
// bone of +0x198's frame +0x210 gives its new position, the step is the change from the last one, +0x10, and the bone
// is put back to the origin; the step goes to +0x1F0 unless +0x2AC skips it once), +0x30 the same into +0x200, +0x34
// turns too (the bone's rotation as an angle about the up axis, _293450 (0x293450), 360 less it when the axis points
// down; the change from the last angle +0x24 goes to +0x20 and +0x2B0, the bone's rotation reset). With no animation
// (+0x1C8) the bone and the block are cleared. Returns what the game leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00101200 {
PS2X_DECOMP(0x101200, TakeRootMotion_101200, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    const uint32_t axis = frame.at(0), angle = frame.at(0x10);
    for (uint32_t c = 0; c < 0xC; c += 4)
    {
        g.st32(obj + 0x1F0 + c, 0);
        g.st32(obj + 0x200 + c, 0);
    }
    const uint32_t block = g.ld32(obj + 0x180);
    auto rootBone = [&]() {
        const uint32_t anim = g.ld32(obj + 0x198);
        return anim + g.ld32(obj + 0x210) * g.ld32(anim + 0x24) + 0x4C;
    };
    // the step: the bone's position less the last one (+0x10), which becomes the new last; the bone goes to the origin
    auto takeStep = [&](uint32_t bone) {
        g.stu64(block, g.ldu64(bone + 0x18));
        g.st32(block + 8, g.ld32(bone + 0x20));
        const uint32_t b = g.ld32(obj + 0x180);
        for (uint32_t c = 0; c < 0xC; c += 4)
        {
            ctx->f[0] = g.ldf(b + 0x10 + c);
            g.stf(b + c, FPU_SUB_S(g.ldf(b + c), ctx->f[0]));
        }
        const uint32_t b2 = g.ld32(obj + 0x180);
        g.stu64(b2 + 0x10, g.ldu64(bone + 0x18));
        g.st32(b2 + 0x18, g.ld32(bone + 0x20));
        g.st32(bone + 0x20, 0);
        g.st32(bone + 0x18, 0);
        g.st32(bone + 0x1C, 0);
    };
    auto clearAll = [&](uint32_t bone) {
        g.st32(bone + 0x20, 0);
        g.st32(bone + 0x18, 0);
        g.st32(bone + 0x1C, 0);
        const uint32_t b = g.ld32(obj + 0x180);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.st32(b + c, 0);
        const uint32_t b2 = g.ld32(obj + 0x180);
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.st32(b2 + 0x10 + c, 0);
        return b2 + 0x10;
    };
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    if (g.ld32(block + 0x2C) != 0)
    {
        const uint32_t bone = rootBone();
        if (g.ld32(obj + 0x1C8) == 0)
        {
            ret(ctx, clearAll(bone));
            return;
        }
        takeStep(bone);
        const uint32_t skip = g.ld32(obj + 0x2AC);
        if (skip != 0)
        {
            g.st32(obj + 0x2AC, 0);
            ret(ctx, skip);
            return;
        }
        copy3(obj + 0x1F0, g.ld32(obj + 0x180));
        g.st32(obj + 0x2AC, 0);
        ret(ctx, g.ld32(obj + 0x180));
        return;
    }
    if (g.ld32(block + 0x30) != 0)
    {
        const uint32_t bone = rootBone();
        if (g.ld32(obj + 0x1C8) == 0)
        {
            const uint32_t last = clearAll(bone);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.st32(obj + 0x200 + c, 0);
            ret(ctx, last);
            return;
        }
        takeStep(bone);
        copy3(obj + 0x200, g.ld32(obj + 0x180));
        ret(ctx, g.ld32(obj + 0x180));
        return;
    }
    if (g.ld32(block + 0x34) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t bone = rootBone();
    const uint32_t lastZ = g.ld32(bone + 0x20);
    takeStep(bone);
    setReg(ctx, 7, lastZ); // a3: left from the copy
    call(rdram, ctx, runtime, 0x293450u, {bone + 8, axis, angle});
    const float zero = 0.0f;
    if (setCC(ctx, FPU_C_LT_S(g.ldf(axis + 4), zero)))
        g.stf(angle, FPU_SUB_S(360.0f, g.ldf(angle)));
    g.stf(bone + 0x10, zero);
    g.stf(bone + 0x14, 1.0f);
    g.stf(bone + 0x8, zero);
    g.stf(bone + 0xC, zero);
    const uint32_t b = g.ld32(obj + 0x180);
    g.stf(b + 0x20, FPU_SUB_S(g.ldf(angle), g.ldf(b + 0x24)));
    g.stf(g.ld32(obj + 0x180) + 0x24, g.ldf(angle));
    const uint32_t b2 = g.ld32(obj + 0x180);
    ctx->f[0] = g.ldf(b2 + 0x20);
    g.stf(obj + 0x2B0, ctx->f[0]);
    copy3(obj + 0x1F0, b2);
    setReg64(ctx, 2, g.ldu64(b2));
    retVoid(ctx);
}
} // namespace fn_00101200

// ===== 0x1015B8 ApplyRootMotion_1015B8 (was 001015b8_ApplyRootMotion_1015B8.cpp) =====
// 0x1015B8 ApplyRootMotion_1015B8(obj): the root offset (+0x18..+0x20) of the current key (+0x210 * the stride +0x24,
// from +0x4C) of the motion +0x198 is turned by the matrix func_13C3F8 (0x13C3F8)(obj, &m) and added to its position
// row; the method +0x34/+0x38 (obj, &m) takes it; the offset and +0x29C are cleared.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_001015b8 {
PS2X_DECOMP(0x1015B8, ApplyRootMotion_1015B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x90);
    const uint32_t offset = frame.at(0), m = frame.at(0x10);
    const uint32_t motion = g.ld32(obj + 0x198);
    const uint32_t key = motion + g.ld32(obj + 0x210) * g.ld32(motion + 0x24) + 0x4C;
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(offset + i, g.ld32(key + 0x18 + i));
    call(rdram, ctx, runtime, 0x13C3F8u, {obj, m});
    float px = g.ldf(m + 0x30), py = g.ldf(m + 0x34), pz = g.ldf(m + 0x38);
    for (uint32_t r = 0; r < 3; ++r)
    {
        const float d = g.ldf(offset + 4 * r);
        const uint32_t row = m + 0x10 * r;
        px = FPU_ADD_S(px, FPU_MUL_S(g.ldf(row), d));
        py = FPU_ADD_S(py, FPU_MUL_S(g.ldf(row + 4), d));
        pz = FPU_ADD_S(pz, FPU_MUL_S(g.ldf(row + 8), d));
    }
    g.stf(m + 0x30, px);
    g.stf(m + 0x34, py);
    g.stf(m + 0x38, pz);
    const uint32_t vtable = g.ld32(obj + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
    const uint32_t method = g.ld32(vtable + 0x3C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {obj + delta, m});
    g.st32(key + 0x20, 0);
    g.st32(key + 0x18, 0);
    g.st32(key + 0x1C, 0);
    g.st32(obj + 0x29C, 0);
    ret(ctx, reg(ctx, 2));
}
} // namespace fn_001015b8

// ===== 0x1016E0 FileStatics_1016E0 (was 001016e0_FileStatics_1016E0.cpp) =====
// 0x1016E0 FileStatics_1016E0(initialize, priority): g++'s __static_initialization_and_destruction_0 for one
// source file: on initialize at priority 0xFFFF, the word at 0x6B4204 = func_1FC9A8 (0x1FC9A8)(0x689578); nothing to
// destroy
#include "ps2x_decomp.h"
namespace fn_001016e0 {
PS2X_DECOMP(0x1016E0, FileStatics_1016E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg(ctx, 2, 0xFFFFu);
    if (reg64(ctx, 5) == 0xFFFFu && reg64(ctx, 4) != 0)
    {
        const uint32_t made = call(rdram, ctx, runtime, 0x1FC9A8u, {0x689578u});
        g.st32(0x6B4204u, made);
    }
    retVoid(ctx);
}
} // namespace fn_001016e0

// ===== 0x101718 DoNothing_101718 (was 00101718_DoNothing_101718.cpp) =====
// 0x101718 DoNothing_101718(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00101718 {
PS2X_DECOMP(0x101718, DoNothing_101718, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00101718

// ===== 0x101720 DoNothing_101720 (was 00101720_DoNothing_101720.cpp) =====
// 0x101720 DoNothing_101720(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00101720 {
PS2X_DECOMP(0x101720, DoNothing_101720, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00101720

// ===== 0x101728 Return0_101728 (was 00101728_Return0_101728.cpp) =====
// 0x101728 Return0_101728(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101728 {
PS2X_DECOMP(0x101728, Return0_101728, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101728

// ===== 0x101730 Return1_101730 (was 00101730_Return1_101730.cpp) =====
// 0x101730 Return1_101730(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101730 {
PS2X_DECOMP(0x101730, Return1_101730, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00101730

// ===== 0x101738 Return1_101738 (was 00101738_Return1_101738.cpp) =====
// 0x101738 Return1_101738(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101738 {
PS2X_DECOMP(0x101738, Return1_101738, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00101738

// ===== 0x101740 Return0_101740 (was 00101740_Return0_101740.cpp) =====
// 0x101740 Return0_101740(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101740 {
PS2X_DECOMP(0x101740, Return0_101740, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101740

// ===== 0x101748 Return1_101748 (was 00101748_Return1_101748.cpp) =====
// 0x101748 Return1_101748(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101748 {
PS2X_DECOMP(0x101748, Return1_101748, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00101748

// ===== 0x101750 Return0_101750 (was 00101750_Return0_101750.cpp) =====
// 0x101750 Return0_101750(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101750 {
PS2X_DECOMP(0x101750, Return0_101750, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101750

// ===== 0x101758 Return0_101758 (was 00101758_Return0_101758.cpp) =====
// 0x101758 Return0_101758(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101758 {
PS2X_DECOMP(0x101758, Return0_101758, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101758

// ===== 0x101760 Return1_101760 (was 00101760_Return1_101760.cpp) =====
// 0x101760 Return1_101760(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101760 {
PS2X_DECOMP(0x101760, Return1_101760, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00101760

// ===== 0x101768 Return0_101768 (was 00101768_Return0_101768.cpp) =====
// 0x101768 Return0_101768(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101768 {
PS2X_DECOMP(0x101768, Return0_101768, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101768

// ===== 0x101770 Return0_101770 (was 00101770_Return0_101770.cpp) =====
// 0x101770 Return0_101770(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101770 {
PS2X_DECOMP(0x101770, Return0_101770, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101770

// ===== 0x101778 Return0_101778 (was 00101778_Return0_101778.cpp) =====
// 0x101778 Return0_101778(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101778 {
PS2X_DECOMP(0x101778, Return0_101778, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101778

// ===== 0x101780 Return0_101780 (was 00101780_Return0_101780.cpp) =====
// 0x101780 Return0_101780(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101780 {
PS2X_DECOMP(0x101780, Return0_101780, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101780

// ===== 0x101788 Return0_101788 (was 00101788_Return0_101788.cpp) =====
// 0x101788 Return0_101788(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101788 {
PS2X_DECOMP(0x101788, Return0_101788, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101788

// ===== 0x101790 Return0_101790 (was 00101790_Return0_101790.cpp) =====
// 0x101790 Return0_101790(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101790 {
PS2X_DECOMP(0x101790, Return0_101790, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101790

// ===== 0x101798 Return0_101798 (was 00101798_Return0_101798.cpp) =====
// 0x101798 Return0_101798(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101798 {
PS2X_DECOMP(0x101798, Return0_101798, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_00101798

// ===== 0x1017A0 ReturnFloat0_1017A0 (was 001017a0_ReturnFloat0_1017A0.cpp) =====
// 0x1017A0 ReturnFloat0_1017A0(): returns 0.0 in f0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001017a0 {
PS2X_DECOMP(0x1017A0, ReturnFloat0_1017A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_001017a0

// ===== 0x1017B0 DoNothing_1017B0 (was 001017b0_DoNothing_1017B0.cpp) =====
// 0x1017B0 DoNothing_1017B0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001017b0 {
PS2X_DECOMP(0x1017B0, DoNothing_1017B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001017b0

// ===== 0x1017B8 Return0_1017B8 (was 001017b8_Return0_1017B8.cpp) =====
// 0x1017B8 Return0_1017B8(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001017b8 {
PS2X_DECOMP(0x1017B8, Return0_1017B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001017b8

// ===== 0x1017C0 DoNothing_1017C0 (was 001017c0_DoNothing_1017C0.cpp) =====
// 0x1017C0 DoNothing_1017C0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001017c0 {
PS2X_DECOMP(0x1017C0, DoNothing_1017C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001017c0

// ===== 0x1017C8 DoNothing_1017C8 (was 001017c8_DoNothing_1017C8.cpp) =====
// 0x1017C8 DoNothing_1017C8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001017c8 {
PS2X_DECOMP(0x1017C8, DoNothing_1017C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001017c8

// ===== 0x1017D0 DoNothing_1017D0 (was 001017d0_DoNothing_1017D0.cpp) =====
// 0x1017D0 DoNothing_1017D0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001017d0 {
PS2X_DECOMP(0x1017D0, DoNothing_1017D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001017d0

// ===== 0x1017D8 DoNothing_1017D8 (was 001017d8_DoNothing_1017D8.cpp) =====
// 0x1017D8 DoNothing_1017D8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001017d8 {
PS2X_DECOMP(0x1017D8, DoNothing_1017D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001017d8

// ===== 0x1017E0 DoNothing_1017E0 (was 001017e0_DoNothing_1017E0.cpp) =====
// 0x1017E0 DoNothing_1017E0(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001017e0 {
PS2X_DECOMP(0x1017E0, DoNothing_1017E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001017e0

// ===== 0x1017E8 DoNothing_1017E8 (was 001017e8_DoNothing_1017E8.cpp) =====
// 0x1017E8 DoNothing_1017E8(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_001017e8 {
PS2X_DECOMP(0x1017E8, DoNothing_1017E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_001017e8

// ===== 0x1017F0 Return0_1017F0 (was 001017f0_Return0_1017F0.cpp) =====
// 0x1017F0 Return0_1017F0(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001017f0 {
PS2X_DECOMP(0x1017F0, Return0_1017F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001017f0

// ===== 0x1017F8 Return0_1017F8 (was 001017f8_Return0_1017F8.cpp) =====
// 0x1017F8 Return0_1017F8(): returns 0 (a stub).
#include "ps2x_decomp.h"
namespace fn_001017f8 {
PS2X_DECOMP(0x1017F8, Return0_1017F8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
} // namespace fn_001017f8

// ===== 0x101800 Return1_101800 (was 00101800_Return1_101800.cpp) =====
// 0x101800 Return1_101800(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101800 {
PS2X_DECOMP(0x101800, Return1_101800, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00101800

// ===== 0x101808 DoNothing_101808 (was 00101808_DoNothing_101808.cpp) =====
// 0x101808 DoNothing_101808(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00101808 {
PS2X_DECOMP(0x101808, DoNothing_101808, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00101808

// ===== 0x101810 Return1_101810 (was 00101810_Return1_101810.cpp) =====
// 0x101810 Return1_101810(): returns 1 (a stub).
#include "ps2x_decomp.h"
namespace fn_00101810 {
PS2X_DECOMP(0x101810, Return1_101810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
} // namespace fn_00101810

// ===== 0x101818 DoNothing_101818 (was 00101818_DoNothing_101818.cpp) =====
// 0x101818 DoNothing_101818(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00101818 {
PS2X_DECOMP(0x101818, DoNothing_101818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00101818

// ===== 0x101820 DoNothing_101820 (was 00101820_DoNothing_101820.cpp) =====
// 0x101820 DoNothing_101820(): does nothing (an empty stub).
#include "ps2x_decomp.h"
namespace fn_00101820 {
PS2X_DECOMP(0x101820, DoNothing_101820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00101820

// ===== 0x101880 DoNothing_101880 (was 00101880_DoNothing_101880.cpp) =====
// 0x101880 DoNothing_101880(): an empty method (pointers in the data at 0x1258CC and others; funcs2 starts its entry
// at 0x101828, dead tails).
#include "ps2x_decomp.h"
namespace fn_00101880 {
PS2X_DECOMP(0x101880, DoNothing_101880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
} // namespace fn_00101880

// ===== 0x101890 FlipBuffersDC (was 00101890_FlipBuffersDC.cpp) =====
// 0x101890 FlipBuffersDC(obj): flips obj+0xDC between 0 and 1 and points obj+0x184 / +0x180 at the old / new 64-byte
// half (obj+0x100 + 64 * index); when obj+0x1D0 is 0 also obj+0x198 = +0x28 of the new half (returned). Else returns
// the old half.
#include "ps2x_decomp.h"
namespace fn_00101890 {
PS2X_DECOMP(0x101890, FlipBuffersDC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t cur = g.ld32(obj + 0xDC);
    const uint32_t busy = g.ld32(obj + 0x1D0);
    const uint32_t next = cur ^ 1;
    const uint32_t oldHalf = obj + (cur << 6) + 0x100, newHalf = obj + (next << 6) + 0x100;
    g.st32(obj + 0x184, oldHalf);
    g.st32(obj + 0xDC, next);
    g.st32(obj + 0x180, newHalf);
    if (busy != 0)
        return ret(ctx, oldHalf);
    const uint32_t v = g.ld32(newHalf + 0x28);
    g.st32(obj + 0x198, v);
    ret(ctx, v);
}
} // namespace fn_00101890

// ===== 0x1018D8 SetFlag4000 (was 001018d8_SetFlag4000.cpp) =====
// 0x1018D8 SetFlag4000(obj, off): bit 0x4000 of the word obj+0xEC points to is set when off is 0, cleared otherwise;
// returns that pointer.
#include "ps2x_decomp.h"
namespace fn_001018d8 {
PS2X_DECOMP(0x1018D8, SetFlag4000, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flags = g.ld32(g.ld32(obj + 0xEC));
    const uint32_t changed = reg64(ctx, 5) == 0 ? flags | 0x4000u : flags & ~0x4000u;
    const uint32_t p = g.ld32(obj + 0xEC);
    g.st32(p, changed);
    ret(ctx, p);
}
} // namespace fn_001018d8

// ===== 0x101908 HandleMessage_101908 (was 00101908_HandleMessage_101908.cpp) =====
// 0x101908 HandleMessage_101908(obj, msg): the base class (func_13BA18 (0x13BA18)(obj, msg)); then when msg->+0
// is the word at 0x6F8880, func_101008 (0x101008)(obj, with the float at msg->+4->+8)
#include "ps2x_decomp.h"
namespace fn_00101908 {
PS2X_DECOMP(0x101908, HandleMessage_101908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13BA18u);
    setReg(ctx, 2, 0x700000u);
    if (g.ld32(msg) == g.ld32(0x6F8880u))
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 2, g.ld32(msg + 4));
        ctx->f[12] = g.ldf(g.ld32(msg + 4) + 8);
        call(rdram, ctx, runtime, 0x101008u);
    }
    retVoid(ctx);
}
} // namespace fn_00101908

// ===== 0x101960 Use_101960 (was 00101960_Use_101960.cpp) =====
// 0x101960 Use_101960(obj, x): func_100698 (0x100698)(obj, x); r = func_1654F8 (0x1654F8)(the object at
// 0x338668, x); when r is set and has +0x660, func_102600 (0x102600)(obj, r)
#include "ps2x_decomp.h"
namespace fn_00101960 {
PS2X_DECOMP(0x101960, Use_101960, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4), x = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x100698u);
    setReg64(ctx, 5, x);
    const uint32_t r = call(rdram, ctx, runtime, 0x1654F8u, {g.ld32(0x338668u)});
    if (r != 0)
    {
        setReg(ctx, 2, g.ld32(r + 0x660));
        if (g.ld32(r + 0x660) != 0)
        {
            setReg64(ctx, 4, obj);
            call(rdram, ctx, runtime, 0x102600u, {static_cast<uint32_t>(obj), r});
        }
    }
    retVoid(ctx);
}
} // namespace fn_00101960

// ===== 0x1019C0 Call13B510_1019C0 (was 001019c0_Call13B510_1019C0.cpp) =====
// 0x1019C0 Call13B510_1019C0(a0, a1, a2, a3): func_13B510 (0x13B510) with the same arguments; returns what that
// returns
#include "ps2x_decomp.h"
namespace fn_001019c0 {
PS2X_DECOMP(0x1019C0, Call13B510_1019C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    call(rdram, ctx, runtime, 0x13B510u);
    retVoid(ctx);
}
} // namespace fn_001019c0

// ===== 0x1019E0 SetFlag1C8 (was 001019e0_SetFlag1C8.cpp) =====
// 0x1019E0 SetFlag1C8(obj): obj+0x1C8 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_001019e0 {
PS2X_DECOMP(0x1019E0, SetFlag1C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C8, 1);
    ret(ctx, 1);
}
} // namespace fn_001019e0

// ===== 0x1019F0 ClearFields1C8To208 (was 001019f0_ClearFields1C8To208.cpp) =====
// 0x1019F0 ClearFields1C8To208(obj): clears obj+0x1C8, +0x1F0..+0x1F8 and +0x200..+0x208; returns obj+0x1F0.
#include "ps2x_decomp.h"
namespace fn_001019f0 {
PS2X_DECOMP(0x1019F0, ClearFields1C8To208, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C8, 0);
    g.st32(obj + 0x1F4, 0);
    g.st32(obj + 0x1F8, 0);
    g.st32(obj + 0x1F0, 0);
    g.st32(obj + 0x204, 0);
    g.st32(obj + 0x208, 0);
    g.st32(obj + 0x200, 0);
    ret(ctx, obj + 0x1F0);
}
} // namespace fn_001019f0

// ===== 0x101A20 CallFindIndex16_101A20 (was 00101a20_CallFindIndex16_101A20.cpp) =====
// 0x101A20 CallFindIndex16_101A20(obj): FindIndex16 (0x2506E0)(obj->+0xEC, a1 as it came); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00101a20 {
PS2X_DECOMP(0x101A20, CallFindIndex16_101A20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x2506E0u, {g.ld32(obj + 0xEC)});
    retVoid(ctx);
}
} // namespace fn_00101a20

// ===== 0x101A40 CallFindIndex16_101A40 (was 00101a40_CallFindIndex16_101A40.cpp) =====
// 0x101A40 CallFindIndex16_101A40(obj): FindIndex16 (0x2506E0)(obj->+0xF0, a1 as it came); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00101a40 {
PS2X_DECOMP(0x101A40, CallFindIndex16_101A40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x2506E0u, {g.ld32(obj + 0xF0)});
    retVoid(ctx);
}
} // namespace fn_00101a40

// ===== 0x101A60 Entry64AtEC (was 00101a60_Entry64AtEC.cpp) =====
// 0x101A60 Entry64AtEC(obj, i): list = obj->+0xEC: 0 when i (all 64 bits, unsigned) is not below
// list->+4; else 0x2506A0(list, i) + i * 64
#include "ps2x_decomp.h"
namespace fn_00101a60 {
PS2X_DECOMP(0x101A60, Entry64AtEC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t list = g.ld32(obj + 0xEC);
    if (reg64(ctx, 5) >= sext(g.ld32(list + 4)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = call(rdram, ctx, runtime, 0x2506A0u, {list}); // i (a1) as it came
    ret(ctx, base + (i << 6));
}
} // namespace fn_00101a60

// ===== 0x101AA8 Entry64AtF0 (was 00101aa8_Entry64AtF0.cpp) =====
// 0x101AA8 Entry64AtF0(obj, i): list = obj->+0xF0: 0 when i (all 64 bits, unsigned) is not below
// list->+4; else 0x2506A0(list, i) + i * 64
#include "ps2x_decomp.h"
namespace fn_00101aa8 {
PS2X_DECOMP(0x101AA8, Entry64AtF0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t list = g.ld32(obj + 0xF0);
    if (reg64(ctx, 5) >= sext(g.ld32(list + 4)))
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = call(rdram, ctx, runtime, 0x2506A0u, {list}); // i (a1) as it came
    ret(ctx, base + (i << 6));
}
} // namespace fn_00101aa8

// ===== 0x101AF0 GetRecord64 (was 00101af0_GetRecord64.cpp) =====
// 0x101AF0 GetRecord64(obj, index, out): copies the index-th 64-byte record of the table at obj->+0xEC (count +4,
// records +8) to out. Returns 1, or 0 if index is out of range.
#include "ps2x_decomp.h"
namespace fn_00101af0 {
PS2X_DECOMP(0x101AF0, GetRecord64, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = g.ld32(arg(ctx, 0) + 0xEC), index = arg(ctx, 1), out = arg(ctx, 2);
    if (!(index < g.ld32(table + 4)))
        return ret(ctx, 0);
    const uint32_t src = g.ld32(table + 8) + index * 64;
    for (uint32_t half = 0; half < 64; half += 32) // 32 bytes read, then written, as the original
    {
        uint8_t buf[32];
        for (uint32_t i = 0; i < 32; ++i)
            buf[i] = g.ld8(src + half + i);
        for (uint32_t i = 0; i < 32; ++i)
            g.st8(out + half + i, buf[i]);
    }
    ret(ctx, 1);
}
} // namespace fn_00101af0

// ===== 0x101BA0 FindEntry60ByName (was 00101ba0_FindEntry60ByName.cpp) =====
// 0x101BA0 FindEntry60ByName(obj, name): h = IdHash (0x197100)(name, 0x20); returns the index of the first
// of the obj->+0xE4 entries of obj->+0xD8 (0x60 bytes each, the name at +0, its hash at +0x20, compared as whole
// 64-bit registers) with that hash and strncasecmp (0x317358)(entry, name, 0x20) == 0 (all 64 bits); else -1
#include "ps2x_decomp.h"
namespace fn_00101ba0 {
PS2X_DECOMP(0x101BA0, FindEntry60ByName, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t nameWhole = reg64(ctx, 5);
    setReg64(ctx, 4, nameWhole);
    setReg(ctx, 5, 0x20u);
    call(rdram, ctx, runtime, 0x197100u);
    const uint64_t h = reg64(ctx, 2);
    for (uint32_t i = 0; i < g.ld32(obj + 0xE4); ++i)
    {
        const uint32_t e = g.ld32(obj + 0xD8) + i * 0x60;
        if (h != sext(g.ld32(e + 0x20)))
            continue;
        setReg(ctx, 4, e);
        setReg64(ctx, 5, nameWhole);
        setReg(ctx, 6, 0x20u);
        call(rdram, ctx, runtime, 0x317358u);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00101ba0

// ===== 0x101C50 FindByName_101C50 (was 00101c50_FindByName_101C50.cpp) =====
// 0x101C50 FindByName_101C50(obj, name): with h = the hash function at *0x7310BC called on name: the index of
// the first of the obj->+0xE4 0x60-byte entries at obj->+0xD8 for which func_317358 (0x317358)(entry, name, h) is 0;
// -1 when none
#include "ps2x_decomp.h"
namespace fn_00101c50 {
PS2X_DECOMP(0x101C50, FindByName_101C50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1);
    const uint32_t hashFn = g.ld32(0x7310BCu);
    setReg(ctx, 2, hashFn);
    const uint32_t h = call(rdram, ctx, runtime, hashFn, {name});
    for (uint32_t i = 0; i < g.ld32(obj + 0xE4); ++i)
    {
        if (call(rdram, ctx, runtime, 0x317358u, {g.ld32(obj + 0xD8) + i * 0x60, name, h}) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
} // namespace fn_00101c50

// ===== 0x101CF8 GetRecord60Word24 (was 00101cf8_GetRecord60Word24.cpp) =====
// 0x101CF8 GetRecord60Word24(obj, i): the word at +0x24 of record i (0x60 bytes each) of the array at obj+0xD8, or 0
// for i = -1 (whole register).
#include "ps2x_decomp.h"
namespace fn_00101cf8 {
PS2X_DECOMP(0x101CF8, GetRecord60Word24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == sext(0xFFFFFFFFu))
        return ret(ctx, 0);
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(arg(ctx, 1) * 0x60u + g.ld32(obj + 0xD8) + 0x24));
}
} // namespace fn_00101cf8

// ===== 0x101D28 SetField1E0 (was 00101d28_SetField1E0.cpp) =====
// 0x101D28 SetField1E0(obj, value): obj+0x1E0 = the third argument; returns 1.
#include "ps2x_decomp.h"
namespace fn_00101d28 {
PS2X_DECOMP(0x101D28, SetField1E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    g.st32(obj + 0x1E0, value);
    ret(ctx, 1);
}
} // namespace fn_00101d28

// ===== 0x101D38 StartMotion_101D38 (was 00101d38_StartMotion_101D38.cpp) =====
// 0x101D38 StartMotion_101D38(obj, motion, a2, a3, t0, t1, t2): func_1015B8 (0x1015B8) first when +0x29C is set;
// the two motion slots obj + 0x100 / + 0x140 swap (+0xDC flips; +0x184 = the old one, +0x180 = the new one), +0x1A0 =
// motion, +0x1A4 = -1, +0x1B4 = 0, +0x198 = the new slot's +0x28 when +0x1D0 was 0; the new slot is cleared
// (+0x0..+0x24)
// with +0x2C = a3, +0x30 = t0, +0x34 = t2; with t2 set, the 0x40 bytes at (+0x40)->+0x10 are copied to +0x2C0; then
// func_275570 (0x275570)(+0xEC->+0x20, the +0x24 of entry motion (0x60 bytes each) in +0xD8) and func_276498
// (0x276498)
// (the same, f12 = 0); +0x1D0 = +0x2A8 = +0x1C8 = 1, +0x1E0 = a2, +0x198 = +0xEC->+0x20, +0x2A4 = 0 unless t1;
// returns 1
#include "ps2x_decomp.h"
namespace fn_00101d38 {
PS2X_DECOMP(0x101D38, StartMotion_101D38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), motion = arg(ctx, 1), a2 = arg(ctx, 2), a3 = arg(ctx, 3);
    const uint32_t t0 = arg(ctx, 4), t1 = arg(ctx, 5), t2 = arg(ctx, 6);
    if (g.ld32(obj + 0x29C) != 0)
        call(rdram, ctx, runtime, 0x1015B8u); // the arguments as they came
    const uint32_t was = g.ld32(obj + 0xDC), now = was ^ 1;
    const uint32_t started = g.ld32(obj + 0x1D0);
    g.st32(obj + 0x1A0, motion);
    g.st32(obj + 0x1A4, 0xFFFFFFFFu);
    g.st32(obj + 0x184, obj + 0x100 + (was << 6));
    g.st32(obj + 0x1B4, 0);
    g.st32(obj + 0xDC, now);
    const uint32_t slot = obj + 0x100 + (now << 6);
    g.st32(obj + 0x180, slot);
    if (started == 0)
        g.st32(obj + 0x198, g.ld32(slot + 0x28));
    g.st32(g.ld32(obj + 0x180) + 0x2C, a3);
    for (const uint32_t off : {0x0u, 0x8u, 0x4u, 0x14u, 0x18u, 0x10u, 0x20u, 0x24u})
        g.st32(g.ld32(obj + 0x180) + off, 0);
    g.st32(g.ld32(obj + 0x180) + 0x30, t0);
    g.st32(g.ld32(obj + 0x180) + 0x34, t2);
    setReg(ctx, 6, started);
    if (t2 != 0)
    {
        const uint32_t from = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(obj + 0x2C0 + i, g.ld32(from + i));
        setReg64(ctx, 6, g.ld64(from + 0x38)); // left in a2 by the 64-bit copy
    }
    const uint32_t entry = g.ld32(obj + 0xD8) + g.ld32(obj + 0x1A0) * 0x60;
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), g.ld32(entry + 0x24)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xEC) + 0x20)});
    g.st32(obj + 0x1D0, 1);
    g.st32(obj + 0x1E0, a2);
    g.st32(obj + 0x198, g.ld32(g.ld32(obj + 0xEC) + 0x20));
    g.st32(obj + 0x2A8, 1);
    g.st32(obj + 0x1C8, 1);
    if (t1 == 0)
        g.st32(obj + 0x2A4, 0);
    ret(ctx, 1);
}
} // namespace fn_00101d38

// ===== 0x101F38 SetAnim_101F38 (was 00101f38_SetAnim_101F38.cpp) =====
// 0x101F38 SetAnim_101F38(obj, anim, y): +0x1AC = -1, +0x1A8 = anim, flips the buffer index +0xE0 (the
// old buffer obj->+0x188[old] goes to +0x194, the new one to +0x190, and to +0x19C when +0x1D4 is 0), func_275570
// (0x275570)(obj->+0xF0->+0x20, (obj->+0xD8 + anim * 0x60)->+0x24), func_276498 (0x276498)(obj->+0xF0->+0x20) with
// 0.0f, then +0x1E4 = y, +0x19C = obj->+0xF0->+0x20, +0x1CC, +0x1D4, +0x2A4 = 1; returns 1
#include "ps2x_decomp.h"
namespace fn_00101f38 {
PS2X_DECOMP(0x101F38, SetAnim_101F38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), anim = arg(ctx, 1), y = arg(ctx, 2);
    g.st32(obj + 0x1AC, 0xFFFFFFFFu);
    g.st32(obj + 0x1A8, anim);
    const uint32_t old = g.ld32(obj + 0xE0);
    const uint32_t now = old ^ 1;
    const uint32_t oldBuffer = g.ld32(obj + 0x188 + old * 4);
    g.st32(obj + 0xE0, now);
    g.st32(obj + 0x194, oldBuffer);
    const uint32_t buffer = g.ld32(obj + 0x188 + now * 4);
    g.st32(obj + 0x190, buffer);
    if (g.ld32(obj + 0x1D4) == 0)
        g.st32(obj + 0x19C, buffer);
    const uint32_t entry = anim * 0x60 + g.ld32(obj + 0xD8);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(entry + 0x24), y, oldBuffer});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    g.st32(obj + 0x1E4, y);
    g.st32(obj + 0x1CC, 1);
    g.st32(obj + 0x19C, g.ld32(g.ld32(obj + 0xF0) + 0x20));
    g.st32(obj + 0x1D4, 1);
    g.st32(obj + 0x2A4, 1);
    setReg(ctx, 3, 1);
    ret(ctx, 1);
}
} // namespace fn_00101f38

// ===== 0x102008 SetField1E4 (was 00102008_SetField1E4.cpp) =====
// 0x102008 SetField1E4(obj, value): obj+0x1E4 = the third argument, obj+0x2A4 = 1; returns 1.
#include "ps2x_decomp.h"
namespace fn_00102008 {
PS2X_DECOMP(0x102008, SetField1E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    g.st32(obj + 0x1E4, value);
    g.st32(obj + 0x2A4, 1);
    ret(ctx, 1);
}
} // namespace fn_00102008

// ===== 0x102020 CallWithField198_102020 (was 00102020_CallWithField198_102020.cpp) =====
// 0x102020 CallWithField198_102020(obj): func_276498 (0x276498)(obj->+0x198); returns what that returns
#include "ps2x_decomp.h"
namespace fn_00102020 {
PS2X_DECOMP(0x102020, CallWithField198_102020, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(arg(ctx, 0) + 0x198)});
    retVoid(ctx);
}
} // namespace fn_00102020

// ===== 0x102040 BlendMotions_102040 (was 00102040_BlendMotions_102040.cpp) =====
// 0x102040 BlendMotions_102040(obj): with the float +0x1B4 above 0 and a motion +0x1A4 (not -1), func_2764E0
// (0x2764E0)(+0xEC->+0x20, +0x180->+0x28, +0x184->+0x28, f12 = +0x1B4 / +0x1B0); then func_250BC8 (0x250BC8)(+0xEC);
// with +0x2A4 set, the same for the second set (+0x1BC / +0x1B8, +0x1AC, +0xF0, +0x190, +0x194); returns the last
// func_250BC8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"
namespace fn_00102040 {
PS2X_DECOMP(0x102040, BlendMotions_102040, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    auto divide = [&](float a, float b)
    {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    ctx->f[0] = 0.0f;
    ctx->f[1] = g.ldf(obj + 0x1B4);
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])) && g.ld32(obj + 0x1A4) != 0xFFFFFFFFu)
    {
        ctx->f[12] = divide(ctx->f[1], g.ldf(obj + 0x1B0));
        call(rdram, ctx, runtime, 0x2764E0u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), g.ld32(g.ld32(obj + 0x180) + 0x28),
                                             g.ld32(g.ld32(obj + 0x184) + 0x28)});
    }
    uint32_t v0 = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xEC)});
    if (g.ld32(obj + 0x2A4) == 0)
    {
        ret(ctx, v0);
        return;
    }
    ctx->f[1] = g.ldf(obj + 0x1BC);
    ctx->f[0] = 0.0f;
    if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])) && g.ld32(obj + 0x1AC) != 0xFFFFFFFFu)
    {
        ctx->f[12] = divide(ctx->f[1], g.ldf(obj + 0x1B8));
        call(rdram, ctx, runtime, 0x2764E0u,
             {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(obj + 0x190), g.ld32(obj + 0x194)});
    }
    v0 = call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xF0)});
    ret(ctx, v0);
}
} // namespace fn_00102040

// ===== 0x102120 CallIfField2A4_102120 (was 00102120_CallIfField2A4_102120.cpp) =====
// 0x102120 CallIfField2A4_102120(obj): when obj->+0x2A4 is set, func_250BC8 (0x250BC8)(obj->+0xF0) and
// returns what that returns; else returns 0
#include "ps2x_decomp.h"
namespace fn_00102120 {
PS2X_DECOMP(0x102120, CallIfField2A4_102120, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t flag = g.ld32(obj + 0x2A4);
    setReg(ctx, 2, flag);
    if (flag != 0)
        call(rdram, ctx, runtime, 0x250BC8u, {g.ld32(obj + 0xF0)});
    retVoid(ctx);
}
} // namespace fn_00102120

// ===== 0x102148 Apply_102148 (was 00102148_Apply_102148.cpp) =====
// 0x102148 Apply_102148(obj): with the model m = obj->+0xEC->+0x20: func_275570 (0x275570)(m, the word +0x24
// of entry obj->+0x1A0 of the 0x60-byte table at obj->+0xD8), func_276498 (0x276498)(m) with the float at
// obj->+0x180->
// +0x28->+4, +0x1D0 = 1, +0x198 = m, and when obj->+0x180->+0x2C is set the words +0x18, +0x1C, +0x20 of slot
// obj->+0x210 (m->+0x24 bytes each, from m + 0x4C) = 0
#include "ps2x_decomp.h"
namespace fn_00102148 {
PS2X_DECOMP(0x102148, Apply_102148, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0xD8) + g.ld32(obj + 0x1A0) * 0x60;
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), g.ld32(entry + 0x24)});
    const uint32_t info = g.ld32(g.ld32(obj + 0x180) + 0x28);
    ctx->f[12] = g.ldf(info + 4);
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xEC) + 0x20), info});
    g.st32(obj + 0x1D0, 1);
    const uint32_t m = g.ld32(g.ld32(obj + 0xEC) + 0x20);
    g.st32(obj + 0x198, m);
    setReg(ctx, 2, g.ld32(g.ld32(obj + 0x180) + 0x2C));
    if (g.ld32(g.ld32(obj + 0x180) + 0x2C) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t slot = m + g.ld32(obj + 0x210) * g.ld32(m + 0x24) + 0x4C;
    g.st32(slot + 0x20, 0);
    g.st32(slot + 0x18, 0);
    g.st32(slot + 0x1C, 0);
    ret(ctx, slot);
}
} // namespace fn_00102148

// ===== 0x1021E8 Start_1021E8 (was 001021e8_Start_1021E8.cpp) =====
// 0x1021E8 Start_1021E8(obj): with m = obj->+0xF0->+0x20: func_275570 (0x275570)(m, the +0x24 of entry +0x1A8
// of the 0x60-byte table at +0xD8), func_276498 (0x276498)(m) with the float at obj->+0x190 +4; +0x1D4 = 1, +0x19C =
// m
#include "ps2x_decomp.h"
namespace fn_001021e8 {
PS2X_DECOMP(0x1021E8, Start_1021E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0x1A8) * 0x60 + g.ld32(obj + 0xD8);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0xF0) + 0x20), g.ld32(entry + 0x24)});
    ctx->f[12] = g.ldf(g.ld32(obj + 0x190) + 4);
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    g.st32(obj + 0x1D4, 1);
    const uint32_t m = g.ld32(g.ld32(obj + 0xF0) + 0x20);
    g.st32(obj + 0x19C, m);
    setReg(ctx, 3, 1);
    ret(ctx, m);
}
} // namespace fn_001021e8

// ===== 0x102258 StartAnim_102258 (was 00102258_StartAnim_102258.cpp) =====
// 0x102258 StartAnim_102258(obj): func_275570 (0x275570)(obj->+0x180->+0x28, (obj->+0xD8 + obj->+0x1A0 *
// 0x60)->+0x24), func_276498 (0x276498)(obj->+0x180->+0x28) with 0.0f, func_276460 (0x276460)(obj->+0x180->+0x28,
// obj->+0xEC->+0x20); when +0x2A4 is set also func_1D7F70 (0x1D7F70)(a + q->+0x34 * a->+0x24 + 0x4C, q + 0x4C,
// q->+0x24 * q->+0x2C, a, a->+0x24) for a = obj->+0x180->+0x28 and q = obj->+0xF0->+0x20; +0x1D0 = 0 and +0x198 =
// obj->+0x180->+0x28; returns obj->+0x180
#include "ps2x_decomp.h"
namespace fn_00102258 {
PS2X_DECOMP(0x102258, StartAnim_102258, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0x1A0) * 0x60 + g.ld32(obj + 0xD8);
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(g.ld32(obj + 0x180) + 0x28), g.ld32(entry + 0x24)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(g.ld32(obj + 0x180) + 0x28)});
    const bool copy = g.ld32(obj + 0x2A4) != 0;
    call(rdram, ctx, runtime, 0x276460u, {g.ld32(g.ld32(obj + 0x180) + 0x28), g.ld32(g.ld32(obj + 0xEC) + 0x20)});
    if (copy)
    {
        const uint32_t a = g.ld32(g.ld32(obj + 0x180) + 0x28);
        const uint32_t q = g.ld32(g.ld32(obj + 0xF0) + 0x20);
        const uint32_t stride = g.ld32(a + 0x24);
        setReg(ctx, 3, g.ld32(q + 0x24));
        call(rdram, ctx, runtime, 0x1D7F70u,
             {a + g.ld32(q + 0x34) * stride + 0x4C, q + 0x4C, g.ld32(q + 0x24) * g.ld32(q + 0x2C), a, stride});
    }
    g.st32(obj + 0x1D0, 0);
    const uint32_t p = g.ld32(obj + 0x180);
    g.st32(obj + 0x198, g.ld32(p + 0x28));
    setReg(ctx, 3, g.ld32(p + 0x28));
    ret(ctx, p);
}
} // namespace fn_00102258

// ===== 0x102330 Apply_102330 (was 00102330_Apply_102330.cpp) =====
// 0x102330 Apply_102330(obj): with the model m = obj->+0x190: func_275570 (0x275570)(m, the word +0x24 of
// entry obj->+0x1A8 of the 0x60-byte table at obj->+0xD8), func_276498 (0x276498)(m) with 0.0f; then when obj->+0x2A4
// is set func_276460 (0x276460)(m, obj->+0xF0->+0x20), otherwise with s = obj->+0xEC->+0x20 func_1D7F70 (0x1D7F70)(m
// +
// 0x4C, s + 0x4C + m->+0x34 * s->+0x24, m->+0x24 * m->+0x2C); then +0x1D4 = 0 and +0x19C = m
#include "ps2x_decomp.h"
namespace fn_00102330 {
PS2X_DECOMP(0x102330, Apply_102330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t entry = g.ld32(obj + 0xD8) + g.ld32(obj + 0x1A8) * 0x60;
    call(rdram, ctx, runtime, 0x275570u, {g.ld32(obj + 0x190), g.ld32(entry + 0x24)});
    ctx->f[12] = 0.0f;
    call(rdram, ctx, runtime, 0x276498u, {g.ld32(obj + 0x190)});
    if (g.ld32(obj + 0x2A4) != 0)
        call(rdram, ctx, runtime, 0x276460u, {g.ld32(obj + 0x190), g.ld32(g.ld32(obj + 0xF0) + 0x20)});
    else
    {
        const uint32_t m = g.ld32(obj + 0x190), src = g.ld32(g.ld32(obj + 0xEC) + 0x20);
        const uint32_t from = src + g.ld32(m + 0x34) * g.ld32(src + 0x24) + 0x4C;
        const uint32_t bytes = g.ld32(m + 0x24) * g.ld32(m + 0x2C);
        call(rdram, ctx, runtime, 0x1D7F70u, {m + 0x4C, from, bytes, g.ld32(m + 0x24), src});
    }
    g.st32(obj + 0x1D4, 0);
    g.st32(obj + 0x19C, g.ld32(obj + 0x190));
    ret(ctx, g.ld32(obj + 0x190));
}
} // namespace fn_00102330

// ===== 0x1023E0 ReturnArg (was 001023e0_ReturnArg.cpp) =====
// 0x1023E0 ReturnArg(x): returns x (the whole 64-bit register)
#include "ps2x_decomp.h"
namespace fn_001023e0 {
PS2X_DECOMP(0x1023E0, ReturnArg, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
} // namespace fn_001023e0

// ===== 0x1023E8 Attach_1023E8 (was 001023e8_Attach_1023E8.cpp) =====
// 0x1023E8 Attach_1023E8(model, obj): when model is obj->+0x198 and +0x1E0 is 0: +0x1C8 and the words
// +0x1F0 .. +0x1F8 and +0x200 .. +0x208 = 0, func_276498 (0x276498)(model, obj) with the float at model->+0->+0xC,
// and
// func_1015B8 (0x1015B8)(obj) when +0x29C is set; then when obj->+0x180->+0x2C is set and +0x1E0 is 1 the words +0x10
// .. +0x18 of obj->+0x180 = 0; +0x1D8 = 1; returns model
#include "ps2x_decomp.h"
namespace fn_001023e8 {
PS2X_DECOMP(0x1023E8, Attach_1023E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t model64 = reg64(ctx, 4);
    const uint32_t model = static_cast<uint32_t>(model64), obj = arg(ctx, 1);
    if (model == g.ld32(obj + 0x198) && g.ld32(obj + 0x1E0) == 0)
    {
        g.st32(obj + 0x1C8, 0);
        g.st32(obj + 0x1F4, 0);
        g.st32(obj + 0x1F8, 0);
        g.st32(obj + 0x1F0, 0);
        g.st32(obj + 0x204, 0);
        g.st32(obj + 0x208, 0);
        g.st32(obj + 0x200, 0);
        ctx->f[12] = g.ldf(g.ld32(model) + 0xC);
        call(rdram, ctx, runtime, 0x276498u, {model, obj});
        if (g.ld32(obj + 0x29C) != 0)
            call(rdram, ctx, runtime, 0x1015B8u, {obj});
    }
    const uint32_t p = g.ld32(obj + 0x180);
    if (g.ld32(p + 0x2C) != 0 && g.ld32(obj + 0x1E0) == 1)
    {
        g.st32(p + 0x14, 0);
        g.st32(p + 0x18, 0);
        g.st32(p + 0x10, 0);
    }
    g.st32(obj + 0x1D8, 1);
    setReg64(ctx, 2, model64);
    retVoid(ctx);
}
} // namespace fn_001023e8

// ===== 0x1024A8 Start_1024A8 (was 001024a8_Start_1024A8.cpp) =====
// 0x1024A8 Start_1024A8(a, b): when b->+0x1E4 is 0, b->+0x1CC = 0 and func_276498 (0x276498)(a) with the float
// at a->+0->+0xC; then b->+0x1DC = 1; returns a
#include "ps2x_decomp.h"
namespace fn_001024a8 {
PS2X_DECOMP(0x1024A8, Start_1024A8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4);
    const uint32_t b = arg(ctx, 1);
    if (g.ld32(b + 0x1E4) == 0)
    {
        g.st32(b + 0x1CC, 0);
        ctx->f[12] = g.ldf(g.ld32(static_cast<uint32_t>(a)) + 0xC);
        call(rdram, ctx, runtime, 0x276498u);
    }
    g.st32(b + 0x1DC, 1);
    setReg64(ctx, 2, a);
    retVoid(ctx);
}
} // namespace fn_001024a8

// ===== 0x1024F8 ClearCurrentSlot198 (was 001024f8_ClearCurrentSlot198.cpp) =====
// 0x1024F8 ClearCurrentSlot198(obj): clears three words (+0x18..+0x20) of entry obj+0x210 (size (obj+0x198)->+0x24,
// from +0x4C) of the block at obj+0x198, and obj+0x1F0..+0x1F8; returns the entry offset.
#include "ps2x_decomp.h"
namespace fn_001024f8 {
PS2X_DECOMP(0x1024F8, ClearCurrentSlot198, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x198);
    const uint32_t t2 = g.ld32(t1 + 0x24);
    const uint32_t t3 = (g.ld32(obj + 0x210) * t2) + 0x4C;
    g.st32(t1 + t3 + 0x20, 0);
    g.st32(t1 + t3 + 0x18, 0);
    g.st32(t1 + t3 + 0x1C, 0);
    g.st32(obj + 0x1F4, 0);
    g.st32(obj + 0x1F8, 0);
    g.st32(obj + 0x1F0, 0);
    ret(ctx, t3);
}
} // namespace fn_001024f8

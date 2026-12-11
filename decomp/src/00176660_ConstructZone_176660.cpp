// 0x176660 ConstructZone_176660(zone, chunks): builds a level zone from its chunks after the base Construct_13C168:
// vtables (+0x34 / +0x3C / +0x48), cleared fields and the defaults +0xFC = 0.1, +0x100 = 1000, +0x104 = 1; finds its
// "rwID_WORLD" (+0x58), "rwID_CLUMP" (+0x60), the world loaded again (func_1FE428, +0x5C, whose sectors get the
// materials Find5C1424Field10(0x1101) and (3)), the "rwID_AINAVMESH" (set up as the navigation mesh at 0x6F81B0),
// adds the clump to the world, sets the six bounds at +0x114 to -9999999 and has the world's sectors widen them,
// registers its message handlers ("PlayZoneCue", "RePlayZoneCue", "StopZoneCue", "SetZoneCueVolume",
// "PublishPlayerSpawner") on its ref list (+0x38), its "rwID_SPLINE" (+0x64) and "rwID_AUDIOCUES", and sets flag 2
// (SetFlag339D90). Returns the zone.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x176660, ConstructZone_176660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t zone = arg(ctx, 0), chunks = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t refs = zone + 0x38, bounds = zone + 0x114;
    const auto find = [&](uint32_t name) { return call(rdram, ctx, runtime, 0x1FE338u, {chunks, name}); }; // FindInChunks
    const auto listen = [&](uint32_t id) { call(rdram, ctx, runtime, 0x1FF260u, {refs, id, 0, 0x8000}); }; // Call1FECD8IfNot701A70
    const auto handler = [&](uint32_t id, uint32_t name, uint32_t type) { call(rdram, ctx, runtime, 0x1FE690u, {id, name, type}); };

    call(rdram, ctx, runtime, 0x13C168u, {zone, chunks}); // Construct_13C168
    call(rdram, ctx, runtime, 0x10F140u, {zone + 0x44}); // InitVtable68A2D0
    g.st32(zone + 0x3C, 0x6969C8u);
    g.st32(zone + 0x48, 0x6969B0u);
    g.st32(zone + 0x34, 0x6969E8u);
    for (uint32_t f : {0x4Cu, 0x50u, 0x54u, 0x7Cu, 0x98u, 0x9Cu, 0xA0u})
        g.st32(zone + f, 0);
    g.st32(zone + 0xB0, 0x696A30u);
    g.st32(zone + 0xA4, 0);
    g.st32(zone + 0xAC, 0);
    g.st32(zone + 0xA8, 0);
    g.st32(zone + 0xBC, 0);
    g.st32(zone + 0x110, 0);
    g.st32(zone + 0xFC, 0x3DCCCCCDu); // 0.1
    g.st32(zone + 0x100, 0x447A0000u); // 1000
    g.st32(zone + 0x104, 0x3F800000u); // 1
    g.st32(zone + 0x58, find(0x696470u)); // "rwID_WORLD"
    g.st32(zone + 0x60, find(0x696490u)); // "rwID_CLUMP"
    const uint32_t copy = call(rdram, ctx, runtime, 0x1FE428u, {chunks, 0x696470u, 1});
    g.st32(zone + 0x5C, copy);
    if (copy != 0)
    {
        const uint32_t material = call(rdram, ctx, runtime, 0x265168u, {0x1101}); // Find5C1424Field10
        const uint32_t other = call(rdram, ctx, runtime, 0x265168u, {3});
        g.st32(g.ld32(zone + 0x5C) + 0x6C, other);
        call(rdram, ctx, runtime, 0x25CBC8u, {g.ld32(zone + 0x5C), 0x1788A0u, 0}); // RpWorldForAllWorldSectors
        const int32_t count = int32_t(g.ld32(g.ld32(zone + 0x5C) + 0x14));
        for (int32_t k = 0; k < count; ++k)
            g.st32(g.ld32(g.ld32(g.ld32(zone + 0x5C) + 0x10) + 4 * uint32_t(k)) + 8, material);
    }

    if (const uint32_t mesh = find(0x6965D0u); mesh != 0) // "rwID_AINAVMESH"
    {
        call(rdram, ctx, runtime, 0x1AA058u, {call(rdram, ctx, runtime, 0x1A9F10u, {})}); // Call1A96D8At_D0(GetSingleton_1A9F10)
        call(rdram, ctx, runtime, 0x1AA650u, {call(rdram, ctx, runtime, 0x1AA4A0u, {})}); // Call1AA670(GetSingleton_1AA4A0)
        const uint32_t nav = 0x6F81B0u;
        const uint32_t cells = g.ld32(mesh), first = g.ld32(mesh + 4);
        g.st32(nav + 8, first);
        g.st32(nav + 4, cells);
        uint32_t cell = first;
        for (uint32_t k = 0; k < cells; ++k)
            cell = call(rdram, ctx, runtime, 0x1A7FB8u, {cell}) + 0x30; // Reset_1A7FB8
        call(rdram, ctx, runtime, 0x1A8860u, {nav, mesh + 8}); // SetTwoVec3sOrWarn
        call(rdram, ctx, runtime, 0x1A88C0u, {nav, g.ld32(mesh + 0x24), g.ld32(mesh + 0x28), g.ld16(mesh + 0x20), g.ld16(mesh + 0x22)}); // SetupScale_1A8C00
    }
    const uint32_t world = g.ld32(zone + 0x58);
    g.st32(zone + 0x68, world + 0x50);
    if (const uint32_t clump = g.ld32(zone + 0x60); clump != 0)
        call(rdram, ctx, runtime, 0x25E578u, {world, clump}); // WorldAddClump25E578
    for (uint32_t k = 6; k-- > 0;)
        g.st32(bounds + 4 * k, 0xCB18967Fu); // -9999999
    g.st32(zone + 0x12C, 0);
    if (const uint32_t w = g.ld32(zone + 0x58); w != 0)
    {
        g.st32(zone + 0x110, call(rdram, ctx, runtime, 0x1DE2F8u, {w})); // Attach24A160Twice
        if (const uint32_t c = g.ld32(zone + 0x5C); c != 0)
            call(rdram, ctx, runtime, 0x252D20u, {c}); // EnableHandlerOnce
        call(rdram, ctx, runtime, 0x252D20u, {g.ld32(zone + 0x58)});
        call(rdram, ctx, runtime, 0x25CBC8u, {g.ld32(zone + 0x58), 0x178438u, bounds}); // RpWorldForAllWorldSectors
    }
    if (g.ld32(zone + 0x110) != 0)
        listen(0x6F8880u);

    g.st32(zone + 0x64, find(0x696598u)); // "rwID_SPLINE"
    g.st32(zone + 0x70, 0);
    g.st32(zone + 0x6C, g.ld32(zone + 0x58));
    call(rdram, ctx, runtime, 0x17B8F0u, {g.ld32(0x33870Cu), zone}); // CallAppendNodeB4_17B8F0
    handler(0x6B42D8u, 0x696608u, 0x696618u); // "PlayZoneCue", "ZoneCueMessage*"
    listen(0x6B42D8u);
    handler(0x6B42D0u, 0x696628u, 0x696618u); // "RePlayZoneCue"
    listen(0x6B42D0u);
    handler(0x6B42E0u, 0x696638u, 0x696618u); // "StopZoneCue"
    listen(0x6B42E0u);
    handler(0x6B42E8u, 0x696648u, 0x696660u); // "SetZoneCueVolume", "ZoneVolumeMessage*"
    listen(0x6B42E8u);
    call(rdram, ctx, runtime, 0x3124F4u, {zone + 0xF8, 0, 4}); // memset
    call(rdram, ctx, runtime, 0x3124F4u, {zone + 0xE8, 0, 0x10});
    call(rdram, ctx, runtime, 0x3124F4u, {zone + 0x108, 0, 4});
    for (uint32_t f : {0x80u, 0x88u, 0xC0u, 0xCCu, 0xD0u, 0xDCu, 0xE0u})
        g.st32(zone + f, 0);
    for (uint32_t f : {0xD8u, 0x10Cu, 0xC8u, 0xD4u})
        g.st32(zone + f, 1);
    call(rdram, ctx, runtime, 0x10F1C8u, {zone + 0x44, find(0x6965E0u)}); // SetIfEmpty(.., "rwID_AUDIOCUES")
    handler(0x6BEED8u, 0x696678u, 0); // "PublishPlayerSpawner"
    listen(0x6BEED8u);
    call(rdram, ctx, runtime, 0x1D81A0u, {2, 1}); // SetFlag339D90
    ret(ctx, zone);
}

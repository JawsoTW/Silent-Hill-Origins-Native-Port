// 0x163890 AddSfx_163890(bank, desc): clears bank+0x6AF4; a desc whose type (desc+0x14) is not "rwID_RWS" (strcmp
// hook 0x7310B0) returns 0. Otherwise bank+0x6AF8 = the sfx name desc+0x10 (or, with none, "Broken.Name" after the
// warning "AddSFX: Please send sfx names to target"), loads the clump named by desc+0x18 (FormatNth_196C70 (0x196C70)
// (name, bank, 0)) and, when there is one, finds its "sfx_attach_data" text: first among the plugin entries of its
// frame (clump+4: CountUsedPluginEntries_286E90, GetTableEntry16_286E60, the entry name GetField0_287080 + 2;
// GetArrayEntry_2870B0(entry, 0) is the text), else by RpClumpForAllAtomics (0x255168) with the callback 0x165290
// and a {text, &text} pair on the stack. The text, less a leading "6.sfx_attach_data:", is added under the 16-byte
// key desc+0x28: the slot in bank+8 (bank+0x1008 = slot count) holding that key, else a new one (AddSlot16 (0x1653C8))
// given the key, goes to func_163040 (0x163040)(bank, text, slot). The clump is then destroyed (0x2557E0). Returns
// bank+0x6494 (kept on the stack).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x163890, AddSfx_163890, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bank = arg(ctx, 0);
    const uint32_t desc = arg(ctx, 1);
    const Frame frame(ctx, 0xB0);
    const uint32_t hooks = 0x73108Cu;
    const uint32_t strcmpHook = hooks + 0x24;
    const uint32_t text = frame.at(0), textRef = frame.at(4), result = frame.at(8);

    g.st32(bank + 0x6AF4, 0);
    if (call(rdram, ctx, runtime, g.ld32(strcmpHook), {g.ld32(desc + 0x14), 0x693DD0u}) != 0) // "rwID_RWS"
        return ret(ctx, 0);
    const uint32_t sfxName = g.ld32(desc + 0x10);
    g.st32(bank + 0x6AF8, sfxName);
    const uint32_t clumpName = g.ld32(desc + 0x18);
    if (sfxName == 0)
    {
        call(rdram, ctx, runtime, 0x107A18u, {0x693E60u}); // "AddSFX: Please send sfx names to target"
        g.st32(bank + 0x6AF8, 0x693E88u); // "Broken.Name"
    }
    g.st32(result, bank + 0x6494);
    const uint32_t clump = call(rdram, ctx, runtime, 0x196C70u, {clumpName, bank, 0});
    if (clump == 0)
        return ret(ctx, g.ld32(result));

    // look for the "sfx_attach_data" plugin entry of the clump's frame
    g.st32(text, 0);
    g.st32(textRef, text);
    const uint32_t frameObj = g.ld32(clump + 4);
    const int32_t entries = int32_t(call(rdram, ctx, runtime, 0x286E90u, {frameObj}));
    bool found = false;
    for (int32_t i = 0; i < entries;)
    {
        const uint32_t entry = call(rdram, ctx, runtime, 0x286E60u, {frameObj, uint32_t(i)});
        const uint32_t entryName = call(rdram, ctx, runtime, 0x287080u, {entry}) + 2;
        const uint32_t differs = call(rdram, ctx, runtime, g.ld32(strcmpHook), {0x693E40u, entryName});
        ++i;
        if (differs == 0)
        {
            call(rdram, ctx, runtime, 0x287088u, {entry});
            g.st32(g.ld32(textRef), call(rdram, ctx, runtime, 0x2870B0u, {entry, 0}));
            found = true;
            break;
        }
    }
    if (!found)
        call(rdram, ctx, runtime, 0x255168u, {clump, 0x165290u, text}); // RpClumpForAllAtomics(clump, callback, pair)

    if (g.ld32(text) != 0)
    {
        const uint32_t prefix = 0x693E98u; // "6.sfx_attach_data:"
        const uint32_t prefixLength = call(rdram, ctx, runtime, 0x312AE0u, {prefix});
        if (call(rdram, ctx, runtime, 0x312DE0u, {g.ld32(text), prefix, prefixLength}) == 0)
            g.st32(text, g.ld32(text) + prefixLength);
        const uint32_t count = g.ld8(bank + 0x1008);
        const uint32_t key = desc + 0x28;
        const uint32_t name = g.ld32(text);
        uint32_t slot = 0;
        setReg(ctx, 6, 0);
        if (count != 0)
        {
            // registers as the game's search loop leaves them
            setReg(ctx, 5, g.ld32(key));
            setReg(ctx, 8, count);
            for (uint32_t k = 0; k < count; ++k)
            {
                const uint32_t at = bank + 8 + k * 0x10;
                setReg(ctx, 6, k + 1);
                if (g.ld32(at) == g.ld32(key) && g.ld32(at + 4) == g.ld32(key + 4) &&
                    g.ld32(at + 8) == g.ld32(key + 8) && g.ld32(at + 0xC) == g.ld32(key + 0xC))
                {
                    setReg(ctx, 6, k);
                    slot = at;
                    break;
                }
            }
        }
        if (slot == 0)
        {
            setReg(ctx, 7, 0);
            const uint32_t index = call(rdram, ctx, runtime, 0x1653C8u, {bank});
            slot = bank + (index << 4) + 8;
            g.st32(slot, g.ld32(key));
            g.st32(slot + 4, g.ld32(key + 4));
            g.st32(slot + 8, g.ld32(key + 8));
            g.st32(slot + 0xC, g.ld32(key + 0xC));
        }
        call(rdram, ctx, runtime, 0x163040u, {bank, name, slot, slot}); // a3 still holds the slot too
    }
    call(rdram, ctx, runtime, 0x2557E0u, {clump});
    ret(ctx, g.ld32(result));
}

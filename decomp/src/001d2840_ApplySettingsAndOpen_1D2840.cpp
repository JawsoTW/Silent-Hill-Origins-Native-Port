// 0x1D2840 ApplySettingsAndOpen(name, arg): writes the settings back to the option store, then opens a message.
// First it releases the pending handle at [0x6F86C8] (NotifyAndRelease 0x1FF460 on {handle, 0}) unless it is the
// empty one [0x701A70] or holds nothing. It converts the name's hashed string (HashNameNoCase_1F36B8 0x1F3648,
// Utf16ToUtf8_206C30 into a 0x100-byte stack buffer; the text is not used again), reads the 14 values of
// LookupValue_17E5F0 and the 22 of LookupValue_17E820, and the slot count from float 9 (GetFloat6BF9A0 0x17E428,
// truncated, 10 and up become 9). Each value is stored under its table (GetTable3388B8 / GetTable3388F0) in the store
// key [0x339B54] / [0x339B58] (FindOrCreate_6B4144 0x1F48D0, FindOrAddByName 0x1F4F58 with create 1,
// Call1F5080Mode1Ref 0x1F4BB8), plus 0x6A0DC8 = 1 under 0x6A0DC0. Then the float table is cleared, float 9 set back
// to the count and applied and published (0x17E458, 0x17E440, 0x17E530, 0x17F0F0), and for each slot 1..count the
// name the hook [0x73108C] formats from 0x6A0DE0 is stored as 1 under [0x339B50]. Ends with OpenMessage_1D2600(name,
// arg, 0) and returns what it returns.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1D2840, ApplySettingsAndOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t name = arg(ctx, 0), param = arg(ctx, 1);
    const Frame frame(ctx, 0x280);
    const uint32_t sp = frame.at(0);
    const int saves[10][2] = {{23, 0x1F0}, {30, 0x1E0}, {16, 0x260}, {17, 0x250}, {18, 0x240},
                              {19, 0x230}, {20, 0x220}, {21, 0x210}, {22, 0x200}, {31, 0x1D0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x270u), ctx->f[20]);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ctx->f[20] = g.ldf(frame.at(0x270u));
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto args = [&](std::initializer_list<uint32_t> v) { // a0.. as the game sets them; the rest stay as they are
        int i = 4;
        for (uint32_t x : v)
            setReg(ctx, i++, x);
    };
    constexpr uint32_t kFindOrCreate = 0x1F48D0u, kFindOrAdd = 0x1F4F58u, kSetRef = 0x1F4BB8u;
    // store value under the key (the key word is read before FindOrCreate, as the game does)
    const auto store = [&](uint32_t key, uint32_t table, uint32_t value) {
        const uint32_t root = callAt(kFindOrCreate);
        if (root == 0)
            return;
        args({root, key, 1u});
        const uint32_t entry = callAt(kFindOrAdd);
        if (entry == 0)
            return;
        args({entry, table, value});
        callAt(kSetRef);
    };

    const uint32_t pending = g.ld32(0x6F86C8u);
    setReg(ctx, 6, pending);
    if (pending != g.ld32(0x701A70u) && g.ld32(pending) != 0)
    {
        g.st32(sp, pending);
        g.st32(sp + 4u, 0u);
        args({sp});
        callAt(0x1FF460u); // NotifyAndRelease
    }
    args({name, 0u});
    const uint32_t hashed = callAt(0x1F3648u); // HashNameNoCase_1F36B8
    args({hashed, sp + 0x10u, 0x100u});
    callAt(0x206C30u); // Utf16ToUtf8_206C30
    for (uint32_t i = 0; i < 14u; ++i)
    {
        args({i});
        g.st32(sp + 0x110u + 4u * i, callAt(0x17E5F0u)); // LookupValue_17E5F0
    }
    for (uint32_t i = 0; i < 22u; ++i)
    {
        args({i});
        g.st32(sp + 0x150u + 4u * i, callAt(0x17E820u)); // LookupValue_17E820
    }
    args({9u});
    callAt(0x17E428u); // GetFloat6BF9A0
    int32_t slots = cvtws(ctx->f[0]);
    if (!(slots < 10))
        slots = 9;
    callAt(0x1F4920u); // Find1F4E98ThenMethodC
    for (uint32_t i = 0; i < 14u; ++i)
    {
        args({i});
        const uint32_t table = callAt(0x17E5D8u); // GetTable3388B8
        store(g.ld32(0x339B54u), table, g.ld32(sp + 0x110u + 4u * i));
    }
    const float count = cvtsw(slots);
    for (uint32_t i = 0; i < 22u; ++i)
    {
        args({i});
        const uint32_t table = callAt(0x17E808u); // GetTable3388F0
        store(g.ld32(0x339B58u), table, g.ld32(sp + 0x150u + 4u * i));
    }
    store(0x6A0DC0u, 0x6A0DC8u, 1u);
    callAt(0x17E458u); // ClearTable6BF9A0
    args({9u});
    ctx->f[12] = count;
    callAt(0x17E440u); // SetFloat6BF9A0
    callAt(0x17E530u); // ApplyFloatTable_17E530
    callAt(0x17F0F0u); // PublishSettings_17F0F0
    const uint32_t text = sp + 0x1B0u;
    for (int32_t i = 1; i <= slots; ++i)
    {
        args({text, 0x6A0DE0u, static_cast<uint32_t>(i)});
        callAt(g.ld32(0x73108Cu)); // the format hook
        store(g.ld32(0x339B50u), text, 1u);
    }
    args({name, param, 0u});
    return finish(callAt(0x1D2600u)); // OpenMessage_1D2600
}

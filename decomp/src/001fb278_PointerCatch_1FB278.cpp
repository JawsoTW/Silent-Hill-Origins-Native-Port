// 0x1FB278 PointerCatch(catchType, throwType, object): the type_info test of whether a thrown pointer is caught by
// a catch pointer type; returns the object (or what a class conversion gives), 0 when it is not caught.
// Type conversions go through 0x1FB858 (CallVirtualWithGetters) with a type's getter: 0x1FB030 (class-like, whose
// virtual slot does the conversion), 0x1FBF60 (pointer: +8 pointee), 0x1FBEF0 (qualified: +8 type, +0xC bits
// 1 const / 2 volatile), 0x1FBE10 (function-like).
// - The same type (SameNamePtr) is caught as it is (the full 64-bit object comes back).
// - A class-like thrown type hands the test to its virtual slot (vtable +0x10 this offset, +0x14 the function).
// - Both must be pointers. Their pointees lose their qualifiers; the catch side must keep every qualifier the throw
//   side has. Same pointee: caught. A void pointee catches all but function-like ones. A class-like pointee hands
//   it to the virtual slot. Otherwise both pointees must be pointers again and the test repeats a level down: from
//   there a qualifier lost at the catch side, or (once a catch level was not const) any difference, fails.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB278, PointerCatch, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t catchType = arg(ctx, 0), throwType = arg(ctx, 1);
    const uint64_t object64 = reg64(ctx, 6);
    const uint32_t object = static_cast<uint32_t>(object64);
    const Frame frame(ctx, 0xB0);
    const int saves[9][2] = {{17, 0x20}, {16, 0x10}, {22, 0x70}, {30, 0x90}, {23, 0x80},
                             {21, 0x60}, {20, 0x50}, {19, 0x40}, {18, 0x30}};
    for (const auto &sv : saves)
        st<uint64_t>(rdram, frame.at(static_cast<uint32_t>(sv[1])), reg64(ctx, sv[0]));
    st<uint64_t>(rdram, frame.at(0xA0), reg64(ctx, 31));

    constexpr uint32_t kClass = 0x1FB030u, kPointer = 0x1FBF60u, kQualified = 0x1FBEF0u, kFunction = 0x1FBE10u;
    const auto sameName = [&](uint32_t a, uint32_t b) {
        setReg(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1FABB0u, {}); // SameNamePtr
        return reg64(ctx, 2) != 0;
    };
    const auto as = [&](uint32_t type, uint32_t getter) -> uint32_t { // the type seen as getter's kind, or 0
        if (type == 0)
            return 0u;
        const uint32_t vt = g.ld32(type + 4u);
        setReg(ctx, 4, g.ld32(vt + 4u));
        setReg(ctx, 5, getter);
        setReg(ctx, 6, 1u);
        setReg(ctx, 7, type + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt)))));
        setReg(ctx, 8, 0x1FB210u);
        setReg(ctx, 9, type);
        call(rdram, ctx, runtime, 0x1FB858u, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const uint32_t result = frame.at(0);
    const auto done = [&]() { ret(ctx, g.ld32(result)); };
    const auto byClass = [&](uint32_t cls) { // the class's own test
        const uint32_t vt = g.ld32(cls + 4u);
        setReg(ctx, 4, cls + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x10u)))));
        setReg(ctx, 5, catchType);
        setReg(ctx, 6, 1u);
        setReg64(ctx, 7, object64);
        setReg(ctx, 8, 0u);
        setReg(ctx, 9, 0u);
        call(rdram, ctx, runtime, g.ld32(vt + 0x14u), {});
        g.st32(result, static_cast<uint32_t>(reg64(ctx, 2)));
        done();
    };
    uint32_t catchBits = 0, throwBits = 0;
    const auto unqualify = [&](uint32_t &type, uint32_t &bits) {
        bits = 0;
        if (const uint32_t q = as(type, kQualified))
        {
            type = g.ld32(q + 8u);
            bits = g.ld32(q + 0xCu);
        }
    };

    if (sameName(catchType, throwType))
    {
        setReg64(ctx, 2, object64);
        return retVoid(ctx);
    }
    g.st32(result, 0u);
    const uint32_t cls = as(throwType, kClass);
    setReg(ctx, 10, cls); // t2 holds it
    if (cls != 0)
        return byClass(cls);
    throwType = as(throwType, kPointer);
    if (throwType == 0)
        return done();
    const uint32_t catchPtr = as(catchType, kPointer);
    if (catchPtr == 0)
        return done();
    throwType = g.ld32(throwType + 8u);
    catchType = g.ld32(catchPtr + 8u);
    unqualify(throwType, throwBits);
    unqualify(catchType, catchBits);
    if ((catchBits & 1u) < (throwBits & 1u) || (catchBits & 2u) < (throwBits & 2u))
        return done();
    bool allConst = (catchBits & 1u) != 0;
    if (sameName(catchType, throwType))
    {
        g.st32(result, object);
        return done();
    }
    call(rdram, ctx, runtime, 0x1FB908u, {}); // TypeInfo_void
    if (sameName(catchType, static_cast<uint32_t>(reg64(ctx, 2))))
    {
        if (throwType == 0 || as(throwType, kFunction) == 0)
        {
            g.st32(result, object);
            return done();
        }
    }
    const uint32_t cls2 = as(throwType, kClass);
    setReg(ctx, 10, cls2);
    if (cls2 != 0)
        return byClass(cls2);
    throwType = as(throwType, kPointer);
    if (throwType == 0)
        return done();
    catchType = as(catchType, kPointer);
    if (catchType == 0)
        return done();
    catchType = g.ld32(catchType + 8u);
    throwType = g.ld32(throwType + 8u);
    for (;;)
    {
        unqualify(throwType, throwBits);
        unqualify(catchType, catchBits);
        const uint32_t c1 = catchBits & 1u, t1 = throwBits & 1u, c2 = catchBits & 2u, t2 = throwBits & 2u;
        if (c1 < t1 || c2 < t2)
            return done();
        if (!allConst && (t1 < c1 || t2 < c2))
            return done();
        setReg(ctx, 6, t1);
        if (sameName(catchType, throwType))
        {
            g.st32(result, object);
            return done();
        }
        catchType = as(catchType, kPointer);
        throwType = as(throwType, kPointer);
        if (catchType == 0 || throwType == 0)
            return done();
        catchType = g.ld32(catchType + 8u);
        if ((catchBits & 1u) == 0)
            allConst = false;
        throwType = g.ld32(throwType + 8u);
    }
}

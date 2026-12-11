// vu0_native.cpp (sho patch 4839): finds the game's VU0 code set and runs its programs natively.
#include "vu0_native.h"
#include "vu0_native_prog.h"
#include <cfenv>

namespace vu0native
{
    namespace
    {
        struct Known
        {
            const char *name;
            uint32_t bytes;    // the part of code memory the set fills (the rest keeps whatever was there before)
            uint64_t fnv1a64;  // of those bytes
            const Program *(*programs)(size_t &);
        };
        const Known kKnown[] = {
            {"collision (0x3372F0)", 0xEF0u, 0x7781615f5f085cb3ull, programsA},
            {"collision + rows (0x3372F0 + 0x335D80)", 0xEF0u, 0x0bdd22c60797a88eull, programsAR},
            {"contact (0x336300)", 0xFC8u, 0x3c9e94d5b905c1eeull, programsB},
        };
        uint64_t fnv(const uint8_t *p, uint32_t n)
        {
            uint64_t h = 0xcbf29ce484222325ull;
            for (uint32_t k = 0; k < n; ++k)
                h = (h ^ p[k]) * 0x100000001b3ull;
            return h;
        }
    }

    int identify(const uint8_t *code)
    {
        if (!code)
            return kNone;
        for (int k = 0; k < 3; ++k)
            if (fnv(code, kKnown[k].bytes) == kKnown[k].fnv1a64)
                return k;
        return kNone;
    }

    const char *imageName(int image)
    {
        return image >= 0 && image < 3 ? kKnown[image].name : "unknown";
    }

    RunFn find(int image, uint32_t entry)
    {
        if (image < 0 || image >= 3)
            return nullptr;
        size_t n = 0;
        const Program *p = kKnown[image].programs(n);
        for (size_t k = 0; k < n; ++k)
            if (p[k].entry == entry)
                return p[k].run;
        return nullptr;
    }

    bool run(RunFn fn, Core &c, bool hwVf0)
    {
        const int previous = std::fegetround();
        const bool set = std::fesetround(FE_TOWARDZERO) == 0;
        const bool done = fn(c, hwVf0);
        if (set && previous != -1)
            std::fesetround(previous);
        return done;
    }
}

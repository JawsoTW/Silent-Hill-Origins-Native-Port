// vu0_native_prog.h (sho patch 4839): what the translated VU0 programs (vu0_program_*.inc, made by
// tools/vu0/vu0_translate.py) need: the per-program locals and the three kinds of results that land later.
#pragma once
#include "vu0_native_core.h"
#include <cstddef>

namespace vu0native
{
    struct FE // one MAC/status result on its way (lands 4 cycles after its instruction)
    {
        uint32_t mac, cur, extra;
    };
    static constexpr uint32_t kLoopLimit = 1u << 20; // a program that loops this often goes back to the interpreter
    struct Program
    {
        uint32_t entry;
        bool (*run)(Core &, bool);
    };
    const Program *programsA(size_t &count);  // collision code (uploaded from 0x3372F0)
    const Program *programsAR(size_t &count); // the same with the row programs over its start (from 0x335D80)
    const Program *programsB(size_t &count);  // contact code (uploaded from 0x336300)
}

#ifndef VU0N_COV
#define VU0N_COV(pc) ((void)0)
#endif
#define PROGRAM_LOCALS                                                                                                 \
    State &S = c.m_state;                                                                                              \
    uint8_t *M = c.m_mem;                                                                                              \
    Core::GS gs_;                                                                                                      \
    Core::PS2Memory *mem_ = nullptr;                                                                                   \
    Out o;                                                                                                             \
    c.m_out = &o;                                                                                                      \
    FE fm[8]{};                                                                                                        \
    uint32_t nf = 0;                                                                                                   \
    uint32_t cl[8]{};                                                                                                  \
    uint32_t nc = 0;                                                                                                   \
    float qn = 0.0f;                                                                                                   \
    uint32_t qdi = 0;                                                                                                  \
    int32_t bkn = 0;                                                                                                   \
    bool tk = false;                                                                                                   \
    uint32_t jt = 0;                                                                                                   \
    uint32_t loops = 0;                                                                                                \
    (void)gs_; (void)mem_; (void)tk; (void)jt; (void)bkn; (void)qn; (void)qdi; (void)loops; (void)M; (void)hwVf0;
#define commitF(k)                                                                                                     \
    do                                                                                                                 \
    {                                                                                                                  \
        const FE &e_ = fm[(nf - 1u - (k)) & 7u];                                                                       \
        const uint32_t cur_ = e_.cur & 0xFu;                                                                           \
        S.mac = e_.mac;                                                                                                \
        S.status = (S.status & 0xFF0u) | cur_ | ((cur_ | e_.extra) << 6);                                             \
    } while (0)
#define commitC(k) do { S.clip = cl[(nc - 1u - (k)) & 7u]; } while (0)
#define commitQ() do { S.q = qn; S.status = (S.status & 0xFCFu) | qdi | (qdi << 6); } while (0)

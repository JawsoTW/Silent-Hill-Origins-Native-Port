static bool vu0_AR_000(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x0u);
    // 0x000  NOP | LQ.xyzw vf10, 0(vi1)
    o = Out{};
    c.execLower(0x01EA0800u, M, 4096u, gs_, mem_, 0x400002FFu);
S1:
    VU0N_COV(0x8u);
    // 0x008  NOP | NOP
    o = Out{};
    S.pc = 0x10u; return true;
}

static bool vu0_AR_010(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x10u);
    // 0x010  ADDAx.xyzw ACC, vf10, vf0x | LQ.xyzw vf17, 0(vi2)
    o = Out{};
    c.execUpper(0x01E0503Cu);
    c.execLower(0x01F11000u, M, 4096u, gs_, mem_, 0x01E0503Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0x18u);
    // 0x018  MADDAx.xyzw ACC, vf4, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E220BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0x20u);
    // 0x020  MADDAy.xyzw ACC, vf5, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E228BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0x28u);
    // 0x028  MADDAz.xyzw ACC, vf6, vf2z | NOP
    o = Out{};
    c.execUpper(0x01E230BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0x30u);
    // 0x030  MADDAx.xyzw ACC, vf7, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E338BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0x38u);
    // 0x038  MADDAy.xyzw ACC, vf8, vf3y | NOP
    o = Out{};
    c.execUpper(0x41E340BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0x40u);
    // 0x040  MADDz.xyzw vf10, vf9, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E34A8Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0x48u; return true;
}

static bool vu0_AR_048(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x48u);
    // 0x048  ADDAx.xyzw ACC, vf17, vf0x | LQ.xyzw vf24, 0(vi3)
    o = Out{};
    c.execUpper(0x01E0883Cu);
    c.execLower(0x01F81800u, M, 4096u, gs_, mem_, 0x01E0883Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0x50u);
    // 0x050  MADDAx.xyzw ACC, vf11, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E258BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0x58u);
    // 0x058  MADDAy.xyzw ACC, vf12, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E260BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0x60u);
    // 0x060  MADDAz.xyzw ACC, vf13, vf2z | SQ.xyzw vf10, 0(vi1)
    o = Out{};
    c.execUpper(0x01E268BEu);
    c.execLower(0x03E15000u, M, 4096u, gs_, mem_, 0x01E268BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0x68u);
    // 0x068  MADDAx.xyzw ACC, vf14, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E370BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0x70u);
    // 0x070  MADDAy.xyzw ACC, vf15, vf3y | NOP
    o = Out{};
    c.execUpper(0x41E378BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0x78u);
    // 0x078  MADDz.xyzw vf17, vf16, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E3844Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0x80u; return true;
}

static bool vu0_AR_080(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x80u);
    // 0x080  ADDAx.xyzw ACC, vf24, vf0x | LQ.xyzw vf31, 0(vi4)
    o = Out{};
    c.execUpper(0x01E0C03Cu);
    c.execLower(0x01FF2000u, M, 4096u, gs_, mem_, 0x01E0C03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0x88u);
    // 0x088  MADDAx.xyzw ACC, vf18, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E290BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0x90u);
    // 0x090  MADDAy.xyzw ACC, vf19, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E298BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0x98u);
    // 0x098  MADDAz.xyzw ACC, vf20, vf2z | SQ.xyzw vf17, 0(vi2)
    o = Out{};
    c.execUpper(0x01E2A0BEu);
    c.execLower(0x03E28800u, M, 4096u, gs_, mem_, 0x01E2A0BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0xa0u);
    // 0x0a0  MADDAx.xyzw ACC, vf21, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E3A8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0xa8u);
    // 0x0a8  MADDAy.xyzw ACC, vf22, vf3y | NOP
    o = Out{};
    c.execUpper(0x41E3B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0xb0u);
    // 0x0b0  MADDz.xyzw vf24, vf23, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E3BE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0xb8u; return true;
}

static bool vu0_AR_0b8(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0xb8u);
    // 0x0b8  ADDAx.xyzw ACC, vf31, vf0x | LQ.xyzw vf10, 0(vi1)
    o = Out{};
    c.execUpper(0x01E0F83Cu);
    c.execLower(0x01EA0800u, M, 4096u, gs_, mem_, 0x01E0F83Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0xc0u);
    // 0x0c0  MADDAx.xyzw ACC, vf25, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E2C8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0xc8u);
    // 0x0c8  MADDAy.xyzw ACC, vf26, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E2D0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0xd0u);
    // 0x0d0  MADDAz.xyzw ACC, vf27, vf2z | SQ.xyzw vf24, 0(vi3)
    o = Out{};
    c.execUpper(0x01E2D8BEu);
    c.execLower(0x03E3C000u, M, 4096u, gs_, mem_, 0x01E2D8BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0xd8u);
    // 0x0d8  MADDAx.xyzw ACC, vf28, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E3E0BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0xe0u);
    // 0x0e0  MADDAy.xyzw ACC, vf29, vf3y | NOP
    o = Out{};
    c.execUpper(0x41E3E8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0xe8u);
    // 0x0e8  MADDz.xyzw vf31, vf30, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E3F7CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0xf0u; return true;
}

static bool vu0_AR_0f0(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0xf0u);
    // 0x0f0  ADDAx.xyzw ACC, vf10, vf0x | LQ.xyzw vf17, 0(vi2)
    o = Out{};
    c.execUpper(0x01E0503Cu);
    c.execLower(0x01F11000u, M, 4096u, gs_, mem_, 0x01E0503Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0xf8u);
    // 0x0f8  MADDAx.xyzw ACC, vf4, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E220BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0x100u);
    // 0x100  MADDAy.xyzw ACC, vf5, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E228BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0x108u);
    // 0x108  MADDAz.xyzw ACC, vf6, vf2z | SQ.xyzw vf31, 0(vi4)
    o = Out{};
    c.execUpper(0x01E230BEu);
    c.execLower(0x03E4F800u, M, 4096u, gs_, mem_, 0x01E230BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0x110u);
    // 0x110  MADDAx.xyzw ACC, vf7, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E338BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0x118u);
    // 0x118  MADDAy.xyzw ACC, vf8, vf3y | NOP
    o = Out{};
    c.execUpper(0x41E340BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0x120u);
    // 0x120  MADDz.xyzw vf10, vf9, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E34A8Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0x128u; return true;
}

static bool vu0_AR_128(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x128u);
    // 0x128  NOP | LQ.xyzw vf10, 0(vi1)
    o = Out{};
    c.execLower(0x01EA0800u, M, 4096u, gs_, mem_, 0x400002FFu);
S1:
    VU0N_COV(0x130u);
    // 0x130  NOP | NOP
    o = Out{};
    S.pc = 0x138u; return true;
}

static bool vu0_AR_138(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x138u);
    // 0x138  ADDAx.xyzw ACC, vf10, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0503Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0x140u);
    // 0x140  MADDAx.xyzw ACC, vf4, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E220BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0x148u);
    // 0x148  MADDAy.xyzw ACC, vf5, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E228BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0x150u);
    // 0x150  MADDAz.xyzw ACC, vf6, vf2z | NOP
    o = Out{};
    c.execUpper(0x01E230BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0x158u);
    // 0x158  MADDAx.xyzw ACC, vf7, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E338BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0x160u);
    // 0x160  MADDAy.xyzw ACC, vf8, vf3y | NOP
    o = Out{};
    c.execUpper(0x01E340BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0x168u);
    // 0x168  MADDz.xyzw vf10, vf9, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E34A8Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S7:
    VU0N_COV(0x170u);
    // 0x170  NOP | NOP
    o = Out{};
    commitF(2);
S8:
    VU0N_COV(0x178u);
    // 0x178  NOP | NOP
    o = Out{};
    commitF(1);
S9:
    VU0N_COV(0x180u);
    // 0x180  NOP | NOP
    o = Out{};
    commitF(0);
S10:
    VU0N_COV(0x188u);
    // 0x188  NOP | SQ.xyzw vf10, 0(vi1)
    o = Out{};
    c.execLower(0x03E15000u, M, 4096u, gs_, mem_, 0x400002FFu);
S11:
    VU0N_COV(0x190u);
    // 0x190  NOP | NOP
    o = Out{};
    S.pc = 0x198u; return true;
}

static bool vu0_AR_198(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x198u);
    // 0x198  ADDAx.xyzw ACC, vf10, vf0x | LQ.xyzw vf17, 0(vi2)
    o = Out{};
    c.execUpper(0x01E0503Cu);
    c.execLower(0x01F11000u, M, 4096u, gs_, mem_, 0x01E0503Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0x1a0u);
    // 0x1a0  MADDAx.xyzw ACC, vf4, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E220BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0x1a8u);
    // 0x1a8  MADDAy.xyzw ACC, vf5, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E228BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0x1b0u);
    // 0x1b0  MADDAz.xyzw ACC, vf6, vf2z | NOP
    o = Out{};
    c.execUpper(0x01E230BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0x1b8u);
    // 0x1b8  MADDAx.xyzw ACC, vf7, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E338BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0x1c0u);
    // 0x1c0  MADDAy.xyzw ACC, vf8, vf3y | NOP
    o = Out{};
    c.execUpper(0x41E340BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0x1c8u);
    // 0x1c8  MADDz.xyzw vf10, vf9, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E34A8Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0x1d0u; return true;
}

static bool vu0_AR_1d0(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x1d0u);
    // 0x1d0  ADDAx.xyzw ACC, vf17, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0883Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0x1d8u);
    // 0x1d8  MADDAx.xyzw ACC, vf11, vf2x | NOP
    o = Out{};
    c.execUpper(0x01E258BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0x1e0u);
    // 0x1e0  MADDAy.xyzw ACC, vf12, vf2y | NOP
    o = Out{};
    c.execUpper(0x01E260BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0x1e8u);
    // 0x1e8  MADDAz.xyzw ACC, vf13, vf2z | SQ.xyzw vf10, 0(vi1)
    o = Out{};
    c.execUpper(0x01E268BEu);
    c.execLower(0x03E15000u, M, 4096u, gs_, mem_, 0x01E268BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0x1f0u);
    // 0x1f0  MADDAx.xyzw ACC, vf14, vf3x | NOP
    o = Out{};
    c.execUpper(0x01E370BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0x1f8u);
    // 0x1f8  MADDAy.xyzw ACC, vf15, vf3y | NOP
    o = Out{};
    c.execUpper(0x01E378BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0x200u);
    // 0x200  MADDz.xyzw vf17, vf16, vf3z | NOP
    o = Out{};
    c.execUpper(0x01E3844Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S7:
    VU0N_COV(0x208u);
    // 0x208  NOP | NOP
    o = Out{};
    commitF(2);
S8:
    VU0N_COV(0x210u);
    // 0x210  NOP | NOP
    o = Out{};
    commitF(1);
S9:
    VU0N_COV(0x218u);
    // 0x218  NOP | NOP
    o = Out{};
    commitF(0);
S10:
    VU0N_COV(0x220u);
    // 0x220  NOP | SQ.xyzw vf17, 0(vi2)
    o = Out{};
    c.execLower(0x03E28800u, M, 4096u, gs_, mem_, 0x400002FFu);
S11:
    VU0N_COV(0x228u);
    // 0x228  NOP | NOP
    o = Out{};
    S.pc = 0x230u; return true;
}

static bool vu0_AR_4b0(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x4b0u);
    // 0x4b0  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S1:
    VU0N_COV(0x4b8u);
    // 0x4b8  NOP | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S2:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S3:
    VU0N_COV(0x4c8u);
    // 0x4c8  MULAw.xyzw ACC, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01E041BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S4:
    VU0N_COV(0x4d0u);
    // 0x4d0  MADD.xyzw vf8, vf2, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E21229u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S5:
    VU0N_COV(0x4d8u);
    // 0x4d8  MUL.xyzw vf3, vf2, vf3 | NOP
    o = Out{};
    c.execUpper(0x41E310EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S6:
    VU0N_COV(0x4e0u);
    // 0x4e0  MUL.xyzw vf4, vf2, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4112Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0x4e8u; return true;
}

static bool vu0_AR_4e8(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x4e8u);
    // 0x4e8  NOP | LQI.xyzw vf5, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E5137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S1:
    VU0N_COV(0x4f0u);
    // 0x4f0  NOP | LQI.xyzw vf6, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x81E61B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S2:
    VU0N_COV(0x4f8u);
    // 0x4f8  NOP | LQI.xyzw vf7, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x81E7237Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S3:
    VU0N_COV(0x500u);
    // 0x500  MULAw.xyzw ACC, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01E041BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S4:
    VU0N_COV(0x508u);
    // 0x508  MADD.xyzw vf8, vf5, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E52A29u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S5:
    VU0N_COV(0x510u);
    // 0x510  MUL.xyzw vf6, vf5, vf6 | NOP
    o = Out{};
    c.execUpper(0x41E629AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S6:
    VU0N_COV(0x518u);
    // 0x518  MUL.xyzw vf7, vf5, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E729EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0x520u; return true;
}

static bool vu0_AR_520(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x520u);
    // 0x520  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S1:
    VU0N_COV(0x528u);
    // 0x528  NOP | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S2:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x000002FFu);
S3:
    VU0N_COV(0x538u);
    // 0x538  MAXw.xyzw vf9, vf0, vf0w | NOP
    o = Out{};
    c.execUpper(0x01E00253u);
S4:
    VU0N_COV(0x540u);
    // 0x540  MUL.xyzw vf8, vf2, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2122Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S5:
    VU0N_COV(0x548u);
    // 0x548  MUL.xyzw vf3, vf2, vf3 | NOP
    o = Out{};
    c.execUpper(0x41E310EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S6:
    VU0N_COV(0x550u);
    // 0x550  MUL.xyzw vf4, vf2, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4112Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    commitF(1);
    commitF(0);
    S.pc = 0x558u; return true;
}

static bool vu0_AR_dd0(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0xdd0u);
    // 0xdd0  NOP | ILW.x vi15, 96(vi2)
    o = Out{};
    c.execLower(0x090F1060u, M, 4096u, gs_, mem_, 0x000002FFu);
S1:
    VU0N_COV(0xdd8u);
    // 0xdd8  NOP | LQ.xyzw vf8, 2(vi0)
    o = Out{};
    c.execLower(0x01E80002u, M, 4096u, gs_, mem_, 0x000002FFu);
S2:
    VU0N_COV(0xde0u);
    // 0xde0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
S3:
    VU0N_COV(0xde8u);
    // 0xde8  NOP | NOP
    o = Out{};
    switch (jt) {
    case 0x250u: goto S4;
    case 0x270u: goto S5;
    case 0x2c0u: goto S6;
    case 0x300u: goto S7;
    case 0x5b0u: goto S8;
    case 0x5f8u: goto S9;
    case 0x618u: goto S10;
    case 0x780u: goto S11;
    case 0x7d8u: goto S12;
    case 0x830u: goto S13;
    case 0x840u: goto S14;
    case 0x858u: goto S15;
    case 0x918u: goto S16;
    case 0xad0u: goto S17;
    case 0xc80u: goto S18;
    case 0xd10u: goto S19;
    case 0xd20u: goto S20;
    case 0xd50u: goto S21;
    case 0xd80u: goto S22;
    default: return false; // a jump the translation doesn't know
    }
S4:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S23;
S5:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S24;
S6:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S25;
S7:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    goto S26;
S8:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S27;
S9:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S28;
S10:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S29;
S11:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S30;
S12:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S31;
S13:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S32;
S14:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S33;
S15:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S34;
S16:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S35;
S17:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S36;
S18:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S37;
S19:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S38;
S20:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S39;
S21:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S40;
S22:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S41;
S23:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S42;
S24:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S43;
S25:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    goto S44;
S26:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    goto S45;
S27:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S46;
S28:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S47;
S29:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S48;
    goto S49;
S30:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S50;
S31:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S51;
S32:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S52;
    case 0x270u: goto S53;
    case 0x2c0u: goto S54;
    case 0x300u: goto S55;
    case 0x5b0u: goto S56;
    case 0x5f8u: goto S57;
    case 0x618u: goto S58;
    case 0x780u: goto S59;
    case 0x7d8u: goto S60;
    case 0x830u: goto S61;
    case 0x840u: goto S62;
    case 0x858u: goto S63;
    case 0x918u: goto S64;
    case 0xad0u: goto S65;
    case 0xc80u: goto S66;
    case 0xd10u: goto S67;
    case 0xd20u: goto S68;
    case 0xd50u: goto S69;
    case 0xd80u: goto S70;
    default: return false; // a jump the translation doesn't know
    }
S33:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S71;
S34:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S72;
S35:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S73;
S36:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S74;
S37:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S75;
S38:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S76;
S39:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S77;
S40:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S78;
S41:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S79;
S42:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S80;
S43:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S81;
S44:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    goto S82;
S45:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    goto S83;
S46:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S84;
S47:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S85;
S48:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S86;
S49:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S87;
S50:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S88;
S51:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S89;
S52:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S90;
S53:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S91;
S54:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S92;
S55:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    goto S93;
S56:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S94;
S57:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S95;
S58:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S96;
S59:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S60:
    VU0N_COV(0x7d8u);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S61:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S97;
S62:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S98;
S63:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S99;
S64:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S100;
S65:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S101;
S66:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S102;
S67:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S103;
S68:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S104;
S69:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S105;
S70:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S106;
S71:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S107;
    case 0x270u: goto S108;
    case 0x2c0u: goto S109;
    case 0x300u: goto S110;
    case 0x5b0u: goto S111;
    case 0x5f8u: goto S112;
    case 0x618u: goto S113;
    case 0x780u: goto S114;
    case 0x7d8u: goto S115;
    case 0x830u: goto S116;
    case 0x840u: goto S117;
    case 0x858u: goto S118;
    case 0x918u: goto S119;
    case 0xad0u: goto S120;
    case 0xc80u: goto S121;
    case 0xd10u: goto S122;
    case 0xd20u: goto S123;
    case 0xd50u: goto S124;
    case 0xd80u: goto S125;
    default: return false; // a jump the translation doesn't know
    }
S72:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S126;
S73:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S127;
S74:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S128;
S75:
    VU0N_COV(0xc90u);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    goto S129;
S76:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S130;
S77:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S131;
S78:
    VU0N_COV(0xd60u);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    goto S132;
S79:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    goto S133;
S80:
    VU0N_COV(0x268u);
    // 0x268  MULx.xyzw vf7, vf8, vf1x | IBEQ vi2, vi1, 0x2b8
    o = Out{};
    c.execUpper(0x01E141D8u);
    tk = (int16_t)S.vi[1] == (int16_t)S.vi[2];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S134;
S81:
    VU0N_COV(0x288u);
    // 0x288  MAX.xyzw vf8, vf8, vf6 | IBEQ vi2, vi1, 0x2b8
    o = Out{};
    c.execUpper(0x01E6422Bu);
    tk = (int16_t)S.vi[1] == (int16_t)S.vi[2];
    goto S135;
S82:
    VU0N_COV(0x2d8u);
    // 0x2d8  NOP | NOP
    o = Out{};
    goto S136;
S83:
    VU0N_COV(0x318u);
    // 0x318  NOP | LQI.xyzw vf10, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x81EA337Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S137;
S84:
    VU0N_COV(0x5c8u);
    // 0x5c8  ADDx.xyzw vf31, vf12, vf0x | LQ.xyzw vf27, 80(vi0)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x01FB0050u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S138;
S85:
    VU0N_COV(0x610u);
    commitF(2);
    // 0x610  MULq.xyzw vf14, vf14, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0739Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S139;
S86:
    VU0N_COV(0x570u);
    // 0x570  ADDx.xyzw vf31, vf7, vf0x | LQ.xyzw vf25, 64(vi9)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x01F94840u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S140;
S87:
    VU0N_COV(0x630u);
    // 0x630  NOP | IBGTZ vi8, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[8] > 0;
    goto S141;
S88:
    VU0N_COV(0x798u);
    // 0x798  ADDx.xyz vf5, vf15, vf0x | MOVE.xyzw vf27, vf8
    o = Out{};
    c.execUpper(0x01C07940u);
    c.execLower(0x81FB433Cu, M, 4096u, gs_, mem_, 0x01C07940u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S142;
S89:
    VU0N_COV(0x7f0u);
    // 0x7f0  ADDx.xyz vf10, vf15, vf0x | IADD vi5, vi13, vi0
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01C07A80u);
    c.execLower(0x80006970u, M, 4096u, gs_, mem_, 0x01C07A80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S143;
S90:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S144;
S91:
    VU0N_COV(0x278u);
    commitF(1);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S145;
S92:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(1);
    goto S146;
S93:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(1);
    goto S147;
S94:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S148;
S95:
    VU0N_COV(0x600u);
    commitF(2);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S149;
S96:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S150;
    goto S151;
S97:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S152;
    case 0x270u: goto S153;
    case 0x2c0u: goto S154;
    case 0x300u: goto S155;
    case 0x5b0u: goto S156;
    case 0x5f8u: goto S157;
    case 0x618u: goto S158;
    case 0x780u: goto S159;
    case 0x7d8u: goto S160;
    case 0x830u: goto S161;
    case 0x840u: goto S162;
    case 0x858u: goto S163;
    case 0x918u: goto S164;
    case 0xad0u: goto S165;
    case 0xc80u: goto S166;
    case 0xd10u: goto S167;
    case 0xd20u: goto S168;
    case 0xd50u: goto S169;
    case 0xd80u: goto S170;
    default: return false; // a jump the translation doesn't know
    }
S98:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S171;
S99:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S172;
S100:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S173;
S101:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S174;
S102:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S175;
S103:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S176;
S104:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S177;
S105:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S178;
S106:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S179;
S107:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S180;
S108:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S181;
S109:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    goto S182;
S110:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    goto S183;
S111:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S184;
S112:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S185;
S113:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S186;
S114:
    VU0N_COV(0x780u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S115:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S116:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S187;
S117:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S188;
S118:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S189;
S119:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S190;
S120:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S191;
S121:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S192;
S122:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S193;
S123:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S194;
S124:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S195;
S125:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S196;
S126:
    VU0N_COV(0x870u);
    // 0x870  MADDx.xyzw vf14, vf29, vf31x | IADDI vi12, vi0, 2
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01FFEB88u);
    c.execLower(0x800C00B2u, M, 4096u, gs_, mem_, 0x01FFEB88u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S197;
S127:
    VU0N_COV(0x930u);
    commitF(0);
    // 0x930  MULAx.xyzw ACC, vf24, vf21x | SQ.xyzw vf27, 56(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x03E0D838u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S198;
S128:
    VU0N_COV(0xae8u);
    // 0xae8  NOP | FCSET vi1, 0x000000
    o = Out{};
    c.execLower(0x22000000u, M, 4096u, gs_, mem_, 0x000002FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S199;
S129:
    VU0N_COV(0xc98u);
    // 0xc98  ADDx.yz vf2, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x00C80080u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S200;
S130:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S201;
S131:
    VU0N_COV(0xd38u);
    // 0xd38  MADDAx.xyzw ACC, vf27, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E7D8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S202;
S132:
    VU0N_COV(0xd68u);
    // 0xd68  MINI.xyzw vf1, vf1, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E5086Fu);
    goto S203;
S133:
    VU0N_COV(0xd98u);
    // 0xd98  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S204;
S134:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (tk) goto S205;
    goto S206;
S135:
    VU0N_COV(0x290u);
    // 0x290  MINI.xyzw vf7, vf7, vf5 | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01E539EFu);
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x01E539EFu);
    commitF(1);
    if (tk) goto S207;
    goto S208;
S136:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | NOP
    o = Out{};
    goto S209;
S137:
    VU0N_COV(0x320u);
    // 0x320  NOP | LQI.xyzw vf12, (vi8++)
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x81EC437Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S210;
S138:
    VU0N_COV(0x5d0u);
    // 0x5d0  NOP | FMAND vi10, vi10
    o = Out{};
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S211;
S139:
    VU0N_COV(0x340u);
    // 0x340  MUL.xyzw vf14, vf10, vf12 | LQI.xyzw vf11, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01EC53AAu);
    c.execLower(0x81EB337Cu, M, 4096u, gs_, mem_, 0x01EC53AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S212;
S140:
    VU0N_COV(0x578u);
    // 0x578  NOP | LQ.xyzw vf27, 48(vi0)
    o = Out{};
    c.execLower(0x01FB0030u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S213;
S141:
    VU0N_COV(0x638u);
    // 0x638  NOP | ISUBIU vi8, vi8, 0x1
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S214;
    goto S215;
S142:
    VU0N_COV(0x7a0u);
    // 0x7a0  ADDx.xyz vf6, vf16, vf0x | MOVE.xyzw vf28, vf9
    o = Out{};
    c.execUpper(0x01C08180u);
    c.execLower(0x81FC4B3Cu, M, 4096u, gs_, mem_, 0x01C08180u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S216;
S143:
    VU0N_COV(0x7f8u);
    // 0x7f8  MULAx.xyzw ACC, vf22, vf24x | MOVE.xyz vf11, vf16
    o = Out{};
    c.execUpper(0x01F8B1BCu);
    c.execLower(0x81CB833Cu, M, 4096u, gs_, mem_, 0x01F8B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S217;
S144:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S80;
S145:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S218;
S146:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S82;
S147:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S83;
S148:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S84;
S149:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S219;
S150:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S86;
S151:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S87;
S152:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S90;
S153:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S91;
S154:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S92;
S155:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S93;
S156:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S94;
S157:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S95;
S158:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S96;
S159:
    VU0N_COV(0x780u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S160:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S161:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S97;
S162:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S98;
S163:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S99;
S164:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S100;
S165:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S101;
S166:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S102;
S167:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S103;
S168:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S104;
S169:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S105;
S170:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S106;
S171:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S107;
    case 0x270u: goto S108;
    case 0x2c0u: goto S109;
    case 0x300u: goto S110;
    case 0x5b0u: goto S111;
    case 0x5f8u: goto S112;
    case 0x618u: goto S113;
    case 0x780u: goto S114;
    case 0x7d8u: goto S115;
    case 0x830u: goto S116;
    case 0x840u: goto S117;
    case 0x858u: goto S118;
    case 0x918u: goto S119;
    case 0xad0u: goto S120;
    case 0xc80u: goto S121;
    case 0xd10u: goto S122;
    case 0xd20u: goto S123;
    case 0xd50u: goto S124;
    case 0xd80u: goto S125;
    default: return false; // a jump the translation doesn't know
    }
S172:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S173:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S127;
S174:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S175:
    VU0N_COV(0xc90u);
    commitF(1);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S176:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S177:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S131;
S178:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S179:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S133;
S180:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S144;
S181:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S220;
S182:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S146;
S183:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S147;
S184:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S148;
S185:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S221;
S186:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S150;
    goto S151;
S187:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S152;
    case 0x270u: goto S153;
    case 0x2c0u: goto S154;
    case 0x300u: goto S155;
    case 0x5b0u: goto S156;
    case 0x5f8u: goto S157;
    case 0x618u: goto S158;
    case 0x780u: goto S159;
    case 0x7d8u: goto S160;
    case 0x830u: goto S161;
    case 0x840u: goto S162;
    case 0x858u: goto S163;
    case 0x918u: goto S164;
    case 0xad0u: goto S165;
    case 0xc80u: goto S166;
    case 0xd10u: goto S167;
    case 0xd20u: goto S168;
    case 0xd50u: goto S169;
    case 0xd80u: goto S170;
    default: return false; // a jump the translation doesn't know
    }
S188:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S171;
S189:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S172;
S190:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S173;
S191:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S174;
S192:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S193:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S176;
S194:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S177;
S195:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S178;
S196:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S179;
S197:
    VU0N_COV(0x878u);
    // 0x878  MULAx.xyzw ACC, vf22, vf24x | NOP
    o = Out{};
    c.execUpper(0x01F8B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S222;
S198:
    VU0N_COV(0x938u);
    // 0x938  MADDAy.xyzw ACC, vf25, vf21y | SQ.xyzw vf28, 57(vi0)
    o = Out{};
    c.execUpper(0x01F5C8BDu);
    c.execLower(0x03E0E039u, M, 4096u, gs_, mem_, 0x01F5C8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S223;
S199:
    VU0N_COV(0xaf0u);
    // 0xaf0  MULAx.xyzw ACC, vf24, vf21x | LQ.xyzw vf24, 3(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x01F80003u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S224;
S200:
    VU0N_COV(0xca0u);
    // 0xca0  ADDw.x vf2, vf6, vf7w | FCAND vi1, 0x000004
    o = Out{};
    c.execUpper(0x01073083u);
    c.execLower(0x24000004u, M, 4096u, gs_, mem_, 0x01073083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S225;
    goto S226;
S201:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    goto S227;
S202:
    VU0N_COV(0xd40u);
    // 0xd40  MADDw.xyzw vf2, vf6, vf0w | B 0x810
    o = Out{};
    c.execUpper(0x01E0308Bu);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S228;
S203:
    VU0N_COV(0xd70u);
    // 0xd70  ADDw.xyzw vf2, vf2, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E71083u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S229;
S204:
    VU0N_COV(0xda0u);
    // 0xda0  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S230;
S205:
    VU0N_COV(0x2b8u);
    // 0x2b8  NOP | NOP
    o = Out{};
    commitF(1);
    goto S231;
S206:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S232;
S207:
    VU0N_COV(0x2b8u);
    // 0x2b8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S233;
S208:
    VU0N_COV(0x298u);
    // 0x298  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S234;
S209:
    VU0N_COV(0x2e8u);
    // 0x2e8  MAXz.x vf8, vf8, vf8z | NOP
    o = Out{};
    c.execUpper(0x01084212u);
    goto S235;
S210:
    VU0N_COV(0x328u);
    // 0x328  NOP | NOP
    o = Out{};
    goto S236;
S211:
    VU0N_COV(0x5d8u);
    // 0x5d8  NOP | IBNE vi10, vi0, 0x618
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[10];
    commitF(1);
    goto S237;
S212:
    VU0N_COV(0x348u);
    // 0x348  NOP | LQI.xyzw vf13, (vi8++)
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x81ED437Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S238;
S213:
    VU0N_COV(0x580u);
    commitF(1);
    commitF(0);
    // 0x580  OPMULA.xyz ACC, vf24, vf25 | LQ.xyzw vf28, 49(vi0)
    o = Out{};
    c.execUpper(0x01D9C2FEu);
    c.execLower(0x01FC0031u, M, 4096u, gs_, mem_, 0x01D9C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S239;
S214:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S86;
S215:
    VU0N_COV(0x640u);
    // 0x640  NOP | IBGTZ vi1, 0x740
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[1] > 0;
    goto S240;
S216:
    VU0N_COV(0x7a8u);
    // 0x7a8  ADDx.xyz vf7, vf17, vf0x | MOVE.xyzw vf29, vf10
    o = Out{};
    c.execUpper(0x01C089C0u);
    c.execLower(0x81FD533Cu, M, 4096u, gs_, mem_, 0x01C089C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S241;
S217:
    VU0N_COV(0x800u);
    // 0x800  MADDAy.xyzw ACC, vf22, vf24y | MOVE.xyz vf12, vf17
    o = Out{};
    c.execUpper(0x01F8B0BDu);
    c.execLower(0x81CC8B3Cu, M, 4096u, gs_, mem_, 0x01F8B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S242;
S218:
    VU0N_COV(0x288u);
    // 0x288  MAX.xyzw vf8, vf8, vf6 | IBEQ vi2, vi1, 0x2b8
    o = Out{};
    c.execUpper(0x01E6422Bu);
    tk = (int16_t)S.vi[1] == (int16_t)S.vi[2];
    if (++loops > kLoopLimit) return false;
    goto S135;
S219:
    VU0N_COV(0x610u);
    // 0x610  MULq.xyzw vf14, vf14, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0739Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S243;
S220:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S81;
S221:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S85;
S222:
    VU0N_COV(0x880u);
    // 0x880  MADDAy.xyzw ACC, vf22, vf24y | FMAND vi10, vi10
    o = Out{};
    c.execUpper(0x01F8B0BDu);
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x01F8B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S244;
S223:
    VU0N_COV(0x940u);
    // 0x940  MADDz.xyz vf24, vf26, vf21z | SQ.xyzw vf29, 58(vi0)
    o = Out{};
    c.execUpper(0x01D5D60Au);
    c.execLower(0x03E0E83Au, M, 4096u, gs_, mem_, 0x01D5D60Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S245;
S224:
    VU0N_COV(0xaf8u);
    // 0xaf8  MADDAy.xyzw ACC, vf25, vf21y | IADD vi12, vi0, vi0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01F5C8BDu);
    c.execLower(0x80000330u, M, 4096u, gs_, mem_, 0x01F5C8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S246;
S225:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S247;
S226:
    VU0N_COV(0xca8u);
    // 0xca8  ADDx.xz vf2, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01480080u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S248;
S227:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    S.pc = 0x830u; return true;
S228:
    VU0N_COV(0xd48u);
    commitF(1);
    commitF(0);
    // 0xd48  SUB.xyzw vf1, vf1, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2086Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S249;
S229:
    VU0N_COV(0xd78u);
    // 0xd78  SUBw.xyzw vf1, vf1, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E70847u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S250;
S230:
    VU0N_COV(0xda8u);
    // 0xda8  MADDAx.xyzw ACC, vf27, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E7D8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S251;
S231:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(0);
    goto S252;
S232:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S81;
S233:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S253;
S234:
    VU0N_COV(0x2a0u);
    // 0x2a0  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S254;
S235:
    VU0N_COV(0x2f0u);
    // 0x2f0  MINIz.x vf7, vf7, vf7z | NOP
    o = Out{};
    c.execUpper(0x010739D6u);
    goto S255;
S236:
    VU0N_COV(0x330u);
    // 0x330  NOP | NOP
    o = Out{};
    goto S256;
S237:
    VU0N_COV(0x5e0u);
    // 0x5e0  NOP | LQ.xyzw vf28, 81(vi0)
    o = Out{};
    c.execLower(0x01FC0051u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S257;
    goto S258;
S238:
    VU0N_COV(0x350u);
    // 0x350  NOP | NOP
    o = Out{};
    commitF(1);
    goto S259;
S239:
    VU0N_COV(0x588u);
    // 0x588  OPMSUB.xyz vf21, vf25, vf24 | LQ.xyzw vf29, 50(vi0)
    o = Out{};
    c.execUpper(0x01D8CD6Eu);
    c.execLower(0x01FD0032u, M, 4096u, gs_, mem_, 0x01D8CD6Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S260;
S240:
    VU0N_COV(0x648u);
    // 0x648  ADD.xyzw vf24, vf5, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E02E28u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S261;
    goto S262;
S241:
    VU0N_COV(0x7b0u);
    // 0x7b0  ADD.xyzw vf21, vf1, vf0 | MOVE.xyzw vf30, vf11
    o = Out{};
    c.execUpper(0x01E00D68u);
    c.execLower(0x81FE5B3Cu, M, 4096u, gs_, mem_, 0x01E00D68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S263;
S242:
    VU0N_COV(0x808u);
    // 0x808  MADDz.w vf8, vf22, vf24z | NOP
    o = Out{};
    c.execUpper(0x0038B20Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S264;
S243:
    VU0N_COV(0x340u);
    // 0x340  MUL.xyzw vf14, vf10, vf12 | LQI.xyzw vf11, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01EC53AAu);
    c.execLower(0x81EB337Cu, M, 4096u, gs_, mem_, 0x01EC53AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S265;
S244:
    VU0N_COV(0x888u);
    // 0x888  MADDz.xyzw vf24, vf22, vf24z | IBNE vi10, vi0, 0x8f0
    o = Out{};
    c.execUpper(0x01F8B60Au);
    tk = (int16_t)0 != (int16_t)S.vi[10];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S266;
S245:
    VU0N_COV(0x948u);
    // 0x948  MULAx.xyzw ACC, vf22, vf31x | LQ.xyzw vf26, 4(vi0)
    o = Out{};
    c.execUpper(0x01FFB1BCu);
    c.execLower(0x01FA0004u, M, 4096u, gs_, mem_, 0x01FFB1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S267;
S246:
    VU0N_COV(0xb00u);
    // 0xb00  MADDz.xyz vf24, vf26, vf21z | IADDI vi11, vi0, 4
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01D5D60Au);
    c.execLower(0x800B0132u, M, 4096u, gs_, mem_, 0x01D5D60Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S268;
S247:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S269;
S248:
    VU0N_COV(0xcb0u);
    // 0xcb0  ADDw.y vf2, vf6, vf7w | FCAND vi1, 0x000010
    o = Out{};
    c.execUpper(0x00873083u);
    c.execLower(0x24000010u, M, 4096u, gs_, mem_, 0x00873083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S270;
    goto S271;
S249:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S272;
S250:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S273;
S251:
    VU0N_COV(0xdb0u);
    // 0xdb0  MADDAy.xyzw ACC, vf28, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E7E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S274;
S252:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    if (++loops > kLoopLimit) return false;
    goto S44;
S253:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    if (++loops > kLoopLimit) return false;
    goto S44;
S254:
    VU0N_COV(0x2a8u);
    // 0x2a8  MAX.xyzw vf8, vf8, vf16 | IBNE vi2, vi1, 0x278
    o = Out{};
    c.execUpper(0x01F0422Bu);
    tk = (int16_t)S.vi[1] != (int16_t)S.vi[2];
    goto S275;
S255:
    VU0N_COV(0x2f8u);
    // 0x2f8  NOP | NOP
    o = Out{};
    goto S276;
S256:
    VU0N_COV(0x338u);
    // 0x338  NOP | NOP
    o = Out{};
    goto S277;
S257:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S278;
S258:
    VU0N_COV(0x5e8u);
    // 0x5e8  NOP | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 191;
    goto S279;
S259:
    VU0N_COV(0x358u);
    // 0x358  NOP | NOP
    o = Out{};
    commitF(0);
    goto S280;
S260:
    VU0N_COV(0x590u);
    commitF(1);
    commitF(0);
    // 0x590  MUL.xyzw vf24, vf21, vf21 | ILW.x vi15, 120(vi2)
    o = Out{};
    c.execUpper(0x01F5AE2Au);
    c.execLower(0x090F1078u, M, 4096u, gs_, mem_, 0x01F5AE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S281;
S261:
    VU0N_COV(0x740u);
    // 0x740  MULAw.y ACC, vf23, vf12w | ILW.x vi15, 128(vi2)
    o = Out{};
    c.execUpper(0x008CB9BFu);
    c.execLower(0x090F1080u, M, 4096u, gs_, mem_, 0x008CB9BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S282;
S262:
    VU0N_COV(0x650u);
    // 0x650  SUBw.x vf2, vf0, vf0w | IBGTZ vi4, 0x6d8
    o = Out{};
    c.execUpper(0x01000087u);
    tk = (int16_t)S.vi[4] > 0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S283;
S263:
    VU0N_COV(0x7b8u);
    // 0x7b8  MULAx.xyzw ACC, vf22, vf24x | MOVE.xyzw vf31, vf12
    o = Out{};
    c.execUpper(0x01F8B1BCu);
    c.execLower(0x81FF633Cu, M, 4096u, gs_, mem_, 0x01F8B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S284;
S264:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S285;
S265:
    VU0N_COV(0x348u);
    // 0x348  NOP | LQI.xyzw vf13, (vi8++)
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x81ED437Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S238;
S266:
    VU0N_COV(0x890u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x890  CLIPw.xyz vf24, vf25w | FMAND vi11, vi11
    o = Out{};
    c.execUpper(0x01D9C1FFu);
    c.execLower(0x340B5800u, M, 4096u, gs_, mem_, 0x01D9C1FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (tk) goto S286;
    goto S287;
S267:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf22, vf31y | IADDIU vi4, vi0, 0x80
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01FFB0BDu);
    c.execLower(0x10040080u, M, 4096u, gs_, mem_, 0x01FFB0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S288;
S268:
    VU0N_COV(0xb08u);
    // 0xb08  NOP | IADDI vi4, vi0, 2
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x800400B2u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S289;
S269:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S270:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S290;
S271:
    VU0N_COV(0xcb8u);
    // 0xcb8  ADDx.xy vf2, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01880080u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S291;
S272:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    goto S292;
S273:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S292;
S274:
    VU0N_COV(0xdb8u);
    // 0xdb8  MADDAz.xyzw ACC, vf29, vf7z | NOP
    o = Out{};
    c.execUpper(0x01E7E8BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S293;
S275:
    VU0N_COV(0x2b0u);
    // 0x2b0  MINI.xyzw vf7, vf7, vf15 | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01EF39EFu);
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x01EF39EFu);
    commitF(1);
    if (tk) goto S294;
    goto S295;
S276:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    goto S296;
S277:
    VU0N_COV(0x340u);
    // 0x340  MUL.xyzw vf14, vf10, vf12 | LQI.xyzw vf11, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01EC53AAu);
    c.execLower(0x81EB337Cu, M, 4096u, gs_, mem_, 0x01EC53AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S297;
S278:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S298;
    goto S299;
S279:
    VU0N_COV(0x5f0u);
    // 0x5f0  NOP | LQ.xyzw vf29, 82(vi0)
    o = Out{};
    c.execLower(0x01FD0052u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S300;
    case 0x270u: goto S301;
    case 0x2c0u: goto S302;
    case 0x300u: goto S303;
    case 0x5b0u: goto S304;
    case 0x5f8u: goto S305;
    case 0x618u: goto S306;
    case 0x780u: goto S307;
    case 0x7d8u: goto S308;
    case 0x830u: goto S309;
    case 0x840u: goto S310;
    case 0x858u: goto S311;
    case 0x918u: goto S312;
    case 0xad0u: goto S313;
    case 0xc80u: goto S314;
    case 0xd10u: goto S315;
    case 0xd20u: goto S316;
    case 0xd50u: goto S317;
    case 0xd80u: goto S318;
    default: return false; // a jump the translation doesn't know
    }
S280:
    VU0N_COV(0x360u);
    // 0x360  SUBx.xyzw vf31, vf14, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E777C4u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S319;
S281:
    VU0N_COV(0x598u);
    commitF(0);
    // 0x598  MULAx.w ACC, vf0, vf24x | MOVE.xyzw vf31, vf7
    o = Out{};
    c.execUpper(0x003801BCu);
    c.execLower(0x81FF3B3Cu, M, 4096u, gs_, mem_, 0x003801BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S320;
S282:
    VU0N_COV(0x748u);
    // 0x748  MSUBAw.y ACC, vf23, vf7w | MOVE.xyzw vf27, vf3
    o = Out{};
    c.execUpper(0x0087B8FFu);
    c.execLower(0x81FB1B3Cu, M, 4096u, gs_, mem_, 0x0087B8FFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S321;
S283:
    VU0N_COV(0x658u);
    // 0x658  MUL.xyzw vf26, vf5, vf5 | MR32.xyzw vf1, vf0
    o = Out{};
    c.execUpper(0x01E52EAAu);
    c.execLower(0x81E1033Du, M, 4096u, gs_, mem_, 0x01E52EAAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S322;
    goto S323;
S284:
    VU0N_COV(0x7c0u);
    // 0x7c0  MADDAy.xyzw ACC, vf22, vf24y | IADDIU vi14, vi0, 0x40
    bkn = S.vi[14];
    o = Out{};
    c.execUpper(0x01F8B0BDu);
    c.execLower(0x100E0040u, M, 4096u, gs_, mem_, 0x01F8B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S324;
S285:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S325;
S286:
    VU0N_COV(0x8f0u);
    // 0x8f0  ADDAx.xyzw ACC, vf30, vf0x | IBEQ vi11, vi0, 0x908
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    tk = (int16_t)0 == (int16_t)S.vi[11];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S326;
S287:
    VU0N_COV(0x898u);
    // 0x898  ADDAx.xyzw ACC, vf22, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S327;
S288:
    VU0N_COV(0x958u);
    // 0x958  MADDz.xyz vf31, vf22, vf31z | IADDIU vi5, vi0, 0x44
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01DFB7CAu);
    c.execLower(0x10050044u, M, 4096u, gs_, mem_, 0x01DFB7CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S328;
S289:
    VU0N_COV(0xb10u);
    commitF(1);
    commitF(0);
    // 0xb10  CLIPw.xyz vf24, vf24w | MOVE.xyzw vf25, vf25
    o = Out{};
    c.execUpper(0x01D8C1FFu);
    c.execLower(0x81F9CB3Cu, M, 4096u, gs_, mem_, 0x01D8C1FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S329;
S290:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S330;
S291:
    VU0N_COV(0xcc0u);
    // 0xcc0  ADDw.z vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x00473083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S331;
    goto S332;
S292:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S293:
    VU0N_COV(0xdc0u);
    // 0xdc0  MADDw.xyzw vf2, vf6, vf0w | B 0x810
    o = Out{};
    c.execUpper(0x01E0308Bu);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S333;
S294:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S334;
S295:
    VU0N_COV(0x2b8u);
    // 0x2b8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S335;
S296:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    if (++loops > kLoopLimit) return false;
    goto S45;
S297:
    VU0N_COV(0x348u);
    // 0x348  NOP | LQI.xyzw vf13, (vi8++)
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x81ED437Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S336;
S298:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S337;
S299:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S338;
S300:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S339;
S301:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S340;
S302:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S341;
S303:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    goto S342;
S304:
    VU0N_COV(0x5b0u);
    commitQ();
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    if (++loops > kLoopLimit) return false;
    goto S27;
S305:
    VU0N_COV(0x5f8u);
    commitQ();
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S28;
S306:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S343;
S307:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S344;
S308:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S345;
S309:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S32;
S310:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S346;
S311:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S34;
S312:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S347;
S313:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S348;
S314:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S349;
S315:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S350;
S316:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S351;
S317:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S352;
S318:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S353;
S319:
    VU0N_COV(0x368u);
    // 0x368  MUL.xyzw vf15, vf11, vf13 | LQI.xyzw vf10, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01ED5BEAu);
    c.execLower(0x81EA337Cu, M, 4096u, gs_, mem_, 0x01ED5BEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S354;
S320:
    VU0N_COV(0x5a0u);
    // 0x5a0  MADDAy.w ACC, vf22, vf24y | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x0038B0BDu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 182;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S355;
S321:
    VU0N_COV(0x750u);
    // 0x750  MADDAx.y ACC, vf23, vf2x | MOVE.xyzw vf28, vf4
    o = Out{};
    c.execUpper(0x0082B8BCu);
    c.execLower(0x81FC233Cu, M, 4096u, gs_, mem_, 0x0082B8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S356;
S322:
    VU0N_COV(0x6d8u);
    commitF(2);
    // 0x6d8  ABS.xyz vf25, vf24 | NOP
    o = Out{};
    c.execUpper(0x01D9C1FDu);
    commitF(1);
    goto S357;
S323:
    VU0N_COV(0x660u);
    // 0x660  ADD.xyzw vf24, vf10, vf0 | IBGTZ vi6, 0x6d8
    o = Out{};
    c.execUpper(0x01E05628u);
    tk = (int16_t)S.vi[6] > 0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S358;
S324:
    VU0N_COV(0x7c8u);
    // 0x7c8  MADDz.w vf3, vf22, vf24z | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x0038B0CAu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 251;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S359;
S325:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S326:
    VU0N_COV(0x8f8u);
    // 0x8f8  ADD.xyzw vf13, vf21, vf0 | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB68u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S360;
    goto S361;
S327:
    VU0N_COV(0x8a0u);
    // 0x8a0  MSUB.w vf24, vf24, vf24 | NOP
    o = Out{};
    c.execUpper(0x0038C62Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S362;
S328:
    VU0N_COV(0x960u);
    // 0x960  OPMULA.xyz ACC, vf24, vf22 | IADDIU vi6, vi0, 0x20
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01D6C2FEu);
    c.execLower(0x10060020u, M, 4096u, gs_, mem_, 0x01D6C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S363;
S329:
    VU0N_COV(0xb18u);
    commitC(0);
    // 0xb18  SUB.xyzw vf0, vf25, vf25 | FCGET vi10
    o = Out{};
    c.execUpper(0x01F9C82Cu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x380A0000u, M, 4096u, gs_, mem_, 0x01F9C82Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S364;
S330:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S331:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S365;
S332:
    VU0N_COV(0xcc8u);
    // 0xcc8  ADDx.xyzw vf2, vf0, vf8x | FCAND vi1, 0x000002
    o = Out{};
    c.execUpper(0x01E80080u);
    c.execLower(0x24000002u, M, 4096u, gs_, mem_, 0x01E80080u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S366;
S333:
    VU0N_COV(0xdc8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xdc8  SUB.xyzw vf1, vf1, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2086Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S249;
S334:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S367;
S335:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S368;
S336:
    VU0N_COV(0x350u);
    // 0x350  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S259;
S337:
    VU0N_COV(0x570u);
    // 0x570  ADDx.xyzw vf31, vf7, vf0x | LQ.xyzw vf25, 64(vi9)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x01F94840u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S369;
S338:
    VU0N_COV(0x630u);
    // 0x630  NOP | IBGTZ vi8, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[8] > 0;
    goto S370;
S339:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S371;
S340:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S372;
S341:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    goto S373;
S342:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    goto S374;
S343:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S375;
    goto S376;
S344:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S377;
S345:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S378;
S346:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S379;
S347:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S380;
S348:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S381;
S349:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S382;
S350:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S383;
S351:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S384;
S352:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S385;
S353:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S386;
S354:
    VU0N_COV(0x370u);
    // 0x370  NOP | LQI.xyzw vf12, (vi8++)
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x81EC437Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S387;
S355:
    VU0N_COV(0x5a8u);
    // 0x5a8  MADDz.w vf21, vf22, vf24z | NOP
    o = Out{};
    c.execUpper(0x0038B54Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S388;
    case 0x270u: goto S389;
    case 0x2c0u: goto S390;
    case 0x300u: goto S391;
    case 0x5b0u: goto S392;
    case 0x5f8u: goto S393;
    case 0x618u: goto S394;
    case 0x780u: goto S395;
    case 0x7d8u: goto S396;
    case 0x830u: goto S397;
    case 0x840u: goto S398;
    case 0x858u: goto S399;
    case 0x918u: goto S400;
    case 0xad0u: goto S401;
    case 0xc80u: goto S402;
    case 0xd10u: goto S403;
    case 0xd20u: goto S404;
    case 0xd50u: goto S405;
    case 0xd80u: goto S406;
    default: return false; // a jump the translation doesn't know
    }
S356:
    VU0N_COV(0x758u);
    // 0x758  MADD.y vf2, vf22, vf2 | MOVE.xyzw vf29, vf5
    o = Out{};
    c.execUpper(0x0082B0A9u);
    c.execLower(0x81FD2B3Cu, M, 4096u, gs_, mem_, 0x0082B0A9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S407;
S357:
    VU0N_COV(0x6e0u);
    commitF(0);
    // 0x6e0  OPMULA.xyz ACC, vf25, vf22 | IADDIU vi10, vi0, 0xd8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01D6CAFEu);
    c.execLower(0x100A00D8u, M, 4096u, gs_, mem_, 0x01D6CAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S408;
S358:
    VU0N_COV(0x668u);
    // 0x668  MUL.xyzw vf26, vf10, vf10 | NOP
    o = Out{};
    c.execUpper(0x01EA56AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S409;
    goto S410;
S359:
    VU0N_COV(0x7d0u);
    // 0x7d0  NOP | IADDI vi13, vi0, 1
    bkn = S.vi[13];
    o = Out{};
    c.execLower(0x800D0072u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    switch (jt) {
    case 0x250u: goto S411;
    case 0x270u: goto S412;
    case 0x2c0u: goto S413;
    case 0x300u: goto S414;
    case 0x5b0u: goto S415;
    case 0x5f8u: goto S416;
    case 0x618u: goto S417;
    case 0x780u: goto S418;
    case 0x7d8u: goto S419;
    case 0x830u: goto S420;
    case 0x840u: goto S421;
    case 0x858u: goto S422;
    case 0x918u: goto S423;
    case 0xad0u: goto S424;
    case 0xc80u: goto S425;
    case 0xd10u: goto S426;
    case 0xd20u: goto S427;
    case 0xd50u: goto S428;
    case 0xd80u: goto S429;
    default: return false; // a jump the translation doesn't know
    }
S360:
    VU0N_COV(0x908u);
    // 0x908  ADDx.xyzw vf18, vf14, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E07480u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S430;
S361:
    VU0N_COV(0x900u);
    // 0x900  MSUBx.xyzw vf14, vf29, vf31x | NOP
    o = Out{};
    c.execUpper(0x01FFEB8Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S431;
S362:
    VU0N_COV(0x8a8u);
    // 0x8a8  ADDAx.xyzw ACC, vf21, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0A83Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S432;
S363:
    VU0N_COV(0x968u);
    // 0x968  OPMSUB.xyz vf25, vf22, vf24 | IADD vi10, vi0, vi0
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01D8B66Eu);
    c.execLower(0x800002B0u, M, 4096u, gs_, mem_, 0x01D8B66Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S433;
S364:
    VU0N_COV(0xb20u);
    // 0xb20  SUB.xyzw vf18, vf0, vf0 | LQ.xyzw vf26, 152(vi10)
    o = Out{};
    c.execUpper(0x01E004ACu);
    c.execLower(0x01FA5098u, M, 4096u, gs_, mem_, 0x01E004ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S434;
S365:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S435;
S366:
    VU0N_COV(0xcd0u);
    // 0xcd0  SUBx.yz vf1, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x00C80044u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S436;
S367:
    VU0N_COV(0x288u);
    // 0x288  MAX.xyzw vf8, vf8, vf6 | IBEQ vi2, vi1, 0x2b8
    o = Out{};
    c.execUpper(0x01E6422Bu);
    tk = (int16_t)S.vi[1] == (int16_t)S.vi[2];
    if (++loops > kLoopLimit) return false;
    goto S135;
S368:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    if (++loops > kLoopLimit) return false;
    goto S44;
S369:
    VU0N_COV(0x578u);
    // 0x578  NOP | LQ.xyzw vf27, 48(vi0)
    o = Out{};
    c.execLower(0x01FB0030u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S437;
S370:
    VU0N_COV(0x638u);
    // 0x638  NOP | ISUBIU vi8, vi8, 0x1
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S438;
    goto S439;
S371:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S440;
S372:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S441;
S373:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    goto S442;
S374:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    goto S443;
S375:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S444;
S376:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S445;
S377:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S446;
S378:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S447;
S379:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S448;
    case 0x270u: goto S449;
    case 0x2c0u: goto S450;
    case 0x300u: goto S451;
    case 0x5b0u: goto S452;
    case 0x5f8u: goto S453;
    case 0x618u: goto S454;
    case 0x780u: goto S455;
    case 0x7d8u: goto S456;
    case 0x830u: goto S457;
    case 0x840u: goto S458;
    case 0x858u: goto S459;
    case 0x918u: goto S460;
    case 0xad0u: goto S461;
    case 0xc80u: goto S462;
    case 0xd10u: goto S463;
    case 0xd20u: goto S464;
    case 0xd50u: goto S465;
    case 0xd80u: goto S466;
    default: return false; // a jump the translation doesn't know
    }
S380:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S467;
S381:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    commitQ();
    goto S468;
S382:
    VU0N_COV(0xc90u);
    commitC(0);
    commitQ();
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S383:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S469;
S384:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S470;
S385:
    VU0N_COV(0xd60u);
    commitQ();
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S386:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    goto S471;
S387:
    VU0N_COV(0x378u);
    // 0x378  NOP | IBEQ vi6, vi9, 0x3d0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] == (int16_t)S.vi[6];
    commitF(1);
    goto S472;
S388:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S473;
S389:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S474;
S390:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    goto S475;
S391:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    goto S476;
S392:
    VU0N_COV(0x5b0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    if (++loops > kLoopLimit) return false;
    goto S27;
S393:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S477;
S394:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S478;
S395:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S479;
S396:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S480;
S397:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S481;
S398:
    VU0N_COV(0x840u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S33;
S399:
    VU0N_COV(0x858u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S34;
S400:
    VU0N_COV(0x918u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S35;
S401:
    VU0N_COV(0xad0u);
    commitF(2);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S482;
S402:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S483;
S403:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S484;
S404:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S485;
S405:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S486;
S406:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S487;
S407:
    VU0N_COV(0x760u);
    // 0x760  SUBAw.x ACC, vf2, vf7w | MOVE.xyzw vf30, vf6
    o = Out{};
    c.execUpper(0x0107107Fu);
    c.execLower(0x81FE333Cu, M, 4096u, gs_, mem_, 0x0107107Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S488;
S408:
    VU0N_COV(0x6e8u);
    // 0x6e8  OPMSUB.xyz vf25, vf22, vf25 | IADDIU vi11, vi0, 0x40
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01D9B66Eu);
    c.execLower(0x100B0040u, M, 4096u, gs_, mem_, 0x01D9B66Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S489;
S409:
    VU0N_COV(0x6d8u);
    commitF(2);
    commitF(1);
    // 0x6d8  ABS.xyz vf25, vf24 | NOP
    o = Out{};
    c.execUpper(0x01D9C1FDu);
    commitF(0);
    goto S490;
S410:
    VU0N_COV(0x670u);
    // 0x670  SUB.xyzw vf1, vf6, vf11 | NOP
    o = Out{};
    c.execUpper(0x01EB306Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S491;
S411:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S492;
S412:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S493;
S413:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(1);
    goto S494;
S414:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(1);
    goto S495;
S415:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    goto S496;
S416:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S497;
S417:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(1);
    goto S498;
S418:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S499;
S419:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S500;
S420:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S501;
S421:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S502;
S422:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S503;
S423:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S504;
S424:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S505;
S425:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(1);
    goto S506;
S426:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S507;
S427:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(1);
    goto S508;
S428:
    VU0N_COV(0xd50u);
    commitF(1);
    commitF(0);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S40;
S429:
    VU0N_COV(0xd80u);
    commitF(1);
    commitF(0);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S41;
S430:
    VU0N_COV(0x910u);
    // 0x910  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x250u: goto S509;
    case 0x270u: goto S510;
    case 0x2c0u: goto S511;
    case 0x300u: goto S512;
    case 0x5b0u: goto S513;
    case 0x5f8u: goto S514;
    case 0x618u: goto S515;
    case 0x780u: goto S516;
    case 0x7d8u: goto S517;
    case 0x830u: goto S518;
    case 0x840u: goto S519;
    case 0x858u: goto S520;
    case 0x918u: goto S521;
    case 0xad0u: goto S522;
    case 0xc80u: goto S523;
    case 0xd10u: goto S524;
    case 0xd20u: goto S525;
    case 0xd50u: goto S526;
    case 0xd80u: goto S527;
    default: return false; // a jump the translation doesn't know
    }
S431:
    VU0N_COV(0x908u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x908  ADDx.xyzw vf18, vf14, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E07480u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S528;
S432:
    VU0N_COV(0x8b0u);
    // 0x8b0  MSUBx.xyzw vf13, vf29, vf24x | FCAND vi1, 0x000012
    o = Out{};
    c.execUpper(0x01F8EB4Cu);
    c.execLower(0x24000012u, M, 4096u, gs_, mem_, 0x01F8EB4Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S529;
S433:
    VU0N_COV(0x970u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x970  ABS.xyzw vf0, vf25 | FMAND vi4, vi4
    o = Out{};
    c.execUpper(0x01E0C9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x34042000u, M, 4096u, gs_, mem_, 0x01E0C9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S530;
S434:
    VU0N_COV(0xb28u);
    commitF(1);
    commitF(0);
    // 0xb28  NOP | MTIR vi10, vf26x
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x800AD3FCu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S531;
S435:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S436:
    VU0N_COV(0xcd8u);
    // 0xcd8  SUBw.x vf1, vf6, vf7w | FCAND vi1, 0x000008
    o = Out{};
    c.execUpper(0x01073047u);
    c.execLower(0x24000008u, M, 4096u, gs_, mem_, 0x01073047u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S532;
    goto S533;
S437:
    VU0N_COV(0x580u);
    commitF(1);
    commitQ();
    commitF(0);
    // 0x580  OPMULA.xyz ACC, vf24, vf25 | LQ.xyzw vf28, 49(vi0)
    o = Out{};
    c.execUpper(0x01D9C2FEu);
    c.execLower(0x01FC0031u, M, 4096u, gs_, mem_, 0x01D9C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S239;
S438:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S86;
S439:
    VU0N_COV(0x640u);
    // 0x640  NOP | IBGTZ vi1, 0x740
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[1] > 0;
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S240;
S440:
    VU0N_COV(0x268u);
    // 0x268  MULx.xyzw vf7, vf8, vf1x | IBEQ vi2, vi1, 0x2b8
    o = Out{};
    c.execUpper(0x01E141D8u);
    tk = (int16_t)S.vi[1] == (int16_t)S.vi[2];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S134;
S441:
    VU0N_COV(0x288u);
    // 0x288  MAX.xyzw vf8, vf8, vf6 | IBEQ vi2, vi1, 0x2b8
    o = Out{};
    c.execUpper(0x01E6422Bu);
    tk = (int16_t)S.vi[1] == (int16_t)S.vi[2];
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S135;
S442:
    VU0N_COV(0x2d8u);
    // 0x2d8  NOP | NOP
    o = Out{};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S136;
S443:
    VU0N_COV(0x318u);
    // 0x318  NOP | LQI.xyzw vf10, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x81EA337Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S137;
S444:
    VU0N_COV(0x570u);
    // 0x570  ADDx.xyzw vf31, vf7, vf0x | LQ.xyzw vf25, 64(vi9)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x01F94840u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S140;
S445:
    VU0N_COV(0x630u);
    // 0x630  NOP | IBGTZ vi8, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[8] > 0;
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S141;
S446:
    VU0N_COV(0x798u);
    // 0x798  ADDx.xyz vf5, vf15, vf0x | MOVE.xyzw vf27, vf8
    o = Out{};
    c.execUpper(0x01C07940u);
    c.execLower(0x81FB433Cu, M, 4096u, gs_, mem_, 0x01C07940u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S142;
S447:
    VU0N_COV(0x7f0u);
    // 0x7f0  ADDx.xyz vf10, vf15, vf0x | IADD vi5, vi13, vi0
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01C07A80u);
    c.execLower(0x80006970u, M, 4096u, gs_, mem_, 0x01C07A80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S143;
S448:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S180;
S449:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S181;
S450:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S182;
S451:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S183;
S452:
    VU0N_COV(0x5b0u);
    commitF(2);
    commitQ();
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    goto S534;
S453:
    VU0N_COV(0x5f8u);
    commitF(2);
    commitQ();
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S535;
S454:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S186;
S455:
    VU0N_COV(0x780u);
    commitF(2);
    commitQ();
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S456:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitQ();
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S457:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S187;
S458:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S188;
S459:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S189;
S460:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S190;
S461:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S191;
S462:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S192;
S463:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S193;
S464:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S194;
S465:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S195;
S466:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S196;
S467:
    VU0N_COV(0x930u);
    commitF(0);
    commitQ();
    // 0x930  MULAx.xyzw ACC, vf24, vf21x | SQ.xyzw vf27, 56(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x03E0D838u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S198;
S468:
    VU0N_COV(0xae8u);
    // 0xae8  NOP | FCSET vi1, 0x000000
    o = Out{};
    c.execLower(0x22000000u, M, 4096u, gs_, mem_, 0x000002FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(1);
    goto S536;
S469:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S201;
S470:
    VU0N_COV(0xd38u);
    commitQ();
    // 0xd38  MADDAx.xyzw ACC, vf27, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E7D8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S202;
S471:
    VU0N_COV(0xd98u);
    // 0xd98  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S204;
S472:
    VU0N_COV(0x380u);
    // 0x380  NOP | FSAND vi5, 0x001
    o = Out{};
    c.execLower(0x2C050001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S537;
    goto S538;
S473:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S539;
S474:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S540;
S475:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(1);
    goto S541;
S476:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(1);
    goto S542;
S477:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S543;
S478:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S544;
    goto S545;
S479:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S546;
S480:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S547;
S481:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S548;
    case 0x270u: goto S549;
    case 0x2c0u: goto S550;
    case 0x300u: goto S551;
    case 0x5b0u: goto S552;
    case 0x5f8u: goto S553;
    case 0x618u: goto S554;
    case 0x780u: goto S555;
    case 0x7d8u: goto S556;
    case 0x830u: goto S557;
    case 0x840u: goto S558;
    case 0x858u: goto S559;
    case 0x918u: goto S560;
    case 0xad0u: goto S561;
    case 0xc80u: goto S562;
    case 0xd10u: goto S563;
    case 0xd20u: goto S564;
    case 0xd50u: goto S565;
    case 0xd80u: goto S566;
    default: return false; // a jump the translation doesn't know
    }
S482:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S74;
S483:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S567;
S484:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S568;
S485:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S569;
S486:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S570;
S487:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S571;
S488:
    VU0N_COV(0x768u);
    // 0x768  MSUBw.x vf2, vf22, vf12w | IADDIU vi14, vi0, 0x20
    bkn = S.vi[14];
    o = Out{};
    c.execUpper(0x010CB08Fu);
    c.execLower(0x100E0020u, M, 4096u, gs_, mem_, 0x010CB08Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S572;
S489:
    VU0N_COV(0x6f0u);
    commitF(1);
    commitF(0);
    // 0x6f0  ADD.xyzw vf0, vf0, vf25 | FMAND vi10, vi10
    o = Out{};
    c.execUpper(0x01F90028u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x01F90028u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S573;
S490:
    VU0N_COV(0x6e0u);
    // 0x6e0  OPMULA.xyz ACC, vf25, vf22 | IADDIU vi10, vi0, 0xd8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01D6CAFEu);
    c.execLower(0x100A00D8u, M, 4096u, gs_, mem_, 0x01D6CAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S408;
S491:
    VU0N_COV(0x678u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x678  MUL.xyzw vf24, vf1, vf1 | NOP
    o = Out{};
    c.execUpper(0x01E10E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S574;
S492:
    VU0N_COV(0x258u);
    commitF(0);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S575;
S493:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S43;
S494:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S44;
S495:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S45;
S496:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S46;
S497:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S47;
S498:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S48;
    goto S49;
S499:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S50;
S500:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S51;
S501:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S52;
    case 0x270u: goto S53;
    case 0x2c0u: goto S54;
    case 0x300u: goto S55;
    case 0x5b0u: goto S56;
    case 0x5f8u: goto S57;
    case 0x618u: goto S58;
    case 0x780u: goto S59;
    case 0x7d8u: goto S60;
    case 0x830u: goto S61;
    case 0x840u: goto S62;
    case 0x858u: goto S63;
    case 0x918u: goto S64;
    case 0xad0u: goto S65;
    case 0xc80u: goto S66;
    case 0xd10u: goto S67;
    case 0xd20u: goto S68;
    case 0xd50u: goto S69;
    case 0xd80u: goto S70;
    default: return false; // a jump the translation doesn't know
    }
S502:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S71;
S503:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S72;
S504:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S73;
S505:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S74;
S506:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S75;
S507:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S76;
S508:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S77;
S509:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S576;
S510:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S577;
S511:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(1);
    goto S578;
S512:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(1);
    goto S579;
S513:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    goto S534;
S514:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S535;
S515:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(1);
    goto S580;
S516:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S517:
    VU0N_COV(0x7d8u);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S518:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S581;
S519:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S582;
S520:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S583;
S521:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S584;
S522:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S585;
S523:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(1);
    goto S586;
S524:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S587;
S525:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(1);
    goto S588;
S526:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(1);
    goto S589;
S527:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(1);
    goto S590;
S528:
    VU0N_COV(0x910u);
    // 0x910  NOP | NOP
    o = Out{};
    switch (jt) {
    case 0x250u: goto S591;
    case 0x270u: goto S592;
    case 0x2c0u: goto S593;
    case 0x300u: goto S594;
    case 0x5b0u: goto S595;
    case 0x5f8u: goto S596;
    case 0x618u: goto S597;
    case 0x780u: goto S598;
    case 0x7d8u: goto S599;
    case 0x830u: goto S600;
    case 0x840u: goto S601;
    case 0x858u: goto S602;
    case 0x918u: goto S603;
    case 0xad0u: goto S604;
    case 0xc80u: goto S605;
    case 0xd10u: goto S606;
    case 0xd20u: goto S607;
    case 0xd50u: goto S608;
    case 0xd80u: goto S609;
    default: return false; // a jump the translation doesn't know
    }
S529:
    VU0N_COV(0x8b8u);
    // 0x8b8  ADDAx.xyzw ACC, vf30, vf0x | IBNE vi1, vi0, 0x8f0
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S610;
S530:
    VU0N_COV(0x978u);
    // 0x978  CLIPw.xyz vf31, vf26w | IBNE vi4, vi0, 0x990
    o = Out{};
    c.execUpper(0x01DAF9FFu);
    tk = (int16_t)0 != (int16_t)S.vi[4];
    cl[nc++ & 7u] = o.workingClip;
    goto S611;
S531:
    VU0N_COV(0xb30u);
    // 0xb30  ADDA.xyzw ACC, vf0, vf30 | LQ.xyzw vf25, 216(vi10)
    o = Out{};
    c.execUpper(0x01FE02BCu);
    c.execLower(0x01F950D8u, M, 4096u, gs_, mem_, 0x01FE02BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S612;
S532:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S613;
S533:
    VU0N_COV(0xce0u);
    // 0xce0  SUBx.xz vf1, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01480044u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S614;
S534:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S46;
S535:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S47;
S536:
    VU0N_COV(0xaf0u);
    // 0xaf0  MULAx.xyzw ACC, vf24, vf21x | LQ.xyzw vf24, 3(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x01F80003u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S224;
S537:
    VU0N_COV(0x3d0u);
    // 0x3d0  NOP | ISUBIU vi6, vi0, 0x1
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x12060001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S615;
S538:
    VU0N_COV(0x388u);
    // 0x388  SUBx.xyzw vf30, vf15, vf7x | IBNE vi0, vi5, 0x3c0
    o = Out{};
    c.execUpper(0x01E77F84u);
    tk = (int16_t)S.vi[5] != (int16_t)0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S616;
S539:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S80;
S540:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S81;
S541:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S82;
S542:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S83;
S543:
    VU0N_COV(0x608u);
    commitF(2);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S617;
S544:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S86;
S545:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S87;
S546:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S88;
S547:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S89;
S548:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S90;
S549:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S91;
S550:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S92;
S551:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S93;
S552:
    VU0N_COV(0x5b0u);
    commitF(2);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S534;
S553:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S95;
S554:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S96;
S555:
    VU0N_COV(0x780u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S556:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S557:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S97;
S558:
    VU0N_COV(0x840u);
    commitF(2);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S582;
S559:
    VU0N_COV(0x858u);
    commitF(2);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S583;
S560:
    VU0N_COV(0x918u);
    commitF(2);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S584;
S561:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S101;
S562:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S102;
S563:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S103;
S564:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S104;
S565:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S105;
S566:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S106;
S567:
    VU0N_COV(0xc90u);
    commitF(1);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S568:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S569:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S131;
S570:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S571:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S133;
S572:
    VU0N_COV(0x770u);
    // 0x770  SUB.xyzw vf21, vf0, vf1 | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x01E1056Cu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 240;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S618;
S573:
    VU0N_COV(0x6f8u);
    // 0x6f8  SUBz.w vf26, vf22, vf26z | IBEQ vi10, vi11, 0x728
    o = Out{};
    c.execUpper(0x003AB686u);
    tk = (int16_t)S.vi[11] == (int16_t)S.vi[10];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S619;
S574:
    VU0N_COV(0x680u);
    // 0x680  MUL.xyzw vf25, vf1, vf11 | NOP
    o = Out{};
    c.execUpper(0x01EB0E6Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S620;
S575:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S621;
S576:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S42;
S577:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S43;
S578:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S44;
S579:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S45;
S580:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S48;
    goto S49;
S581:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S52;
    case 0x270u: goto S53;
    case 0x2c0u: goto S54;
    case 0x300u: goto S55;
    case 0x5b0u: goto S56;
    case 0x5f8u: goto S57;
    case 0x618u: goto S58;
    case 0x780u: goto S59;
    case 0x7d8u: goto S60;
    case 0x830u: goto S61;
    case 0x840u: goto S62;
    case 0x858u: goto S63;
    case 0x918u: goto S64;
    case 0xad0u: goto S65;
    case 0xc80u: goto S66;
    case 0xd10u: goto S67;
    case 0xd20u: goto S68;
    case 0xd50u: goto S69;
    case 0xd80u: goto S70;
    default: return false; // a jump the translation doesn't know
    }
S582:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S71;
S583:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S72;
S584:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S73;
S585:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S74;
S586:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S75;
S587:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S76;
S588:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S77;
S589:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S78;
S590:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S79;
S591:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S576;
S592:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S577;
S593:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S578;
S594:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S579;
S595:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    if (++loops > kLoopLimit) return false;
    goto S534;
S596:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S535;
S597:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S580;
S598:
    VU0N_COV(0x780u);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S599:
    VU0N_COV(0x7d8u);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S600:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S581;
S601:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S582;
S602:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S583;
S603:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S584;
S604:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S585;
S605:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S586;
S606:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S587;
S607:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S588;
S608:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S589;
S609:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S590;
S610:
    VU0N_COV(0x8c0u);
    // 0x8c0  MSUBx.xyzw vf15, vf29, vf31x | NOP
    o = Out{};
    c.execUpper(0x01FFEBCCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S622;
    goto S623;
S611:
    VU0N_COV(0x980u);
    // 0x980  NOP | FMAND vi5, vi5
    o = Out{};
    c.execLower(0x34052800u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S624;
    goto S625;
S612:
    VU0N_COV(0xb38u);
    // 0xb38  NOP | IBLTZ vi10, 0xb68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[10] < 0;
    goto S626;
S613:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S627;
S614:
    VU0N_COV(0xce8u);
    // 0xce8  SUBw.y vf1, vf6, vf7w | FCAND vi1, 0x000020
    o = Out{};
    c.execUpper(0x00873047u);
    c.execLower(0x24000020u, M, 4096u, gs_, mem_, 0x00873047u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S628;
    goto S629;
S615:
    VU0N_COV(0x3d8u);
    // 0x3d8  NOP | LQI.xyzw vf10, (vi1++)
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x81EA0B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S630;
S616:
    VU0N_COV(0x390u);
    // 0x390  MUL.xyzw vf14, vf10, vf12 | LQI.xyzw vf11, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01EC53AAu);
    c.execLower(0x81EB337Cu, M, 4096u, gs_, mem_, 0x01EC53AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S631;
    goto S632;
S617:
    VU0N_COV(0x610u);
    // 0x610  MULq.xyzw vf14, vf14, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0739Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S633;
S618:
    VU0N_COV(0x778u);
    // 0x778  ADDx.xyzw vf31, vf7, vf0x | IADD vi13, vi0, vi0
    bkn = S.vi[13];
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x80000370u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S634;
    case 0x270u: goto S635;
    case 0x2c0u: goto S636;
    case 0x300u: goto S637;
    case 0x5b0u: goto S638;
    case 0x5f8u: goto S639;
    case 0x618u: goto S640;
    case 0x780u: goto S641;
    case 0x7d8u: goto S642;
    case 0x830u: goto S643;
    case 0x840u: goto S644;
    case 0x858u: goto S645;
    case 0x918u: goto S646;
    case 0xad0u: goto S647;
    case 0xc80u: goto S648;
    case 0xd10u: goto S649;
    case 0xd20u: goto S650;
    case 0xd50u: goto S651;
    case 0xd80u: goto S652;
    default: return false; // a jump the translation doesn't know
    }
S619:
    VU0N_COV(0x700u);
    // 0x700  NOP | IADDIU vi10, vi0, 0x22
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A0022u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S653;
    goto S654;
S620:
    VU0N_COV(0x688u);
    commitF(1);
    // 0x688  ADDAx.x ACC, vf0, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S655;
S621:
    VU0N_COV(0x268u);
    // 0x268  MULx.xyzw vf7, vf8, vf1x | IBEQ vi2, vi1, 0x2b8
    o = Out{};
    c.execUpper(0x01E141D8u);
    tk = (int16_t)S.vi[1] == (int16_t)S.vi[2];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S134;
S622:
    VU0N_COV(0x8f0u);
    // 0x8f0  ADDAx.xyzw ACC, vf30, vf0x | IBEQ vi11, vi0, 0x908
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    tk = (int16_t)0 == (int16_t)S.vi[11];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S656;
S623:
    VU0N_COV(0x8c8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x8c8  ADDx.xyzw vf18, vf15, vf0x | IBNE vi11, vi0, 0x8e0
    o = Out{};
    c.execUpper(0x01E07C80u);
    tk = (int16_t)0 != (int16_t)S.vi[11];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S657;
S624:
    VU0N_COV(0x990u);
    // 0x990  NOP | IBEQ vi5, vi0, 0x9a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[5];
    goto S658;
S625:
    VU0N_COV(0x988u);
    // 0x988  NOP | IADDIU vi10, vi10, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A5008u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S659;
S626:
    VU0N_COV(0xb40u);
    commitF(0);
    // 0xb40  MADDAx.xyzw ACC, vf14, vf25x | NOP
    o = Out{};
    c.execUpper(0x01F970BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S660;
    goto S661;
S627:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S628:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S662;
S629:
    VU0N_COV(0xcf0u);
    // 0xcf0  SUBx.xy vf1, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01880044u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S663;
S630:
    VU0N_COV(0x3e0u);
    // 0x3e0  NOP | LQI.xyzw vf12, (vi7++)
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x81EC3B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S664;
S631:
    VU0N_COV(0x3c0u);
    // 0x3c0  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S665;
S632:
    VU0N_COV(0x398u);
    // 0x398  NOP | LQI.xyzw vf13, (vi8++)
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x81ED437Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S666;
S633:
    VU0N_COV(0x340u);
    // 0x340  MUL.xyzw vf14, vf10, vf12 | LQI.xyzw vf11, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01EC53AAu);
    c.execLower(0x81EB337Cu, M, 4096u, gs_, mem_, 0x01EC53AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S265;
S634:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S667;
S635:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S668;
S636:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    goto S669;
S637:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    goto S670;
S638:
    VU0N_COV(0x5b0u);
    commitF(2);
    commitF(1);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S27;
S639:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S671;
S640:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S672;
S641:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S673;
S642:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S674;
S643:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S675;
S644:
    VU0N_COV(0x840u);
    commitF(2);
    commitF(1);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S33;
S645:
    VU0N_COV(0x858u);
    commitF(2);
    commitF(1);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S34;
S646:
    VU0N_COV(0x918u);
    commitF(2);
    commitF(1);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S35;
S647:
    VU0N_COV(0xad0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S36;
S648:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S676;
S649:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S677;
S650:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S678;
S651:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S679;
S652:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S680;
S653:
    VU0N_COV(0x728u);
    commitF(1);
    commitF(0);
    // 0x728  OPMULA.xyz ACC, vf24, vf1 | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01C1C2FEu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01C1C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    goto S681;
S654:
    VU0N_COV(0x708u);
    // 0x708  NOP | FMAND vi10, vi10
    o = Out{};
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S682;
S655:
    VU0N_COV(0x690u);
    // 0x690  MADDAy.x ACC, vf22, vf24y | NOP
    o = Out{};
    c.execUpper(0x0118B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S683;
S656:
    VU0N_COV(0x8f8u);
    // 0x8f8  ADD.xyzw vf13, vf21, vf0 | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB68u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S684;
    goto S685;
S657:
    VU0N_COV(0x8d0u);
    // 0x8d0  NOP | RSQRT Q, vf0w, vf24w
    o = Out{};
    c.execLower(0x81F803BEu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    if (tk) goto S686;
    goto S687;
S658:
    VU0N_COV(0x998u);
    // 0x998  NOP | FMAND vi6, vi6
    o = Out{};
    c.execLower(0x34063000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitC(0);
    if (tk) goto S688;
    goto S689;
S659:
    VU0N_COV(0x990u);
    // 0x990  NOP | IBEQ vi5, vi0, 0x9a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[5];
    commitC(0);
    goto S690;
S660:
    VU0N_COV(0xb68u);
    // 0xb68  ADDAx.xyzw ACC, vf22, vf0x | IBEQ vi12, vi11, 0xbf0
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    tk = (int16_t)S.vi[11] == (int16_t)S.vi[12];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S691;
S661:
    VU0N_COV(0xb48u);
    // 0xb48  MADDAy.xyzw ACC, vf15, vf25y | IADDI vi12, vi12, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01F978BDu);
    c.execLower(0x800C6072u, M, 4096u, gs_, mem_, 0x01F978BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S692;
S662:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S693;
S663:
    VU0N_COV(0xcf8u);
    // 0xcf8  SUBw.z vf1, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x00473047u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S694;
    goto S695;
S664:
    VU0N_COV(0x3e8u);
    // 0x3e8  NOP | NOP
    o = Out{};
    goto S696;
S665:
    VU0N_COV(0x3c8u);
    // 0x3c8  NOP | ISUBIU vi6, vi6, 0x4
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x12063004u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S697;
S666:
    VU0N_COV(0x3a0u);
    // 0x3a0  NOP | IBEQ vi6, vi9, 0x3d0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] == (int16_t)S.vi[6];
    commitF(1);
    goto S698;
S667:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S699;
S668:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S700;
S669:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(1);
    goto S701;
S670:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(1);
    goto S702;
S671:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S703;
S672:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S704;
    goto S705;
S673:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S706;
S674:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S707;
S675:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S708;
    case 0x270u: goto S709;
    case 0x2c0u: goto S710;
    case 0x300u: goto S711;
    case 0x5b0u: goto S712;
    case 0x5f8u: goto S713;
    case 0x618u: goto S714;
    case 0x780u: goto S715;
    case 0x7d8u: goto S716;
    case 0x830u: goto S717;
    case 0x840u: goto S718;
    case 0x858u: goto S719;
    case 0x918u: goto S720;
    case 0xad0u: goto S721;
    case 0xc80u: goto S722;
    case 0xd10u: goto S723;
    case 0xd20u: goto S724;
    case 0xd50u: goto S725;
    case 0xd80u: goto S726;
    default: return false; // a jump the translation doesn't know
    }
S676:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S727;
S677:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S728;
S678:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S729;
S679:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S730;
S680:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S731;
S681:
    VU0N_COV(0x730u);
    // 0x730  OPMSUB.xyz vf1, vf1, vf24 | NOP
    o = Out{};
    c.execUpper(0x01D8086Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S732;
S682:
    VU0N_COV(0x710u);
    // 0x710  SUBy.w vf26, vf22, vf26y | IBEQ vi10, vi0, 0x728
    o = Out{};
    c.execUpper(0x003AB685u);
    tk = (int16_t)0 == (int16_t)S.vi[10];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S733;
S683:
    VU0N_COV(0x698u);
    // 0x698  MADDz.x vf2, vf22, vf24z | NOP
    o = Out{};
    c.execUpper(0x0118B08Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S734;
S684:
    VU0N_COV(0x908u);
    // 0x908  ADDx.xyzw vf18, vf14, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E07480u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S430;
S685:
    VU0N_COV(0x900u);
    // 0x900  MSUBx.xyzw vf14, vf29, vf31x | NOP
    o = Out{};
    c.execUpper(0x01FFEB8Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S431;
S686:
    VU0N_COV(0x8e0u);
    // 0x8e0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S735;
S687:
    VU0N_COV(0x8d8u);
    // 0x8d8  ADDx.xyzw vf18, vf14, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E07480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S736;
S688:
    VU0N_COV(0x9a8u);
    // 0x9a8  NOP | IBNE vi6, vi0, 0x9c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[6];
    goto S737;
S689:
    VU0N_COV(0x9a0u);
    // 0x9a0  NOP | IADDIU vi10, vi10, 0x4
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A5004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S738;
S690:
    VU0N_COV(0x998u);
    // 0x998  NOP | FMAND vi6, vi6
    o = Out{};
    c.execLower(0x34063000u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S688;
    goto S689;
S691:
    VU0N_COV(0xb70u);
    // 0xb70  MSUB.xyzw vf26, vf24, vf24 | LQ.xyzw vf25, 2(vi12)
    o = Out{};
    c.execUpper(0x01F8C6ADu);
    c.execLower(0x01F96002u, M, 4096u, gs_, mem_, 0x01F8C6ADu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S739;
    goto S740;
S692:
    VU0N_COV(0xb50u);
    // 0xb50  MADDz.xyzw vf17, vf16, vf25z | MR32.xyzw vf26, vf26
    o = Out{};
    c.execUpper(0x01F9844Au);
    c.execLower(0x81FAD33Du, M, 4096u, gs_, mem_, 0x01F9844Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S741;
S693:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S694:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S742;
S695:
    VU0N_COV(0xd00u);
    // 0xd00  SUBx.xyzw vf1, vf0, vf8x | B 0x810
    o = Out{};
    c.execUpper(0x01E80044u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S743;
S696:
    VU0N_COV(0x3f0u);
    // 0x3f0  NOP | NOP
    o = Out{};
    goto S744;
S697:
    VU0N_COV(0x3d8u);
    // 0x3d8  NOP | LQI.xyzw vf10, (vi1++)
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x81EA0B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S630;
S698:
    VU0N_COV(0x3a8u);
    // 0x3a8  NOP | FSAND vi5, 0x001
    o = Out{};
    c.execLower(0x2C050001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S745;
    goto S746;
S699:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S80;
S700:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S81;
S701:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S82;
S702:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S83;
S703:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S85;
S704:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S86;
S705:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S87;
S706:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S88;
S707:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S89;
S708:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S90;
S709:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S91;
S710:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S92;
S711:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S93;
S712:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S94;
S713:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S95;
S714:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S96;
S715:
    VU0N_COV(0x780u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S716:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S717:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S97;
S718:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S98;
S719:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S99;
S720:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S100;
S721:
    VU0N_COV(0xad0u);
    commitF(2);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S585;
S722:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S102;
S723:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S103;
S724:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S104;
S725:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S105;
S726:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S106;
S727:
    VU0N_COV(0xc90u);
    commitF(1);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S728:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S729:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S131;
S730:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S731:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S133;
S732:
    VU0N_COV(0x738u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0x738  MULq.xyzw vf1, vf1, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E0085Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E0085Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S747;
S733:
    VU0N_COV(0x718u);
    // 0x718  NOP | MR32.xyzw vf1, vf1
    o = Out{};
    c.execLower(0x81E10B3Du, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S748;
    goto S749;
S734:
    VU0N_COV(0x6a0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x6a0  ADDAx.y ACC, vf0, vf25x | RSQRT Q, vf0w, vf2x
    o = Out{};
    c.execUpper(0x0099003Cu);
    c.execLower(0x806203BEu, M, 4096u, gs_, mem_, 0x0099003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    goto S750;
S735:
    VU0N_COV(0x8e8u);
    commitF(0);
    commitQ();
    // 0x8e8  MULq.xyzw vf13, vf13, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S751;
    case 0x270u: goto S752;
    case 0x2c0u: goto S753;
    case 0x300u: goto S754;
    case 0x5b0u: goto S755;
    case 0x5f8u: goto S756;
    case 0x618u: goto S757;
    case 0x780u: goto S758;
    case 0x7d8u: goto S759;
    case 0x830u: goto S760;
    case 0x840u: goto S761;
    case 0x858u: goto S762;
    case 0x918u: goto S763;
    case 0xad0u: goto S764;
    case 0xc80u: goto S765;
    case 0xd10u: goto S766;
    case 0xd20u: goto S767;
    case 0xd50u: goto S768;
    case 0xd80u: goto S769;
    default: return false; // a jump the translation doesn't know
    }
S736:
    VU0N_COV(0x8e0u);
    // 0x8e0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    commitF(1);
    goto S770;
S737:
    VU0N_COV(0x9b0u);
    // 0x9b0  NOP | FCAND vi1, 0x00003f
    o = Out{};
    c.execLower(0x2400003Fu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S771;
    goto S772;
S738:
    VU0N_COV(0x9a8u);
    // 0x9a8  NOP | IBNE vi6, vi0, 0x9c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[6];
    if (++loops > kLoopLimit) return false;
    goto S737;
S739:
    VU0N_COV(0xbf0u);
    // 0xbf0  ADD.xyzw vf13, vf27, vf0 | FCAND vi1, 0x000003
    o = Out{};
    c.execUpper(0x01E0DB68u);
    c.execLower(0x24000003u, M, 4096u, gs_, mem_, 0x01E0DB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S773;
S740:
    VU0N_COV(0xb78u);
    // 0xb78  NOP | IBEQ vi12, vi4, 0xb98
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] == (int16_t)S.vi[12];
    commitF(2);
    goto S774;
S741:
    VU0N_COV(0xb58u);
    // 0xb58  MADDAz.xyzw ACC, vf16, vf25z | IBNE vi12, vi11, 0xb28
    o = Out{};
    c.execUpper(0x01F980BEu);
    tk = (int16_t)S.vi[11] != (int16_t)S.vi[12];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S775;
S742:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S776;
S743:
    VU0N_COV(0xd08u);
    // 0xd08  NOP | NOP
    o = Out{};
    commitF(2);
    goto S777;
S744:
    VU0N_COV(0x3f8u);
    // 0x3f8  NOP | NOP
    o = Out{};
    goto S778;
S745:
    VU0N_COV(0x3d0u);
    // 0x3d0  NOP | ISUBIU vi6, vi0, 0x1
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x12060001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S615;
S746:
    VU0N_COV(0x3b0u);
    // 0x3b0  SUBx.xyzw vf31, vf14, vf7x | IBEQ vi0, vi5, 0x370
    o = Out{};
    c.execUpper(0x01E777C4u);
    tk = (int16_t)S.vi[5] == (int16_t)0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S779;
S747:
    VU0N_COV(0x740u);
    // 0x740  MULAw.y ACC, vf23, vf12w | ILW.x vi15, 128(vi2)
    o = Out{};
    c.execUpper(0x008CB9BFu);
    c.execLower(0x090F1080u, M, 4096u, gs_, mem_, 0x008CB9BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S780;
S748:
    VU0N_COV(0x728u);
    commitF(0);
    // 0x728  OPMULA.xyz ACC, vf24, vf1 | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01C1C2FEu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01C1C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    if (++loops > kLoopLimit) return false;
    goto S681;
S749:
    VU0N_COV(0x720u);
    commitF(0);
    // 0x720  SUBx.w vf26, vf22, vf26x | MR32.xyzw vf1, vf1
    o = Out{};
    c.execUpper(0x003AB684u);
    c.execLower(0x81E10B3Du, M, 4096u, gs_, mem_, 0x003AB684u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S781;
S750:
    VU0N_COV(0x6a8u);
    // 0x6a8  MADDAy.y ACC, vf22, vf25y | NOP
    o = Out{};
    c.execUpper(0x0099B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S782;
S751:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S783;
S752:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S784;
S753:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S785;
S754:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    goto S786;
S755:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S787;
S756:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S788;
S757:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S789;
S758:
    VU0N_COV(0x780u);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S759:
    VU0N_COV(0x7d8u);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S760:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S790;
S761:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S791;
S762:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S792;
S763:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S793;
S764:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S794;
S765:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S795;
S766:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S796;
S767:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S797;
S768:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S798;
S769:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S799;
S770:
    VU0N_COV(0x8e8u);
    commitF(0);
    commitQ();
    // 0x8e8  MULq.xyzw vf13, vf13, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S751;
    case 0x270u: goto S752;
    case 0x2c0u: goto S753;
    case 0x300u: goto S754;
    case 0x5b0u: goto S755;
    case 0x5f8u: goto S756;
    case 0x618u: goto S757;
    case 0x780u: goto S758;
    case 0x7d8u: goto S759;
    case 0x830u: goto S760;
    case 0x840u: goto S761;
    case 0x858u: goto S762;
    case 0x918u: goto S763;
    case 0xad0u: goto S764;
    case 0xc80u: goto S765;
    case 0xd10u: goto S766;
    case 0xd20u: goto S767;
    case 0xd50u: goto S768;
    case 0xd80u: goto S769;
    default: return false; // a jump the translation doesn't know
    }
S771:
    VU0N_COV(0x9c0u);
    // 0x9c0  ADD.xyzw vf14, vf27, vf0 | ILW.x vi4, 136(vi10)
    o = Out{};
    c.execUpper(0x01E0DBA8u);
    c.execLower(0x09045088u, M, 4096u, gs_, mem_, 0x01E0DBA8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S800;
S772:
    VU0N_COV(0x9b8u);
    // 0x9b8  NOP | IADDIU vi10, vi10, 0x2
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A5002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S801;
S773:
    VU0N_COV(0xbf8u);
    // 0xbf8  NOP | IBNE vi1, vi0, 0xc20
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    commitF(2);
    goto S802;
S774:
    VU0N_COV(0xb80u);
    // 0xb80  ADDAx.xyzw ACC, vf21, vf0x | FCAND vi1, 0x000003
    o = Out{};
    c.execUpper(0x01E0A83Cu);
    c.execLower(0x24000003u, M, 4096u, gs_, mem_, 0x01E0A83Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (tk) goto S803;
    goto S804;
S775:
    VU0N_COV(0xb60u);
    commitF(2);
    commitF(1);
    // 0xb60  MADD.xyzw vf18, vf18, vf22 | SQ.xyzw vf17, 55(vi12)
    o = Out{};
    c.execUpper(0x01F694A9u);
    c.execLower(0x03EC8837u, M, 4096u, gs_, mem_, 0x01F694A9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (tk) goto S805;
    goto S806;
S776:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S227;
S777:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(1);
    goto S807;
S778:
    VU0N_COV(0x400u);
    // 0x400  MUL.xyzw vf14, vf10, vf12 | LQI.xyzw vf11, (vi1++)
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01EC53AAu);
    c.execLower(0x81EB0B7Cu, M, 4096u, gs_, mem_, 0x01EC53AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S808;
S779:
    VU0N_COV(0x3b8u);
    // 0x3b8  MUL.xyzw vf15, vf11, vf13 | LQI.xyzw vf10, (vi6++)
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01ED5BEAu);
    c.execLower(0x81EA337Cu, M, 4096u, gs_, mem_, 0x01ED5BEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    if (tk) goto S354;
    goto S809;
S780:
    VU0N_COV(0x748u);
    // 0x748  MSUBAw.y ACC, vf23, vf7w | MOVE.xyzw vf27, vf3
    o = Out{};
    c.execUpper(0x0087B8FFu);
    c.execLower(0x81FB1B3Cu, M, 4096u, gs_, mem_, 0x0087B8FFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S810;
S781:
    VU0N_COV(0x728u);
    commitF(0);
    // 0x728  OPMULA.xyz ACC, vf24, vf1 | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01C1C2FEu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01C1C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    if (++loops > kLoopLimit) return false;
    goto S681;
S782:
    VU0N_COV(0x6b0u);
    // 0x6b0  MADDz.y vf2, vf22, vf25z | NOP
    o = Out{};
    c.execUpper(0x0099B08Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S811;
S783:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S812;
S784:
    VU0N_COV(0x278u);
    commitF(0);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S813;
S785:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    goto S814;
S786:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    goto S815;
S787:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S816;
S788:
    VU0N_COV(0x600u);
    commitF(1);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S817;
S789:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S818;
    goto S819;
S790:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S152;
    case 0x270u: goto S153;
    case 0x2c0u: goto S154;
    case 0x300u: goto S155;
    case 0x5b0u: goto S156;
    case 0x5f8u: goto S157;
    case 0x618u: goto S158;
    case 0x780u: goto S159;
    case 0x7d8u: goto S160;
    case 0x830u: goto S161;
    case 0x840u: goto S162;
    case 0x858u: goto S163;
    case 0x918u: goto S164;
    case 0xad0u: goto S165;
    case 0xc80u: goto S166;
    case 0xd10u: goto S167;
    case 0xd20u: goto S168;
    case 0xd50u: goto S169;
    case 0xd80u: goto S170;
    default: return false; // a jump the translation doesn't know
    }
S791:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S820;
S792:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S821;
S793:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S822;
S794:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S823;
S795:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S824;
S796:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S825;
S797:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S826;
S798:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S827;
S799:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S828;
S800:
    VU0N_COV(0x9c8u);
    // 0x9c8  ADD.xyzw vf15, vf28, vf0 | ILW.z vi6, 136(vi10)
    o = Out{};
    c.execUpper(0x01E0E3E8u);
    c.execLower(0x08465088u, M, 4096u, gs_, mem_, 0x01E0E3E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S829;
S801:
    VU0N_COV(0x9c0u);
    // 0x9c0  ADD.xyzw vf14, vf27, vf0 | ILW.x vi4, 136(vi10)
    o = Out{};
    c.execUpper(0x01E0DBA8u);
    c.execLower(0x09045088u, M, 4096u, gs_, mem_, 0x01E0DBA8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S800;
S802:
    VU0N_COV(0xc00u);
    commitF(1);
    // 0xc00  MULz.xyzw vf18, vf18, vf25z | FCAND vi1, 0x00000c
    o = Out{};
    c.execUpper(0x01F9949Au);
    c.execLower(0x2400000Cu, M, 4096u, gs_, mem_, 0x01F9949Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (tk) goto S830;
    goto S831;
S803:
    VU0N_COV(0xb98u);
    // 0xb98  MSUBx.xyzw vf13, vf27, vf24x | IBEQ vi1, vi0, 0xbc8
    o = Out{};
    c.execUpper(0x01F8DB4Cu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S832;
S804:
    VU0N_COV(0xb88u);
    // 0xb88  ADD.xyzw vf13, vf21, vf0 | JR vi15
    o = Out{};
    c.execUpper(0x01E0AB68u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S833;
S805:
    VU0N_COV(0xb28u);
    // 0xb28  NOP | MTIR vi10, vf26x
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x800AD3FCu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S834;
S806:
    VU0N_COV(0xb68u);
    // 0xb68  ADDAx.xyzw ACC, vf22, vf0x | IBEQ vi12, vi11, 0xbf0
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    tk = (int16_t)S.vi[11] == (int16_t)S.vi[12];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S835;
S807:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(0);
    goto S836;
S808:
    VU0N_COV(0x408u);
    // 0x408  NOP | LQI.xyzw vf13, (vi7++)
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x81ED3B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S837;
S809:
    VU0N_COV(0x3c0u);
    // 0x3c0  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S838;
S810:
    VU0N_COV(0x750u);
    // 0x750  MADDAx.y ACC, vf23, vf2x | MOVE.xyzw vf28, vf4
    o = Out{};
    c.execUpper(0x0082B8BCu);
    c.execLower(0x81FC233Cu, M, 4096u, gs_, mem_, 0x0082B8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S356;
S811:
    VU0N_COV(0x6b8u);
    commitF(2);
    commitF(1);
    commitF(0);
    commitQ();
    // 0x6b8  MULq.xyzw vf2, vf2, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E0109Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E0109Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S839;
S812:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S80;
S813:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S218;
S814:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S82;
S815:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S83;
S816:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S84;
S817:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S219;
S818:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S86;
S819:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S87;
S820:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S107;
    case 0x270u: goto S108;
    case 0x2c0u: goto S109;
    case 0x300u: goto S110;
    case 0x5b0u: goto S111;
    case 0x5f8u: goto S112;
    case 0x618u: goto S113;
    case 0x780u: goto S114;
    case 0x7d8u: goto S115;
    case 0x830u: goto S116;
    case 0x840u: goto S117;
    case 0x858u: goto S118;
    case 0x918u: goto S119;
    case 0xad0u: goto S120;
    case 0xc80u: goto S121;
    case 0xd10u: goto S122;
    case 0xd20u: goto S123;
    case 0xd50u: goto S124;
    case 0xd80u: goto S125;
    default: return false; // a jump the translation doesn't know
    }
S821:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S822:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S127;
S823:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S824:
    VU0N_COV(0xc90u);
    commitF(1);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S825:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S826:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S131;
S827:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S828:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S133;
S829:
    VU0N_COV(0x9d0u);
    // 0x9d0  ADD.xyzw vf16, vf29, vf0 | IBEQ vi1, vi0, 0xa38
    o = Out{};
    c.execUpper(0x01E0EC28u);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S840;
S830:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S841;
S831:
    VU0N_COV(0xc08u);
    // 0xc08  ADD.xyzw vf13, vf28, vf0 | IBNE vi1, vi0, 0xc20
    o = Out{};
    c.execUpper(0x01E0E368u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S842;
S832:
    VU0N_COV(0xba0u);
    // 0xba0  MULx.w vf13, vf22, vf26x | FCAND vi1, 0x00000c
    o = Out{};
    c.execUpper(0x003AB358u);
    c.execLower(0x2400000Cu, M, 4096u, gs_, mem_, 0x003AB358u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S843;
    goto S844;
S833:
    VU0N_COV(0xb90u);
    // 0xb90  MULz.xyzw vf18, vf18, vf25z | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execUpper(0x01F9949Au);
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x01F9949Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S845;
    case 0x270u: goto S846;
    case 0x2c0u: goto S847;
    case 0x300u: goto S848;
    case 0x5b0u: goto S849;
    case 0x5f8u: goto S850;
    case 0x618u: goto S851;
    case 0x780u: goto S852;
    case 0x7d8u: goto S853;
    case 0x830u: goto S854;
    case 0x840u: goto S855;
    case 0x858u: goto S856;
    case 0x918u: goto S857;
    case 0xad0u: goto S858;
    case 0xc80u: goto S859;
    case 0xd10u: goto S860;
    case 0xd20u: goto S861;
    case 0xd50u: goto S862;
    case 0xd80u: goto S863;
    default: return false; // a jump the translation doesn't know
    }
S834:
    VU0N_COV(0xb30u);
    // 0xb30  ADDA.xyzw ACC, vf0, vf30 | LQ.xyzw vf25, 216(vi10)
    o = Out{};
    c.execUpper(0x01FE02BCu);
    c.execLower(0x01F950D8u, M, 4096u, gs_, mem_, 0x01FE02BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S864;
S835:
    VU0N_COV(0xb70u);
    // 0xb70  MSUB.xyzw vf26, vf24, vf24 | LQ.xyzw vf25, 2(vi12)
    o = Out{};
    c.execUpper(0x01F8C6ADu);
    c.execLower(0x01F96002u, M, 4096u, gs_, mem_, 0x01F8C6ADu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S865;
    goto S866;
S836:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S227;
S837:
    VU0N_COV(0x410u);
    // 0x410  NOP | NOP
    o = Out{};
    goto S867;
S838:
    VU0N_COV(0x3c8u);
    // 0x3c8  NOP | ISUBIU vi6, vi6, 0x4
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x12063004u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S868;
S839:
    VU0N_COV(0x6c0u);
    // 0x6c0  MULq.xyzw vf1, vf1, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0085Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S869;
S840:
    VU0N_COV(0x9d8u);
    commitF(2);
    // 0x9d8  ADDx.xyzw vf13, vf30, vf0x | LQ.xyzw vf18, 56(vi4)
    o = Out{};
    c.execUpper(0x01E0F340u);
    c.execLower(0x01F22038u, M, 4096u, gs_, mem_, 0x01E0F340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (tk) goto S870;
    goto S871;
S841:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IBEQ vi1, vi0, 0xc40
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    goto S872;
S842:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | NOP
    o = Out{};
    if (tk) goto S873;
    goto S874;
S843:
    VU0N_COV(0xbc8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xbc8  NOP | RSQRT Q, vf0w, vf13w
    o = Out{};
    c.execLower(0x81ED03BEu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S875;
S844:
    VU0N_COV(0xba8u);
    // 0xba8  MSUBy.xyzw vf13, vf28, vf24y | IBEQ vi1, vi0, 0xbc8
    o = Out{};
    c.execUpper(0x01F8E34Du);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S876;
S845:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S877;
S846:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S878;
S847:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    goto S879;
S848:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    goto S880;
S849:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S881;
S850:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S95;
S851:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S882;
S852:
    VU0N_COV(0x780u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S853:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S854:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S883;
S855:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S884;
S856:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S885;
S857:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S886;
S858:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S101;
S859:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S887;
S860:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S888;
S861:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S889;
S862:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S890;
S863:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S891;
S864:
    VU0N_COV(0xb38u);
    // 0xb38  NOP | IBLTZ vi10, 0xb68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[10] < 0;
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S626;
S865:
    VU0N_COV(0xbf0u);
    // 0xbf0  ADD.xyzw vf13, vf27, vf0 | FCAND vi1, 0x000003
    o = Out{};
    c.execUpper(0x01E0DB68u);
    c.execLower(0x24000003u, M, 4096u, gs_, mem_, 0x01E0DB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S773;
S866:
    VU0N_COV(0xb78u);
    // 0xb78  NOP | IBEQ vi12, vi4, 0xb98
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] == (int16_t)S.vi[12];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S774;
S867:
    VU0N_COV(0x418u);
    // 0x418  NOP | NOP
    o = Out{};
    commitF(0);
    goto S892;
S868:
    VU0N_COV(0x3d8u);
    // 0x3d8  NOP | LQI.xyzw vf10, (vi1++)
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x81EA0B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S630;
S869:
    VU0N_COV(0x6c8u);
    // 0x6c8  NOP | B 0x740
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S893;
S870:
    VU0N_COV(0xa38u);
    // 0xa38  NOP | IADD vi7, vi6, vi14
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x800E31F0u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S894;
S871:
    VU0N_COV(0x9e0u);
    // 0x9e0  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S895;
S872:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S896;
    goto S897;
S873:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S898;
S874:
    VU0N_COV(0xc18u);
    // 0xc18  ADD.xyzw vf13, vf29, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0EB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S899;
S875:
    VU0N_COV(0xbd0u);
    // 0xbd0  NOP | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S900;
S876:
    VU0N_COV(0xbb0u);
    // 0xbb0  MULy.w vf13, vf22, vf26y | NOP
    o = Out{};
    c.execUpper(0x003AB359u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S843;
    goto S901;
S877:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S902;
S878:
    VU0N_COV(0x278u);
    commitF(1);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S145;
S879:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(1);
    goto S903;
S880:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(1);
    goto S904;
S881:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S905;
S882:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S906;
    goto S907;
S883:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S908;
    case 0x270u: goto S909;
    case 0x2c0u: goto S910;
    case 0x300u: goto S911;
    case 0x5b0u: goto S912;
    case 0x5f8u: goto S913;
    case 0x618u: goto S914;
    case 0x780u: goto S915;
    case 0x7d8u: goto S916;
    case 0x830u: goto S917;
    case 0x840u: goto S918;
    case 0x858u: goto S919;
    case 0x918u: goto S920;
    case 0xad0u: goto S921;
    case 0xc80u: goto S922;
    case 0xd10u: goto S923;
    case 0xd20u: goto S924;
    case 0xd50u: goto S925;
    case 0xd80u: goto S926;
    default: return false; // a jump the translation doesn't know
    }
S884:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S171;
S885:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S927;
S886:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S928;
S887:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S929;
S888:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S930;
S889:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S931;
S890:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S932;
S891:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S933;
S892:
    VU0N_COV(0x420u);
    // 0x420  SUBx.xyzw vf31, vf14, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E877C4u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S934;
S893:
    VU0N_COV(0x6d0u);
    // 0x6d0  NOP | NOP
    o = Out{};
    commitF(1);
    goto S935;
S894:
    VU0N_COV(0xa40u);
    // 0xa40  NOP | LQ.xyzw vf24, 0(vi7)
    o = Out{};
    c.execLower(0x01F83800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S936;
S895:
    VU0N_COV(0x9e8u);
    // 0x9e8  NOP | IBEQ vi1, vi0, 0xa08
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    goto S937;
S896:
    VU0N_COV(0xc40u);
    // 0xc40  NOP | IBNE vi13, vi0, 0xc68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[13];
    goto S938;
S897:
    VU0N_COV(0xc38u);
    // 0xc38  SUB.xyzw vf13, vf0, vf13 | NOP
    o = Out{};
    c.execUpper(0x01ED036Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S939;
S898:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IBEQ vi1, vi0, 0xc40
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    commitF(0);
    goto S940;
S899:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S941;
S900:
    VU0N_COV(0xbd8u);
    // 0xbd8  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S942;
S901:
    VU0N_COV(0xbb8u);
    // 0xbb8  MSUBz.xyzw vf13, vf29, vf24z | NOP
    o = Out{};
    c.execUpper(0x01F8EB4Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S943;
S902:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S80;
S903:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S82;
S904:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S83;
S905:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S84;
S906:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S86;
S907:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S87;
S908:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S90;
S909:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S91;
S910:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S92;
S911:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S93;
S912:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S94;
S913:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S95;
S914:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S96;
S915:
    VU0N_COV(0x780u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S916:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S917:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S97;
S918:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S98;
S919:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S99;
S920:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S100;
S921:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S101;
S922:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S102;
S923:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S103;
S924:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S104;
S925:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S105;
S926:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S106;
S927:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S928:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S127;
S929:
    VU0N_COV(0xc90u);
    commitF(1);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S930:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S931:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S131;
S932:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S933:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S133;
S934:
    VU0N_COV(0x428u);
    // 0x428  MUL.xyzw vf15, vf11, vf13 | LQI.xyzw vf10, (vi1++)
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01ED5BEAu);
    c.execLower(0x81EA0B7Cu, M, 4096u, gs_, mem_, 0x01ED5BEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S944;
S935:
    VU0N_COV(0x740u);
    // 0x740  MULAw.y ACC, vf23, vf12w | ILW.x vi15, 128(vi2)
    o = Out{};
    c.execUpper(0x008CB9BFu);
    c.execLower(0x090F1080u, M, 4096u, gs_, mem_, 0x008CB9BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S945;
S936:
    VU0N_COV(0xa48u);
    commitF(0);
    // 0xa48  MUL.xyzw vf25, vf24, vf21 | ILW.y vi5, 136(vi10)
    o = Out{};
    c.execUpper(0x01F5C66Au);
    c.execLower(0x08855088u, M, 4096u, gs_, mem_, 0x01F5C66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S946;
S937:
    VU0N_COV(0x9f0u);
    // 0x9f0  NOP | IADDI vi12, vi0, 3
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x800C00F2u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S947;
    goto S948;
S938:
    VU0N_COV(0xc48u);
    // 0xc48  NOP | LQ.xyzw vf17, 59(vi0)
    o = Out{};
    c.execLower(0x01F1003Bu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S949;
    goto S950;
S939:
    VU0N_COV(0xc40u);
    // 0xc40  NOP | IBNE vi13, vi0, 0xc68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[13];
    goto S951;
S940:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S896;
    goto S897;
S941:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IBEQ vi1, vi0, 0xc40
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    goto S952;
S942:
    VU0N_COV(0xbe0u);
    // 0xbe0  MULz.xyzw vf18, vf18, vf25z | JR vi15
    o = Out{};
    c.execUpper(0x01F9949Au);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S953;
S943:
    VU0N_COV(0xbc0u);
    // 0xbc0  MULz.w vf13, vf22, vf26z | NOP
    o = Out{};
    c.execUpper(0x003AB35Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S843;
S944:
    VU0N_COV(0x430u);
    // 0x430  NOP | LQI.xyzw vf12, (vi7++)
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x81EC3B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S954;
S945:
    VU0N_COV(0x748u);
    // 0x748  MSUBAw.y ACC, vf23, vf7w | MOVE.xyzw vf27, vf3
    o = Out{};
    c.execUpper(0x0087B8FFu);
    c.execLower(0x81FB1B3Cu, M, 4096u, gs_, mem_, 0x0087B8FFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S955;
S946:
    VU0N_COV(0xa50u);
    commitF(0);
    // 0xa50  MULAx.xyzw ACC, vf22, vf25x | LQ.xyzw vf26, 6(vi0)
    o = Out{};
    c.execUpper(0x01F9B1BCu);
    c.execLower(0x01FA0006u, M, 4096u, gs_, mem_, 0x01F9B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S956;
S947:
    VU0N_COV(0xa08u);
    // 0xa08  NOP | IBEQ vi13, vi0, 0xa28
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[13];
    goto S957;
S948:
    VU0N_COV(0x9f8u);
    // 0x9f8  SUB.xyzw vf13, vf0, vf13 | ISUBIU vi13, vi13, 0x1
    bkn = S.vi[13];
    o = Out{};
    c.execUpper(0x01ED036Cu);
    c.execLower(0x120D6801u, M, 4096u, gs_, mem_, 0x01ED036Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S958;
S949:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf14, 58(vi0)
    o = Out{};
    c.execLower(0x01EE003Au, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S959;
S950:
    VU0N_COV(0xc50u);
    // 0xc50  NOP | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S960;
S951:
    VU0N_COV(0xc48u);
    // 0xc48  NOP | LQ.xyzw vf17, 59(vi0)
    o = Out{};
    c.execLower(0x01F1003Bu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S961;
    goto S962;
S952:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S896;
    goto S897;
S953:
    VU0N_COV(0xbe8u);
    commitF(0);
    commitQ();
    // 0xbe8  MULq.xyzw vf13, vf13, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S751;
    case 0x270u: goto S752;
    case 0x2c0u: goto S753;
    case 0x300u: goto S754;
    case 0x5b0u: goto S755;
    case 0x5f8u: goto S756;
    case 0x618u: goto S757;
    case 0x780u: goto S758;
    case 0x7d8u: goto S759;
    case 0x830u: goto S760;
    case 0x840u: goto S761;
    case 0x858u: goto S762;
    case 0x918u: goto S763;
    case 0xad0u: goto S764;
    case 0xc80u: goto S765;
    case 0xd10u: goto S766;
    case 0xd20u: goto S767;
    case 0xd50u: goto S768;
    case 0xd80u: goto S769;
    default: return false; // a jump the translation doesn't know
    }
S954:
    VU0N_COV(0x438u);
    // 0x438  NOP | IBEQ vi1, vi9, 0x498
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] == (int16_t)S.vi[1];
    commitF(1);
    goto S963;
S955:
    VU0N_COV(0x750u);
    // 0x750  MADDAx.y ACC, vf23, vf2x | MOVE.xyzw vf28, vf4
    o = Out{};
    c.execUpper(0x0082B8BCu);
    c.execLower(0x81FC233Cu, M, 4096u, gs_, mem_, 0x0082B8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S356;
S956:
    VU0N_COV(0xa58u);
    // 0xa58  MADDAy.xyzw ACC, vf22, vf25y | ILW.x vi13, 3(vi6)
    o = Out{};
    c.execUpper(0x01F9B0BDu);
    c.execLower(0x090D3003u, M, 4096u, gs_, mem_, 0x01F9B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S964;
S957:
    VU0N_COV(0xa10u);
    // 0xa10  NOP | IADDI vi13, vi0, 0
    bkn = S.vi[13];
    o = Out{};
    c.execLower(0x800D0032u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S965;
    goto S966;
S958:
    VU0N_COV(0xa00u);
    // 0xa00  NOP | NOP
    o = Out{};
    goto S967;
S959:
    VU0N_COV(0xc70u);
    // 0xc70  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S968;
S960:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S969;
S961:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf14, 58(vi0)
    o = Out{};
    c.execLower(0x01EE003Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S959;
S962:
    VU0N_COV(0xc50u);
    // 0xc50  NOP | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S960;
S963:
    VU0N_COV(0x440u);
    // 0x440  NOP | FSAND vi5, 0x001
    o = Out{};
    c.execLower(0x2C050001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S970;
    goto S971;
S964:
    VU0N_COV(0xa60u);
    // 0xa60  MADDz.w vf25, vf22, vf25z | IADDIU vi10, vi0, 0xcc
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x0039B64Au);
    c.execLower(0x100A00CCu, M, 4096u, gs_, mem_, 0x0039B64Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S972;
S965:
    VU0N_COV(0xa28u);
    // 0xa28  ADDx.xyzw vf16, vf28, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0E400u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S973;
S966:
    VU0N_COV(0xa18u);
    // 0xa18  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S974;
S967:
    VU0N_COV(0xa08u);
    // 0xa08  NOP | IBEQ vi13, vi0, 0xa28
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[13];
    goto S975;
S968:
    VU0N_COV(0xc78u);
    // 0xc78  NOP | LQ.xyzw vf16, 56(vi0)
    o = Out{};
    c.execLower(0x01F00038u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S976;
    case 0x270u: goto S977;
    case 0x2c0u: goto S978;
    case 0x300u: goto S979;
    case 0x5b0u: goto S980;
    case 0x5f8u: goto S981;
    case 0x618u: goto S982;
    case 0x780u: goto S983;
    case 0x7d8u: goto S984;
    case 0x830u: goto S985;
    case 0x840u: goto S986;
    case 0x858u: goto S987;
    case 0x918u: goto S988;
    case 0xad0u: goto S989;
    case 0xc80u: goto S990;
    case 0xd10u: goto S991;
    case 0xd20u: goto S992;
    case 0xd50u: goto S993;
    case 0xd80u: goto S994;
    default: return false; // a jump the translation doesn't know
    }
S969:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf16, 58(vi0)
    o = Out{};
    c.execLower(0x01F0003Au, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S976;
    case 0x270u: goto S977;
    case 0x2c0u: goto S978;
    case 0x300u: goto S979;
    case 0x5b0u: goto S980;
    case 0x5f8u: goto S981;
    case 0x618u: goto S982;
    case 0x780u: goto S983;
    case 0x7d8u: goto S984;
    case 0x830u: goto S985;
    case 0x840u: goto S986;
    case 0x858u: goto S987;
    case 0x918u: goto S988;
    case 0xad0u: goto S989;
    case 0xc80u: goto S990;
    case 0xd10u: goto S991;
    case 0xd20u: goto S992;
    case 0xd50u: goto S993;
    case 0xd80u: goto S994;
    default: return false; // a jump the translation doesn't know
    }
S970:
    VU0N_COV(0x498u);
    // 0x498  NOP | ISUBIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x12010001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S995;
S971:
    VU0N_COV(0x448u);
    // 0x448  SUBx.xyzw vf30, vf15, vf8x | IBNE vi0, vi5, 0x480
    o = Out{};
    c.execUpper(0x01E87F84u);
    tk = (int16_t)S.vi[5] != (int16_t)0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S996;
S972:
    VU0N_COV(0xa68u);
    // 0xa68  MADDAz.xyzw ACC, vf22, vf25z | IADDIU vi11, vi0, 0x80
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01F9B0BEu);
    c.execLower(0x100B0080u, M, 4096u, gs_, mem_, 0x01F9B0BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S997;
S973:
    VU0N_COV(0xa30u);
    // 0xa30  ADDx.xyzw vf15, vf29, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0EBC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S998;
    case 0x270u: goto S999;
    case 0x2c0u: goto S1000;
    case 0x300u: goto S1001;
    case 0x5b0u: goto S1002;
    case 0x5f8u: goto S1003;
    case 0x618u: goto S1004;
    case 0x780u: goto S1005;
    case 0x7d8u: goto S1006;
    case 0x830u: goto S1007;
    case 0x840u: goto S1008;
    case 0x858u: goto S1009;
    case 0x918u: goto S1010;
    case 0xad0u: goto S1011;
    case 0xc80u: goto S1012;
    case 0xd10u: goto S1013;
    case 0xd20u: goto S1014;
    case 0xd50u: goto S1015;
    case 0xd80u: goto S1016;
    default: return false; // a jump the translation doesn't know
    }
S974:
    VU0N_COV(0xa20u);
    // 0xa20  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S4;
    case 0x270u: goto S5;
    case 0x2c0u: goto S6;
    case 0x300u: goto S7;
    case 0x5b0u: goto S8;
    case 0x5f8u: goto S9;
    case 0x618u: goto S10;
    case 0x780u: goto S11;
    case 0x7d8u: goto S12;
    case 0x830u: goto S13;
    case 0x840u: goto S14;
    case 0x858u: goto S15;
    case 0x918u: goto S16;
    case 0xad0u: goto S17;
    case 0xc80u: goto S18;
    case 0xd10u: goto S19;
    case 0xd20u: goto S20;
    case 0xd50u: goto S21;
    case 0xd80u: goto S22;
    default: return false; // a jump the translation doesn't know
    }
S975:
    VU0N_COV(0xa10u);
    // 0xa10  NOP | IADDI vi13, vi0, 0
    bkn = S.vi[13];
    o = Out{};
    c.execLower(0x800D0032u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S965;
    goto S966;
S976:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1017;
S977:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1018;
S978:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S1019;
S979:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    goto S1020;
S980:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1021;
S981:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1022;
S982:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S1023;
S983:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1024;
S984:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1025;
S985:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1026;
S986:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1027;
S987:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1028;
S988:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1029;
S989:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1030;
S990:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S1031;
S991:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1032;
S992:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S1033;
S993:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S1034;
S994:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S1035;
S995:
    VU0N_COV(0x4a0u);
    // 0x4a0  NOP | NOP
    o = Out{};
    goto S1036;
S996:
    VU0N_COV(0x450u);
    // 0x450  MUL.xyzw vf14, vf10, vf12 | LQI.xyzw vf11, (vi1++)
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01EC53AAu);
    c.execLower(0x81EB0B7Cu, M, 4096u, gs_, mem_, 0x01EC53AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S1037;
    goto S1038;
S997:
    VU0N_COV(0xa70u);
    // 0xa70  MSUB.xyzw vf0, vf26, vf22 | MOVE.xyzw vf24, vf24
    o = Out{};
    c.execUpper(0x01F6D02Du);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F8C33Cu, M, 4096u, gs_, mem_, 0x01F6D02Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S1039;
S998:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1040;
S999:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1041;
S1000:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    goto S1042;
S1001:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    goto S1043;
S1002:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1044;
S1003:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1045;
S1004:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S1046;
S1005:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1047;
S1006:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1048;
S1007:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1049;
S1008:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1050;
S1009:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1051;
S1010:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1052;
S1011:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1053;
S1012:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S1054;
S1013:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1055;
S1014:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S1056;
S1015:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S1057;
S1016:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S1058;
S1017:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1059;
S1018:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S43;
S1019:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    goto S1060;
S1020:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    goto S1061;
S1021:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1062;
S1022:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1063;
S1023:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1064;
    goto S1065;
S1024:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1066;
S1025:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1067;
S1026:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S1068;
    case 0x270u: goto S1069;
    case 0x2c0u: goto S1070;
    case 0x300u: goto S1071;
    case 0x5b0u: goto S1072;
    case 0x5f8u: goto S1073;
    case 0x618u: goto S1074;
    case 0x780u: goto S1075;
    case 0x7d8u: goto S1076;
    case 0x830u: goto S1077;
    case 0x840u: goto S1078;
    case 0x858u: goto S1079;
    case 0x918u: goto S1080;
    case 0xad0u: goto S1081;
    case 0xc80u: goto S1082;
    case 0xd10u: goto S1083;
    case 0xd20u: goto S1084;
    case 0xd50u: goto S1085;
    case 0xd80u: goto S1086;
    default: return false; // a jump the translation doesn't know
    }
S1027:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1087;
S1028:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1088;
S1029:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1089;
S1030:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1090;
S1031:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1091;
S1032:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1092;
S1033:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1093;
S1034:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S1094;
S1035:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S1095;
S1036:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | NOP
    o = Out{};
    S.pc = 0x4b0u; return true;
S1037:
    VU0N_COV(0x480u);
    // 0x480  NOP | ISUBIU vi1, vi1, 0x4
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x12010804u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1096;
S1038:
    VU0N_COV(0x458u);
    // 0x458  NOP | LQI.xyzw vf13, (vi7++)
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x81ED3B7Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1097;
S1039:
    VU0N_COV(0xa78u);
    // 0xa78  ADDAx.xyzw ACC, vf22, vf0x | MOVE.xyzw vf14, vf18
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    c.execLower(0x81EE933Cu, M, 4096u, gs_, mem_, 0x01E0B03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1098;
S1040:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1099;
S1041:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1100;
S1042:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    commitF(1);
    goto S1101;
S1043:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    commitF(1);
    goto S1102;
S1044:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1103;
S1045:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1104;
S1046:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1105;
    goto S1106;
S1047:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1107;
S1048:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1108;
S1049:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S1109;
    case 0x270u: goto S1110;
    case 0x2c0u: goto S1111;
    case 0x300u: goto S1112;
    case 0x5b0u: goto S1113;
    case 0x5f8u: goto S1114;
    case 0x618u: goto S1115;
    case 0x780u: goto S1116;
    case 0x7d8u: goto S1117;
    case 0x830u: goto S1118;
    case 0x840u: goto S1119;
    case 0x858u: goto S1120;
    case 0x918u: goto S1121;
    case 0xad0u: goto S1122;
    case 0xc80u: goto S1123;
    case 0xd10u: goto S1124;
    case 0xd20u: goto S1125;
    case 0xd50u: goto S1126;
    case 0xd80u: goto S1127;
    default: return false; // a jump the translation doesn't know
    }
S1050:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1128;
S1051:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S1129;
S1052:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S1130;
S1053:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1131;
S1054:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1132;
S1055:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1133;
S1056:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1134;
S1057:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S1135;
S1058:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S1136;
S1059:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S80;
S1060:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    if (++loops > kLoopLimit) return false;
    goto S82;
S1061:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    if (++loops > kLoopLimit) return false;
    goto S83;
S1062:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S84;
S1063:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S85;
S1064:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S86;
S1065:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S87;
S1066:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S88;
S1067:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S89;
S1068:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S90;
S1069:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S91;
S1070:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S92;
S1071:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S93;
S1072:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    if (++loops > kLoopLimit) return false;
    goto S94;
S1073:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S95;
S1074:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S96;
S1075:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S1076:
    VU0N_COV(0x7d8u);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S1077:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S97;
S1078:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S98;
S1079:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S99;
S1080:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S100;
S1081:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S101;
S1082:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S102;
S1083:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S103;
S1084:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S104;
S1085:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S105;
S1086:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S106;
S1087:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S107;
    case 0x270u: goto S108;
    case 0x2c0u: goto S109;
    case 0x300u: goto S110;
    case 0x5b0u: goto S111;
    case 0x5f8u: goto S112;
    case 0x618u: goto S113;
    case 0x780u: goto S114;
    case 0x7d8u: goto S115;
    case 0x830u: goto S116;
    case 0x840u: goto S117;
    case 0x858u: goto S118;
    case 0x918u: goto S119;
    case 0xad0u: goto S120;
    case 0xc80u: goto S121;
    case 0xd10u: goto S122;
    case 0xd20u: goto S123;
    case 0xd50u: goto S124;
    case 0xd80u: goto S125;
    default: return false; // a jump the translation doesn't know
    }
S1088:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S126;
S1089:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S127;
S1090:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S128;
S1091:
    VU0N_COV(0xc90u);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S1092:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S130;
S1093:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S131;
S1094:
    VU0N_COV(0xd60u);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S1095:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    if (++loops > kLoopLimit) return false;
    goto S133;
S1096:
    VU0N_COV(0x488u);
    // 0x488  NOP | NOP
    o = Out{};
    commitF(1);
    goto S1137;
S1097:
    VU0N_COV(0x460u);
    // 0x460  NOP | IBEQ vi1, vi9, 0x498
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] == (int16_t)S.vi[1];
    commitF(1);
    goto S1138;
S1098:
    VU0N_COV(0xa80u);
    // 0xa80  MSUBw.w vf26, vf25, vf25w | LQ.xyzw vf15, 56(vi5)
    o = Out{};
    c.execUpper(0x0039CE8Fu);
    c.execLower(0x01EF2838u, M, 4096u, gs_, mem_, 0x0039CE8Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1139;
S1099:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S80;
S1100:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S81;
S1101:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S82;
S1102:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S83;
S1103:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S84;
S1104:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S85;
S1105:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S86;
S1106:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S87;
S1107:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S88;
S1108:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S89;
S1109:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S90;
S1110:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S91;
S1111:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S92;
S1112:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S93;
S1113:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S94;
S1114:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S95;
S1115:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S96;
S1116:
    VU0N_COV(0x780u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S1117:
    VU0N_COV(0x7d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S1118:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S97;
S1119:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S98;
S1120:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S99;
S1121:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S100;
S1122:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S101;
S1123:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S102;
S1124:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S103;
S1125:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S104;
S1126:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S105;
S1127:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S106;
S1128:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S107;
    case 0x270u: goto S108;
    case 0x2c0u: goto S109;
    case 0x300u: goto S110;
    case 0x5b0u: goto S111;
    case 0x5f8u: goto S112;
    case 0x618u: goto S113;
    case 0x780u: goto S114;
    case 0x7d8u: goto S115;
    case 0x830u: goto S116;
    case 0x840u: goto S117;
    case 0x858u: goto S118;
    case 0x918u: goto S119;
    case 0xad0u: goto S120;
    case 0xc80u: goto S121;
    case 0xd10u: goto S122;
    case 0xd20u: goto S123;
    case 0xd50u: goto S124;
    case 0xd80u: goto S125;
    default: return false; // a jump the translation doesn't know
    }
S1129:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S1130:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S127;
S1131:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S1132:
    VU0N_COV(0xc90u);
    commitF(1);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S1133:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S1134:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S131;
S1135:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S1136:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S133;
S1137:
    VU0N_COV(0x490u);
    // 0x490  NOP | NOP
    o = Out{};
    commitF(0);
    S.pc = 0x498u; return true;
S1138:
    VU0N_COV(0x468u);
    // 0x468  NOP | FSAND vi5, 0x001
    o = Out{};
    c.execLower(0x2C050001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S1140;
    goto S1141;
S1139:
    VU0N_COV(0xa88u);
    commitF(2);
    // 0xa88  ABS.xyzw vf0, vf24 | FMAND vi10, vi10
    o = Out{};
    c.execUpper(0x01E0C1FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x01E0C1FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(1);
    goto S1142;
S1140:
    VU0N_COV(0x498u);
    // 0x498  NOP | ISUBIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x12010001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S995;
S1141:
    VU0N_COV(0x470u);
    // 0x470  SUBx.xyzw vf31, vf14, vf8x | IBEQ vi0, vi5, 0x430
    o = Out{};
    c.execUpper(0x01E877C4u);
    tk = (int16_t)S.vi[5] == (int16_t)0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1143;
S1142:
    VU0N_COV(0xa90u);
    // 0xa90  NOP | IBNE vi10, vi11, 0xab8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[11] != (int16_t)S.vi[10];
    commitF(0);
    goto S1144;
S1143:
    VU0N_COV(0x478u);
    // 0x478  MUL.xyzw vf15, vf11, vf13 | LQI.xyzw vf10, (vi1++)
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01ED5BEAu);
    c.execLower(0x81EA0B7Cu, M, 4096u, gs_, mem_, 0x01ED5BEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    if (tk) goto S944;
    goto S1145;
S1144:
    VU0N_COV(0xa98u);
    // 0xa98  NOP | IADDI vi12, vi0, 2
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x800C00B2u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1146;
    goto S1147;
S1145:
    VU0N_COV(0x480u);
    // 0x480  NOP | ISUBIU vi1, vi1, 0x4
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x12010804u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1148;
S1146:
    VU0N_COV(0xab8u);
    // 0xab8  ADD.xyzw vf13, vf21, vf0 | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB68u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1149;
S1147:
    VU0N_COV(0xaa0u);
    // 0xaa0  ADDAx.xyzw ACC, vf21, vf0x | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01E0A83Cu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01E0A83Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    goto S1150;
S1148:
    VU0N_COV(0x488u);
    // 0x488  NOP | NOP
    o = Out{};
    commitF(1);
    goto S1151;
S1149:
    VU0N_COV(0xac0u);
    // 0xac0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S1152;
S1150:
    VU0N_COV(0xaa8u);
    // 0xaa8  MSUBw.xyzw vf13, vf24, vf25w | JR vi15
    o = Out{};
    c.execUpper(0x01F9C34Fu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1153;
S1151:
    VU0N_COV(0x490u);
    // 0x490  NOP | NOP
    o = Out{};
    commitF(0);
    S.pc = 0x498u; return true;
S1152:
    VU0N_COV(0xac8u);
    // 0xac8  NOP | ILW.y vi13, 3(vi4)
    o = Out{};
    c.execLower(0x088D2003u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S1154;
    case 0x270u: goto S1155;
    case 0x2c0u: goto S1156;
    case 0x300u: goto S1157;
    case 0x5b0u: goto S1158;
    case 0x5f8u: goto S1159;
    case 0x618u: goto S1160;
    case 0x780u: goto S1161;
    case 0x7d8u: goto S1162;
    case 0x830u: goto S1163;
    case 0x840u: goto S1164;
    case 0x858u: goto S1165;
    case 0x918u: goto S1166;
    case 0xad0u: goto S1167;
    case 0xc80u: goto S1168;
    case 0xd10u: goto S1169;
    case 0xd20u: goto S1170;
    case 0xd50u: goto S1171;
    case 0xd80u: goto S1172;
    default: return false; // a jump the translation doesn't know
    }
S1153:
    VU0N_COV(0xab0u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0xab0  MULq.xyzw vf13, vf13, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S751;
    case 0x270u: goto S752;
    case 0x2c0u: goto S753;
    case 0x300u: goto S754;
    case 0x5b0u: goto S755;
    case 0x5f8u: goto S756;
    case 0x618u: goto S757;
    case 0x780u: goto S758;
    case 0x7d8u: goto S759;
    case 0x830u: goto S760;
    case 0x840u: goto S761;
    case 0x858u: goto S762;
    case 0x918u: goto S763;
    case 0xad0u: goto S764;
    case 0xc80u: goto S765;
    case 0xd10u: goto S766;
    case 0xd20u: goto S767;
    case 0xd50u: goto S768;
    case 0xd80u: goto S769;
    default: return false; // a jump the translation doesn't know
    }
S1154:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S1173;
S1155:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S1174;
S1156:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    commitF(0);
    goto S1175;
S1157:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    commitF(0);
    goto S1176;
S1158:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(1);
    goto S1177;
S1159:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1178;
S1160:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(0);
    goto S1179;
S1161:
    VU0N_COV(0x780u);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1180;
S1162:
    VU0N_COV(0x7d8u);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1181;
S1163:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1182;
S1164:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1183;
S1165:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1184;
S1166:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1185;
S1167:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1186;
S1168:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(0);
    goto S1187;
S1169:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1188;
S1170:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(0);
    goto S1189;
S1171:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(0);
    goto S1190;
S1172:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(0);
    goto S1191;
S1173:
    VU0N_COV(0x258u);
    // 0x258  MUL.xyzw vf6, vf2, vf3 | LQI.xyzw vf13, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E311AAu);
    c.execLower(0x81ED1B7Cu, M, 4096u, gs_, mem_, 0x01E311AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1192;
S1174:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf16, vf12, vf13 | LQI.xyzw vf3, (vi3++)
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01ED642Au);
    c.execLower(0x81E31B7Cu, M, 4096u, gs_, mem_, 0x01ED642Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1193;
S1175:
    VU0N_COV(0x2c8u);
    // 0x2c8  MAXy.x vf8, vf8, vf8y | NOP
    o = Out{};
    c.execUpper(0x01084211u);
    goto S1194;
S1176:
    VU0N_COV(0x308u);
    // 0x308  MAXw.x vf8, vf8, vf8w | NOP
    o = Out{};
    c.execUpper(0x01084213u);
    goto S1195;
S1177:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1196;
S1178:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1197;
S1179:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1198;
    goto S1199;
S1180:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1200;
S1181:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S51;
S1182:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S1201;
    case 0x270u: goto S1202;
    case 0x2c0u: goto S1203;
    case 0x300u: goto S1204;
    case 0x5b0u: goto S1205;
    case 0x5f8u: goto S1206;
    case 0x618u: goto S1207;
    case 0x780u: goto S1208;
    case 0x7d8u: goto S1209;
    case 0x830u: goto S1210;
    case 0x840u: goto S1211;
    case 0x858u: goto S1212;
    case 0x918u: goto S1213;
    case 0xad0u: goto S1214;
    case 0xc80u: goto S1215;
    case 0xd10u: goto S1216;
    case 0xd20u: goto S1217;
    case 0xd50u: goto S1218;
    case 0xd80u: goto S1219;
    default: return false; // a jump the translation doesn't know
    }
S1183:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1220;
S1184:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1221;
S1185:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1222;
S1186:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1223;
S1187:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1224;
S1188:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1225;
S1189:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1226;
S1190:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S1227;
S1191:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S1228;
S1192:
    VU0N_COV(0x260u);
    // 0x260  MUL.xyzw vf5, vf2, vf4 | LQI.xyzw vf14, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E4116Au);
    c.execLower(0x81EE237Cu, M, 4096u, gs_, mem_, 0x01E4116Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S80;
S1193:
    VU0N_COV(0x280u);
    // 0x280  MUL.xyzw vf15, vf12, vf14 | LQI.xyzw vf4, (vi4++)
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01EE63EAu);
    c.execLower(0x81E4237Cu, M, 4096u, gs_, mem_, 0x01EE63EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S81;
S1194:
    VU0N_COV(0x2d0u);
    // 0x2d0  MINIy.x vf7, vf7, vf7y | NOP
    o = Out{};
    c.execUpper(0x010739D5u);
    if (++loops > kLoopLimit) return false;
    goto S82;
S1195:
    VU0N_COV(0x310u);
    // 0x310  MINIw.x vf7, vf7, vf7w | IADD vi1, vi0, vi6
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010739D7u);
    c.execLower(0x80060070u, M, 4096u, gs_, mem_, 0x010739D7u);
    if (++loops > kLoopLimit) return false;
    goto S83;
S1196:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S84;
S1197:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S85;
S1198:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S86;
S1199:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S87;
S1200:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1229;
S1201:
    VU0N_COV(0x250u);
    // 0x250  NOP | LQI.xyzw vf12, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81EC137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S90;
S1202:
    VU0N_COV(0x270u);
    // 0x270  NOP | LQI.xyzw vf2, (vi2++)
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x81E2137Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S91;
S1203:
    VU0N_COV(0x2c0u);
    // 0x2c0  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S92;
S1204:
    VU0N_COV(0x300u);
    // 0x300  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S93;
S1205:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    if (++loops > kLoopLimit) return false;
    goto S94;
S1206:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S95;
S1207:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S96;
S1208:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S1209:
    VU0N_COV(0x7d8u);
    commitF(1);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S1210:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S97;
S1211:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S98;
S1212:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S99;
S1213:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S100;
S1214:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S101;
S1215:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S102;
S1216:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S103;
S1217:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S104;
S1218:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S105;
S1219:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S106;
S1220:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S107;
    case 0x270u: goto S108;
    case 0x2c0u: goto S109;
    case 0x300u: goto S110;
    case 0x5b0u: goto S111;
    case 0x5f8u: goto S112;
    case 0x618u: goto S113;
    case 0x780u: goto S114;
    case 0x7d8u: goto S115;
    case 0x830u: goto S116;
    case 0x840u: goto S117;
    case 0x858u: goto S118;
    case 0x918u: goto S119;
    case 0xad0u: goto S120;
    case 0xc80u: goto S121;
    case 0xd10u: goto S122;
    case 0xd20u: goto S123;
    case 0xd50u: goto S124;
    case 0xd80u: goto S125;
    default: return false; // a jump the translation doesn't know
    }
S1221:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S126;
S1222:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S127;
S1223:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S128;
S1224:
    VU0N_COV(0xc90u);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S129;
S1225:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S130;
S1226:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S131;
S1227:
    VU0N_COV(0xd60u);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S132;
S1228:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    if (++loops > kLoopLimit) return false;
    goto S133;
S1229:
    VU0N_COV(0x798u);
    // 0x798  ADDx.xyz vf5, vf15, vf0x | MOVE.xyzw vf27, vf8
    o = Out{};
    c.execUpper(0x01C07940u);
    c.execLower(0x81FB433Cu, M, 4096u, gs_, mem_, 0x01C07940u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S142;
}

static bool vu0_AR_df0(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0xdf0u);
    // 0xdf0  SUB.xyzw vf1, vf1, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4086Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0xdf8u);
    // 0xdf8  SUB.xyzw vf3, vf3, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E218ECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0xe00u);
    // 0xe00  NOP | IADDIU vi8, vi0, 0xe0
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x100800E0u, M, 4096u, gs_, mem_, 0x000002FFu);
S3:
    VU0N_COV(0xe08u);
    // 0xe08  NOP | IADD vi1, vi0, vi0
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x80000070u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
S4:
    VU0N_COV(0xe10u);
    // 0xe10  SUBx.xyzw vf1, vf1, vf5x | NOP
    o = Out{};
    c.execUpper(0x01E50844u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
S5:
    VU0N_COV(0xe18u);
    // 0xe18  SUBx.xyzw vf3, vf3, vf5x | NOP
    o = Out{};
    c.execUpper(0x01E518C4u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S6:
    VU0N_COV(0xe20u);
    // 0xe20  NOP | NOP
    o = Out{};
S7:
    VU0N_COV(0xe28u);
    // 0xe28  NOP | NOP
    o = Out{};
    commitF(1);
S8:
    VU0N_COV(0xe30u);
    // 0xe30  NOP | FMAND vi9, vi8
    o = Out{};
    c.execLower(0x34094000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
S9:
    VU0N_COV(0xe38u);
    // 0xe38  NOP | FMAND vi9, vi9
    o = Out{};
    c.execLower(0x34094800u, M, 4096u, gs_, mem_, 0x000002FFu);
S10:
    VU0N_COV(0xe40u);
    // 0xe40  NOP | IBNE vi9, vi8, 0xe58
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[8] != (int16_t)S.vi[9];
S11:
    VU0N_COV(0xe48u);
    // 0xe48  NOP | NOP
    o = Out{};
    if (tk) goto S12;
    goto S13;
S12:
    VU0N_COV(0xe58u);
    // 0xe58  NOP | NOP
    o = Out{};
    goto S14;
S13:
    VU0N_COV(0xe50u);
    // 0xe50  NOP | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S15;
S14:
    VU0N_COV(0xe60u);
    // 0xe60  NOP | NOP
    o = Out{};
    S.pc = 0xe68u; return true;
S15:
    VU0N_COV(0xe58u);
    // 0xe58  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S14;
}

static bool vu0_AR_e68(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0xe68u);
    // 0xe68  MULAx.xyz ACC, vf5, vf1x | NOP
    o = Out{};
    c.execUpper(0x01C129BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0xe70u);
    // 0xe70  MADDAy.xyz ACC, vf6, vf1y | NOP
    o = Out{};
    c.execUpper(0x01C130BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S2:
    VU0N_COV(0xe78u);
    // 0xe78  MADDz.xyz vf9, vf7, vf1z | NOP
    o = Out{};
    c.execUpper(0x01C13A4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S3:
    VU0N_COV(0xe80u);
    // 0xe80  MULAx.xyz ACC, vf5, vf2x | NOP
    o = Out{};
    c.execUpper(0x01C229BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S4:
    VU0N_COV(0xe88u);
    // 0xe88  MADDAy.xyz ACC, vf6, vf2y | NOP
    o = Out{};
    c.execUpper(0x01C230BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S5:
    VU0N_COV(0xe90u);
    // 0xe90  MADDz.xyz vf10, vf7, vf2z | NOP
    o = Out{};
    c.execUpper(0x01C23A8Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S6:
    VU0N_COV(0xe98u);
    // 0xe98  MULAx.xyz ACC, vf5, vf3x | NOP
    o = Out{};
    c.execUpper(0x01C329BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S7:
    VU0N_COV(0xea0u);
    // 0xea0  MADDAy.xyz ACC, vf6, vf3y | NOP
    o = Out{};
    c.execUpper(0x01C330BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S8:
    VU0N_COV(0xea8u);
    // 0xea8  MADDz.xyz vf11, vf7, vf3z | NOP
    o = Out{};
    c.execUpper(0x01C33ACAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S9:
    VU0N_COV(0xeb0u);
    // 0xeb0  MULAx.xyz ACC, vf5, vf4x | NOP
    o = Out{};
    c.execUpper(0x01C429BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S10:
    VU0N_COV(0xeb8u);
    // 0xeb8  MADDAy.xyz ACC, vf6, vf4y | NOP
    o = Out{};
    c.execUpper(0x01C430BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S11:
    VU0N_COV(0xec0u);
    // 0xec0  MADDAz.xyz ACC, vf7, vf4z | NOP
    o = Out{};
    c.execUpper(0x01C438BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S12:
    VU0N_COV(0xec8u);
    // 0xec8  MADDw.xyz vf12, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01C0430Bu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S13:
    VU0N_COV(0xed0u);
    // 0xed0  NOP | NOP
    o = Out{};
    commitF(2);
S14:
    VU0N_COV(0xed8u);
    // 0xed8  NOP | NOP
    o = Out{};
    commitF(1);
S15:
    VU0N_COV(0xee0u);
    // 0xee0  NOP | NOP
    o = Out{};
    commitF(0);
S16:
    VU0N_COV(0xee8u);
    // 0xee8  NOP | NOP
    o = Out{};
    S.pc = 0xef0u; return true;
}

static const Program kPrograms_AR[] = {
    {0x000u, vu0_AR_000},
    {0x010u, vu0_AR_010},
    {0x048u, vu0_AR_048},
    {0x080u, vu0_AR_080},
    {0x0b8u, vu0_AR_0b8},
    {0x0f0u, vu0_AR_0f0},
    {0x128u, vu0_AR_128},
    {0x138u, vu0_AR_138},
    {0x198u, vu0_AR_198},
    {0x1d0u, vu0_AR_1d0},
    {0x4b0u, vu0_AR_4b0},
    {0x4e8u, vu0_AR_4e8},
    {0x520u, vu0_AR_520},
    {0xdd0u, vu0_AR_dd0},
    {0xdf0u, vu0_AR_df0},
    {0xe68u, vu0_AR_e68},
};

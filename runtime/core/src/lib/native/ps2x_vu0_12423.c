/* port 12423: see ps2x_vu0_12423.h. Each program below is the VU0 code it replaces, pair by pair (the PS2 code is in
 * the comment above each step), with the flag pipeline kept: an FMAC result's MAC and status flags land 4 cycles
 * after it, which is when the VU code reads them (FMAND) and what the registers hold when the program ends. */
#include "ps2x_vu0_12423.h"

#include <fenv.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---- one lane, as the VU works it out ---- */

/* an operand as the VU sees it: denormals read as (signed) 0, infinities and NaNs as the largest float */
static float vuOperand(float value)
{
    uint32_t bits;
    memcpy(&bits, &value, 4);
    const uint32_t exponent = (bits >> 23) & 0xFFu;
    if (exponent == 0u)
        bits &= 0x80000000u;
    else if (exponent == 0xFFu)
        bits = (bits & 0x80000000u) | 0x7F7FFFFFu;
    memcpy(&value, &bits, 4);
    return value;
}

/* the exact answer decides zero / overflow / underflow and the lane's flags (Z 1, S 2, U 4, O 8); otherwise the
 * float answer (rounded toward zero) stands */
static unsigned vuSettleLane(float *value, long double exact)
{
    const int negative = signbit(exact) != 0;
    const long double magnitude = fabsl(exact);
    unsigned flags = negative ? 0x2u : 0u;
    uint32_t bits = negative ? 0x80000000u : 0u;
    if (magnitude == 0.0L)
    {
        flags |= 0x1u;
        memcpy(value, &bits, 4);
    }
    else if (magnitude > (long double)FLT_MAX)
    {
        flags |= 0x8u;
        bits |= 0x7F7FFFFFu;
        memcpy(value, &bits, 4);
    }
    else if (magnitude < (long double)FLT_MIN)
    {
        flags |= 0x5u;
        memcpy(value, &bits, 4);
    }
    return flags;
}

/* ---- the flag pipeline ---- */

typedef struct FlagResult
{
    uint32_t mac, cur, extra;
} FlagResult;

typedef struct Pipe
{
    FlagResult results[8];
    uint32_t count;
} Pipe;

/* the MAC and status of one FMAC instruction (lanes in dest: x 8, y 4, z 2, w 1) */
static FlagResult vuFlags(const unsigned laneFlags[4], unsigned dest, uint32_t extraSticky)
{
    FlagResult f = {0u, 0u, extraSticky};
    for (unsigned c = 0; c < 4u; ++c)
    {
        const uint32_t lane = 1u << (3u - c);
        if ((dest & lane) == 0u)
            continue;
        if (laneFlags[c] & 0x1u)
            f.mac |= lane;
        if (laneFlags[c] & 0x2u)
            f.mac |= lane << 4;
        if (laneFlags[c] & 0x4u)
            f.mac |= lane << 8;
        if (laneFlags[c] & 0x8u)
            f.mac |= lane << 12;
        f.cur |= laneFlags[c];
    }
    return f;
}

static void pipePush(Pipe *p, FlagResult f)
{
    p->results[p->count++ & 7u] = f;
}

/* the result pushed k instructions before the newest one lands */
static void pipeLand(Pipe *p, Vu0Regs12423 *r, uint32_t k)
{
    const FlagResult *e = &p->results[(p->count - 1u - k) & 7u];
    const uint32_t cur = e->cur & 0xFu;
    r->mac = e->mac;
    r->status = (r->status & 0xFF0u) | cur | ((cur | e->extra) << 6);
}

/* ---- the FMAC instructions these programs use ---- */

static float laneOf(const float *v, unsigned c) { return vuOperand(v[c]); }

/* fd = fs - ft (SUB) */
static FlagResult vuSub(Vu0Regs12423 *r, unsigned fd, unsigned fs, unsigned ft, unsigned dest)
{
    float result[4];
    unsigned flags[4] = {0u, 0u, 0u, 0u};
    for (unsigned c = 0; c < 4u; ++c)
    {
        const float a = laneOf(r->vf[fs], c), b = laneOf(r->vf[ft], c);
        result[c] = a - b;
        if (dest & (1u << (3u - c)))
            flags[c] = vuSettleLane(&result[c], (long double)a - (long double)b);
    }
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
            r->vf[fd][c] = result[c];
    return vuFlags(flags, dest, 0u);
}

/* fd = fs - ft.bc (SUBbc) */
static FlagResult vuSubBroadcast(Vu0Regs12423 *r, unsigned fd, unsigned fs, unsigned ft, unsigned bc, unsigned dest)
{
    float result[4];
    unsigned flags[4] = {0u, 0u, 0u, 0u};
    const float b = laneOf(r->vf[ft], bc);
    for (unsigned c = 0; c < 4u; ++c)
    {
        const float a = laneOf(r->vf[fs], c);
        result[c] = a - b;
        if (dest & (1u << (3u - c)))
            flags[c] = vuSettleLane(&result[c], (long double)a - (long double)b);
    }
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
            r->vf[fd][c] = result[c];
    return vuFlags(flags, dest, 0u);
}

/* fd = fs * ft (MUL) */
static FlagResult vuMul(Vu0Regs12423 *r, unsigned fd, unsigned fs, unsigned ft, unsigned dest)
{
    float result[4];
    unsigned flags[4] = {0u, 0u, 0u, 0u};
    for (unsigned c = 0; c < 4u; ++c)
    {
        const float a = laneOf(r->vf[fs], c), b = laneOf(r->vf[ft], c);
        result[c] = a * b;
        if (dest & (1u << (3u - c)))
            flags[c] = vuSettleLane(&result[c], (long double)a * (long double)b);
    }
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
            r->vf[fd][c] = result[c];
    return vuFlags(flags, dest, 0u);
}

/* ACC = fs * ft.bc (MULAbc) */
static FlagResult vuMulAccBroadcast(Vu0Regs12423 *r, unsigned fs, unsigned ft, unsigned bc, unsigned dest)
{
    float result[4];
    unsigned flags[4] = {0u, 0u, 0u, 0u};
    const float b = laneOf(r->vf[ft], bc);
    for (unsigned c = 0; c < 4u; ++c)
    {
        const float a = laneOf(r->vf[fs], c);
        result[c] = a * b;
        if (dest & (1u << (3u - c)))
            flags[c] = vuSettleLane(&result[c], (long double)a * (long double)b);
    }
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
            r->acc[c] = result[c];
    return vuFlags(flags, dest, 0u);
}

/* ACC = fs + ft.bc (ADDAbc) */
static FlagResult vuAddAccBroadcast(Vu0Regs12423 *r, unsigned fs, unsigned ft, unsigned bc, unsigned dest)
{
    float result[4];
    unsigned flags[4] = {0u, 0u, 0u, 0u};
    const float b = laneOf(r->vf[ft], bc);
    for (unsigned c = 0; c < 4u; ++c)
    {
        const float a = laneOf(r->vf[fs], c);
        result[c] = a + b;
        if (dest & (1u << (3u - c)))
            flags[c] = vuSettleLane(&result[c], (long double)a + (long double)b);
    }
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
            r->acc[c] = result[c];
    return vuFlags(flags, dest, 0u);
}

/* ACC + fs * ft.bc into ACC (MADDAbc, toAcc 1) or into fd (MADDbc); the product's own flags go to the sticky bits */
static FlagResult vuMulAddBroadcast(Vu0Regs12423 *r, int toAcc, unsigned fd, unsigned fs, unsigned ft, unsigned bc,
                                    unsigned dest)
{
    float result[4];
    unsigned flags[4] = {0u, 0u, 0u, 0u};
    uint32_t extra = 0u;
    const float b = laneOf(r->vf[ft], bc);
    for (unsigned c = 0; c < 4u; ++c)
    {
        const float a = laneOf(r->vf[fs], c), acc = laneOf(r->acc, c);
        result[c] = acc + a * b;
        if (dest & (1u << (3u - c)))
            flags[c] = vuSettleLane(&result[c], (long double)acc + (long double)a * (long double)b);
    }
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
        {
            const float a = laneOf(r->vf[fs], c);
            float product = a * b;
            extra |= vuSettleLane(&product, (long double)a * (long double)b) & 0xFu;
        }
    float *out = toAcc ? r->acc : r->vf[fd];
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
            out[c] = result[c];
    return vuFlags(flags, dest, extra);
}

/* fd = the larger of fs and ft.bc, lane by lane (MAXbc: no flags) */
static void vuMaxBroadcast(Vu0Regs12423 *r, unsigned fd, unsigned fs, unsigned ft, unsigned bc, unsigned dest)
{
    float result[4];
    const float b = laneOf(r->vf[ft], bc);
    for (unsigned c = 0; c < 4u; ++c)
    {
        const float a = laneOf(r->vf[fs], c);
        result[c] = a > b ? a : b;
    }
    for (unsigned c = 0; c < 4u; ++c)
        if (dest & (1u << (3u - c)))
            r->vf[fd][c] = result[c];
}

/* VU0 data: quadword at (base + offset) * 16, wrapped to the 4 KB */
static uint8_t *vuQuad(uint8_t *data, int32_t quad)
{
    return data + (((uint32_t)quad * 16u) & 0xFFFu);
}

static void vuLoad(Vu0Regs12423 *r, unsigned vf, const uint8_t *at)
{
    if (vf != 0u)
        memcpy(r->vf[vf], at, 16);
}

/* LQI vf, (vi++): load, then step the address register on (16-bit) */
static void vuLoadStep(Vu0Regs12423 *r, unsigned vf, unsigned vi, uint8_t *data)
{
    vuLoad(r, vf, vuQuad(data, (int32_t)(uint16_t)r->vi[vi]));
    if (vi != 0u)
        r->vi[vi] = (int16_t)(r->vi[vi] + 1);
}

enum
{
    X = 0, Y = 1, Z = 2, W = 3,
    XYZW = 0xF, XYZ = 0xE
};

/* ---- the programs ---- */

/* 0xDF0 (collision): is the point inside the box? vf1 = vf1 - vf4 - vf5.x and vf3 = vf3 - vf2 - vf5.x (the
 * distances past each side, less the margin); vi1 = 1 when x, y and z of both are negative, else 0 */
static void vu0BoxContainsPoint(Vu0Regs12423 *r, uint8_t *data)
{
    Pipe p = {{{0u, 0u, 0u}}, 0u};
    (void)data;
    pipePush(&p, vuSub(r, 1, 1, 4, XYZW));            /* 0xdf0 SUB.xyzw vf1, vf1, vf4 */
    pipePush(&p, vuSub(r, 3, 3, 2, XYZW));            /* 0xdf8 SUB.xyzw vf3, vf3, vf2 */
    r->vi[8] = (int16_t)(r->vi[0] + 0xE0);            /* 0xe00 IADDIU vi8, vi0, 0xe0 */
    r->vi[1] = (int16_t)(r->vi[0] + r->vi[0]);        /* 0xe08 IADD vi1, vi0, vi0 */
    pipeLand(&p, r, 1);
    pipePush(&p, vuSubBroadcast(r, 1, 1, 5, X, XYZW)); /* 0xe10 SUBx.xyzw vf1, vf1, vf5x */
    pipeLand(&p, r, 1);
    pipePush(&p, vuSubBroadcast(r, 3, 3, 5, X, XYZW)); /* 0xe18 SUBx.xyzw vf3, vf3, vf5x */
    /* 0xe20, 0xe28 NOP */
    pipeLand(&p, r, 1);
    r->vi[9] = (int32_t)(r->mac & (uint32_t)(uint16_t)r->vi[8]); /* 0xe30 FMAND vi9, vi8 (vf1's signs landed) */
    pipeLand(&p, r, 0);
    r->vi[9] = (int32_t)(r->mac & (uint32_t)(uint16_t)r->vi[9]); /* 0xe38 FMAND vi9, vi9 (vf3's signs landed) */
    if ((int16_t)r->vi[8] == (int16_t)r->vi[9])      /* 0xe40 IBNE vi9, vi8, 0xe58 */
        r->vi[1] = (int16_t)(r->vi[0] + 1);           /* 0xe50 IADDIU vi1, vi0, 0x1 */
    r->pc = 0xE68u;
}

/* 0xE68 (collision): four points vf1..vf4 through the matrix rows vf5, vf6, vf7 (+ vf8 for the last, scaled by
 * vf0.w): vf9..vf12 xyz = the transformed points (w kept) */
static void vu0TransformFourPoints(Vu0Regs12423 *r, uint8_t *data)
{
    Pipe p = {{{0u, 0u, 0u}}, 0u};
    (void)data;
    pipePush(&p, vuMulAccBroadcast(r, 5, 1, X, XYZ));           /* 0xe68 MULAx.xyz ACC, vf5, vf1x */
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 6, 1, Y, XYZ));     /* 0xe70 MADDAy.xyz ACC, vf6, vf1y */
    pipePush(&p, vuMulAddBroadcast(r, 0, 9, 7, 1, Z, XYZ));     /* 0xe78 MADDz.xyz vf9, vf7, vf1z */
    pipePush(&p, vuMulAccBroadcast(r, 5, 2, X, XYZ));           /* 0xe80 MULAx.xyz ACC, vf5, vf2x */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 6, 2, Y, XYZ));     /* 0xe88 MADDAy.xyz ACC, vf6, vf2y */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 0, 10, 7, 2, Z, XYZ));    /* 0xe90 MADDz.xyz vf10, vf7, vf2z */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAccBroadcast(r, 5, 3, X, XYZ));           /* 0xe98 MULAx.xyz ACC, vf5, vf3x */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 6, 3, Y, XYZ));     /* 0xea0 MADDAy.xyz ACC, vf6, vf3y */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 0, 11, 7, 3, Z, XYZ));    /* 0xea8 MADDz.xyz vf11, vf7, vf3z */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAccBroadcast(r, 5, 4, X, XYZ));           /* 0xeb0 MULAx.xyz ACC, vf5, vf4x */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 6, 4, Y, XYZ));     /* 0xeb8 MADDAy.xyz ACC, vf6, vf4y */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 7, 4, Z, XYZ));     /* 0xec0 MADDAz.xyz ACC, vf7, vf4z */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 0, 12, 8, 0, W, XYZ));    /* 0xec8 MADDw.xyz vf12, vf8, vf0w */
    pipeLand(&p, r, 3);
    pipeLand(&p, r, 2); /* 0xed0 NOP */
    pipeLand(&p, r, 1); /* 0xed8 NOP */
    pipeLand(&p, r, 0); /* 0xee0 NOP */
    r->pc = 0xEF0u;
}

/* 0x128 (rows): vf10 = the quadword at vi1 */
static void vu0LoadRowStart(Vu0Regs12423 *r, uint8_t *data)
{
    vuLoad(r, 10, vuQuad(data, r->vi[1]));            /* 0x128 LQ.xyzw vf10, 0(vi1) */
    r->pc = 0x138u;
}

/* 0x138 (rows): the quadword at vi1 (already in vf10) moved by vf2 through the matrix vf4/vf5/vf6 and vf3 through
 * vf7/vf8/vf9, stored back at vi1 */
static void vu0MoveRowThroughMatrices(Vu0Regs12423 *r, uint8_t *data)
{
    Pipe p = {{{0u, 0u, 0u}}, 0u};
    pipePush(&p, vuAddAccBroadcast(r, 10, 0, X, XYZW));         /* 0x138 ADDAx.xyzw ACC, vf10, vf0x */
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 4, 2, X, XYZW));    /* 0x140 MADDAx.xyzw ACC, vf4, vf2x */
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 5, 2, Y, XYZW));    /* 0x148 MADDAy.xyzw ACC, vf5, vf2y */
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 6, 2, Z, XYZW));    /* 0x150 MADDAz.xyzw ACC, vf6, vf2z */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 7, 3, X, XYZW));    /* 0x158 MADDAx.xyzw ACC, vf7, vf3x */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 1, 0, 8, 3, Y, XYZW));    /* 0x160 MADDAy.xyzw ACC, vf8, vf3y */
    pipeLand(&p, r, 3);
    pipePush(&p, vuMulAddBroadcast(r, 0, 10, 9, 3, Z, XYZW));   /* 0x168 MADDz.xyzw vf10, vf9, vf3z */
    pipeLand(&p, r, 3);
    pipeLand(&p, r, 2); /* 0x170 NOP */
    pipeLand(&p, r, 1); /* 0x178 NOP */
    pipeLand(&p, r, 0); /* 0x180 NOP */
    memcpy(vuQuad(data, r->vi[1]), r->vf[10], 16);              /* 0x188 SQ.xyzw vf10, 0(vi1) */
    r->pc = 0x198u;
}

/* 0x520 (rows): loads vf2, vf3, vf4 from vi2, vi3, vi4 (each stepped on); vf9 = all vf0.w; vf8 = vf2 * vf2,
 * vf3 = vf2 * vf3, vf4 = vf2 * vf4 */
static void vu0ScaleRowVectors(Vu0Regs12423 *r, uint8_t *data)
{
    Pipe p = {{{0u, 0u, 0u}}, 0u};
    vuLoadStep(r, 2, 2, data);                                  /* 0x520 LQI.xyzw vf2, (vi2++) */
    vuLoadStep(r, 3, 3, data);                                  /* 0x528 LQI.xyzw vf3, (vi3++) */
    vuLoadStep(r, 4, 4, data);                                  /* 0x530 LQI.xyzw vf4, (vi4++) */
    vuMaxBroadcast(r, 9, 0, 0, W, XYZW);                        /* 0x538 MAXw.xyzw vf9, vf0, vf0w */
    pipePush(&p, vuMul(r, 8, 2, 2, XYZW));                      /* 0x540 MUL.xyzw vf8, vf2, vf2 */
    pipePush(&p, vuMul(r, 3, 2, 3, XYZW));                      /* 0x548 MUL.xyzw vf3, vf2, vf3 */
    pipePush(&p, vuMul(r, 4, 2, 4, XYZW));                      /* 0x550 MUL.xyzw vf4, vf2, vf4 */
    pipeLand(&p, r, 2);
    pipeLand(&p, r, 1);
    pipeLand(&p, r, 0);
    r->pc = 0x558u;
}

/* ---- finding and running them ---- */

typedef struct Entry12423
{
    int image; /* 4839's code image: 0 collision, 1 collision + rows */
    uint32_t entry;
    Vu0Program12423 run;
    const char *name;
} Entry12423;

static const Entry12423 kPrograms12423[] = {
    {0, 0xDF0u, vu0BoxContainsPoint, "box contains point"},
    {0, 0xE68u, vu0TransformFourPoints, "transform four points"},
    {1, 0xDF0u, vu0BoxContainsPoint, "box contains point"},
    {1, 0xE68u, vu0TransformFourPoints, "transform four points"},
    {1, 0x128u, vu0LoadRowStart, "load row start"},
    {1, 0x138u, vu0MoveRowThroughMatrices, "move row through matrices"},
    {1, 0x520u, vu0ScaleRowVectors, "scale row vectors"},
};

Vu0Program12423 ps2xVu0FindProgram12423(int image, uint32_t entry)
{
    for (size_t k = 0; k < sizeof kPrograms12423 / sizeof kPrograms12423[0]; ++k)
        if (kPrograms12423[k].image == image && kPrograms12423[k].entry == entry)
            return kPrograms12423[k].run;
    return 0;
}

const char *ps2xVu0ProgramName12423(int image, uint32_t entry)
{
    for (size_t k = 0; k < sizeof kPrograms12423 / sizeof kPrograms12423[0]; ++k)
        if (kPrograms12423[k].image == image && kPrograms12423[k].entry == entry)
            return kPrograms12423[k].name;
    return "none";
}

void ps2xVu0RunProgram12423(Vu0Program12423 program, Vu0Regs12423 *regs, uint8_t *data)
{
    const int previous = fegetround();
    const int set = fesetround(FE_TOWARDZERO) == 0;
    program(regs, data);
    if (set)
        fesetround(previous);
}

int ps2xVu0Plain12423On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_12423_OFF");
        on = !(e && e[0] == '1');
    }
    return on;
}

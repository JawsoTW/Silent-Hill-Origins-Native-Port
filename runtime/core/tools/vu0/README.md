# VU0 programs as C++ (sho patch 4839)

The game's VU0 microprograms are translated to C++ once, here, and the C++ is part of the build
(`src/lib/vu0native/`). Python is only needed to make them again.

The game has three VU0 code sets, uploaded through VIF0 from DMA chains in its own memory:

| Set | Chain | Pairs | Programs the game starts (VCALLMS) |
|---|---|---|---|
| A: collision | 0x3372F0 | 478 | 0xDD0 (support point by shape type), 0xDF0, 0xE68 |
| R: row programs (over A's start) | 0x335D80 | 171 at 0x0 | 0x0 .. 0x1D0 (RunRowPrograms 0x2A4DB8), 0x4B0 / 0x4E8 / 0x520 (BestPickSearch 0x2A4648) |
| B: contact | 0x336300 | 505 | 0xC08, 0x0 (GjkDistance 0x2CFF40), 0xC58 |

Making them again (code images from an F9 capture's EE memory, `chain.py ram.bin 3372f0 336300 335d80`; A+R is
the captured VU0 code record):

    python3 make_core.py ../../src/lib/vu gen/vu0_native_core.h
    J=c80,d10,d20,d50,d80,250,270,2c0,300,830,840,858,918,ad0
    python3 vu0_translate.py img_3372f0.bin A  --entries dd0,df0,e68 --jr $J --out vu0_program_A.inc
    python3 vu0_translate.py img_AR.bin     AR --entries 0,10,48,80,b8,f0,128,138,198,1d0,4b0,4e8,520,dd0,df0,e68 --jr $J --out vu0_program_AR.inc
    python3 vu0_translate.py img_336300.bin B  --entries c08,0,c58 --jr 0,c08,c58 --out vu0_program_B.inc

`--jr` lists where register jumps go (the shape tables at VU0 data qwords 96 / 120 / 128, the same in every
capture); every JALR / BAL return address is added. A jump anywhere else hands the program back to the
interpreter.

How it works: a VU0 program always starts from an empty pipeline and the VU's timing never depends on the data,
so `vu0_translate.py` steps the interpreter's timing rules (stalls per register lane, ACC forwarding, 4-cycle
MAC/status/clip, 7/13-cycle Q, the branch that reads a VI as it was before the pair in front of it, delay slots,
the E bit) while it walks the program, and writes into the C++ where each flag and Q lands. A program point
reached with different timing gets its own copy. The instruction bodies are the interpreter's own, copied by
`make_core.py`.

Checked in the cloud against the interpreter: 44,000 runs over every program (the four F9 captures' registers and
VU0 data, then shaken up), all registers, flags, Q, pc and VU0 data the same. In the game the first 200 runs of
each program are checked again (see ps2_runtime.cpp, "port 4839").

Found on the way: at 0x5B0 in set A, `SUBw.w vf0, vf21, vf23w` sits beside `RSQRT Q, vf0w, vf21w`. The
interpreter lets the RSQRT read the value the upper instruction just wrote to vf0; on the PS2 vf0 can't be
written and reads 1.0. No test run reached that code (it sits past the jumps the game uses); PS2X_4839_HW_VF0=1
does it the PS2's way.

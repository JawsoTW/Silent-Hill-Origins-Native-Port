# Hand-written game functions from the fourth decomp thread (sho patches 05NN)

This thread takes the game code from 0x2A0000 to its end (0x329F2C), patch numbers 0500, 0501, ... Its patches only
add files (one `.cpp` per function, `decomp_d.h`, this README), so they apply in any order after 0308.

Most functions here call other game functions (`ps2x_decomp::Calls`). They are written straight from the game code,
quirks included: same calls in the same order with the same arguments (also registers the callee reads that the
game only leaves set by chance), same stack frame size when a stack buffer is handed on, the game's own division
results and `break 7` on a division by zero.

`decomp_d.h` (only for these files):
- `jal(rdram, ctx, runtime, fn, {args})`: `ps2x_decomp::call` that also puts the caller's s0-s7 gp sp fp ra back
  whole (128 bits). `call()` alone restores only their low 32 bits, sign-extended, so a 64-bit value a caller keeps
  in s0 (doubles, long longs) would come back changed.
- `divLo` / `divuLo`: the EE's div / divu as PS2Recomp does them (lo and hi too), `divZeroBreak`: the game's break 7.
- `tailJump`: a `j func` at the end (pc left at the callee, as the recompiled code does).

How they were tested (cloud, project folder `decomp-d/`): each one against PS2Recomp's recompiled version (upstream
e563698 with 0127-cpu-math applied, as on the PC) on 4,000 random cases. Every call either one makes goes to one fake
callee that logs the target and the argument registers that target really reads (worked out for every game function
from the ELF: `decomp-d/live.py`, `callee_masks.inc`), then answers from a hash of those (v0 / v1 / f0, every
caller-saved register clobbered, sometimes a word written through a pointer argument). Both runs must make the same
calls in the same order with the same arguments and end the same (v0, s0-s7 gp sp fp ra f0 pc, RAM, scratchpad).
A function that calls itself really runs itself on both sides. Callees that can wait (syscalls, function pointers,
hardware registers, anywhere below them) are left out for now: `call()` needs callees that finish at once.

0500 (64 functions):

| Address  | Function | Kind | What it is |
|----------|----------|------|------------|
| 0x2A0730 | ratio2A0730 | Calls | (a, b): newlib mprec's ratio() for two bigints: da = 0x2A0490(a, &ka), db = 0x2A0490(b, &kb) (doubles in 64-bit registers), k = ka - kb + ... |
| 0x2A2B30 | ResetState2A2B30 | Calls | (obj): obj->+0x40 = -1 (64-bit), obj->+0 \|= 0x240C, 0x29C620(obj), obj->+0x38 = -1; returns -1 |
| 0x2A3670 | StreamCall321A10 | Calls | (obj, ...): calls 0x321A10 with obj->+0x38 in place of obj (the other arguments as they came) and returns what it returns |
| 0x2A3690 | StreamCall321AD0 | Calls | (obj, ...): calls 0x321AD0 with obj->+0x38 in place of obj (the other arguments as they came) and returns what it returns |
| 0x2A36B0 | StreamCall321A08 | Calls | (obj, ...): calls 0x321A08 with obj->+0x38 in place of obj (the other arguments as they came) and returns what it returns |
| 0x2A8B38 | Init6AE3B8WithXY | Calls | (obj, x f12, y f13): 0x2AA1C8(obj, 0x6AE3B8), then the two floats into obj (f13 at +0x40, f12 at +0x4C; +0x44 and +0x48 = 0.0, f0 = 0.0); returns obj |
| 0x2A9D58 | SetTreeFloat54 | Calls | (node, f12): for a group node (node->+0x5C points at 8): itself on each of its children (node->+0x40: {array +0, count +4}, 0x60 bytes each, the ... |
| 0x2A9DE8 | SetTreeFloat50 | Calls | (node, f12): for a group node (node->+0x5C points at 8): itself on each of its children (node->+0x40: {array +0, count +4}, 0x60 bytes each, the ... |
| 0x2AD2E0 | IfBitSetCall2B7C48 | Calls | (obj, item, r): if bit item->+0x20 (16-bit) is set in the bit array obj->+0x68: 0x2B7C48(obj->+0, that number) and returns r; else 0 |
| 0x2AD5C8 | Call2B7CE8Id | Calls | (obj, item): returns 0x2B7CE8(obj->+0, item->+0x20 (16-bit)) |
| 0x2AD5E8 | Call2B7D08Self | Calls | (obj): 0x2B7D08(obj->+0); returns obj |
| 0x2AE098 | Call2AD538Self | Calls | (obj): 0x2AE0D0() (returns 1, result unused), then 0x2AD538(obj->+0, obj); returns 1 |
| 0x2B2F18 | InitTimer2B2F18 | Calls | (obj): fills obj with its defaults (+4 = 3, +0x10 +0x14 +0x18 +8 +0xC = 0, +0x20 = 100, +0x24 = 10, +0x1C = 100, +0 = -1), 0x2B2FE8(obj, 100, ... |
| 0x2B4740 | InLimits2B4740 | Calls | (obj): 0 for no obj; else with lim = 0x24B4B8(sp buffer {x, y}) (both gp-0x7ECC when it returns 0): 1 when obj's low 4 bits are 0 and neither x < ... |
| 0x2C0F18 | Reset2C0F18 | Calls | (obj, rec): obj->+0x11C = obj->+0x110 = 0, 0x2BDD88(obj, rec), then rec's +0x10 +0x40 +0x4C +0x34 +4 = 0; returns what 0x2BDD88 returns |
| 0x2D6B18 | Init6AEDD0 | Calls | (obj): 0x2AA1C8(obj, 0x6AEDD0); returns obj |
| 0x2DB348 | FindKey16InList | Calls | (key): 0 for no key; else the first entry of the ring list at gp-0x7028 (links 0x20 into each entry) whose 16-byte key (entry->+0) equals key ... |
| 0x2DBE10 | ResolveRef2DBE10 | Calls | (ref): when ref->+4 == 1 (by name), looks ref->+0 up with 0x2DC060(0x707C98, it): found: ref->+0 = it, ref->+4 = 0, returns ref; not found: 0. ... |
| 0x2DC060 | FindKey16InRing | Calls | (list, key): walks the ring list->+4 (links 0x20 into each entry, back to list + 4) for the first entry whose 16-byte key (entry->+0) equals key ... |
| 0x2DD1B0 | CheckAt0C | Calls | (obj): obj, or 0 when 0x2E0D88(obj + 0xC) returns -1 (all 64 bits set) |
| 0x2DDAC0 | SameRecord2DDAC0 | Calls | (a, b): 1 when the two records match: same 16-byte key at +4 (0x2DF450), same +0, same 16-bit +0xC and the same byte +0x18 apart from bit 2; else 0 |
| 0x2DDD08 | RecordInRange2DDD08 | Calls | (range, rec): 1 when rec fits range: rec->+0xC (16-bit) == range->+4, range->+8 <= rec->+0 <= range->+0xC (unsigned), same 16-byte key ... |
| 0x2DDE28 | FindKey16In6843A8 | Calls | (key): the first of the 9 entries at 0x6843A8 whose 16-byte key equals key (0x2DF450), else 0 |
| 0x2DF450 | Key16Compare | Calls | (a, b): 0 when a and b are the same pointer, else memcmp(a, b, 16) (the pointer test is on the whole 64-bit registers, as the game's beq) |
| 0x2DF6E0 | CopyGuid | Calls | (src, dst, swap): copies a 16-byte id; with swap the first three fields (4, 2, 2 bytes) are written through 0x2E1070 (a cursor on its 0x60-byte ... |
| 0x2E83A8 | Decode2E83A8 | Calls | (a, n, c, k): k as a signed byte; q = (n >> 1) / k (signed; by 0: the game's break 7); k == 1: returns 0x2E8790(a, c, q); k == 2: 0x2E88C0(a, c, ... |
| 0x2E9C60 | Call2EDCD8At2C0 | Calls | (obj): returns 0x2EDCD8(obj + 0x2C0) |
| 0x2E9D80 | Call2EDCF0At2C0 | Calls | (obj): returns 0x2EDCF0(obj + 0x2C0) |
| 0x2ED850 | Call2EE380Mode1 | Calls | (x, y): 0x2EE380(0x70E890, x, y, 1); returns 1 |
| 0x2ED880 | Call2EE380Mode0 | Calls | (x, y): 0x2EE380(0x70E890, x, y, 0); returns what it returns |
| 0x2EE1B0 | SplitBitsCall2EE1F0 | Calls | (obj, p): n = obj->+8 (byte), w = *p: returns 0x2EE1F0(obj, w & low n bits, w >> n with those bits cleared, 0) (shift counts use the low 5 bits, ... |
| 0x2F2B68 | Call2F7248Rect | Calls | (a, src): builds {w = src->+0x28, h = src->+0x2C (16-bit), (src->+0x30 << 10) / w, 1} at the bottom of its 0x20-byte frame and returns 0x2F7248(a, ... |
| 0x2F3A30 | CheckPath2F3A30 | Calls | (a, b, path): 0x81010016 unless 0x2F2058(a, b, path) and 0x2F1D10(path) (no wildcards or control chars) both say yes; then 0 when 0x2F1CA0(path) ... |
| 0x2F6E00 | ScaleCall2F6DB8 | Calls | (i, x): e = 0x686340 + i * 0x184 (16-bit fields +0x2A mul, +0x2C div): returns 0x2F6DB8(i, x * mul / div, mul) (signed divide; by 0: the game's ... |
| 0x303218 | Call24DB70On5C02D0 | Calls | (a, b, c, d): returns 0x24DB70(0x5C02D0, a, b, c, d) |
| 0x303370 | StackAllocTop | Calls | (n): takes (n + 3) & ~3 bytes off the top of the arena (top at gp-0x7320, floor at 0x6B3D54) and returns the new top; when it would pass the ... |
| 0x3033E8 | StackAllocBottom | Calls | (n): the same arena from the bottom (0x6B3D54 goes up by (n + 3) & ~3, limit gp-0x7320); returns the old bottom; when it would pass the top: puts ... |
| 0x304D90 | IndexOf304D90 | Calls | (obj, out, item): when obj and obj->+0 are set, *out == -1 and item and item->+0 are set: i = 0x3040D0(obj, item) (its index); i != -1: *out = i, ... |
| 0x304EE0 | FindOrAddEntry24 | Calls | (tab, key, kind, x, y): e = 0x304EA0(the same arguments) (a lookup); found: kind 1 sets e->+4 = 1 and e->+0x20 = y; returns e. Not found: appends ... |
| 0x3051B0 | PushNew16 | Calls | (list): n = 0x303370(16) (an allocation); with n: n's +4 +0 +0xC = 0, n->+8 = *list, *list = n, returns n; else 0 |
| 0x307218 | AttachOrStore307218 | Calls | (obj, out): with obj->+4 set: returns 0x24B670(*out, obj->+4, (word at 0x730FC8) + 0x20); else *out = that address and returns 0x730000 (what the ... |
| 0x310F90 | Init6B1028WithXY | Calls | (obj, x f12, y f13): 0x2AA1C8(obj, 0x6B1028), then the two floats into obj (f12 at +0x44, f13 at +0x40); returns obj |
| 0x313338 | FileNo313338 | Calls | (fp): newlib-style: fp->+0x54 (its reent) = _impure_ptr (0x686CCC) when 0; if that reent's +0x38 is 0, 0x3133F8(reent) (its init); returns ... |
| 0x3133F8 | sinit | Calls | (reent): newlib's __sinit: reent->+0x3C = 0x313498 (its cleanup), +0x38 = 1, the three std streams (0x313390(reent + 0x1E4 / 0x23C / 0x294, flags ... |
| 0x313B58 | smakebuf | Calls | (fp): newlib's __smakebuf as this game has it (never allocates): unbuffered streams (flag 2) just get the 1-byte buffer fp + 0x43 (size 1) and ... |
| 0x315008 | CallWithReent315030 | Calls | (x): newlib wrapper: 0x315030(_impure_ptr (0x686CCC), x, a 16-byte buffer on the stack) (the buffer is the bottom of its 0x20-byte frame, as in ... |
| 0x317238 | index | Calls | (s, c): newlib's index(), which is strchr (0x3126DC) with the same arguments |
| 0x3172D8 | strlwr | Calls | (s): newlib's strlwr: every upper-case (ctype bit 1) char (newlib ctype table 0x6B11D1, indexed by the signed char) goes through tolower ... |
| 0x317358 | strncasecmp | Calls | (a, b, n): newlib's strncasecmp with tolower (0x31E6E8) on the signed chars while comparing; the final difference is tolower of the two unsigned ... |
| 0x3175B0 | strupr | Calls | (s): newlib's strupr: every lower-case (ctype bit 2) char (newlib ctype table 0x6B11D1, indexed by the signed char) goes through toupper ... |
| 0x317630 | StrCat16 | Calls | (dst, src): appends the 16-bit string src to dst (lengths from 0x317700, copy with 0x1D7F70) and ends it; returns dst |
| 0x317828 | itoa | Calls | (v, buf, base): newlib-style itoa: for a negative v only base 10 negates it; digits (from the table at 0x687038) low first by unsigned division, a ... |
| 0x31A350 | itoa16 | Calls | (v, buf, base): itoa (0x317828) for 16-bit chars: digits from the 16-bit table at 0x687070, the same negative handling (only base 10 negates, '-' ... |
| 0x31E740 | CallWithReent31E728 | Calls | (...): newlib wrapper: 0x31E728(_impure_ptr (0x686CCC), the other arguments as they came) |
| 0x31F560 | close_r | Calls | (reent, x0): newlib reentrant wrapper: errno (0x7292B8) = 0, r = 0x321A08(...); r == -1 (64-bit) with errno set: reent->_errno = errno. Returns r |
| 0x31F5B8 | fstat_r | Calls | (reent, x0, x1): newlib reentrant wrapper: errno (0x7292B8) = 0, r = 0x321AD0(...); r == -1 (64-bit) with errno set: reent->_errno = errno. Returns r |
| 0x31F618 | Reent3_321A10 | Calls | (reent, x0, x1, x2): newlib reentrant wrapper: errno (0x7292B8) = 0, r = 0x321A10(...); r == -1 (64-bit) with errno set: reent->_errno = errno. ... |
| 0x320CC8 | ratio320CC8 | Calls | (a, b): newlib mprec's ratio() for two bigints: da = 0x3209B0(a, &ka), db = 0x3209B0(b, &kb) (doubles in 64-bit registers), k = ka - kb + ... |
| 0x320D90 | StrCpy16 | Calls | (dst, src): copies the 16-bit string src (length from 0x317700) with 0x1D7F70 (a memcpy) and ends it with a 0 char; returns dst |
| 0x3219E0 | SetErrno5Fail | Calls | (): sets errno (through __getreent, 0x312268) to 5 (EIO) and returns -1 |
| 0x325710 | Tag4Differs72D1E8 | Calls | (): 1 when the 4 bytes at 0x72D1E8 differ from those at 0x68753C, from those at the pointer in 0x6875F0, and 0x68753C's from that pointer's ... |
| 0x3257A0 | Reset72D1E8 | Calls | (): clears the word at 0x6875DC and memset(0x72D1E8, 0, 4); returns 0 |
| 0x3268C8 | Tag4Differs72D6A8 | Calls | (): 1 when the 4 bytes at 0x72D6A8 differ from those at 0x68753C, from those at the pointer in 0x6875FC, and 0x68753C's from that pointer's ... |
| 0x3291D0 | fixdfdi | Calls | (double a): libgcc's __fixdfdi: a < 0 (0x1F7BF0(a, 0) < 0): -__fixunsdfdi(0 - a) (0x1F7660 = __subdf3, 0x329270 = __fixunsdfdi), else ... |

Later batches (0501-0563, the rest of this thread's functions, including the ranges taken over from other workers): each has its own notes file here, `05NN.md`, with how it was tested, the broken copies that failed and the same table. The thread finished on 2026-11-19 with batch 0563 (decomp at 8,701 of 8,701 real functions).

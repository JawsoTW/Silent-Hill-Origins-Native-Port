# Notes 1040 to third-retest-1118

One section per batch of work, as written at the time. Put together for the GitHub copy by tools/merge_decomp.py.

---

<!-- was 1040.md -->
# Batch 1040 (seventh worker, 0x270000-0x27FFFF), 2026-11-19

1 hand-written function, 4,000 cases ALL MATCH in the full run and one at a time (cloud-tested only).
- 2742F8 CdDeviceCreate(count, a1, buffers, bufferSize, t0, name, flag, t3): makes the buffered disc device
  (0x5C bytes, its functions +0x14..+0x4C) and `count` 0x80-byte file records (+0x58; each gets the device, a
  slice of the buffers and its size, the game's unrolled store order kept), runs 274BB0 DeviceInit (must give 1),
  makes a semaphore per record (+0x60) and one at gp-0x7074, sets up the SIF (326E90, 323F00 when flagged,
  handlers 274A80 / 274B58, 326EE0), binds client 0x705448 to server 0x525446, and sends the open command at
  0x705480 through sceSifCallRpc (324BB8). A failure frees the records and the device and gives 0.

Kit (decomp-1000): new case 0x2742F8u (bump fakes, region 0x705400). harness.cpp: with bump fakes on, the fakes
for 0x273618 give 0 and 0x274BB0 gives 1, 3 times in 4. Test needs
NOFOLLOW="0x274BB0 0x326E90 0x323F00 0x323F18 0x326EE0 0x3249D8 0x3215A0".
Mutants: command words, reply check, semaphore slot, record fields, allocation hint, a3 at the file allocation,
last DMA clear all fail. Not seen: the flag check (323F00 is fake with no effect), store order inside records, a0
left as 0x700000, the 0 at sp+0.

---

<!-- was 1041.md -->
# Batch 1041 (seventh worker, 0x270000-0x27FFFF), 2026-11-19

1 hand-written function, 4,000 cases ALL MATCH in the full run and one at a time (cloud-tested only).
- 273C90 CdStreamRead(file, dest, size): the CD device's read. Checks the device's +0x44(file), cuts a read past
  the end (gives what was left), then direct mode reads whole sectors into a 16-aligned dest (else error 3 at
  +0x3C, 0), and buffered mode copies from the buffer (uncached), reads whole sectors straight into dest when it can,
  and refills the buffer for the rest. Each disc read sends {id, sectors, where} at 0x705480 with sceSifCallRpc
  (0x324BB8, function 5) under the device semaphore (gp-0x7074) after draining the file's semaphore (+0x60).
  Sizes and positions are handled as the game's 64-bit registers (slt / sltu / sltiu are 64-bit in PS2Recomp too).

Kit (decomp-1000): new case 0x273C90u (buffers of whole sectors, pos <= end, small semaphore counts on the stack).
Test needs NOFOLLOW="0x321360 0x321390 0x321340 0x321B90" (kernel semaphore syscalls, the data cache).
Mutants: the cut, +0x40 / +0x3C, the end clamp after a copy, the direct-read threshold, the command words, the
done call, the +0x20 copy all fail. Not seen (no effect with fake callees): a3 / a2 left at fake calls, one wait
too many in the drain, the uncached mirror bit, <= vs < at the copy size, and +0x6C = 0 vs the in-sector place after
a refill (the next copy works it out again).

With this batch 0x270000-0x27FFFF has no unwritten real functions left.

---

<!-- was 1042.md -->
# Batch 1042 (seventh worker, packet builders taken from the fourth worker), 2026-11-19

1 hand-written function, 4,000 cases ALL MATCH (cloud-tested only), tested with the sixth worker's packet kit
(decomp-0900, every callee fake and logged with a0-t3 and the memory they point at).
- 2694A8 BeginEffectMaterialPacket(mat): the 0x267D60 family. The effect e = *(*(mat+0x2C)+8 + 0x6B3888) gives a
  second texture link (e+0x40), two 0x40-byte blocks e+0 / e+4 (a missing one is an identity-like block in the
  frame), and GS values e+0x68 / +0x70 (0x1000000 means 0x6B34E8) / +0x78. 0x22EF58(0, 0x27) and 0x21 quads of
  effect registers, then the 0x260770 packet from its first GIF tag, then 0x22EF58(0, 3) and FOGCOL back.
  t0 is left as 0x6B34E8 at the first callee (the kit logs it).

Kit: my copy of decomp-0900 with case 0x2694A8u; the case is in decomp-1000/kit0900_cases_seventh.inc (append it to
decomp-0900/c_cases.inc to rerun). Mutants: fog substitution, block rows, the block's 0x20003, clamp bits, raster
size check, raster kind, a missing block, t0, the 0x48 value, the tag count, gp-0x7B80 all fail. f0 = mat+0x1C at
the end is kept as the game does it but the kit does not compare f0.

---

<!-- was 1043.md -->
# Batch 1043 (seventh worker, packet builders taken from the fourth worker), 2026-11-19

1 hand-written function, 4,000 cases ALL MATCH (cloud-tested only), tested with the sixth worker's packet kit.
- 26A028 BeginFogEffectMaterialPacket(mat): the 0x267D60 family with one texture: the effect's source through
  0x267078 into the frame, the far plane cache at gp-0x78BC / -0x78C0, the texture link (e+4 or the base's first
  word, stored at mat+0x40) with 0x260770's texture state, 0x22EF58(0, 0x21) and 0x1A quads of fog/alpha
  registers, the 0x260770 packet from its first GIF tag, then 0x22EF58(0, 4) and ALPHA_1 / TEST_1 back.

Kit: case 0x26A028u in decomp-1000/kit0900_cases_seventh.inc (append to decomp-0900/c_cases.inc to rerun).
Mutants (link fallback, mat+0x40, far check / near offset, raster kind 5, a filter case, the clamp flag, the alpha
words, the tag count, ALPHA_1 address, a2 at 0x267078) all fail.

---

<!-- was 1044.md -->
# Batch 1044 (seventh worker, packet builders taken from the fourth worker), 2026-11-19

1 hand-written function, 4,000 cases ALL MATCH (cloud-tested only), tested with the sixth worker's packet kit.
- 26AA28 BeginTwoTextureFogMaterialPacket(mat): the 0x267D60 family: the effect's source through 0x267078, the two
  textures as 0x2694A8, 0x22EF58(0, 0x28) and 0x22 quads (FOGCOL_2 e+0x30, TEX0_2, FOGCOL, TEX0_1, the blend
  quad, the 0x267078 output with e+8 in, the 0x62C4D0 quad, DIRECT 6, 0x43 e+0x28, CLAMP_2, 0x48, TEX1_2, 0x4F),
  the 0x260770 packet from its first GIF tag, then 0x22EF58(0, 3) and FOGCOL back. a3 / t0 at 0x267078 and t2 = 0
  at 0x22E5F8 are left as the game leaves them (the kit logs a0-t3).

Kit: case 0x26AA28u in decomp-1000/kit0900_cases_seventh.inc. Mutants (t0, a3, t2, the ELF quad, e+8 packing, the
0x48 value, FOGCOL_2, the tag count, the t2 link) all fail.

---

<!-- was 1045.md -->
# Batch 1045 (seventh worker, packet builders taken from the fourth worker), 2026-11-19

1 hand-written function, 4,000 cases ALL MATCH (cloud-tested only), tested with the sixth worker's packet kit.
- 26B540 BeginBlockEffectMaterialPacket(mat): the 0x267D60 family. The effect's block e+0 (or an identity-like
  block in the frame), the material's own texture link with 0x260770's texture state, 0x22EF58(0, 4) and UNPACK
  {0x10000003, 0x6C0303BC01000404} with rows 0 / 1 / 3 of the block, then 0x22EF58(0, 0x12), the tag
  {0x1000000F, 0} and the 0x260770 packet from its first GIF tag. Returns 1.

Kit: case 0x26B540u in decomp-1000/kit0900_cases_seventh.inc (all four packet-builder cases are there now; append
the file to decomp-0900/c_cases.inc to rerun). Mutants (block rows, the block's defaults, the tag counts, raster
kind, clamp, gp-0x6F38) all fail.
With this batch the four packet builders taken from the fourth worker (2694A8, 26A028, 26AA28, 26B540) are done.

---

<!-- was 1100.md -->
# 1100: 52 functions of 13-42 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1100, kit decomp-h = a copy of
  the fourth thread's decomp-d kit plus h_cases.inc for these functions). Bodies written in decomp-h/gen/b1100a.py and
  b1100b.py, wrapped into files by gen/mk.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match (v0, s-regs,
  gp/sp/fp/ra, f0, RAM, scratchpad, and each call's target and arguments). v1 and the stack are not compared.
- Partly tested: InitSlots7214C8 only ever saw one CreateSema result in the kit (its slot set-up path or its fail path
  only). The stream-tag readers (0x30D090 ... 0x30DCD0) get the right tag from the fake callee half the time (new
  kit switch g_hOutWord), so both paths run.
- New PS2Recomp quirk row: bltz / bgez test only the low 32 bits (5 functions, marked in the files).
- Not done here (left for later batches): the hardware-register / COP0 / VU0 functions and the split leftovers
  (0x2F1BD8, 0x309840, 0x326F58: middles of other functions).

| Address  | Function | Kind | What it is |
|----------|----------|------|------------|
| 0x2F0D28 | OpenStreamChecked | Calls | (desc): 0x81018001 when not initialised (the word at 0x686338 is 0); 0x81010016 unless desc->+4 is 2 or 3 and desc->+8 is 0; h = 0x2F7E58(desc), ... |
| 0x2F1AA0 | TakeResult70F100 | Calls | (wait, &value, &extra): -1 when nothing is pending (0x70F100->+4 is 0); value = it; then waits on the semaphore at 0x70F628 (0x321360) or, without ... |
| 0x2F23C8 | FlushChannel | Calls | (i): channel i (0x898 bytes each) of the table at 0x71B748: when +0x800 (bytes waiting) > 0 and +0x894 is 1, 0x2F67F0(i, channel + 0x400, waiting, ... |
| 0x2F2570 | NextOrError | Calls | (a, b, &err): r = 0x2F2458(a, b, &err); when r is 0x7FFFFFFF, err = 0x81019002; returns r |
| 0x2F2AD8 | CountChain | Calls | (a, start): follows the chain from start with 0x2F2570(a, x, &err) (a 0x40-byte stack frame) and counts the links: 0 for start -1; returns err ... |
| 0x2F3988 | StartChannel | Calls | (i): 0x81010013 unless 0x2F7DE8(i) works; 0x81019003 unless 0x2F6538(i) works and channel i (0x898 bytes each at 0x71B748) +0x888 is not 1; ... |
| 0x2F67B0 | ScaledCall2F7B00 | Calls | (i, buf, count, n): with unit = the halfword at +0x2A of entry i (0x184 bytes each) of the table at 0x686340, returns 0x2F7B00(i, buf, count * ... |
| 0x2F67F0 | ScaledCall2F7B20 | Calls | (i, buf, count, n): with unit = the halfword at +0x2A of entry i (0x184 bytes each) of the table at 0x686340, returns 0x2F7B20(i, buf, count * ... |
| 0x2F7118 | InitSlots7214C8 | Calls | (): clears the word at 0x686648, creates a semaphore (0x321320, max 0x7F, init 0, attr 0x6B01B8, in a 0x30-byte stack frame) and keeps its id at ... |
| 0x2F9A98 | ResetByMode | Calls | (obj, ...): 0x2F9480(obj) when obj->+0x40->+0x184 is 3, else 0x2F95F0(obj) (a1, a2 passed through, a3 = obj) |
| 0x2FA758 | StepDecode | Calls | (dec, n, go): when go is set: mode 3 (dec->+0x184) runs 0x2F9FB8(dec, the buffer +0x1D4 when +0x160 is 3 else +0x1C8, n - 1, a3 = n); other modes ... |
| 0x2FDDC8 | ReportFormatted | Calls | (obj, fmt, args): formats into a 0x100-byte buffer on the stack (0x323AA8(buf, 0x100, fmt, args), a vsnprintf), then returns 0x2FDD70(obj, buf) |
| 0x301FC0 | StartPicture | Calls | (r): +0xFC = 0, +0x864 = 1, +0x85C = +0x860 + 1; reads fields of 1, 5, 6, 1, 6, 6 bits (dropped), +0x1B4 = 1 bit, +0x1B8 = 1 bit (bit reader ... |
| 0x3029B8 | ReadHeaderFields154 | Calls | (r): skips 3 bits; when the next bit is set reads two 8-bit values (dropped) and a third into +0x154; then +0x158 = 14 bits, skips 1, +0x15C = 14 ... |
| 0x302A48 | SkipHeaderFields | Calls | (r): reads and drops fields of 1, 8, 1, 7, 1, 20, 1, 22, 1 and 22 bits (bit reader 0x300488); returns the last |
| 0x307280 | NewListHead | Calls | (owner, &out, size, tag): 0x22EF58(0, 0x80), n = 0x22F778(size + 0x18, 0) (an allocation); *out = n and its fields +4 = 0, +0 = 0, +0xC = ... |
| 0x309738 | SetUpAndRegister | Calls | (obj): 0x309820(obj), then 0x2AD5A0(obj->+0, obj); returns 1 |
| 0x30D090 | ReadType3Word | Calls | (obj, s): tag type 3 version 0 (as ReadTypeCThen2D6B18), then reads 4 bytes into obj (0x249EF8(s->+0, obj, 4)); s->+4 += 8 and 1 when that worked, ... |
| 0x30D130 | ReadType1Half | Calls | (obj, s): tag type 1 version 0, then reads 2 bytes into obj (0x249E58(s->+0, obj, 2)); s->+4 += 6 and 1 when that worked, else 0 |
| 0x30D690 | WriteType12 | Calls | (obj, s): writes the tag 0x12 (version 0) with 0x249E08(s->+0, &tag, 4) when the stream s->+0 is set (0 when that fails), then ... |
| 0x30D718 | WriteType13 | Calls | (obj, s): writes the tag 0x13 (version 0) with 0x249E08(s->+0, &tag, 4) when the stream s->+0 is set (0 when that fails), then ... |
| 0x30D998 | ReadTypeCThen2D6B18 | Calls | (obj, s): reads the stream's 4-byte tag (0x249EF8(s->+0, &tag, 4), a 0x40-byte stack frame); 0 unless it worked and the tag is type 0xC, version ... |
| 0x30DA20 | ReadTypeDThen311298 | Calls | (obj, s): reads the stream's 4-byte tag (0x249EF8(s->+0, &tag, 4), a 0x40-byte stack frame); 0 unless it worked and the tag is type 0xD, version ... |
| 0x30DC38 | ReadType12Value | Calls | (obj, s): tag type 0x12 version 0, then v = 0x30ABD8(&value, s) must work; 0x30F7E8(obj, value), s->+4 += 4, 1 |
| 0x30DCD0 | ReadType13Object | Calls | (obj, s): tag type 0x13 version 0, then 0x30AFB8(&value, s) must work; 0x2D6080(obj, value), 0x2D68E8(value) (drops the reference), s->+4 += 4, 1 |
| 0x312048 | CloseStream | Calls | (s): frees its buffer (0x2DC200(s->+0x10)) unless s->+0xC says it is not owned, then 0x321170(s->+0) and 0x321130(s->+0) (delete the thread / ... |
| 0x3120A0 | CreateSemaphore | Calls | (out, max, init): CreateSema (0x321320) with a SemaParam in a 0x40-byte stack frame (+4 init count, +8 max count); *out = the id; returns out, or ... |
| 0x313AD0 | fwrite | Calls | (buf, size, count, fp): newlib fwrite: one iovec {buf, size * count} in a 0x60-byte stack frame for __sfvwrite (0x31F798(fp, &uio)); returns count ... |
| 0x313F10 | sprintf | Calls | (buf, fmt, ...): newlib sprintf: a string FILE in a 0xE0-byte stack frame (_p = _bf._base = buf, _w = _bf._size = 0x7FFFFFFF, flags 0x208, _data = ... |
| 0x314098 | StreamWrite | Calls | (fp, buf, n): newlib __swrite: in append mode (__SAPP, 0x100) first seeks to the end (0x31F618(fp->_data, fp->_file, 0, 2)); clears __SOFF ... |
| 0x314E00 | sprintfWide | Calls | (buf, fmt, ...): newlib a sprintf that ends with two 0 bytes: a string FILE in a 0xE0-byte stack frame (_p = _bf._base = buf, _w = _bf._size = ... |
| 0x314EB8 | atexit | Calls | (fn): newlib atexit: adds fn to the reent's exit-function block (reent->+0x148, the built-in one at +0x14C the first time; a new 0x88-byte block ... |
| 0x315610 | ReleaseRecursiveLock | Calls | (): counts the word at 0x687034 down; at 0 the owner word 0x687030 becomes -1 and the semaphore at 0x687618 is signalled (0x321340); returns the ... |
| 0x317200 | ReentWrapper316FF0 | Calls | (a, b, c): newlib's plain wrapper of a reentrant call: returns 0x316FF0(_impure_ptr (the word at 0x686CCC), a, b, c) |
| 0x317470 | strstr | Leaf | (s, find): newlib strstr: the first place in s where the string find starts (s itself when find is empty), or 0 |
| 0x31E6B0 | ReentWrapper31E480 | Calls | (a, b, c): newlib's plain wrapper of a reentrant call: returns 0x31E480(_impure_ptr (the word at 0x686CCC), a, b, c) |
| 0x31FDF0 | Balloc | Calls | (reent, k): newlib Balloc: a bigint with room for 1 << k words, from the free list k of reent->+0x4C (made with calloc 0x31E1F0(reent, 4, 16) the ... |
| 0x3229F8 | PutCharCrLf | Calls | (c): writes c with 0x322910; a newline (10) goes out as 13 then 10 |
| 0x323AF0 | PrintfWith323A08 | Calls | (fmt, ...): with interrupts off (0x326E90; back on with 0x326EE0 when they were on), runs the formatter 0x322C98(0x323A08, &state (a 0 word), -1, ... |
| 0x323B70 | PrintfWith323A30 | Calls | (fmt, ...): with interrupts off (0x326E90; back on with 0x326EE0 when they were on), runs the formatter 0x322C98(0x323A30, &state (a 0 word), -1, ... |
| 0x323EC8 | StopTimerAlarm | Calls | (): 0x321E28(5), 0x321050(5, the word at 0x72A014), then clears the word at 0x687550; returns what 0x321050 gave |
| 0x324650 | GetEntry64 | Calls | (table, i): entry i (0x40 bytes each) of the array at table->+0x1C when 0 <= i < table->+0x20; else returns what 0x324620 gives (the error path; ... |
| 0x324760 | SendRpc8With | Calls | (a0, a1, a2, req): 0x324158(0x80000008, req, 0x40, req->+0x24, t0 = req->+0x28, t1 = req->+0x2C); returns 0x800 when that gives 0, else 0 |
| 0x3248C8 | SendRpc8 | Calls | (a0, a1, a2, req): 0x324158(0x80000008, req, 0x40, 0, t0 = 0, t1 = 0); returns 0x800 when that gives 0, else 0 |
| 0x324B28 | CopyRequestToSlot | Calls | (req): slot = req->+0x34, q = slot->+0x40: appends slot to q's list (first q->+0xC, last q->+0x10, link +0x3C), copies the request fields into the ... |
| 0x326F98 | FindWord | Leaf | (p, end, value): the first word from p on that equals value (whole registers compared, as the game does), checking p before testing p < end each ... |
| 0x328050 | TimeToCycles | Calls | (sec, usec): the bus clock count for a time: sec * 147456000 + (usec * 147456000) / 1000000 (64-bit; the division is 0x1F6C28, __udivdi3) |
| 0x3283A0 | ClearTable72FB48 | Calls | (): clears the words at 0x6885B0 and 0x6885B4, then memset(0x72FB48, 0, 0x200) as a tail call (0x3124F4) |
| 0x328480 | SendRequest1 | Calls | (id, b, c): puts {id & 0xFFFF, b, c, 0x2072FD48 (the buffer 0x72FD48 seen uncached)} in a 0x20-byte stack frame and returns 0x321750(1, &those) |
| 0x328530 | SendRequest5 | Calls | (a, b, size): puts {a, b, size & 0xFFFF} in a 0x20-byte stack frame and returns 0x321750(-5, &those) |
| 0x328568 | SendRequest6 | Calls | (a, b, size): puts {a, b, size & 0xFFFF} in a 0x20-byte stack frame and returns 0x321750(-6, &those) |
| 0x328720 | DispatchByMode | Calls | (): when 0x321780() returns 0x2000000, returns 0x328760(); else returns 0x321790() (registers passed through) |

---

<!-- was 1101.md -->
# 1101: 29 functions of 42-58 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1101, kit decomp-h).
  Bodies in decomp-h/gen/b1101a.py and b1101b.py (gen/mk.py makes the files).
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match (v0, s-regs,
  gp/sp/fp/ra, f0, RAM, scratchpad, and each call's target and arguments). v1 and the stack are not compared.
- Partly tested: BindRpc701 and InitTtyRpc only saw one result (the RPC bind / id never failed in the kit); TtyRead
  and BindRpc701 always get a ready channel / server (with none they wait forever, in the game too).
- Kit changes (decomp-h): SignalException stub (code after a function's return in the recompiled reference may trap),
  more globals in h_cases.inc.
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md now lists the 1101 files too.
- Left out: 0x321EF8 (a thread loop that never returns; the kit cannot run it).

| Address  | Function | Kind | What it is |
|----------|----------|------|------------|
| 0x2F0C50 | ShutdownStreamSystem | Calls | (): 0x81018001 when not running (0x686338); else stops a pending request (0x2F1B70(0, 0) when 0x70F104 is set), ends the stream thread (0x70F620: ... |
| 0x2F0E00 | PostRequest3 | Calls | (file): posts request 3 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 when the handle h = 0x2F7F78(file) is negative; ... |
| 0x2F0EB0 | PostRequest4 | Calls | (file): posts request 4 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 when the handle h = 0x2F7F78(file) is negative; ... |
| 0x2F0F60 | PostRequest2 | Calls | (file, x): posts request 2 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 when the handle h = 0x2F7F78(file) is negative; ... |
| 0x2F1358 | PostRequest8Named | Calls | (file, name): as PostRequest3 with request 8, after checking strlen(name) (0x312AE0) is below 0x80 (else 0x8101005B); the name is copied to ... |
| 0x2F2880 | CountUsedBlocks | Calls | (i, &err): err = 0; for every block number from channel i's +0x890 (0x898-byte channels at 0x71B748) below the limit +0x170 of table entry i ... |
| 0x2F6418 | OpenFileInChannel | Calls | (i, path): StartChannel (0x2F3988(i)), then 0x2F3A30(i, path, &found) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) (a 0x2D0-byte stack frame); any ... |
| 0x2F6FC0 | PickNewerSector | Calls | (): clears the word at 0x686648 (the newest number), waits on the semaphore 0x7214C0, 0x321B90(0x7235C0, 0x7236BF) (cache range), then picks the ... |
| 0x2F7560 | ReadSlotDirectory | Calls | (i): with slot i (0x24 bytes at 0x7214C8) and its handle (+4): 0 when 0x2F8550(handle) says 3; else clears the words at 0x721558 and 0x721554, ... |
| 0x2F8488 | QueryRpc1302 | Calls | (x): 0 unless the RPC is up (0x686660); under the semaphore 0x727B80: the word at 0x7257C0 = x, then the RPC call 0x324BB8(0x7256C0, 0x80001302, ... |
| 0x2F87F0 | BindRpc701 | Calls | (): 0x324390(0), then binds the RPC client 0x727C40 to server 0x80000701 (0x3249D8(client, id, 0)) until its server field (+0x24) is set, waiting ... |
| 0x2F9B60 | EndPicture | Calls | (dec): in mode 3 with an error pending (+0x130), reports 0x6B0678 (0x2FDD70) and clears it; picks the output by the mode (+0x184): 2 = +0x1F0, 1 = ... |
| 0x2FA698 | FinishDecode | Calls | (obj): with dec = obj->+0x40: 0 unless dec->+4 and dec->+8 are set; reports 0x6B0708 (0x2FDD70(dec, ..., a2 = +0x128)) when +0x130 is set, else ... |
| 0x3006D8 | BeginField | Calls | (dec, out, &mode, pair, &flags): marks the current field (dec->+0x820) of dec (+0x6DC of its 0x140-byte record = 1) and +0x1C0 = 1; for a ... |
| 0x3085F8 | SetRasterLayout3 | Calls | (obj, w, h, d): 0 unless obj is set, w > 0, h >= 3, d > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj) must make one, else 0) ... |
| 0x3086D0 | SetRasterLayoutC | Calls | (obj, w, h, d): 0 unless obj is set, w > 0, h >= 2, d > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj) must make one, else 0) ... |
| 0x3087A0 | SetRasterLayout10 | Calls | (obj, w, h): 0 unless obj is set, w > 0, h > 0; the record r = 0x304358(obj) (when there is none, 0x308368(obj) must make one, else 0) must have ... |
| 0x30D7A0 | WriteType1E | Calls | (obj, s): when the stream s->+0 is set, writes the tag 0x1E, then 3 and obj->+0x44 (0x249E08(stream, &word, 4) each, in a 0x40-byte stack frame; 0 ... |
| 0x3120E8 | CreateStreamThread | Calls | (s, arg, priority, stackSize): the stack is s->+0x10 when set (+0xC = 1, not owned), else a new one from 0x2DC258(stackSize, 0x30800) (+0xC = 0); ... |
| 0x31E1F0 | _calloc_r | Calls | (reent, n, size): newlib _calloc_r: p = _malloc_r(reent, n * size) (0x31D0D8); clears the chunk's usable size (from the header word before p): up ... |
| 0x322780 | TtyRead | Calls | (buf, n): reads up to n characters from the TTY channel (record at 0x729C28): for each, waits until the channel has one (+4 set), copies the byte ... |
| 0x322850 | InitTtyRpc | Calls | (): 0x3215A0(0), then the TTY channel record at 0x729C10: +0 = 0x328480(0x210, record, 0x322470) (0 when negative); +4/+8/+0xC = 0, +0x14 = ... |
| 0x322948 | TtyPutChar | Calls | (c): adds c to the line buffer at 0x729EC0 (length at 0x68754C); when it holds 0x7E already it is sent first (ends with a 0 at +0x7F, ... |
| 0x324558 | AllocIdSlot | Calls | (table): with interrupts off (0x326E90 ... 0x326EE0), takes the first free one of table->+8 slots (0x40 bytes each at table->+4, free when bit 0 ... |
| 0x3247A0 | SendRequestC | Calls | (req, id): e = 0x324650(id, req->+0x10 >> 16) when bit 2 of req->+0x10 is set, else 0x324620(id); copies req's +0x14, +0x1C into e, +0x20 = ... |
| 0x324908 | SendRequest9 | Calls | (req, id): e = 0x324620(id) (the slot); e->+0x1C = req->+0x1C, +0x14 = req->+0x14, +0x20 = 0x80000009; with r = 0x324878(req->+0x20, id), +0x24 = ... |
| 0x327228 | RestoreHandlers687DC8 | Calls | (): when 0x3271C0() says so (else returns 0x680000, as the game leaves it): 0x327158 for the handler pairs at 0x687DC8 and +8, copies 0x7A8 bytes ... |
| 0x327DA8 | StartTimer | Calls | (id): the timer record at (id >> 10) * 64: 0x80008002 when id is negative or its low 10 bits are not the record's +8; 0x80000010 when it is the ... |
| 0x328648 | RestoreHandlers688938 | Calls | (): 0x328638 for the handler pairs at 0x688938, +8 and +0x10 (copying 0x330 bytes from 0x6885B8 to 0x80075000 with 0x3285E0 and flushing the ... |

---

<!-- was 1102.md -->
# 1102: 31 functions of 59-72 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1102, kit decomp-h).
  Bodies in decomp-h/gen/b1102a.py and b1102b.py (gen/mk.py makes the files).
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match (v0, s-regs,
  gp/sp/fp/ra, f0, RAM, scratchpad, and each call's target and arguments). v1 and the stack are not compared.
- Kit change (decomp-h harness.cpp): fake callees now answer differently from case to case (a per-case seed); before,
  the first call of every case got the same fake answer, so some paths were never taken. 1100-1102 were re-run with
  it: all match except RestoreHandlers687DC8 (1101), whose return value was wrong (it returns 0, the loop's last
  test, not the last call's result): fixed in src and re-tested. Also g_hOutWord2 (two stream tag types) and more
  globals / cases in h_cases.inc.
- Partly tested: LoadChannelHeader / WriteChannelHeader only saw one result (the header read / write never failed).
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md lists the 1102 files too.
- Left out: 0x326FF0 (loops over a kernel memory search syscall, 0x326FD8, that the kit cannot answer).

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F0030 | WriteRecordTable | (table, stream): writes a 0 tag word (0x249E08(stream, &tag, 4), an 0x80-byte stack frame), then the header (0x2EF478( |
| 0x2F1020 | PostRequest5Named | (file, name, x, y, z): posts request 5 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 |
| 0x2F1140 | PostRequest6Named | (file, name, x, y, z): posts request 6 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 |
| 0x2F1260 | PostRequest7Named | (file, name): posts request 7 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 |
| 0x2F1570 | PostRequestBNamed | (file, name): posts request 11 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 |
| 0x2F1668 | PostRequestCNamed | (file, name, mode): posts request 12 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 |
| 0x2F1768 | PostRequest9TwoNames | (file, name, name2): posts request 9 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 |
| 0x2F22A8 | LookupBlock | (i, offset, err): the block entry for offset in channel i: the 0x100-entry page offset >> 16 (signed) is loaded into the |
| 0x2F2458 | LookupBlockData | (i, offset, err): b = LookupBlock (0x2F22A8(i, offset, err)); 0 when that set *err; when block b is not the one held |
| 0x2F4A30 | StatFileInChannel | (i, path, out): StartChannel (0x2F3988(i)), then 0x2F3A30(i, path, &found) and 0x2F3D08(i, &found, &entry, 0, t0 = 0) (a |
| 0x2F6578 | LoadChannelHeader | (i): reads the channel header (0x2F7968(i, 0x720CC0, 0, 1, t0 = 0)); 0 when that fails, else its 0x184 bytes are copied |
| 0x2F6690 | WriteChannelHeader | (i): fills the sector buffer 0x720CC0 with 0xFF (0x800 bytes, memset 0x3124F4), copies channel i's 0x184-byte entry of |
| 0x2F7460 | ReadSlotDirectory4 | (i): as ReadSlotDirectory with request 4: 0 when 0x2F8550(handle) says 3; else copies the slot's +8, +0xC and +0x10 to |
| 0x2F7638 | ReadSlotDirectory2 | (i): as ReadSlotDirectory (slot i of the 0x24-byte table at 0x7214C8, handle at +4): 0 when 0x2F8550(handle) says 3; |
| 0x2F7860 | ReadSlotDirectoryA | (i, out): as ReadSlotDirectory with request 10 (0x80-byte stack frame): 0 when 0x2F8550(handle) says 3; else clears the |
| 0x2F7E58 | OpenSlot | (desc): i = 0x2F7E20(desc) (a free slot), -1 when negative; builds a request on the stack (a 0x70-byte frame): desc's four |
| 0x2F8550 | GetSlotState | (i): 0x321B90(0x727AC0, 0x727B40) (cache range), 0x326E90(), copies the 64 bytes at 0x727AC0 to 0x727B40, 0x326EE0() |
| 0x302AE0 | ReadQuantMatrices | (dec): the number of matrices: with +0x14C set, 1 unless +0x194 is set (then 3 when +0x188 is set, else 2); without, |
| 0x30DD70 | ReadType1EThen2D6B18 | (obj, stream): reads a tag word (0x249EF8(stream->+0, &w, 4)) that must be type 0x1E version 0; then a type 3 version 0 |
| 0x314CB0 | __sccl | (tab, fmt) (newlib scanf): builds the 256-entry character class table for a %[ conversion from fmt (just past the '['): |
| 0x317E88 | BufferedWrite728FE8 | (fd, data, n, flush): a 0x80-byte write buffer at 0x728FE8 (count word 0x687060, write pointer 0x687064): with flush |
| 0x319258 | BufferedWrite729068 | (fd, data, n, flush): a 0x80-byte write buffer at 0x729068 (count word 0x687068, write pointer 0x68706C): with flush |
| 0x31AB48 | BufferedWrite729238 | (fd, data, n, flush): a 0x80-byte write buffer at 0x729238 (count word 0x6870BC, write pointer 0x6870C0): with flush |
| 0x31FED0 | multadd | (ptr, b, m, a) (newlib dtoa): b = b * m + a on the 16-bit halves of each 32-bit word; a carry out of the top word is |
| 0x320498 | pow5mult | (ptr, b, k) (newlib dtoa): b * 5^k: first by 5, 25 or 125 for k & 3 (multadd 0x31FED0 with the table at 0x6B2398), then by |
| 0x321FD0 | StartTtyThread | (): -1 when the TTY thread (id at 0x687548) runs already (above 0); CreateSema (0x321320) with a SemaParam at sp+0x30 |
| 0x324F10 | SifCallRpcRetry | (a0..t3, stack args s0, s1): calls 0x324BB8 (SifCallRpc) with the same eight register arguments and the first stack |
| 0x3267C8 | BindRpc80000006 | (): 0 when bound already (the word at 0x6875F8 not negative); else binds the RPC client 0x72D680 to server 0x80000006 |
| 0x326D80 | LoadModuleNamed | (name): 0 (with the message 0x6B2A60 printed, 0x323AF0) when the prefix 0x6B2A50 plus the name would not fit the |
| 0x327ED8 | SetTimerHandler | (id, time, handler, arg): the timer record at (id >> 10) * 64, checked as StartTimer (0x80008002, 0x80000010 for the one |
| 0x3282B0 | AddAlarm | (time, handler, arg): 0x80000016 without a handler; takes a record from the free list at 0x72FB40 (0x80008005 when it |

---

<!-- was 1103.md -->
# 1103: 22 functions of 73-86 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1103, kit decomp-h).
  Bodies in decomp-h/gen/b1103a.py and b1103b.py (helpers shared with later batches in gen/h_common.py).
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code, with the per-case
  fake callee answers; all match.
- Quirks: the bltz / bgez (and blez) low-32-bit row in RECOMP_QUIRKS.md lists the 1103 files too.
- Left out: 0x302808 (the MPEG start code search loops until the bit reader finds a code; with test data it may never
  end).

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F1440 | PostRequestANamed | (file, name, x, y, z, w): posts request 10 to the stream thread: 0x81018001 when not ready (0x686338), 0x81018002 |
| 0x2F2620 | SetBlockData | (i, offset, value, err): as LookupBlockData, b = LookupBlock (0x2F22A8(i, offset, err)) and block b brought in (flushed |
| 0x2F2750 | FindFreeBlock | (i, err): scans channel i's blocks from its cursor (+0x890 of the 0x71B748 table) up to the block count (+0x170 of the |
| 0x2F4300 | CountUsedInChain | (i, sector, n, err): walks n entries of a block chain from sector: each sector (0x2F6D78(i, 0x71C880, sector, 1), -1 with |
| 0x2F4900 | SetFileTime | (i, path, time): finds path in channel i (0x2F2958(i, &found, path, 0), a 0x430-byte stack frame; its error is returned), |
| 0x2F5AC8 | ChangeDirectory | (i, path, out): resolves path in channel i (0x2F3A30(i, path, &found), a 0x2E0-byte stack frame; its error is returned); |
| 0x2F6C38 | ReadCachedSector | (i, out, sector): sector + the channel's first sector (+0x34 of the 0x686340 table) is copied (0x400 bytes, 32 at a time) |
| 0x2F7728 | ReadSlotDirectory6 | (i): as ReadSlotDirectory with request 6: 0 when 0x2F8550(handle) says 3; 0 with the message 0x6B01D0 (0x323AF0) unless |
| 0x2F7CB8 | ReadSlotDirectory9 | (i, x): as ReadSlotDirectory with request 9 (0x80-byte stack frame): 0 when 0x2F8550(handle) says 3; else the request |
| 0x2F8358 | SendRpc1301 | (req, buf, end): 0 when the RPC is not bound (0x686660); under the semaphore 0x727B80 (0x321360 / 0x321340) the block at |
| 0x2F8668 | SendRpc131C | (handle, kind, req, data, t0): 0 with the message 0x6B0458 (0x2F87C8) when the request's length (req->+0) is above 0x2080; |
| 0x2FDAC8 | SetTexturePacket | (obj, reg, data, w, x): (64-bit) the key for GS register reg (below 10): data shifted into place by the register's mask |
| 0x302060 | ReadPictureHeader | (dec): MPEG picture header (0x300488 reads n bits): temporal reference (10), type (3, +0x160), vbv delay (16); for P and B |
| 0x304120 | CheckStreamsIdle | (set): 0x303C60(set); every stream of the set (set->+4 of them, 0x28 bytes each at set->+8, each with a queue at +0x1C) |
| 0x305060 | ReleaseNode | (tree, node, owner): drops one reference of the node's entry (0x304EA0(node->+0x1C->+8, owner), +8); when it reaches 0 the |
| 0x307318 | SetRasterFormat | (raster, x): prepares the raster's data (0x307140(data, raster), 0x307200(data), 0x307208(raster), 0x307218(data, x), |
| 0x315030 | _findenv_r | (reent, name, offset) (newlib): under the environment lock (0x31FDE0 / 0x31FDE8) looks name (up to any '=') up in |
| 0x320598 | __lshift | (ptr, b, k) (newlib dtoa): b << k bits: a new Bigint big enough (Balloc 0x31FDF0 with b's k grown until maxwds fits), |
| 0x323FE0 | SendPacketDma | (dest, flags, packet, size, data, dataDest, dataSize): 0 unless 16 <= size <= 0x70; the packet's first word keeps its |
| 0x3249D8 | SifBindRpc | (client, id, mode): clears client->+0x10 and +0x24; takes a request slot (0x324558(0x72BA40), -1 without one): client->+0 |
| 0x326BD8 | LoadModuleRequest | (path, argLen): 0x3283D8(0, 0) and (1, 0), 0x3215F0(), then the IOP load request at 0x72D6C0: the path (without its 0) at |
| 0x328180 | AddAlarmLocked | (time, handler, arg): AddAlarm with interrupts held (0x326E90 / 0x326EE0 when it was enabled) and the other timer calls |

---

<!-- was 1104.md -->
# 1104: 15 functions of 90-101 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1104, kit decomp-h).
  Bodies in decomp-h/gen/b1104a.py and b1104b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Fixed before they matched: SortByKey and TtyRequestDone returned the wrong v0 on one path (the game's v0 there is a
  value loaded in a branch delay slot); _malloc_trim_r and ungetc read an argument after a call had changed it;
  WriteSlotData's message call needed the game's t3 / t4 (the printf reads them).
- Kit additions (decomp-h): g_hPtrTarget (one callee, an allocator, always answers a test window pointer; __mdiff's
  Balloc), cases for the slot data / info functions (small units, data in the window), __mdiff and __b2d (short
  bigints).
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md lists MatchWildcard, __mdiff, TtyRequestDone and
  QueryDeviceRpc too.
- Left out: 0x322608 TtyWrite (waits for the TTY interrupt handler to clear 0x729C1C, so it cannot end in the kit) and
  0x324394 (a wrong split inside 0x324390).

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F1D70 | MatchWildcard | (name, pattern): whether name matches pattern with '?' (any one character, or the end) and '*' (any run): the literal |
| 0x2F2058 | MakeFullPath | (i, path, out): 0 when path is 0x80 bytes or more (strlen 0x312AE0); out = channel i's current directory (+0x808 of the |
| 0x2F2958 | ReadDirEntry | (i, out, sector, index): follows the chain from sector two entries per sector (0x2F25B8(i, sector, &err) gives the next; |
| 0x2F6110 | SetFileMode | (i, path, mode): StartChannel (0x2F3988(i)) and path resolved (0x2F3A30, into a 0x2E0-byte stack frame), the entry found |
| 0x2F6298 | RenameFile | (i, from, to): StartChannel (0x2F3988(i)) and from resolved (0x2F3A30, into a 0x380-byte stack frame); their errors are |
| 0x2F7968 | ReadSlotData | (i, out, where, n, x): as the slot directory requests with request 1 (0xA0-byte stack frame): 0 when 0x2F8550(handle) |
| 0x2F7B20 | WriteSlotData | (i, data, where, n): as the slot directory requests with request 2: 0 when 0x2F8550(handle) says 3; 0 with the message |
| 0x306400 | SortByKey | (base, n, size, keyOffset, lo, hi): nothing without a base, with records smaller than keyOffset + 4, or unless lo < hi; for |
| 0x31DB00 | _malloc_trim_r | (reent, pad) (newlib): under the malloc lock (0x3155B0 / 0x315610) gives whole 4 KB pages at the top of the heap (the top |
| 0x31FB60 | ungetc | (c, fp) (newlib): -1 for EOF; with fp's reent (+0x54, the default 0x686CCC when unset) initialised (__sinit 0x3133F8 when |
| 0x320758 | __mdiff | (ptr, a, b) (newlib dtoa): |a - b| as a new Bigint (Balloc 0x31FDF0) with sign (+0xC) set when a < b (cmp 0x3206F0): |
| 0x3209B0 | __b2d | (a, e) (newlib dtoa): the Bigint a as a double in [1, 2) (64-bit, returned in v0) from its top 53 bits: *e = 32 - the |
| 0x320B48 | __d2b | (ptr, d, e, bits) (newlib dtoa): the double d (64-bit, sign dropped) as a Bigint (Balloc 0x31FDF0(ptr, 1)) of its |
| 0x322470 | TtyRequestDone | (cmd, n, rec): the TTY server's answer for command cmd on request record rec: 3 (read) takes the answer (0x328568(rec->+0, |
| 0x325A68 | QueryDeviceRpc | (): with the current device (0x325000(), under 0x325480(1) / 0x3254B0()): -9 when RPC is off (0x6875DC), there is no |

---

<!-- was 1105.md -->
# 1105: 13 functions of 103-118 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1105, kit decomp-h).
  Bodies in decomp-h/gen/b1105a.py and b1105b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Fixed before they matched: MpegDecodeMotionVectors ends in a tail jump made from the caller's stack (now
  tailJump after the frame is gone); MatrixStreamRead's last call needed the game's a3 (left from its copy loop).
- Kit additions (decomp-h): g_hV0Target / g_hV0Vals (one callee answers one of four chosen values), used so the MPEG
  slice header sees start codes and slice codes, and MatrixStreamRead's read length matches; cases for every 1105
  function (stream tags, short names, doubles for log10, malloc chunks for _memalign_r).
- Partly tested: MpegReadSliceHeader's "error happened" branch (+0x12C set by a callee) never ran.
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md lists Mc2StartThread and sceStdioGetstat too.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F0AA8 | Mc2StartThread | () (sceMc2 init, 0x100-byte stack frame): stops a running system first (0x2F0C50 when 0x686338 is 1); creates the |
| 0x2F4158 | WriteSectorInChain | (dev, data, cluster, sector): follows the cluster chain (0x2F2570(dev, cluster, &err): err is returned when set, |
| 0x2F7288 | ReadSlotInfo | (i, out): as the slot directory requests with request 3 (0xB0-byte stack frame): 0 when 0x2F8550(handle) says 3; else |
| 0x2FF930 | MpegDecodeMotionVectors | (dec, vectors, a2, table, k, full, t2, t3, stack: s6, s3, fp) (MPEG motion vectors, 0xB0-byte |
| 0x301858 | MpegReadSliceHeader | (dec, a1, mbAddressOut, flagOut, predictors) (_sceMpegSlice): dec +0x12C = 0, 0x302968(dec); skips bytes |
| 0x303A88 | SetupBatchRecord | (pool, rec, desc): rec (0x28 bytes) is cleared; a count desc +0x2C over 0x20 (error 0x29), a desc +0x20 over 0x20 (0x28) |
| 0x306720 | MatrixStreamRead | (stream, matrix): finds the struct chunk (0x249C28(stream, 1, &length, &version)); a missing chunk, a version outside |
| 0x30ABD8 | ReadType14Mesh | (out, stream): a type 0x14 header word (0x249EF8(stream->file, buf, 4)) and three 16-bit counts a, b, c (0x249E58(file, |
| 0x30C6C0 | ReadType1AThreeReals | (out, stream): a type 0x1A header word (0x249EF8(stream->file, buf, 4)), then three times a type 5 header and one real |
| 0x30D1D0 | ReadType4WordArray | (out, count, stream): reads a type 4 header word (0x249EF8(stream->file, buf, 4)) and a count word that must equal |
| 0x31E2B0 | _memalign_r | (reent, alignment, bytes) (newlib mallocr.c): alignments up to 16 are plain _malloc_r (0x31D0D8); else nb = |
| 0x31F3B8 | __ieee754_log10 | (x as a 64-bit double in a0) (newlib e_log10.c, soft-float calls: __muldf3 0x1F76C8, __adddf3 0x1F7608, |
| 0x326448 | sceStdioGetstat | (name, stat): under the RPC lock (0x325480(0xC) / 0x3254B0(), RPC set up first by 0x325508 when 0x6875DC is 0) the |

---

<!-- was 1106.md -->
# 1106: 10 functions of 115-160 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1106, kit decomp-h).
  Bodies in decomp-h/gen/b1106a.py and b1106b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Kit additions (decomp-h): cases for every 1106 function. ConnectNodeLinks keeps its root, nodes and list counts
  outside the test window (0x1E00000), because fake callees write through window pointers and grew the counts (a hang).
  _strtoul_r / _strtol_r get the game's ctype table (h_ctype.inc) and generated number strings in bases 0/2/8/10/16/36.
- Quirks: the bltz / bgez / blez low-32-bit row in RECOMP_QUIRKS.md now lists floor, SifCallRpc, InitFileIoRpc and
  CallNamedRpc too.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F50B0 | ReadFileAt | (dev, path, out, offset, size) (0x330-byte stack frame): 0x2F3988 (its error returned), the path res |
| 0x305908 | ConnectNodeLinks | (root, world): for each of root's nodes (+4 of them, 0x28 bytes each from +8): every entry (0x |
| 0x30A9E8 | WriteType14Mesh | (mesh, stream): the writer of ReadType14Mesh (0x30ABD8): with a file (stream +0) a type 0x14 he |
| 0x316FF0 | _strtoul_r | (reent, nptr, endptr, base) (newlib, 64-bit unsigned long; __udivdi3 0x1F6C28, __umoddi3 0x3299C8, _ |
| 0x31E480 | _strtol_r | (reent, nptr, endptr, base) (newlib, 64-bit long; __umoddi3 0x3299C8, __udivdi3 0x1F6C28, __muldi3 0x |
| 0x31E768 | floor | (x as a 64-bit double in a0) (newlib s_floor.c, soft-float: __adddf3 0x1F7608, __gtdf2 0x1F7BF0, huge = t |
| 0x320290 | __multiply | (ptr, a, b) (newlib dtoa): a * b as a new Bigint (Balloc 0x31FDF0, one size up when a's maxwds is to |
| 0x324BB8 | SifCallRpc | (cd, fno, mode, send, ssize, recv, rsize, end, stack: endParam) (libkernel): a packet from 0x324558( |
| 0x325508 | InitFileIoRpc | () (the file I/O client): 0x324390(0), the words 0x72D240 / 0x72D244 = 0, 0x326E90() (0x326EE0()  |
| 0x326968 | CallNamedRpc | (name, len, data, resultOut, fno): with server 0x80000006 bound (0x3267C8; -0x10000 when that fail |

---

<!-- was 1107.md -->
# 1107: 8 functions of 140-157 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1107, kit decomp-h).
  Bodies in decomp-h/gen/b1107a.py and b1107b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Fixed before they matched: malloc_extend_top's "foreign break below the top" exit returns 0x680000, the value a
  branch delay slot (lui v0, 0x68) leaves in v0.
- Kit additions (decomp-h): g_hTagTarget (a reader whose buffer gets one chosen header word first, then another),
  so ReadType19FourReals reaches its success path; cases for every 1107 function (open-file entries and the no-wait
  table for sceLseek / sceRead, a top chunk and sbrk answers around its end for malloc_extend_top, node lists outside
  the test window for MarkLinkedEntries).
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md lists RemoveEntry, sceLseek and sceRead too.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F3A90 | FindDirEntry | (dev, out, indexOut, name, cluster, count) (0x4B0-byte stack frame): reads the directory cluster by cluster (1 KB, two 0 |
| 0x2F5898 | RemoveEntry | (dev, path) (0x370-byte stack frame): 0x2F3988 (its error returned), the path resolved (0x2F3A30(dev, path, buf)) and lo |
| 0x2F8D10 | sceMpegCreate | (mp, work, size) (libmpeg): work is cleared (0x3124F4(work, 0)) and aligned to 4; with under 0x19A0 bytes left an error  |
| 0x305698 | MarkLinkedEntries | (root): for each of root's nodes (+4 of them, at least one, 0x28 bytes each from +8): every used item (+4) of the node's |
| 0x30C480 | ReadType19FourReals | (out, stream): a type 0x19 header word (0x249EF8(stream->file, buf, 4)), then four times a type 5 header and one real (0 |
| 0x31CE70 | malloc_extend_top | (reent, nb) (newlib mallocr.c): grows the top chunk (av +8, av = 0x6870C8) by sbrk (_sbrk_r 0x31F6D8): size nb + top_pad |
| 0x325BE0 | sceLseek | (fd, offset, whence) (the file I/O client, call 4): the file entry from 0x325000(fd) under the RPC lock (0x325480(4) / 0 |
| 0x325E20 | sceRead | (fd, buf, size) (the file I/O client, call 2): as sceLseek (0x325BE0) with lock 2, the request's buffer and size, the en |

---

<!-- was 1108.md -->
# 1108: 6 functions of 164-193 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1108, kit decomp-h).
  Bodies in decomp-h/gen/b1108a.py and b1108b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Kit additions (decomp-h): g_hTagWords / g_hTagN (the reader gives a set list of words in order), so
  ReadType1CWordList reaches its success path; cases for every 1108 function (a malloc arena with acyclic bin lists for
  _free_r, decoder frames with ready words for the MPEG ones, servers that answer at once for InitMcRpc).
- Partly tested: InitMcRpc's busy wait (a server not answering yet) never runs, since the test can't answer later.
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md lists InitMcRpc, MpegSetPictureInfo and sceOpen too.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F8048 | InitMcRpc | () (the memory card client): 1 at once when 0x686660 is 1; else 0x727B80 = 0, 0x324390(0) and the servers 0x80001300 (in |
| 0x2F91C8 | MpegPickOutputPicture | (dec, keep) (libmpeg, leaf): with picture structure s (+0x184) and type t (+0x160): a B picture (3) shows the current fr |
| 0x2F9FB8 | MpegSetPictureInfo | (dec, pic) (libmpeg): the stream time for mp (dec +0x868) +0x10: the picture's own (+0x18) when it has one or there is n |
| 0x30CD58 | ReadType1CWordList | (out, stream): a type 0x1C header word (0x249EF8(stream->file, buf, 4)), two type 3 headers each with a word a, b (strea |
| 0x31D808 | _free_r | (reent, mem) (newlib mallocr.c): nothing for 0; under the malloc lock (0x3155B0 / 0x315610) the chunk joins a free previ |
| 0x3257D8 | sceOpen | (name, flags, mode, ...) (the file I/O client, call 0): the variable arguments are kept on the stack (+0x120..); under t |

---

<!-- was 1109.md -->
# 1109: 5 functions of 197-237 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1109, kit decomp-h).
  Bodies in decomp-h/gen/b1109a.py and b1109b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Fixed before they matched: BuildNodeTables' allocation calls see the registers its search loops leave behind
  (a1-a3, t0-t3), so the hand-written code sets those the same way.
- Kit additions (decomp-h): cases for every 1109 function (every memory card command for McCallRpc, the status
  buffers for sceIoctl, a small graph visited at most once per node for the recursive SortNodeVisit).
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md lists sceIoctl too.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F88B0 | McCallRpc | (nowait, cmd, ...) (the memory card client): the request block 0x727C00 points at itself and gets the six argument words |
| 0x3019F8 | MpegSetupFrameBuffers | (mp) (libmpeg): the decoder (mp +0x40) gets default sequence values when it has none (+0x858 = 0); its size in macrobloc |
| 0x303D30 | SortNodeVisit | (sorter, index): the node at index (sorter +0 -> +8, 0x28 bytes each) is moved to the next sorted place (sorter +4): unl |
| 0x305E50 | BuildNodeTables | (obj, desc): counts from 0x305CD8() and 0x305C08(desc, 0, 0); the work heap (0x303370 / 0x3033E8) is cleared (0x3124F4); |
| 0x326090 | sceIoctl | (fd, request, arg) (the file I/O client, call 5): under the RPC lock (0x325480(5) / 0x3254B0(); the client set up first  |

---

<!-- was 1110.md -->
# 1110: 4 functions of 237-276 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1110, kit decomp-h).
  Bodies in decomp-h/gen/b1110a.py, b1110b.py and b1110c.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Fixed before they matched: the LookupPath test gave the slot pointer in the wrong register (t3, not t0).
- Kit additions (decomp-h): cases for every 1110 function (node lists outside the window for LinkNodeEntries, normal,
  subnormal, equal and bad doubles for fmod, both field orders for MpegSetFieldPairInfo, unaligned out entries for LookupPath).
- Quirks: the bltz / bgez low-32-bit row in RECOMP_QUIRKS.md lists MpegSetFieldPairInfo too.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F3D08 | LookupPath | (dev, path, entryOut, clusterOut, slotOut) (memory card file system): reads the device's root entry (0x2F2958(dev, buf,  |
| 0x2FA278 | MpegSetFieldPairInfo | (dec, pic1, pic2) (libmpeg): like MpegSetPictureInfo for a pair of field pictures (the first field is pic1 when dec +0x1 |
| 0x3052E0 | LinkNodeEntries | (root): for each node from the last one back (root +4 of them, 0x28 bytes from +8): its definition's items (+0 -> +0x20  |
| 0x31E958 | __ieee754_fmod | (x, y as 64-bit doubles in a0 / a1) (newlib e_fmod.c, soft-float for the bad cases: (x * y) / (x * y) with __muldf3 0x1F |

---

<!-- was 1111.md -->
# 1111: 4 functions of 290-355 instructions (eighth decomp thread, 0x2F0000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1111, kit decomp-h).
  Bodies in decomp-h/gen/b1111a.py .. b1111d.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Game quirk kept: CreateEntry checks the parent count against s3, a register it never sets (the caller's value).
- Kit additions (decomp-h): two more fixed-answer callees (g_hV0Target4 / 5 in harness.cpp); cases for every 1111
  function, with directory entries and the BCD clock preset on the stack where the callees would fill them.
- Quirks: none new.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x2F4430 | AddDirEntry | (dev, entry, cluster, skip, errOut) (memory card file system): writes the 0x200-byte entry into the directory starting a |
| 0x2F4B20 | CreateEntry | (dev, path, mode) (memory card file system: a new file or, with mode flag 0x20, directory; mode 0 means 0x8417): the pat |
| 0x2F5BF0 | ListDirectory | (dev, path, skip, max, table, countOut) (memory card file system, like sceMcGetDir): the path (checked by 0x2F7DE8, erro |
| 0x2FE8F0 | MpegAddPredictionBlock | (dec, ref, mbY, mbX, y, rows, x, yOffset, then on the stack dy, dx, half, dir) (libmpeg motion compensation): adds a pre |

---

<!-- was 1112.md -->
# 1112: 2 functions of 351-367 instructions (eighth decomp thread, 0x2F0000 up; its last batch)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1112, kit decomp-h).
  Bodies in decomp-h/gen/b1112a.py and b1112b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- Quirks: none new.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x3178C8 | FormatDouble | (value as a 64-bit double, precision, format 'f' or 'e', strip, signOut): writes the number into the static buffer 0x728 |
| 0x31DC70 | _realloc_r | (reent, oldmem, bytes) (newlib mallocr.c rEALLOc): no oldmem is _malloc_r 0x31D0D8; else under the malloc lock (0x3155B0 |

---

<!-- was 1113.md -->
# 1113: 2 functions of 417-460 instructions (eighth decomp thread, back 2026-11-18, range 0x300000 up)

- Hand-written from the game code as plain C, one file each in decomp/src (BATCHES.txt batch 1113, kit decomp-h).
  Bodies in decomp-h/gen/b1113a.py and b1113b.py.
- Tested (cloud only, the PC was off): every function 4000 random cases against PS2Recomp's code; all match.
- _malloc_r keeps the registers its bin searches leave (a1-a3, t0-t3) and hands them to the lock / extend calls.
- Quirks: none new.

| Address | Name | What it does (start of the file comment) |
|---|---|---|
| 0x31A3F8 | FormatDoubleWide | (value as a 64-bit double, precision, format 'f' or 'e', strip, signOut): FormatDouble 0x3178C8 for 16-bit characters: w |
| 0x31D0D8 | _malloc_r | (reent, bytes) (newlib mallocr.c mALLOc, dlmalloc 2.6): under the malloc lock (0x3155B0 / 0x315610), nb = bytes + 4 roun |

---

<!-- was 1114.md -->
# 1114 (eighth worker, decomp-h)
- 0x325070 FileIoRpcDone: file I/O RPC end callback. Switches on the command through the 25-entry jump table at 0x6B27B0 (cmds 2, 11, 12, 23/25/26 copy results back; the rest fall through). Result >= 0 calls 0x321350; a negative result frees the handle in 0x687558[32] and returns -1.
- Test: jump table and block (0x72C740 + slot*0x440, uncached) placed in memory with region()+put32. 4000 cases ALL MATCH (cloud only).

---

<!-- was 1115.md -->
# 1115 (eighth worker, decomp-h): the MPEG picture helpers, 0x300798-0x3017B0
18 functions, all 128-bit MMI code, written by hand on a small helper header src/mpeg_mmi.h (lq / sq with the low
four address bits ignored, qfsrv byte funnel shift, pextlb / pextub, paddh, psrlh, pminh / pmaxh, ppacb, pcpyld pairs).
- 0x300798 MpegAddBlocks, 0x300888 MpegClampBlocks: six 8x8 blocks, prediction + residual (or values) clamped to 0..255
  (the 0x00FF halfwords are kept in the code at 0x300930 and read from there) and packed to bytes.
- Put / average motion helpers taking a motion block (a0: +0 dst halfwords, +4 byte offset, +8 / +0xC row counts of two
  parts, +0x10 stride, +0x14 / +0x18 sources): MpegPutLuma/Chroma (+X, +Y, +XY half-pixel forms) 0x300AC8-0x300FC0 and
  MpegAvgLuma/Chroma (same forms) 0x3010C0-0x3016A0.
- Game quirks kept: the average forms round the chroma and the high luma half up only when the sum is above 0; MpegAvgLumaXY
  rounds its four-pixel average with +2 on the first row only (+1 after: the loop overwrites that register); the chroma
  Y / XY forms run the second part only when the low 16 bits of its count are not 0 (psrah of a flag word).
- No float math, so no PS2RECOMP-QUIRK note. Test: a motion block in the window with small counts (negative and
  0x10000 * k too). 4000 cases each, ALL MATCH (cloud only); two deliberate mutations were caught.

---

<!-- was 1116.md -->
# 1116 (eighth worker, decomp-h)
- 0x3068C0 InitVifUploadPacket: an object's upload packet set up (size 0x3D0, STCYCL 4,4 / UNPACK V4-32 head quadword, setup bytes).
- 0x306570 RwMatrixStreamWrite: matrix chunk 0xD + 0x34-byte struct chunk (orthonormalised through 0x24B6F0 when the type bits are 3).
- 0x30F978 GetInsetBounds: the object's bounding box, transformed by an optional matrix (0x2B3678), moved in by its margin (float adds: PS2RECOMP-QUIRK note).
- 0x3125AC strcat, 0x312C28 strncat: newlib's (the 16 / 8-byte zero-byte scan finds the same end as a plain scan; strcat keeps the a2 / a3 / t0 the scan leaves for its strcpy call).
- 0x322228 ResetAndStartThread: a dormant thread's saved context (stack top - 0x2A0) cleared, a0 set, then 0x321140; interrupts off around it (calls only, so the COP0 helpers stay recompiled).
- Skipped: 0x309A30 (not a function: stray stores, a split leftover).
Tests: 4000 cases each, ALL MATCH (cloud only).

---

<!-- was 1117.md -->
# 1117 (eighth worker, decomp-h)
- 0x308E78 logf: newlib's w_logf.c wrapper (__ieee754_logf 0x308FC8, _LIB_VERSION 0x6ACB58, struct exception, matherr, errno; soft-float doubles in full 64-bit registers).
- 0x310228 GetCapsuleBounds: a capsule's bounding box (the "c1 0x144" style words are sqrt.s; float math: PS2RECOMP-QUIRK note).
- 0x308BE0 SubmitMeshList: sets render states through the device function (0x730FE8), fills the batch globals at 0x7063B0 and a packet head, sends it (0x249038) and goes on with the next mesh by calling itself.
Tests: 4000 cases each, ALL MATCH (cloud only).

---

<!-- was 1118.md -->
# 1118 (eighth worker, decomp-h)
- 0x306990 PS2AllNodeBody: the PS2 all-in-one render node (object / instance / render / post-mesh / finish callbacks on a stack state, the upload header at 0x735650, resource list relink).
- 0x309DA8 StreamWriteShape: writes 0xB, a kind's chunk type and 3, then the kind's writer (jump table 0x6B0EC0, put in memory for the test).
- 0x3092F8 NextTreeLeaf: the next leaf of a box query down a binary tree (float compares; f0 keeps the last box limit loaded).
Kit: harness.cpp g_hPokeTarget / g_hPokeOff / g_hPokeVal (a callee fills words of the struct its a0 points at; 1 = every callee) so the render node's callbacks can fill its state.
Tests: 4000 cases each, ALL MATCH (cloud only); deliberate mutations of the render node were caught.

---

<!-- was 1119.md -->
# 1119 (eighth worker, decomp-h)
EE kernel-side helpers that use COP0 (Status IE/EIE, TagLo, ErrorEPC):
- 0x321D48 InterruptsMasked, 0x326EE0 EnableInterrupts (ei), 0x326E90 DisableInterrupts (di until EIE reads clear).
- 0x321D58 / 0x321DC0 / 0x321E28 / 0x321E90 Disable/Enable Intc/Dmac with interrupts off.
- 0x321AE8 WritebackDCacheLines, 0x321C18 InvalidateDCacheLines, 0x3242E0 SyncDCacheRange, 0x321B90 WritebackDCache, 0x321CC0 InvalidateDCache (cache ops: PS2RECOMP-QUIRK, PS2Recomp ignores them).
- 0x321A18 sbrk (heap end 0x687544, ENOMEM), 0x322160 DelayThread (semaphore + alarm), 0x3223A0 its alarm handler.
- 0x327480 StoreAndEret (sets ERL, stores a word, returns through ErrorEPC and eret).
Kit: harness.cpp g_hHw: hardware register reads/writes outside RAM are logged as calls and reads return fresh values; cop0 Status / ErrorEPC compared; PS2Runtime::clearLLBit stub.
Tests: 4000 cases each, ALL MATCH (cloud only).

---

<!-- was 1120.md -->
# 1120 (eighth worker, decomp-h)
Small EE hardware helpers:
- IPU: 0x300698 / 0x3027C8 IpuSyncIfBusy (IPU_CTRL busy without end-of-code: 0x3001A0), 0x302CC8 SaveIpuState (both IPU DMA channels, IPU_BP, IPU_CTRL).
- IPU DMA: 0x302BD8 SetFromIpuChcr, 0x302C50 / 0x302F68 SetToIpuChcr (CHCR written with DMA held via D_ENABLEW), 0x3017B8 StartFromIpuDma.
- Timer 0: 0x327C10 GetTimer0Ticks, 0x327C60 GetTimer0TicksSafe, 0x327680 EnsureTimer0Running.
- INTC: 0x3217B0 WaitVSyncStart, 0x321840 WaitVSyncFlagged (SetVSyncFlag syscall). SIO: 0x322910 SioPutChar.
- 0x324E88 ClaimSlot72CFC0 (first free 16-byte slot under a semaphore).
Tests: 4000 cases each, ALL MATCH (cloud only), harness g_hHw (hardware accesses logged and compared); mutations of SetFromIpuChcr and GetTimer0Ticks were caught.
Skipped: entries in funcs.json that start with a syscall stub and run into the next function (0x327168, 0x327350, 0x3285E0, 0x328710, 0x314EA8 merged splits; syscall stubs stay recompiled).

---

<!-- was 1121.md -->
# 1121 (eighth worker, decomp-h)
- 0x3273A8 RestoreKernelHandlers: unless timer 3 counts, reinstalls handlers from the table at 0x688550 and copies kernel code (0x80076000, 0x82000).
- 0x327520 InitTimer0Alarms: the 128-slot alarm free list at 0x72D740, timer-0 INTC handler 0x327968, T0_MODE setup. Keeps the bgezl low-32-bit quirk (RECOMP_QUIRKS bltz/bgez row).
- 0x327718 ScheduleTimer0Alarm: T0_COMP for the next due alarm (alarms within 0x7333 ticks grouped).
- 0x323C48 SifInitCmd: SIF command state at 0x72A018, DMAC handler 5, SIF registers, tail jump to 0x324118.
Tests: 4000 cases each, ALL MATCH (cloud only); two mutations of ScheduleTimer0Alarm were caught.
Skipped: 0x328760 (TLB setup; keeps a loop count in t9 across calls, which the test fakes scramble; also writes COP0 Wired).

---

<!-- was 1122.md -->
# 1122 (eighth worker, decomp-h)
The MPEG decoder's IPU bit-reader layer (libmpeg). Decoder state: +0x828 reload needed, +0x82C last IPU command,
+0x848 IPU_TOP word, +0x84C bits left, +0x868 / +0x878 input callback argument / failure.
- 0x3001A0 IpuSync, 0x300308 IpuWaitCmd: wait on IPU_CTRL / IPU_CMD while feeding input (0x2F9A20; 0x2FDC08 on failure).
- 0x300028 IpuGetMbAddrInc (VDEC 0, escapes / stuffing), 0x300488 IpuGetBits, 0x300570 IpuShowBits, 0x300600 IpuSkipBits.
- 0x3001A0 and 0x300600 are their own functions in the finer split (kit600/funcs2.json); funcs.json folds them into 0x300028 / 0x300570.
- 0x300028 / 0x300308 keep the bgez low-32-bit quirk on IPU_TOP / IPU_CMD (RECOMP_QUIRKS bltz/bgez row).
Tests: 4000 cases each, ALL MATCH (cloud only); mutations of IpuSync, IpuWaitCmd and IpuGetMbAddrInc were caught.

---

<!-- was 1123.md -->
# 1123 (eighth worker, decomp-h)
MPEG-2 headers and IPU helpers (libmpeg):
- 0x301D10 ReadSequenceHeader (sizes, bit rate, intra / non-intra matrices: from the stream by SETIQ or the defaults at 0x686800 / 0x686840 by DMA).
- 0x3021A8 ReadSequenceExtension, 0x3022E8 ReadQuantMatrixExtension, 0x3023F0 ReadPictureCodingExtension, 0x3023D0 SequenceScalableExtension and 0x3023E0 UnknownExtension (errors).
- 0x302968 IpuAlignByte, 0x302F00 IpuSyncMode, 0x302DB0 RestoreIpuState (undoes 0x302CC8), 0x302FE0 IpuResetAndLoadTables, 0x300948 StartToSprChain (DMA chain at 0x728D40 to the scratchpad channel).
Kit: run.sh END_FIX gets 0x3023d0=0x3023e0 0x3023e0=0x3023f0 0x3023f0=0x3025d8 (the three are one block in both function lists).
Tests: 4000 cases each, ALL MATCH (cloud only); mutations of StartToSprChain, ReadSequenceHeader and IpuResetAndLoadTables were caught.

---

<!-- was 1124.md -->
# 1124 (eighth worker, decomp-h)
- 0x324390 SifInitRpc (RPC state 0x72BA40, system commands 0x80000008-0x8000000C, SIF register 0x80000002 handshake).
- 0x324198 SifCmdInterrupt (SIF0 DMA handler: copies the packet to the stack, calls the command's handler with its gp). A packet over 0x70 bytes overwrites the saved s0 / s1 on the stack; copied (more than 0x90 would reach ra; the test stays below that).
- 0x327968 Timer0Interrupt (runs due alarms, re-arms / frees them, next compare via 0x327718).
- 0x322608 TtyWrite (CR before LF, 0x100-byte packet; keeps the bgez low-32-bit quirk on the send result).
- 0x320EA8 CopyHalfwords.
Tests: 4000 cases each, ALL MATCH (cloud only); mutations of TtyWrite, SifInitRpc, SifCmdInterrupt and Timer0Interrupt were caught.
Skipped: 0x3220C0 (has its own syscall), 0x328980 (kernel exception code that is copied into the kernel, relocated).

---

<!-- was 1125.md -->
# 1125 (eighth worker, decomp-h)
- 0x307490 WriteMaterialPacket: a material's VIF/GIF setup packet at the cursor 0x6B412C (DMA tag, alpha-test flag, TEST register, three VIF UNPACKs of colour / vector / blend mode, TEX0 when the texture changed, the mesh instance word; mesh counts under di/ei, 0x22E5F8 the first time). Writes two gp-relative globals (gp-0x6F34, gp-0x7B18). Float scaling with the FPU quirk helpers.
Tests: 4000 cases, ALL MATCH (cloud only); a mutation of the TEX0 condition was caught.

---

<!-- was 1126.md -->
# 1126 (eighth worker, decomp-h)
- 0x311680 ComputeMassProperties(poly, moment1, moment2, products): a polyhedron's volume and moments by face and projection integrals (Mirtich's method): per face the dominant axis (0x2B47D0), the edge integrals on the projected plane, each sum scaled through soft double (0x1F8150 / 0x1F76C8 / 0x1F7E60) by 0.5 and the constants at 0x6B1188..0x6B11C8, then the face's share added to the volume (f0) and three vectors; those end scaled by 0.5, gp-0x7C90 and 0.5. Float code is kept at register level (exact op order and the f12-f19 leftovers the callees see); f20-f31 saved and restored.
Tests: 4000 cases, ALL MATCH (cloud only); mutations of the axis branch, the loop count and the 4.0 constant were caught. The test data sits past the fakes' out-parameter window (kWin+0x6000): fake writes into the edge-start table otherwise send the original into a runaway loop.

---

<!-- was 1127.md -->
# 1127 (eighth worker, decomp-h)
- 0x310750 SweepPointVsCapsule(obj, from, to, hit): moves a point against obj's capped cylinder (+0x40 half height, +0x44 radius, +0x4C rim radius) for up to 4 steps: classifies the point (between the end planes / inside the radius), tests the rim (0x2AA550), side (0x2AA350) and caps (0x2AA858), keeps the nearest hit (num/den at sp+0x60), and on a hit writes obj, the summed fraction, the point and the normal (some through 0x2AA760). Frame locals stay in guest stack memory (the callees get pointers to them); float code at register level; two bltz on callee results carry the low-32-bit quirk comment.
Tests: 4000 cases, ALL MATCH (cloud only); 9 mutations across the rim, side, cap, inside and step paths were all caught. Fake out-parameter words are -0.0 / 0.5 half the time so the "already touching" branches run.

---

<!-- was 1128.md -->
# 1128 (eighth worker, decomp-h)
- 0x3141A0 svfscanf(fp, fmt, ap): newlib's __svfscanf (the scanf engine) with the EE's 8-byte va slots: format through _mbtowc_r, white space / literal matching, %[*][width][hlL] c s [ d D i o O u x X p e E f g G n %, the 349-byte number buffer with newlib's SIGNOK/NDIGITS/PFXOK/NZDIGITS/DPTOK/EXPOK rules, basefix at 0x6B12F0, ungetc of the unused tail. The four jump tables (0x6B1320, 0x6B1510, 0x6B1530, 0x6B1670) are switch statements.
Tests: 4000 cases, ALL MATCH (cloud only); 11 of 12 mutations caught (the one missed, %ln sign-extending nread, cannot differ: nread is never negative).
Kit: harness g_hStdio models the stdio callees (mbtowc one byte, __srefill a few more bytes or EOF, ungetc, fread, __sccl) so whole formats get parsed; the case loads the real ctype / jump tables 0x6B1150..0x6B1760 from the ELF.

---

<!-- was 1129.md -->
# 1129 (eighth worker, decomp-h)
- 0x322C98 FormatToCallback(out, arg, left, fmt, t0 = ap): the kernel-style printf core; each character goes to out(arg, &left, c) (left kept at sp+0x40), the results summed; a final out(..., 0). Flags - + 0 space # . (and .*), h / l, conversions d i u o x X p c s e f (e/f through 0x1F7E60 / 0x1F8150 / 0x322AC0), "(null)" for a null %s (not counted), any other character printed as itself. Game quirk kept: a precision longer than a string pads it with '0's. PS2Recomp quirk: bltz on a 64-bit %ld value tests its low 32 bits (marked).
- The precision (t0), pad character (a3) and the last format character (a2) are kept in the registers the game keeps them in, since out and the divide helpers see them.
Tests: 4000 cases, ALL MATCH (cloud only); 10 of 11 mutations caught (the missed one, a2 = 10 during width digits, is never seen by a callee). Case: out is a fake with every register compared; t1-t3 zeroed and "%.*" only with a small first slot, so fake out-parameter writes don't land on the saved registers.

---

<!-- was 1130.md -->
# 1130 (eighth worker, decomp-h)
- 0x3160C0 strtod_r(ptr, s00, se): newlib's _strtod_r with doubles as 64-bit words through the soft-float helpers (mul 0x1F76C8, add 0x1F7608, sub 0x1F7660, div 0x1F7970, compare 0x1F7BF0, from int 0x1F7C40 / long long 0x1F6AA8, to int 0x1F7CF8 / long long 0x3291D0). White space and sign (jump table 0x6B17A0), digits (y for the first 9, z up to 16), '.', exponent (more than 8 digits: 9999999), the quick exact cases with tens (0x6B23A8), bigtens / tinytens scaling (0x6B2470 / 0x6B2498; ERANGE in ptr->_errno with HUGE_VAL 0x6B2348 or 0), then the Bigint correction loop (s2b, Balloc, Bcopy, d2b, i2b, pow5mult, mult, lshift, diff, cmp, ratio, ulp, Bfree). *se = the end; a negative number is 0 - rv.
- PS2Recomp quirks (marked): bltz on the 64-bit z and e tests only their low 32 bits.
- Kept as the game does: 32-bit exponent sums wrap (written with unsigned adds, not undefined C++ overflow); a2 = nz at the first from-int call and a1 = bb at the half-way ulp calls (callees see them); int arguments sign-extended.
Tests: 4000 cases, ALL MATCH (cloud only); 15 of 16 mutations caught (missed: the ze == 0x7C900000 edge; two more were equivalent). Case: number strings of random pieces, the ELF tables copied in; harness knob g_hD64Target (1130) makes the double multiply answer near-overflow values half the time.

---

<!-- was 1131.md -->
# 1131 (eighth worker, decomp-h)
- 0x318060 vfprintf_r(reent, fp, fmt, ap): the game's BSD-style printf core with floats. The format goes through mbtowc (0x315260 with _impure_ptr 0x686CCC and MB_CUR_MAX 0x687520) up to each '%'. Flags: # ' * - + space . 0, width, h l ll L q. Conversions: c d i D o O u U x X p s n e E f g G (cvt 0x3178C8; %g picks e or f through log10 0x31F3B8), "(null)" for a null %s, any other character printed as itself. ap slots are 8 bytes.
- Output: a string FILE (flags 0x200) is filled in place (_p +0, _w +8) with memcpy, or inline copies for the 1-, 2- and 16-byte pieces that fit. Any other FILE goes to 0x317E88(file, buf, n, 0) (file +0xE, set to 1 when the word at +0xC is 0), with 0x317E88(file, 0, 0, 1) at the end. Padding uses 16-byte blocks of blanks 0x6B1910 / zeroes 0x6B1920. The ' flag groups digits (0x3190A8). A full string FILE stops it early. Returns the count.
- PS2Recomp quirk (marked): bgez on a 64-bit %lld value tests its low 32 bits.
Tests: 4000 cases, ALL MATCH (cloud only); 19 of 19 mutations caught. Case: a format of random pieces with ap slots made to match. New harness knobs: g_hMbOne (mbtowc answers 1 byte, so the format stays in step with ap) and g_hOutAlways (out-parameter words are always g_hOutWord/2: a small size from the group call).

---

<!-- was 1132.md -->
# 1132 (eighth worker, decomp-h)
- 0x31AD58 vfwprintf_r(reent, fp, fmt, ap): the wide-character twin of vfprintf_r (1131, 0x318060), with 16-bit characters. The format is scanned for '%' directly (no mbtowc). Conversions work as in the twin: cvt 0x31A3F8, wcslen 0x317700, wmemchr 0x320DF0, grouping 0x31BDA0. The tables are 16-bit characters: blanks 0x6B1DA0, zeroes 0x6B1DC0, digits 0x6B1DE0 / 0x6B1E18, L"(null)" 0x6B1E08.
- Output: a string FILE (flags 0x200) takes n characters while 2n bytes are below _w (an unsigned compare), through wmemcpy 0x320EA8. _p then moves on by 2n bytes and _w drops by n (game quirk kept). Any other FILE goes to 0x31AC50(file, buf, n), with 0x31AB48(file, 0, 0, 1) at the end.
- PS2Recomp quirk (marked): bgez on a 64-bit %lld value tests its low 32 bits.
Tests: 4000 cases, ALL MATCH (cloud only). Mutations: 12 of 16 caught. The other 4 can't change anything the test sees: 2 only change character contents that go to fake copy calls, and 2 are equivalent. Case: 1131's case with 16-bit format pieces and strings (now and then a character above 0xFF).

---

<!-- was 1133.md -->
# 1133 (eighth worker, decomp-h)
- 0x319360 vfiprintf_r(reent, fp, fmt, ap): the integer-only twin of vfprintf_r (1131, 0x318060). It has no floats and no L flag: e E f g G L are printed as themselves. It also skips the twin's first call (0x31E740). Output works as in the twin, through the write helper 0x319258(file, buf, n, 0). Its tables are at 0x6B1B00: blanks, zeroes 0x6B1B10, digits 0x6B1B20 / 0x6B1B40, "(null)" 0x6B1B38, jump table 0x6B1B80. Its frame is 0x110: buffer sp+0..0x28, "0x" at sp+0x30, wc / sign / state / size at sp+0x40 / 0x42 / 0x44 / 0x48.
- PS2Recomp quirk (marked): bgez on a 64-bit %lld value tests its low 32 bits.
Tests: 4000 cases, ALL MATCH (cloud only); 10 of 10 mutations caught. Case: 1131's case with these tables, and float pieces taking no ap slot.

---

<!-- was 1134.md -->
# 1134 (eighth worker, decomp-h)
- 0x31BF58 vfiwprintf_r(reent, fp, fmt, ap): the wide-character, integer-only printf core. It is vfwprintf_r (1132, 0x31AD58) without floats, without the L flag and without the first call; e E f g G L are printed as themselves. Its tables are at 0x6B1FF0: blanks, zeroes 0x6B2010, digits 0x6B2030 / 0x6B2068, L"(null)" 0x6B2058, bug text 0x6B2090, jump table 0x6B20D0. Its frame is 0x130: buffer sp+0..0x50, "0x" at sp+0x50, sign / size at sp+0x60 / 0x64.
- PS2Recomp quirk (marked): bgez on a 64-bit %lld value tests its low 32 bits.
Tests: 4000 cases, ALL MATCH (cloud only); 9 of 9 mutations caught. Case: 1132's case with these tables, and float pieces taking no ap slot.

---

<!-- was 1135.md -->
# 1135 (eighth worker, decomp-h)
- 0x30E3E0 SweepSphereVsPolytope(poly, from, to, hit; f12 radius): moves a sphere against a convex polytope (vertices, per-vertex edge runs, face normals, per-face edge runs, 12-byte half-edges with 1/length, ends and the two faces). Finds the start feature (the face it is most in front of, that face's edge it is most outside of, then an end vertex; or "inside"), then walks vertex / edge / face states for at most vertices + faces + edges steps: sweeps against the feature (0x2AA9B8 vertex, 0x2AA350 edge cylinder, 0x2AA8E8 face plane) and the planes where the nearest feature changes, keeping the nearest crossing (num/den at sp+0x80). A hit writes the centre, normal (some via 0x2AA760) and the summed fraction, returns 1; else 0. Frame locals stay in guest stack memory (callees get pointers); float code at register level; the bltz / blez on callee results carry the low-32-bit quirk comment.
Tests: 4000 cases, ALL MATCH (cloud only), on a random small polytope with in-range indices; fake hits answer -0 / 0.5 often. 17 of 19 mutations caught (the 2 missed turn a <= into < at an exact tie).

---

<!-- was 1136.md -->
# 1136 (eighth worker, decomp-h)
- 0x315650 qsort(base, count, size, compare): written by hand from the disassembly. Insertion sort under 7 elements or when the partition moved nothing; otherwise pivot = middle / median of three / (above 40) median of three medians, a partition that keeps equal elements at both ends, the equal runs moved to the middle, recursion on the left part and a loop on the right. Swaps as one 64-bit word, 64-bit words or bytes; the swap loops always do at least one step (as compiled). v0 at the end is size >> 3 on the early returns and 0 otherwise, as in the game.
- The compare result tests carry the low-32-bit quirk comment (row with the other eighth-thread bltz / bgez entries).
- Harness: calleeMask special case for 0x315650 (a0-a3 only); the live-in scan said "everything" because of the jalr through a3.
Tests: 4000 cases, ALL MATCH (cloud only); sizes 1-32, aligned and not, compare a fake answering -1 / 0 / 1 (some cases with no ties). 14 of 17 mutations caught; the 3 missed are equivalent here (byte instead of word swaps, a signed compare of sizes that are never negative, a recursion on one element).

---

<!-- was 1137.md -->
# 1137 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF taken over from the fourth worker 11-18)
- 0x2CFDA0 PairSupportPoint(out, dir, flip, pair, t0 offset): the support point of the difference of the pair's two shapes along dir. Both geometry types 7 -> 0x2CECF8 (a2/a3/t0 passed through untouched). Otherwise 0x2A9890 gives shape 0's point along dir and shape 1's along -dir (swapped when flip > 0); out +0xC = shape 1's point, out +0 = the difference (+ offset if given); returns out . dir in f0. blez on the incoming a2 carries the low-32-bit quirk comment.
Tests: 4000 cases, ALL MATCH (cloud only). 6 of 7 mutations caught (the missed one changes -dir.z on the stack, which only the fake callee would read).

---

<!-- was 1138.md -->
# 1138 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
Ten small glue functions, by hand (b1138a.py): 0x2D70A0 ReleaseWhenCountZero2D70A0, 0x2EB670 / 0x2ECC70 InitIfNeeded (gp flag, check, then 0x2E37C0 on a fixed object), 0x2ED908 Reset70E890, 0x2EDB40 ClaimFlagBits / 0x2EDB80 ReleaseFlagBits (a byte of flags at gp-0x7348 with interrupts off; 64-bit a0 kept whole), 0x2E3E48 InitWithTwo2E3E48, 0x2E89F8 UnlinkAndRelease2E89F8, 0x2EBF98 SendThroughHooks2EBF98 (two function-pointer hooks; v0 is 0 when hook 2 is missing, as the game leaves it), 0x2EEB08 FindInList2EEB08 (matcher through 0x730FC8+0xE8).
Callees with a full live-in mask (0xFF) get the caller's other registers untouched, as the game passes them through.
Tests: 4000 cases each, ALL MATCH (cloud only). 15 of 17 mutations caught; the 2 missed are an equivalent change and one that only hit a comment.
Skipped in this part of the range: VU0 micro-program callers (vcallms: 0x2D4A70, 0x2D4AF0, 0x2D4ED8, 0x2D4EE8, 0x2D4F08) and 0x2E3568 (reads the COP0 Count timer).

---

<!-- was 1139.md -->
# 1139 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1139a.py):
- 0x2DD010 DestroyGroup2DD010: unlinks the group, frees each member item that no entry of the global ring (gp-0x6FE0) owns (0x2DD1B0 asks; 0x2DF138 frees, twice when the ring is empty, as the game does), 0x2E0DC0 on its ring, moves gp-0x741C on, 0x2DD418.
- 0x2EB818 SetupStream2EB818: allocates / frees a stream buffer at obj+0x40+0x1384..0x1394 and starts / stops it through 0x2E8E00 (codes 0x16 / 0x17); waits on the busy word gp-0x7364 (the test clears it from the 0x3215A0 fake with g_hPokeTarget). The "buffer gone" ending of the stop path can't be reached (the buffer was checked at the start).
- 0x2E1BC0 InitDecoder2E1BC0: 0x2E3E48 then reads codes with 0x2E1120 to pick a signed byte of 0x5C0300 for the top nibble of +0x40, fills in four handlers and +0x44 = 4.
Tests: 4000 cases each, ALL MATCH (cloud only). 11 of 12 mutations caught (the missed one is on the unreachable ending).

---

<!-- was 1140.md -->
# 1140 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1140a.py):
- 0x2EB240 ClaimChannels2EB240(kind, count, mask): with interrupts off, claims free slots of the 48-word table at 0x70E5C0 (kind 1: 0-23, 2: 24-47, else all), setting bits in mask[0] / mask[1]; when not enough are free it gives them all back, clears the mask and returns 0 (else 1).
- 0x2E09C0 CreatePool2E09C0(size, itemSize, align, blocks, pool, heap): a block pool header (allocated through gp-0x73D0's allocator / 0x2DC1D8 when not given), size rounded to align, bitmap bytes, a ring of `blocks` blocks (bitmaps cleared with memset), destroyed (0x2E0C00, a3 = the failed 0 answer as the game leaves it) when an allocation fails; then onto the global list at gp-0x6FC0.
Tests: 4000 cases each, ALL MATCH (cloud only). 11 of 11 mutations caught.

---

<!-- was 1141.md -->
# 1141 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1141a.py):
- 0x2E7C18 DecodeDeltaPairs2E7C18(src, dst, groups): unpacks groups of 64 (x, y) u16 pairs: a header word pair (first values, step indices < 0x59 or it returns 0), then 8 rows of nibble words stepped through 0x2E8490 (7 in the last row).
- 0x2EE028 FindFreeRun2EE028(pool, size, out): first fit search of a pool's in-use bitmap for size (in units of +0x14); whole free / full bytes at once, mixed bytes bit by bit (the first byte is always looked at). Marks the run with 0x2EE1F0 and writes start | units << +8 to *out.
- 0x2DFD58 Requeue2DFD58(obj): unlinks a live obj, lets go of its owner, puts it at the head of the gp-0x6FD8 list and recounts it with its new weight (template byte +0x1D, or 2 for a special template).
- 0x2E3C58 CreateNode2E3C58(owner, flags, node, ext4, ext8, tag): node from the 0x708310 pool or given, optional 0x18 / 8 byte extensions (given or pooled, cleared), 0x2E36C0, then onto the owner's ring.
Tests: 4000 cases each, ALL MATCH (cloud only). 38 of 39 mutations caught; the 3 misses can't change the result (a sign extension only in an uncompared stack word, an argument the callee never reads, a bit set again right after).

---

<!-- was 1142.md -->
# 1142 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1142a.py):
- 0x2DB3F0 SetEntryArrays2DB3F0(obj, a, countA, b, countB): lets go of an old pair (freed unless given), then either takes two given arrays of 0x14-byte entries (each checked with 0x2DBE10, counts stored, bit 0 set) or allocates one cleared block split at countA (bit 0 cleared).
- 0x2E39A0 SetExtArrays2E39A0(obj, a, countA, b, countB): the same for the 0x18-byte entries of the extension +0x4C (u16 counts); given entries get a default +0x14 handler 0x2E4508.
Tests: 4000 cases each, ALL MATCH (cloud only). 20 of 20 mutations caught.

---

<!-- was 1143.md -->
# 1143 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1143a.py):
- 0x2E0600 PoolAlloc2E0600(pool, heap): first free item of a block pool (bitmap per block, bit 7 of byte 0 = item 0, full bytes skipped, the block's item count counted down as used bits pass); none free: a new block on the front of the ring with item 0 taken. The scan's a2, a3, t0-t3 are set as the game leaves them, because 0x2DC1D8's live-ins are unknown (mask a0-t3).
- 0x2E9868 ApplyConfig2E9868(obj, cfg): copies a config record into obj +0x40's block (rate packed from a float through 0x308DD8 / 0x1F8088 for mode 1; kind 1 strcpy, 2 a 16-byte copy, 3 a pointer), then 0x2EDCC0(obj + 0x2C0, cfg); returns +0x1040 + 0x1B4.
Tests: 4000 cases each, ALL MATCH (cloud only). 19 of 19 mutations caught.

---

<!-- was 1144.md -->
# 1144 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1144a.py):
- 0x2E37C0 DestroyNode2E37C0(node): recursive teardown (children first, hook +0x38, extension rings emptied, +0x48 released, unlinked unless the root 0x708388, then own extensions / the node back to their pools). a1 = node is set in a delay slot whether or not the last call runs, so it is set here too.
- 0x2E99D0 QueryConfig2E99D0(obj, cfg): builds a request at 0x70E480, flushes and sends it (0x2E8E00 between 0x321210 / 0x321240), reads the answer back uncached; mode 1 turns two unsigned words into a float ratio the compiler's way.
Tests: 4000 cases each, ALL MATCH (cloud only). 22 of 23 mutations caught; the miss can't change the result (cfg +4 is already 0 on that path). Case for 2E37C0 uses g_hPokeTarget = 1 with two pokes to empty the extension rings.

---

<!-- was 1145.md -->
# 1145 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1145a.py):
- 0x2E8C50 HandleReply2E8C50(msg): reply dispatch by type (jump table 0x6AFD00 for 9-16; others to the gp-0x73A4 hook), then sends the next queued 64-byte request from 0x70C400 when nothing is busy.
- 0x2E7F28 EncodeBlocks2E7F28(src, bytes, dst, stride, start, room): ADPCM-style encoder loop: 28 samples per 16-byte block through 0x2E74C0, byte 1 = 2, while room lasts; f0 = 0.0 as the game leaves it on the early exit.
Tests: 4000 cases each, ALL MATCH (cloud only). 21 of 22 mutations caught; the miss can't change the result (min with 28 at 28). The 2E7F28 case uses g_hCopyTarget so the stack sample buffer is compared at each call.

---

<!-- was 1146.md -->
# 1146 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1146a.py):
- 0x2EB3B0 ReleaseChannel2EB3B0(owner): frees the owner's slot of the 48-slot table 0x70E5C0 with interrupts off: sub-slot busy byte and mask bits (the game's shift: 1 << ((slot - 24) & 31), so low slots use bits 8-31), own busy byte, table entry, the owner's +0x5C bits in the five mask words of its core.
- 0x2E8A50 StartLink2E8A50(hook, hookArg, priority): semaphores, the link thread (0x2E9220 at 0x708BC0), then commands 1 and 2 with up to 600 polling rounds each (answer 1 must be 0x116); failures undo and return 0.
Tests: 4000 cases each, ALL MATCH (cloud only). 20 of 22 mutations caught; the 2 misses change arguments the kit doesn't compare (0x3211B0 / 0x2E9110 live-ins unknown, mask 0). The answers come from pokes at absolute addresses (a0 = 0 at 0x3215A0).

---

<!-- was 1147.md -->
# 1147 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1147a.py):
- 0x2D4F20 CarveTable2D4F20(arena, count): carves a hash table from a 16-byte aligned bump arena: header, count 0x28-byte entries, then a power-of-two bucket array (above count / 2), all cleared.
- 0x2DD8F8 TypeSize2DD8F8(type): byte size by 16-byte type id (0x2DF450 compares ids); array ids recurse on a one-element copy and divide by the 0x2DD478 ratio. A zero ratio gives 0xFFFFFFFF (divu by 0 leaves lo = -1, as PS2Recomp does too).
Tests: 4000 cases each, ALL MATCH (cloud only). 21 of 22 mutations caught; the miss can't change the result (aligning an already aligned value). 2DD8F8 uses g_hCopyTarget for the stack copy.

---

<!-- was 1148.md -->
# 1148 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1148a.py):
- 0x2DAE40 ArraysCovered2DAE40(obj, other): every id of obj's two 0x14-byte arrays must match (0x2DF450) one of other's extension 0x18-byte entries; returns obj or 0.
- 0x2EDE10 CreateBitmapPool2EDE10(tag, total, unit, pool, buffer): header (from pool 0x70F0D0 when not given) and bitmap (given or 0x2DC1D8) of a unit allocator; +8 = bit length via table 0x5C0300. A failed bitmap gives the header back to 0x70F0D0 even when it was given (as the game does). The second-pool branch at 0x2EDF34 can't be reached (the header is never 0 there) and is left out.
Tests: 4000 cases each, ALL MATCH (cloud only). 19 of 19 mutations caught.

---

<!-- was 1149.md -->
# 1149 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1149a.py):
- 0x2DB590 CreateValuePair2DB590(type, a, b, obj, buffers): a record holding up to two values of a type: given buffers or blocks from the size-class pools of table 0x6840E8; values copied in (0x1D7F70), then onto list 0x707C98. The game stores +0x1C = 0 before checking the pooled record, i.e. at address 0x1C when the pool is empty; kept. The table scan's a1-a3 are set as the game leaves them (0x2E0600 live-ins unknown).
Tests: 4000 cases, ALL MATCH (cloud only). 12 of 12 mutations caught.

---

<!-- was 1150.md -->
# 1150 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1150a.py):
- 0x2D3C50 SweepToSegment2D3C50(closest, from, delta, start, end; f12 radius): sphere sweep against a segment: line test (0x2AA350 on the normalised direction), hit point projected and clamped; past either end the end point is swept against with 0x2AA9B8. f0 = the hit fraction or 2.0 for a miss; v0 = the last test's answer.
Tests: 4000 cases, ALL MATCH (cloud only). 12 of 12 mutations caught. The case pokes the line test's num / den out floats on the stack (a0 + 0 / + 4).

---

<!-- was 1151.md -->
# 1151 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1151a.py):
- 0x2D6758 CreateGroup2D6758(count): a 0x80-byte group from the allocator hook 0x7310D0 with count 0x60-byte items (0x2B4AD0, each set up by 0x2D6B18), vectors cleared, +0x6C = 1, +0x70 = 2, +0x40 = -1.0.
- 0x2D7918 UpdateBones2D7918(obj): copies rest matrices into the links (lq / sq, low 4 address bits dropped), translates by minus the joint offset (0x24BCD0) and fixes up (0x24B650); with +8 bit 16, local-to-world for bones with a parent (0x24BE90, a3 = the local matrix as the game leaves it).
Tests: 4000 cases each, ALL MATCH (cloud only). 18 of 18 mutations caught (2D7918 checks the stack offset through g_hCopyTarget).

---

<!-- was 1152.md -->
# 1152 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1152a.py):
- 0x2D8BA0 UpdateBones2D8BA0(obj): a second, byte-identical copy of 0x2D7918 in the game; same body (shares its test case).
- 0x2CCD68 AddPlanePoint2CCD68(count, points, p, normal; f12 d): appends p projected onto the plane unless it is within gp-0x7DC0 of the last point (returns 0) or, with 2+ points, within gp-0x7DBC of the first (returns 1, closed).
Tests: 4000 cases each, ALL MATCH (cloud only). 11 of 12 mutations caught; the miss is a store to the leaf's own stack scratch, which nothing reads afterwards.

---

<!-- was 1153.md -->
# 1153 (eighth worker, decomp-h; range 0x2C8000-0x2EFFFF)
By hand (b1153a.py):
- 0x2ECA28 SetVoiceVolume2ECA28(sound): left / right volume word of a voice: direct levels (flags 3-4), nothing (bit 5), or a pan split through the game's table square root (0x684400; exponent halved, sign bit kept in the exponent arithmetic as the game does) scaled by gp-0x7D08; output mode from a jump table (0x6AFF60: mode 2 mono, 3 scaled). Truncating float to int.
Tests: 4000 cases, ALL MATCH (cloud only). 14 of 16 mutations caught; the 2 misses can't change the result (a sign extension shifted out, and a zero level that truncates to 0 either way).

---

<!-- was 1154.md -->
# Batch 1154 (decomp-h, eighth worker)
- 0x2D5388 LinkEdges2D5388: for each mesh part without flags &3, walks its edges and looks each up in a hash table (key k1*0x3FFD+k2, keys 0xFFFF map to 0x20FFDF); among entries with the same node pair (either order) keeps the one whose normal dot is largest above the float at 0x6B3B78 and stores its +0x20 word at edge+0xD0.
- Tested in the cloud only: 4000 cases ALL MATCH, mutations 11 of 11 caught.

---

<!-- was 1155.md -->
# Batch 1155 (decomp-h, eighth worker)
- 0x2D80F8 ReadMeshBlock2D80F8: reads a 0x30-byte mesh block from a stream (two u16s, allocator hook 0x7310D0, counts, 0x4C / 0xB4 records, u16 pairs, header check, +0x20 / +0x24); on failure tears it down (0x2D8380) and frees it through 0x7310D4 when +0 is 0. Two game delay slots set a1 / a2 to the stream before the failure path (setReg).
- 0x2DFB18 BuildItemTree2DFB18: one buffer for a root (template 0x6AF3D0) and count nodes (0x6AF220) built by 0x2D9990 with a stack build context; globals gp-0x73F0 / -0x6FC8 / -0x73EC / -0x73F4. On a node failure the built nodes and the root are released but the buffer is kept (copied as the game does it). a2 left as part of the size sum.
- Tested in the cloud only: 4000 cases ALL MATCH each. Mutations 13 of 13 and 11 of 13 (missed: a2 of 0x2D9CF0, which its callee mask does not compare, and the array word of the {count, array} stack record; the case's copy knob watches 0x2D9990's build context instead).

---

<!-- was 1156.md -->
# Batch 1156 (decomp-h, eighth worker)
- 0x2D6500 UpdateGroupBounds2D6500: recomputes a group's box (+0x10/+0x20, items' boxes joined by 0x2B4168) and sphere (+0x30, from the box then the items' spheres joined by 0x2B4428), flags +0x70 bits 2/3, +0x40 = -1.0. The found count is not reset between the passes (quirk copied). v0 is left as the game leaves it (the ldl/ldr copy or 0xFFFFFFF7).
- Tested in the cloud only: 4000 cases ALL MATCH, mutations 13 of 15 caught (the 2 missed are an unused stack store and an equivalent rewrite).

---

<!-- was 1157.md -->
# Batch 1157 (decomp-h, eighth worker)
- 0x2D9390 ReadMeshBlockChecked2D9390: the 0x2D80F8 reader for a block set up by 0x2D9088, where each u16 pair at +0x1C must equal the table at 0x6AEF38; tear-down 0x2D9658.
- 0x2D2BB0 FillNodeLists2D2BB0: for each entry of obj (+0xC8 / +0xD4) without flag bit 0, prepares it (0x2D2910) and pushes the nodes 0x2C4B30 hands out (0xE0 bytes, links +0xDC) onto the pool's entry list, growing +0x90. The game's 4x unrolled loop is written as a plain loop; for counts of 2^31 and up it copies the game's jump into the unrolled body (untestable: billions of nodes). t0-t3 set as the game leaves them (0x2D2910 compares a0-t3).
- Tested in the cloud only: 4000 cases ALL MATCH each, mutations 12 of 12 and 14 of 14 caught.

---

<!-- was 1200.md -->
# 1200: 203 functions (ninth decomp worker, 0x1F4210-0x220000, kit decomp-1200)

Written by hand straight from the game code (SLUS_217.31), quirks included: gcc 2.9x C++ runtime pieces (type_info objects and their builtin singletons, RTTI compares and upcasts, frame-info registration, bad_alloc what()), function-local statics with atexit destructors, memory-pool operator delete / calloc wrappers, RenderWare plugin registration, the libjpeg error manager and a colour converter, and many small vtable / list / handler helpers. Names are ours (libjpeg ones follow libjpeg). Where a callee is handed a pointer into the game's own stack frame, the file also writes what the game's prologue saved there; loads and stores through pointers that may hold special addresses go through Guest, as the recompiled code does. No float arithmetic, so no PS2RECOMP-QUIRK notes. Tested in the cloud against the recompiled originals (clean base), 4,000 cases each: random inputs plus tailored lists and rows (decomp-1200/c12_cases.inc). All the same, calls included. Not built on the PC or run in the game.

Kit: /mnt/project-files/decomp-1200 (a decomp-c copy that uses the funcs2.json bounds). ExitWithZero (0x1F63A0) is tested with END_FIX_MORE="0x1f63a0=0x1f63a8".

| Address | Name | Flags | What it does |
|---|---|---|---|
| 0x1F4210 | DeleteObject_33EAF8 | Calls | (): when the object at 0x33EAF8 exists, its virtual deleting destructor runs (gcc 2 vtable at obj+4, entry ... |
| 0x1F4258 | ForwardIfKind_6F8918 | Calls | (a, ref): when ref+0 holds the kind kept at 0x6F8918 and ref+4 points somewhere, 0x1F4298(a, word (ref+4)+0 ... |
| 0x1F4388 | SetRange15To34 | Leaf, Void | (obj): float obj+0x18 = 15.0, float obj+0x1C = 34.0 (15.0 is left in f0, 34.0 in f1). |
| 0x1F48D0 | FindOrCreate_6B4144 | Calls | (): r = 0x1F4E98(word 0x6B4144, word 0x33EB00, 1); when r is 0, 0x1F4B88(word 0x6B4144, word 0x33EB00) inst ... |
| 0x1F4998 | NewAndInit1F4A90 | Calls | (p): obj = 0x2023C0(0x28, 2) (allocate), then 0x1F4A90(obj, 0, p, 0, 0, -1) (tail). |
| 0x1F4B28 | DeleteListItems | Calls | (list): for each node of the list at list+4 (node {+0 item, +4 next}; next is read before the item goes): a ... |
| 0x1F5080 | FindByName1F50E8 | Calls | (obj, name, a, b, c): 0x1F50E8(obj, IdHash(name, -1) (0x197100), a, b, c). |
| 0x1F6048 | DestroySingleton_5BEB14 | Calls | (): when the object at 0x5BEB14 exists: 0x205BF8(obj+0x18), operator delete(obj) (0x2022E0), and the pointe ... |
| 0x1F6168 | OpenAndStart_700080 | Calls | (): h = 0x2742F8(3, 2, 0x700080, 0x800, &out1, &out2, 0, 2) (two 0x10-byte stack slots); 0 when h is 0 or 0 ... |
| 0x1F63A0 | ExitWithZero | Calls | (): tail jump to exit (0x327310) with status 0, whatever the caller passed. |
| 0x1F6858 | RunDestructorList | Calls | (): __do_global_dtors: while the pointer at 0x5BEB20 points to a non-zero entry, the pointer steps on by 4 ... |
| 0x1F6C20 | JumpTo1F8430 | Calls | (): tail jump to 0x1F8430 (calls the handler held at 0x5BEC50). |
| 0x1F8150 | ExtendFloatToDouble | Calls | (f): __extendsfdf2 (gcc soft-float fp-bit): unpacks f (0x1F7FC8) into {class, sign, exponent, fraction} on ... |
| 0x1F8430 | CallHandler_5BEC50 | Calls | (): calls the function pointer at 0x5BEC50 (arguments passed through) and returns what it returns. |
| 0x1F8458 | PickIfSameName | Calls | (a, b, value): value when strcmp(a, b) (0x31287C) is 0, else 0. |
| 0x1F8488 | DoNothing_1F8488 | Leaf, Void | (): returns straight away. |
| 0x1F84E8 | CallHandler_5BEC54 | Calls | (): calls the function pointer at 0x5BEC54 (arguments passed through) and returns what it returns. |
| 0x1F8510 | HandlerResultPlus8 | Calls | (): (the function pointer at 0x5BEC54)() + 8. |
| 0x1F8538 | InstallHandler_1F8560 | Calls | (): the handler at 0x5BEC54 becomes 0x1F8560, which is then called straight away (its result is returned). |
| 0x1F8560 | GetStatic_701A30 | Calls | (): the first call (guard word 0x701A40 still 0) sets the guard to 1, clears the 0x10 bytes at 0x701A30 (me ... |
| 0x1F85C8 | HandlerResultPlus4 | Calls | (): (the function pointer at 0x5BEC54)() + 4. |
| 0x1F88C8 | GetShort6 | Leaf | (p): the signed 16-bit value at p+6. |
| 0x1F88D0 | GetShort4 | Leaf | (p): the signed 16-bit value at p+4. |
| 0x1F9428 | SwapHandler_5BF248 | Leaf | (fn): stores fn in the word at 0x5BF248 and returns the old one (a set_*_handler). |
| 0x1F9478 | FirstWordOfHandlerBlock | Calls | (): the word at HandlerResultPlus8() (0x1F8510). |
| 0x1F94F8 | CallFree_1F94F8 | Calls | (p): free(p) (0x315218); returns what it returns. |
| 0x1F9518 | ResolveCached | Calls | (obj, getter, info): 0 when info is given and its kind (int16 at info+4) is not 4. With getter -1 (as a who ... |
| 0x1F9A00 | CallSlot4AndLoad | Calls | (obj): the word at what obj's virtual function at vtable+4 returns (obj passed on). |
| 0x1F9A28 | Dtor_1F9A28 | Calls | (obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is freed (opera ... |
| 0x1F9A58 | SetVtable_6A2CE0 | Leaf | (obj): constructor body: the vtable (word at obj) = 0x6A2CE0; returns obj. |
| 0x1F9A70 | TypeInfoOf_bad_exception | Calls | (): the type_info of class bad_exception (gcc 2 __tf function): the first call (word at 0x735490 still 0) m ... |
| 0x1F9AC0 | Dtor_1F9AC0 | Calls | (obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is freed (opera ... |
| 0x1F9AF0 | SetVtable_6A2CF8 | Leaf | (obj): constructor body: the vtable (word at obj) = 0x6A2CF8; returns obj. |
| 0x1FA6E0 | RegisterFrameInfo | Leaf | (begin, object): __register_frame_info: object {+0 pc_begin 0, +4 pc_end 0, +8 fde_begin = begin, +0xC = be ... |
| 0x1FAAD0 | SwapHandler_5BF5DC | Leaf | (fn): stores fn in the word at 0x5BF5DC and returns the old one (a set_*_handler). |
| 0x1FAAE0 | ReturnSecond_1FAAE0 | Leaf | (a, b): returns b. |
| 0x1FAAE8 | ReturnSecond_1FAAE8 | Leaf | (a, b): returns b. |
| 0x1FAAF0 | BadAllocWhat | Leaf | (): bad_alloc::what(): the string "bad_alloc" at 0x6A2E00. |
| 0x1FAB50 | Dtor_1FAB50 | Calls | (obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is freed (opera ... |
| 0x1FAC38 | InitTypeInfo_6A2E80 | Leaf | (obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A2E80. v0 is left holding 0x6A2E80 (0x6A000 ... |
| 0x1FAC58 | UpcastIfSameType | Calls | (info, target, unused, obj): obj when SameNamePtr(info, target) (0x1FABB0) is true, else 0. |
| 0x1FAEF8 | InitTypeInfo_6A2E50 | Leaf | (obj, name, a, b): {+0 name, +4 vtable 0x6A2E50, +8 a, +0xC b}; returns obj. |
| 0x1FAF18 | TypeInfoOf_class_type_info | Calls | (): the type_info of class class_type_info (gcc 2 __tf function): the first call (word at 0x7354B0 still 0) ... |
| 0x1FAF68 | TypeInfoDtor_1FAF68 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FAF88 | InitTypeInfo_6A2E68 | Leaf | (obj, name, base): {+0 name, +4 vtable 0x6A2E68, +8 base}; returns obj. |
| 0x1FAFA8 | TypeInfoOf_si_type_info | Calls | (): the type_info of class si_type_info (gcc 2 __tf function): the first call (word at 0x7354D0 still 0) ma ... |
| 0x1FAFF8 | TypeInfoDtor_1FAFF8 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FB018 | InitTypeInfo_6A2E80b | Leaf | (obj, name): name at obj+0, vtable (+4) = 0x6A2E80; returns obj. |
| 0x1FB030 | TypeInfoOf_user_type_info | Calls | (): the type_info of class user_type_info (gcc 2 __tf function): the first call (word at 0x7354C0 still 0) ... |
| 0x1FB080 | TypeInfoDtor_1FB080 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FB0A0 | Dtor_1FB0A0 | Calls | (obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is freed (opera ... |
| 0x1FB0D0 | SetVtable_6A2E98 | Leaf | (obj): constructor body: the vtable (word at obj) = 0x6A2E98; returns obj. |
| 0x1FB0E8 | TypeInfoOf_bad_typeid | Calls | (): the type_info of class bad_typeid (gcc 2 __tf function): the first call (word at 0x7354E0 still 0) make ... |
| 0x1FB138 | Dtor_1FB138 | Calls | (obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A2CF8; obj is freed (opera ... |
| 0x1FB168 | SetVtable_6A2EB0 | Leaf | (obj): constructor body: the vtable (word at obj) = 0x6A2EB0; returns obj. |
| 0x1FB180 | TypeInfoOf_bad_cast | Calls | (): the type_info of class bad_cast (gcc 2 __tf function): the first call (word at 0x7354F0 still 0) makes ... |
| 0x1FB1D0 | TypeInfoNotEqual | Calls | (a, b): type_info::operator!=: 1 - SameNamePtr(a, b) (0x1FABB0). |
| 0x1FB1F0 | TypeInfoName | Leaf | (info): type_info::name(): the word at info+0. |
| 0x1FB1F8 | InitTypeInfo_6A2EC8 | Leaf | (obj, name): type_info constructor: name at obj+0, vtable (+4) = 0x6A2EC8; returns obj. |
| 0x1FB250 | TypeInfoBefore | Calls | (a, b): type_info::before(): 1 when strcmp(a->name, b->name) (0x31287C) is negative. |
| 0x1FB740 | IsPointerTypeMatch | Calls | (obj): 0 for no obj; otherwise, with info = word obj+4 {+0 delta (int16), +4 name}: 1 when 0x1FB858(word in ... |
| 0x1FB790 | InitTypeInfo_6A3048 | Leaf | (obj, name, a): when obj is not 0: {+0 name, +4 vtable 0x6A3048, +8 a}. v0 is left holding 0x6A3048 (0x6A00 ... |
| 0x1FB7B0 | InitTypeInfo_6A3038 | Leaf | (obj, name, a, b): when obj is not 0: {+0 name, +4 vtable 0x6A3038, +8 b, +0xC a}. v0 is left holding 0x6A3 ... |
| 0x1FB7D8 | InitTypeInfo_6A3018 | Leaf | (obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A3018. v0 is left holding 0x6A3018 (0x6A000 ... |
| 0x1FB7F8 | InitTypeInfo_6A3008 | Leaf | (obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A3008. v0 is left holding 0x6A3008 (0x6A000 ... |
| 0x1FB818 | InitTypeInfo_6A2FF8 | Leaf | (obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A2FF8. v0 is left holding 0x6A2FF8 (0x6A000 ... |
| 0x1FB838 | InitTypeInfo_6A2FE8 | Leaf | (obj, name): when obj is not 0: name at obj+0, vtable (+4) = 0x6A2FE8. v0 is left holding 0x6A2FE8 (0x6A000 ... |
| 0x1FB908 | TypeInfo_void | Leaf | (): __tfv, the type_info of 'void' (gcc 2): the first call builds the object at 0x5BFA08 {+0 name 0x6A2F60 ... |
| 0x1FB940 | TypeInfo_long_long | Leaf | (): __tfx, the type_info of 'long long' (gcc 2): the first call builds the object at 0x5BFA10 {+0 name 0x6A ... |
| 0x1FB978 | TypeInfo_long | Leaf | (): __tfl, the type_info of 'long' (gcc 2): the first call builds the object at 0x5BFA18 {+0 name 0x6A2F70 ... |
| 0x1FB9B0 | TypeInfo_int | Leaf | (): __tfi, the type_info of 'int' (gcc 2): the first call builds the object at 0x5BFA20 {+0 name 0x6A2F78 ( ... |
| 0x1FB9E8 | TypeInfo_short | Leaf | (): __tfs, the type_info of 'short' (gcc 2): the first call builds the object at 0x5BFA28 {+0 name 0x6A2F80 ... |
| 0x1FBA20 | TypeInfo_bool | Leaf | (): __tfb, the type_info of 'bool' (gcc 2): the first call builds the object at 0x5BFA30 {+0 name 0x6A2F88 ... |
| 0x1FBA58 | TypeInfo_char | Leaf | (): __tfc, the type_info of 'char' (gcc 2): the first call builds the object at 0x5BFA38 {+0 name 0x6A2F90 ... |
| 0x1FBA90 | TypeInfo_wchar_t | Leaf | (): __tfw, the type_info of 'wchar t' (gcc 2): the first call builds the object at 0x5BFA40 {+0 name 0x6A2F ... |
| 0x1FBAC8 | TypeInfo_long_double | Leaf | (): __tfr, the type_info of 'long double' (gcc 2): the first call builds the object at 0x5BFA48 {+0 name 0x ... |
| 0x1FBB00 | TypeInfo_double | Leaf | (): __tfd, the type_info of 'double' (gcc 2): the first call builds the object at 0x5BFA50 {+0 name 0x6A2FA ... |
| 0x1FBB38 | TypeInfo_float | Leaf | (): __tff, the type_info of 'float' (gcc 2): the first call builds the object at 0x5BFA58 {+0 name 0x6A2FB0 ... |
| 0x1FBB70 | TypeInfo_unsigned_int | Leaf | (): __tfUi, the type_info of 'unsigned int' (gcc 2): the first call builds the object at 0x5BFA60 {+0 name ... |
| 0x1FBBA8 | TypeInfo_unsigned_long | Leaf | (): __tfUl, the type_info of 'unsigned long' (gcc 2): the first call builds the object at 0x5BFA68 {+0 name ... |
| 0x1FBBE0 | TypeInfo_unsigned_long_long | Leaf | (): __tfUx, the type_info of 'unsigned long long' (gcc 2): the first call builds the object at 0x5BFA70 {+0 ... |
| 0x1FBC18 | TypeInfo_unsigned_short | Leaf | (): __tfUs, the type_info of 'unsigned short' (gcc 2): the first call builds the object at 0x5BFA78 {+0 nam ... |
| 0x1FBC50 | TypeInfo_unsigned_char | Leaf | (): __tfUc, the type_info of 'unsigned char' (gcc 2): the first call builds the object at 0x5BFA80 {+0 name ... |
| 0x1FBC88 | TypeInfo_signed_char | Leaf | (): __tfSc, the type_info of 'signed char' (gcc 2): the first call builds the object at 0x5BFA88 {+0 name 0 ... |
| 0x1FBCC0 | TypeInfoOf_array_type_info | Calls | (): the type_info of class array_type_info (gcc 2 __tf function): the first call (word at 0x735500 still 0) ... |
| 0x1FBD10 | TypeInfoDtor_1FBD10 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FBD30 | TypeInfoOf_ptmd_type_info | Calls | (): the type_info of class ptmd_type_info (gcc 2 __tf function): the first call (word at 0x735510 still 0) ... |
| 0x1FBD80 | TypeInfoDtor_1FBD80 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FBDA0 | TypeInfoOf_ptmf_type_info | Calls | (): the type_info of class ptmf_type_info (gcc 2 __tf function): the first call (word at 0x735520 still 0) ... |
| 0x1FBDF0 | TypeInfoDtor_1FBDF0 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FBE10 | TypeInfoOf_func_type_info | Calls | (): the type_info of class func_type_info (gcc 2 __tf function): the first call (word at 0x735530 still 0) ... |
| 0x1FBE60 | TypeInfoDtor_1FBE60 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FBE80 | TypeInfoOf_builtin_type_info | Calls | (): the type_info of class builtin_type_info (gcc 2 __tf function): the first call (word at 0x735540 still ... |
| 0x1FBED0 | TypeInfoDtor_1FBED0 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FBEF0 | TypeInfoOf_attr_type_info | Calls | (): the type_info of class attr_type_info (gcc 2 __tf function): the first call (word at 0x735550 still 0) ... |
| 0x1FBF40 | TypeInfoDtor_1FBF40 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FBF60 | TypeInfoOf_pointer_type_info | Calls | (): the type_info of class pointer_type_info (gcc 2 __tf function): the first call (word at 0x735560 still ... |
| 0x1FBFB0 | TypeInfoDtor_1FBFB0 | Calls | (obj, flags): destructor of a type_info subclass: passes straight on to type_info's (0x1FAB80, which resets ... |
| 0x1FC060 | Call1FF298_701A78 | Calls | (): 0x1FF298(0x701A78). |
| 0x1FC190 | ReadTwoWords | Calls | (unused, stream): 0x24D518(stream, &a, 4) then 0x24D518(stream, &b, 4) into two stack words (b set to 0 fir ... |
| 0x1FC5E0 | DoNothing_1FC5E0 | Leaf, Void | (): returns straight away. |
| 0x1FC5E8 | DoNothing_1FC5E8 | Leaf, Void | (): returns straight away. |
| 0x1FC5F0 | ClearOutPair | Leaf | (a, b, outA, outB): *outA = 0, *outB = 0; returns 0. |
| 0x1FC600 | ClearOut | Leaf | (a, out): *out = 0; returns 0. |
| 0x1FC840 | Release1FF460And2042F0 | Calls | (obj): ref = {word 0x701A90, obj} on the stack; unless ref.p is the shared empty one (word 0x701A70) or *re ... |
| 0x1FF380 | Call1FEB08Then1FE690 | Calls | (a, b, c): 0x1FEB08(a, b, c), then 0x1FE690(a, b, c); returns what the second returns. |
| 0x1FF508 | FreeUnflaggedNodes | Calls | (node): walks node {+0 next, +4 prev, +8 flag} by next; each node whose flag is 0 is unlinked (prev->next = ... |
| 0x1FF6A0 | AllocTracked | Calls | (): the count at 0x5C0138 goes up by 1 (the peak at 0x5C013C goes up by 0x40 when the count passes it), the ... |
| 0x1FF700 | FreeTracked | Calls | (p): nothing for 0; otherwise the count at 0x5C0138 goes down by 1 and the free function at 0x7310E4 is cal ... |
| 0x1FF740 | ClearFieldAtOffset_5C0144 | Leaf | (obj): the word at obj + (offset held at 0x5C0144) = 0; returns obj. |
| 0x1FF758 | CopyFieldAtOffset_5C0144 | Leaf | (dst, src): with off = the word at 0x5C0144: word dst+off = word src+off; returns dst. |
| 0x1FF778 | RegisterPlugin7FF | Calls | (): offset = 0x255E78(4, 0x7FF, ClearFieldAtOffset_5C0144, 0, CopyFieldAtOffset_5C0144) (a 4-byte plugin, i ... |
| 0x1FF7C0 | SetFieldAtOffset_5C0144 | Leaf | (obj, value): the word at obj + (offset held at 0x5C0144) = value. v0 is left holding 0x5C0000. |
| 0x1FF800 | StaticDestroy_1FEE80 | Calls | (): runs the file's static destructors: 0x1FEE80(0, 0xFFFF) (__static_initialization_and_destruction_0(init ... |
| 0x1FF8D8 | Call200148_712 | Calls | (): 0x200148(0x712, 0x1FF820). |
| 0x2001E8 | ReadIntoTempBuffer | Calls | (obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate the size kept at obj+4), 0x24D518(stream, buf, word ... |
| 0x200888 | DoNothing_200888 | Leaf, Void | (): returns straight away. |
| 0x200890 | DoNothing_200890 | Leaf, Void | (): returns straight away. |
| 0x200C08 | FindInListById | Calls | (list, id): walks the nodes at list+4 (node {+0 item, +4 next}) and returns the first item whose virtual id ... |
| 0x200DE8 | Detach2558B8 | Calls | (obj, out): with s = word obj+0x3C: 0x2558B8(s, obj), s+4 = 0, *out = obj; returns 0. |
| 0x200FB8 | Find1FE338Then2D6DC0 | Calls | (a): r = 0x1FE338(a, 0x6A36B8); 0 when r is 0, else 0x2D6DC0(r). |
| 0x201890 | PopIfUnused | Calls | (holder): with top = word holder+0: 0 when top+0x20 is set (in use); otherwise, when top is not 0, holder+0 ... |
| 0x2019D0 | Call201010Then19F0B8 | Calls | (a, b, c): r = 0x201010(a, b, c, 0x6A39F8), then 0x19F0B8() (registers as the first call left them); return ... |
| 0x201F90 | GetStatic_6B4158 | Calls | (): a function-local static: the first time (guard word 0x702CD8 still 0) it is built with 0x201FE8(0x6B415 ... |
| 0x2022E0 | OperatorDelete | Calls | (p): nothing for 0; p goes back to the first pool that owns it (0x202B60(word 0x5C0270, p), then 0x203170(w ... |
| 0x202350 | OperatorDeleteArray | Calls | (p): nothing for 0; p goes back to the first pool that owns it (0x202B60(word 0x5C0270, p), then 0x203170(w ... |
| 0x202630 | FreeMemory | Calls | (p): nothing for 0; p goes back to the first pool that owns it (0x202B60(word 0x5C0270, p), then 0x203170(w ... |
| 0x2026A0 | Call201CB0Mode2 | Calls | (a, b): 0x201CB0(a, b, 2, 0x40000, 0); returns what it returns. |
| 0x2026C8 | Calloc_2026C8 | Calls | (count, size): when the pool at 0x5C0274 exists and count * size (EE mult, low 32 bits) is at most 0x400, t ... |
| 0x2046B0 | Dtor_6A3C48 | Calls | (obj, flags): destructor: vtable (word at obj) = 0x6A3C48, ReleaseBuffersAndChild(obj) (0x204780), then the ... |
| 0x204708 | ReturnZero_204708 | Leaf | (): returns 0. |
| 0x204710 | GetWord4_204710 | Leaf | (obj): the word at obj+4. |
| 0x204718 | Check13BE90ThenLoad | Calls | (obj, a, b): 0 when 0x13BE90(a, word obj+8) is non-zero; otherwise 0x1FDE98(b, word (word obj+4)+0, word ob ... |
| 0x204780 | ReleaseBuffersAndChild | Calls | (obj): operator delete(word obj+8) (0x2022E0), obj+8 = 0; when obj+4 holds a child, its virtual deleting de ... |
| 0x204868 | ReplaceBuffer206D58 | Calls | (obj, source): operator delete(word obj+4) (0x2022E0), obj+4 = 0; when source is not 0, obj+4 = 0x206D58(so ... |
| 0x204CC0 | Release1FE170AndNext | Calls | (obj): 0x1FE170(word obj+0); then, when obj+4 is set, 0x203948(word obj+4, obj). |
| 0x204D00 | ReturnZero_204D00 | Leaf | (): returns 0. |
| 0x204D08 | Dtor_204D08 | Calls | (obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A3CB8; obj is freed (opera ... |
| 0x204D38 | Dtor_6A3C80 | Calls | (obj, flags): destructor: vtable (word at obj) = 0x6A3C80, 0x204DA8(obj), then the base vtable 0x6A3CB8; ob ... |
| 0x204D90 | ReturnOne_204D90 | Leaf | (): returns 1. |
| 0x204D98 | GetWord4_204D98 | Leaf | (obj): the word at obj+4. |
| 0x204DA0 | ReturnZero_204DA0 | Leaf | (): returns 0. |
| 0x204DD0 | StaticInit_2045F0 | Calls | (): runs the file's static constructors: 0x2045F0(1, 0xFFFF) (__static_initialization_and_destruction_0(ini ... |
| 0x204DF0 | StaticDestroy_2045F0 | Calls | (): runs the file's static destructors: 0x2045F0(0, 0xFFFF) (__static_initialization_and_destruction_0(init ... |
| 0x2056C8 | GetStatic_735570 | Calls | (): a function-local static: the first time (guard word 0x702D08 still 0) the guard is set to 1, the object ... |
| 0x205CE0 | SetString_5C028C | Calls | (text): the string kept at 0x5C028C is replaced by a copy of text: the old one is freed (0x202350) when the ... |
| 0x205F68 | Call24D518Product | Calls | (a, b, size, count): 0x24D518(a, b, size * count, count) (EE mult, low 32 bits of the signed product); retu ... |
| 0x2062D0 | SetVtable28AndCall205740 | Calls | (obj): the word at obj+0x28 = 0x6A3F18, then 0x205740(obj) (tail). |
| 0x2062F8 | Dtor_6A3F00 | Calls | (obj, flags): obj+0x28 = vtable 0x6A3F00; when obj+0x34 is set and obj+0x2C holds something, 0x202350(word ... |
| 0x2064B8 | StaticInit_2055D0 | Calls | (): runs the file's static constructors: 0x2055D0(1, 0xFFFF) (__static_initialization_and_destruction_0(ini ... |
| 0x2064D8 | StaticDestroy_2055D0 | Calls | (): runs the file's static destructors: 0x2055D0(0, 0xFFFF) (__static_initialization_and_destruction_0(init ... |
| 0x2065F8 | GetWord2014Of1C | Leaf | (obj): the word at (word obj+0x1C)+0x2014. |
| 0x206608 | Call202570Product | Calls | (unused, count, size): 0x202570(count * size, 0x2F) (EE mult: low 32 bits of the signed product, which also ... |
| 0x206628 | Call202630Second | Calls | (unused, p): 0x202630(p); returns what it returns. |
| 0x206648 | DeleteWith2142C8 | Calls | (obj): when obj is not 0: 0x2142C8(obj+0x2018), then operator delete(obj) (0x2022E0). Returns 1. |
| 0x206868 | ReturnZero_206868 | Leaf | (): returns 0. |
| 0x206F38 | FindFirstMatch | Calls | (node, out): r = 0x2506B0(node, out); when r is not 0 it is stored in *out and 0 is returned (stop); otherw ... |
| 0x206F90 | Query2266F0 | Calls | (obj): 0x2266F0(word obj+4, 0x206F38, &result) with result (on the stack) set to 0 first; returns result. |
| 0x206FC0 | Call282DB8ReturnSelf | Calls | (obj, ...): 0x282DB8(obj, ...); returns obj. |
| 0x207010 | CountOrRemember | Leaf | (value, counter): when *counter is 0, value is kept in the word at 0x5C0298 and 0 is returned; otherwise *c ... |
| 0x207038 | FindWithCountOrRemember | Calls | (list, count): the word at 0x5C0298 = 0; 0x255168(list, CountOrRemember (0x207010), &count) with count on t ... |
| 0x208300 | SetHandler2081E0 | Leaf | (obj): the word at (word obj+0x1B4) = 0x2081E0 (also left in v0). |
| 0x208318 | Restart1B4 | Calls | (obj): with s = word obj+0x1B4: s {+0x18 1, +0 0x2081E0, +0x10 0, +0x14 0}; then obj's virtual function at ... |
| 0x20A618 | ResetCounters1B8 | Leaf | (obj): obj+0x1A0, +0xD8, +0x90 = 0; with s = word obj+0x1B8 (read first, returned): s+0xA4, +0xC, +0x10, +0 ... |
| 0x20B0E0 | CreateHandlers1A4 | Calls | (obj): h = obj's allocator (first function of the table at obj+4) called with (obj, 1, 0x1C); obj+0x1A4 = h ... |
| 0x20B140 | NotifyAndCount1A4 | Calls | (obj): when obj+0x54 is set, calls the function at (word obj+0x1CC)+8 (obj passed on); then the count at (w ... |
| 0x20B7E8 | ResetState1C4 | Leaf | (obj): with s = word obj+0x1C4: s+0x24 = 0, s+0x2C = word obj+0x74 (left in v0). |
| 0x20B918 | EmitAndAdvance | Calls | (obj, a, &count, unused, table, &index): calls the function at (word obj+0x1C4)+0xC with (obj, a, count, &t ... |
| 0x20D4D0 | CopyIntoState1C4 | Leaf | (obj): with s = word obj+0x1C4: s+0x5C = word obj+0x138 (left in v0), s+0x60 = word obj+0x74. |
| 0x20D678 | StoreThirdInFourth | Leaf, Void | (a, b, value, out): *out = value. |
| 0x20D680 | ClearFourth | Leaf, Void | (a, b, c, out): *out = 0. |
| 0x20D9F8 | JpegStdError | Leaf | (err): libjpeg's jpeg_std_error: fills in the error manager: methods {+0 error_exit 0x20DA68, +4 emit_messa ... |
| 0x20DC50 | JpegResetErrorMgr | Leaf | (cinfo): libjpeg's reset_error_mgr: with err = cinfo->err (+0): num_warnings (doubleword err+0x70) = 0, the ... |
| 0x20F380 | Shutdown20F380 | Calls | (obj): 0x20ED30(obj, 1), 0x20ED30(obj, 0), 0x20F408(obj, word obj+4, 0x68), obj+4 = 0, then 0x20F4B0(obj) ( ... |
| 0x210638 | DoNothing_210638 | Leaf, Void | (): returns straight away. |
| 0x210640 | SetMode2EAndCallSlot0 | Calls | (obj): with h = word obj+0: h+0x14 = 0x2E, then h's first virtual function (word at (word obj+0)+0) is call ... |
| 0x212168 | DoNothing_212168 | Leaf, Void | (): returns straight away. |
| 0x212170 | SetFlag1C_1CC | Leaf | (obj): the word at (word obj+0x1CC)+0x1C = 1; returns 1. |
| 0x212350 | SetFlag24_18 | Leaf | (obj): the word at (word obj+0x18)+0x24 = 1; returns 1. |
| 0x212568 | DoNothing_212568 | Leaf, Void | (): returns straight away. |
| 0x2142C8 | CloseHandle24 | Calls | (obj): -2 for no obj, no handle at obj+0x24 or no close function at obj+0x2C. Otherwise, when the handle's ... |
| 0x2149D0 | FreeSecond | Calls | (unused, p): free(p) (0x315218); returns what it returns. |
| 0x216EC0 | ForEachInList_702D34 | Calls | (): for each node of the list at 0x702D34 (node {+0 item, +4 next}): 0x217170(item). |
| 0x216F28 | CreateFirstIfEmpty_702D34 | Calls | (p): 0 when the list at 0x702D34 has a first node whose item is set; otherwise obj = 0x2023C0(0x29C, 2) (al ... |
| 0x217748 | FlushPending28C | Calls | (obj): nothing when the list at obj+0x28C is empty. Otherwise obj+0x294 = 0x2287C8(word obj+0x290, 0, 3); e ... |
| 0x217B08 | StaticInit_216DC8 | Calls | (): runs the file's static constructors: 0x216DC8(1, 0xFFFF) (__static_initialization_and_destruction_0(ini ... |
| 0x217B28 | StaticDestroy_216DC8 | Calls | (): runs the file's static destructors: 0x216DC8(0, 0xFFFF) (__static_initialization_and_destruction_0(init ... |
| 0x218780 | Dtor_218780 | Calls | (obj, flags): frees the six buffers at obj+0 .. obj+0x14 (operator delete, 0x2022E0), then obj itself when ... |
| 0x219AC0 | Call2187F8Swapped | Calls | (a, b): 0x2187F8(b, a); returns a. |
| 0x21AF40 | DtorList21B318 | Calls | (list, flags): pops every node off the list at list+0 (next at node+0xC) and passes it to 0x21B318; then fr ... |
| 0x21B420 | InitCounter34 | Leaf | (obj): obj {+0 1, +4 .. +0x30 all 0}; returns obj. |
| 0x21B478 | CopySlotAndAttach | Calls | (dst, src, offset): e = word src+offset is copied to dst+offset; when e is not 0, 0x21B788(e, src+offset, d ... |
| 0x21B4B8 | ReleaseSlot21B798 | Calls | (obj, offset): when the word at obj+offset is set, 0x21B798(it); the word is cleared. Returns obj. |
| 0x21B760 | EntrySizeAt | Leaf | (table, offset): with e = word table+offset: -1 when e is 0, else (word e+0x2C) * 8 + 0x30. |
| 0x21B798 | ReleaseRef | Calls | (obj): the count at obj+0 goes down by 1; when it reaches 0, the buffer at obj+0x30 (if any) is released wi ... |
| 0x21C0E0 | DetachHandler4 | Calls | (obj): when obj+4 is set, calls the function at (word obj+4)+0x28 with obj; then obj+0x14 = 0 and obj+4 = 0. |
| 0x21D450 | ResetPlayback1AC | Leaf | (obj): obj+0x94 = 0; with s = word obj+0x1AC: s+0x1C = 1 when the count at obj+0x148 is 2 or more (returns ... |
| 0x21D4A0 | PickStepper1AC | Calls | (obj): with s = word obj+0x1AC: when s+0x10 is set, s+0xC = 0x21CA68 if obj+0x50 is set and 0x21C918(obj) s ... |
| 0x21D510 | ReturnZero_21D510 | Leaf | (): returns 0. |
| 0x21DAB8 | Call2121D0From70 | Calls | (obj, holder, b, c): 0x2121D0(word holder+0, b, c, 0, (t0 as given), word obj+0x70); returns what it returns. |
| 0x21DAE8 | JpegGrayRgbConvert | Leaf | (cinfo, input_buf, input_row, output_buf, num_rows): libjpeg's gray_rgb_convert (this build writes 4-byte p ... |
| 0x21DCE0 | DoNothing_21DCE0 | Leaf, Void | (): returns straight away. |
| 0x21F7F0 | CreateState1BC | Calls | (obj): s = obj's allocator (first function of the table at obj+4) called with (obj, 1, 0xF8); obj+0x1BC = s ... |

---

<!-- was 1201.md -->
# 1201: 71 functions (ninth decomp worker, 0x1F4210-0x220000, kit decomp-1200)

Written by hand straight from the game code (SLUS_217.31), quirks included: libjpeg colour quantizers and upsamplers, list destructors and static-list walkers, map inserts and lookups, sized-block readers, reference release / notify helpers, chunk readers, global constructors and more small vtable / list helpers. Names are ours (libjpeg ones follow libjpeg). Where a callee is handed a pointer into the game's own stack frame, the file also writes what the game's prologue saved there; loads and stores through pointers that may hold special addresses go through Guest, as the recompiled code does. No float arithmetic, so no PS2RECOMP-QUIRK notes. Tested in the cloud against the recompiled originals (clean base), 4,000 cases each: random inputs plus tailored lists and rows (decomp-1200/c12_cases.inc). All the same, calls included. Not built on the PC or run in the game.

Kit: /mnt/project-files/decomp-1200 (a decomp-c copy that uses the funcs2.json bounds). Junk-prefixed starts are tested with END_FIX_MORE="0x1ff908=0x1ff980 0x1fde68=0x1fde90 0x202790=0x2027b4 0x1fe670=0x1fe690".

| Address | Name | Flags | What it does |
|---|---|---|---|
| 0x1F49E0 | Dtor_6A2820 | Calls | (list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to 0x6A2820, ... |
| 0x1F4A90 | InitEntry_6A2808 | Calls | (obj, owner, name, d, a, b): obj {+0x20 owner, +0 / +4 / +8 / +0x18 / +0x1C 0, +0x14 d, +0xC 0x6A2820, +0x2 ... |
| 0x1F4F58 | FindOrAddByName | Calls | (obj, name, add): r = 0x1F4EE0(obj, IdHash(name, -1) (0x197100), 1); when r is 0 and add is set, 0x1F5080(o ... |
| 0x1F4FD0 | FindInTreeOrCreate | Calls | (node, key, create): node itself when its key (+0x10) is key; otherwise the first match 0x1F4EE0(child, key ... |
| 0x1F55D8 | LoadChunkIfValid | Calls | (owner, header): a chunk header {+0 magic (4 bytes, compared with the string whose address is at 0x33EAFC, ... |
| 0x1F60C0 | LoadModuleFromCd | Calls | (name, argLength, args): builds "cdrom0:\Modules\<name>;1" in a 1 KB stack buffer (0x313F10 = sprintf with ... |
| 0x1F68B0 | RunGlobalConstructors | Calls | (): gcc's __do_global_ctors: the list at 0x688C04 starts with its count, or -1 when the entries up to the f ... |
| 0x1F7FC8 | UnpackFloat | Leaf | (&f, out): gcc soft-float fp-bit unpack_f (no denormals): out {+0 class, +4 sign, +8 exponent, +0xC fractio ... |
| 0x1FA708 | DeregisterFrameInfo | Calls | (begin): __deregister_frame_info: finds the object registered for begin in the list at 0x701A50 (object {+0 ... |
| 0x1FAC88 | SiTypeInfoDcast | Calls | (info, target, a, obj, b, c): __si_type_info::dcast: obj when info is target (SameNamePtr, 0x1FABB0); other ... |
| 0x1FB858 | CallVirtualWithGetters | Calls | (getObject, getFirst, a2, a3, getSecond, t1): obj = getObject(); first = getFirst(); second = getSecond(); ... |
| 0x1FBFD0 | ReadChunk1FC640Delete | Calls | (obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word obj+4) (read), 0x1FC640 ... |
| 0x1FC080 | ReadChunk1FC640Apply | Calls | (obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word obj+4) (read), 0x1FC260 ... |
| 0x1FC118 | LoadAndApply1FC738 | Calls | (obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word obj+4) (read), 0x1FC260 ... |
| 0x1FC1D8 | RegisterChunkReaders | Calls | (): 0x200148(id, reader) for 0x704 -> 0x1FC118, 0x705 -> 0x1FC080, 0x70D -> 0x1FBFD0, 0x70E -> 0x1FC060, 0x ... |
| 0x1FC320 | SkipToNextChunk | Leaf | (it, found): it {+0 current chunk, +4 wanted id}; chunks {+0 size, +4 type, +8 id, +0xC header size} end at ... |
| 0x1FCB50 | ResetPool_701A58 | Calls | (): pool = {+0 block, +4 count} at 0x701A58. When the count is set: 0x1FE238(pool, word block+4), then the ... |
| 0x1FD040 | FindOrCreateEntry | Calls | (key): looks key up in the map returned by 0x1FCBC8 with 0x1FD888(&it, map, &key) (find); an iterator equal ... |
| 0x1FDE68 | SetVtable6A34E0AndCall1FC470 | Calls | (obj): sets the vtable at +0x30 to 0x6A34E0 and tail-calls 0x1FC470(obj) (a base-class constructor/destruct ... |
| 0x1FE088 | LoadEntryContents | Calls | (owner, name): entry = 0x1FD040(owner, name); if the entry has no contents yet (+0xC), it is made the curre ... |
| 0x1FE1A8 | NewNodeAndInsert | Calls | (result, key, value): node = 0x202160(0x60) (allocate) {+0 value, +4 0, +8 0, +0xC 0, +0x50 0}; then 0x1FDC ... |
| 0x1FE670 | StaticInit_1FE548 | Calls | (): 0x1FE548(1, 0xFFFF): this file's global constructors (gcc __static_initialization_and_destruction_0). T ... |
| 0x1FEC30 | ReleaseRef | Calls | (owner, ref): ref {+0 handle, +4 s16 count}; nothing when the handle is the null handle (word 0x701A70), th ... |
| 0x1FEFF8 | RegisterDeleteMessages | Calls | (): sets up the two pools (0x1FF580(0x800, 1), 0x1FF660(0x400, 1)) and registers the delete messages with 0 ... |
| 0x1FF0E8 | ReleaseAllEntries_702898 | Calls | (): for each of the count (word 0x5C0128, re-read every step) 16-byte entries at 0x702898 {+0 used, +4 hand ... |
| 0x1FF3D0 | AssignRef1FECD8 | Calls | (a, ref, b, c): 0x1FEC30(a, ref, b, c), 0x1FEB08(ref), 0x1FE690(ref, b, c); then, unless ref+0 is the share ... |
| 0x1FF460 | NotifyAndRelease | Calls | (ref): h = *ref; returns 0 when h has no nodes (h+0). Otherwise, with h->busy (+0x34) set, calls the virtua ... |
| 0x1FF908 | ResetPool_702C98 | Calls | (): pool = {+0 block, +4 count} at 0x702C98. When the count is set: 0x200258(pool, word block+4), then the ... |
| 0x1FFAA0 | RegisterReader7FF | Calls | (): puts {0x7FF, 0x2001E8 (ReadIntoTempBuffer)} into the function-local static map at 0x702C98 (guard 0x702 ... |
| 0x2000B0 | InitMapHeader | Calls | (map): map {+0 header, +4 size 0, +8 byte 0}; the 0x18-byte header node comes from the free list at 0x33829 ... |
| 0x200148 | MapInsert_702C98 | Calls | (key, value): the function-local static map at 0x702C98 (guard 0x702CB8) is set up on first use (0x2000B0, ... |
| 0x2002C8 | UpdateAll_702CC0 | Calls | (): runs 0x19C810() and 0x1D9CE0(), sets up the function-local static list at 0x702CC0 (guard 0x702CD0; {+0 ... |
| 0x200898 | Dtor_6A3800 | Calls | (list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to 0x6A3800, ... |
| 0x200948 | DestroyList_702CC0 | Calls | (): destructor of the static list at 0x702CC0 {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to ... |
| 0x200B78 | AppendChild | Calls | (list, child, data): child {+0 list, +4 data}; a new 12-byte link {+0 child, +4 next, +8 prev} from 0x20216 ... |
| 0x201658 | Dtor_6A3A00 | Calls | (obj, flags): sets the vtable at +0x3C to 0x6A3A00 and clears +0x18, frees the buffers at +0x10 and +0x14 ( ... |
| 0x201A08 | LoadAndAttach201820 | Calls | (obj, stream): buf = 0x2023C0(word obj+4, 2) (allocate), 0x24D518(stream, buf, word obj+4) (read); r = 0x20 ... |
| 0x202790 | FreePool_6B4158 | Calls | (): 0x2020B8(0x6B4158, 2) for the static pool object at 0x6B4158 (its atexit destructor). The game's code s ... |
| 0x2047D0 | DestroyList_702CE0 | Calls | (): destructor of the static list at 0x702CE0 {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to ... |
| 0x2048C0 | AddHandler_6A3C80 | Calls | (owner, data): a new 8-byte handler {+0 vtable 0x6A3C80, +4 data} from 0x2023C0(8, 2) is appended, in a new ... |
| 0x204BE8 | AddHandlerToTarget | Calls | (key, data): target = 0x203F88(key, 1) (find or create); a new 8-byte handler {+0 vtable 0x6A3C80, +4 data} ... |
| 0x205870 | FindItemByName | Calls | (list, name): walks the nodes at list+4 (node {+0 item, +4 next}) and returns the first item for which the ... |
| 0x205ED0 | FindFileId | Calls | (name): when the word at 0x5C0288 is set, tries 0x2731A0(name, "rb") (open); an open file's first word (rea ... |
| 0x205F98 | RegisterAndRefresh | Calls | (obj): when obj is given and no item in the list of GetStatic_735570() (0x2056C8; nodes {+0 item, +4 next} ... |
| 0x206068 | StreamAtEnd | Calls | (stream): by kind (+0): 1-2 = file, at end when 0x273460(file at +0xC) (feof) is non-zero; 3 = memory, at e ... |
| 0x206238 | DestroyList_735570 | Calls | (): destructor of the static list at 0x735570 {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to ... |
| 0x206358 | Dtor_6A3EE8 | Calls | (list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to 0x6A3EE8, ... |
| 0x206408 | Dtor_6A3ED0 | Calls | (list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to 0x6A3ED0, ... |
| 0x206D58 | DuplicateString | Calls | (text, extra): 0 for no text, or when length + extra is 0 (length from the strlen at 0x7310BC); otherwise c ... |
| 0x206DE0 | DuplicateString_206DE0 | Calls | (text, extra): the same as DuplicateString (0x206D58): 0 for no text, or when length + extra is 0 (length f ... |
| 0x206EA8 | AsciiToWide | Calls | (text, buffer): copies a C string into 16-bit characters (each byte sign-extended), ending with a 0. Calls ... |
| 0x208168 | CreateState1B4 | Calls | (obj): s = obj's allocator (first function of the table at obj+4) called with (obj, 0, 0x1C); obj+0x1B4 = s ... |
| 0x20CD90 | JpegPostProcess1Pass | Calls | (cinfo, input_buf, in_row_group_ctr, in_row_groups_avail, output_buf, out_row_ctr, out_rows_avail): libjpeg ... |
| 0x20D7B0 | H2V1Upsample | Leaf | (cinfo, comp, input, &output): libjpeg's h2v1_upsample: for each of the cinfo->max_v_samp rows (int at cinf ... |
| 0x20DAC0 | JpegEmitMessage | Calls | (cinfo, level): libjpeg's emit_message (err = word cinfo+0): level < 0 (a warning, the whole register): out ... |
| 0x210230 | JpegColorQuantize | Leaf | (cinfo, input_buf, output_buf, num_rows): libjpeg's color_quantize (jquant1, any number of components): eac ... |
| 0x2102E0 | JpegColorQuantize3 | Leaf | (cinfo, input_buf, output_buf, num_rows): libjpeg's color_quantize3 (jquant1, three components): each outpu ... |
| 0x211E78 | JpegPrescanQuantize | Leaf | (cinfo, input_buf, output_buf, num_rows): libjpeg's prescan_quantize (jquant2): counts every RGB pixel of e ... |
| 0x2149F0 | AddIfListEmpty_702D30 | Calls | (item): the list at 0x702D30 {+0 count, +4 head, +8 tail} with 12-byte links {+0 item, +4 next, +8 prev}: w ... |
| 0x216FF0 | LoadAndRelocateTable | Calls | (obj, a, b): result = 0x2179B0(a, b, &obj->header (+0x54), &obj->entries (+0x58)); then each 16-byte entry' ... |
| 0x217510 | Start2157B8At | Calls | (obj, a, pos, f): pos's 16 bytes are copied to the stack (any alignment) with the 4th word set to 0; InitSt ... |
| 0x2177B8 | ReadSizedBlock_2177B8 | Calls | (source, stream, &header, &data): header = 0x2023C0(0xC, 2) (allocate) gets source's first 8 bytes (copied ... |
| 0x217860 | ReadSizedBlock_217860 | Calls | (source, stream, &header, &data): header = 0x2023C0(0xC, 2) (allocate) gets source's first 8 bytes (copied ... |
| 0x217908 | ReadSizedBlock_217908 | Calls | (source, stream, &header, &data): header = 0x2023C0(0xC, 2) (allocate) gets source's first 8 bytes (copied ... |
| 0x2179B0 | ReadSizedBlock16 | Calls | (source, stream, &header, &data): header = 0x2023C0(0x10, 2) (allocate) gets source's first 8 bytes (copied ... |
| 0x219A30 | Dtor_219A30 | Calls | (obj, flags): destroys the parts at +0 (0x21AB40), +8 (0x21AF40) and +4 (0x21ACE8), each with flags 3 and o ... |
| 0x21AE20 | AddRecordToRing | Calls | (ring, source, value): a new record from 0x21B348() gets source's first 12 bytes (the first 8 copied unalig ... |
| 0x21B3A8 | GetPluginCounter | Calls | (obj): the plugin slot at obj + (offset at 0x5C02C8); 0 when the plugin isn't registered (offset < 0). An e ... |
| 0x21B7F0 | RegisterPlugin1101 | Calls | (): 0 when already registered (offset at 0x5C02C8 >= 0). Otherwise offset = 0x256C90(4, 0x1101, ctor 0x21B4 ... |
| 0x21C068 | JpegAbort | Calls | (cinfo): libjpeg's jpeg_abort: when there is a memory manager (cinfo+4), its free_pool (+0x24) frees pool 1 ... |
| 0x21DA20 | JpegNullConvert | Leaf | (cinfo, input_buf, input_row, output_buf, num_rows): libjpeg's null_convert: for each row, interleaves the ... |

---

<!-- was 1202.md -->
# 1202: 28 functions (ninth decomp worker, 0x1F4210-0x220000, kit decomp-1200)

Written by hand straight from the game code (SLUS_217.31), quirks included: libjpeg source manager, marker reader, header read and module inits, interned-string and named-entry tables, package / file lookups, chunk indexing, static-list init/destroy, allocator setup and list destructors. Names are ours (libjpeg ones follow libjpeg). Where a callee is handed a pointer into the game's own stack frame, the file also writes what the game's prologue saved there; loads and stores through pointers that may hold special addresses go through Guest, as the recompiled code does. No float arithmetic, so no PS2RECOMP-QUIRK notes. Tested in the cloud against the recompiled originals (clean base), 4,000 cases each: random inputs plus tailored lists and rows (decomp-1200/c12_cases.inc). All the same, calls included. Not built on the PC or run in the game.

Kit: /mnt/project-files/decomp-1200 (a decomp-c copy that uses the funcs2.json bounds). Dtor_6A3848 (0x2009E8, junk prefix) is tested with END_FIX_MORE="0x2009e8=0x200a98".

| Address | Name | Flags | What it does |
|---|---|---|---|
| 0x1F4298 | CallWithStates6And8Cleared | Calls | (obj): with the state functions at 0x730FD8 (+0x10 set(id, value), +0x14 get(id, &value)): saves states 6 a ... |
| 0x1F5520 | SaveChunk | Calls | (owner, header, space): the counterpart of LoadChunkIfValid. Clears the 16-byte header (0x3124F4 = memset), ... |
| 0x1FC260 | IndexChunkNames | Calls | (data): walks the chunks of data from the iterator 0x1FC6F0(&it, data) makes (chunks {+0 size, +4 type, +8 ... |
| 0x1FCA90 | FindInternedString | Calls | (text): hashes text (h = (h * 7 ^ c) ^ (h >> 29) over its signed bytes) into one of the 128 buckets at 0x5B ... |
| 0x1FCBC8 | GetStatic_701A58 | Calls | (): the function-local static map at 0x701A58 (guard 0x701A64): the first time, its 0x18-byte header node c ... |
| 0x1FDFC0 | CreateFromEntry | Calls | (owner, name, a, b, c, d): entry = 0x1FD040(owner, name); loads the entry's contents first when it has none ... |
| 0x1FE5A0 | SetMatrixAndUpdate | Calls | (obj, matrix): copies the 0x40-byte matrix (unaligned, 8 bytes at a time) to obj+0x10, then 0x24B528(obj + ... |
| 0x1FF820 | BroadcastMessageFromStream | Calls | (record, stream): reads the record's message name (size at +4) from the stream into a buffer from 0x2023C0( ... |
| 0x200368 | FindHandler_702CC0 | Calls | (key, id): sets up the function-local static list at 0x702CC0 (guard 0x702CD0; {+0 count, +4 head, +8 tail, ... |
| 0x200680 | FindItemByNameAndValue | Calls | (owner, name, value): walks owner's links (from owner+4: {+0 item, +4 next}); for each item its virtual nam ... |
| 0x2009E8 | Dtor_6A3848 | Calls | (list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to 0x6A3848, ... |
| 0x201FE8 | InitAllocators | Calls | (result): result+0 = 0; unless already busy (word 0x5C027C), sets busy and creates the two allocators that ... |
| 0x2042F0 | AddOnce_702CF8 | Calls | (owner): item = owner+4's object; when that object's +0x24 is set, returns it. Otherwise adds item to the l ... |
| 0x204530 | FindByName_702CE0 | Calls | (name): sets up the function-local static list at 0x702CE0 (guard 0x702CF0; {+0 count, +4 head, +8 tail, +0 ... |
| 0x2045F0 | StaticInitDestroy_702CF8 | Calls | (initialize, priority): gcc's __static_initialization_and_destruction_0 for the static list at 0x702CF8 {+0 ... |
| 0x205950 | FindOrLoadPackage | Calls | (name): returns the package already in the table (0x205870(0x2056C8(), name)). Otherwise makes a 0x2C-byte ... |
| 0x205E08 | FileExists | Calls | (name, path, tryFile, tryTable): when the word at 0x5C0288 is set or tryFile is, tries to open (0x2731A0 "r ... |
| 0x206178 | AddNamedEntry_702D18 | Calls | (name, a, b): a new 12-byte entry {+0 copy of name (0x206D58(name, 0)), +4 a, +8 b} from 0x2023C0(0xC, 2) i ... |
| 0x207408 | JpegReadHeader | Calls | (cinfo, require_image): libjpeg's jpeg_read_header: only in global_state (+0x14) 200 or 201 (else JERR_BAD_ ... |
| 0x20A378 | JpegInitMarkerReader | Calls | (cinfo): libjpeg's jinit_marker_reader: allocates the 0xAC-byte marker reader (cinfo->mem->alloc_small, cin ... |
| 0x20A558 | JpegReadRestartMarker | Calls | (cinfo): libjpeg's read_restart_marker: gets the next marker (0x209AD0 = next_marker) unless one is waiting ... |
| 0x20B720 | InitState1C4 | Calls | (cinfo): a libjpeg-style module init: allocates the 0x30-byte state (cinfo->mem->alloc_small, pool 1 = JPOO ... |
| 0x212290 | JpegStreamSrc | Calls | (cinfo, stream): libjpeg's jpeg_stdio_src for this game's streams: on first use allocates the source manage ... |
| 0x212360 | JpegFillInputBuffer | Calls | (cinfo): libjpeg's fill_input_buffer for this game's stream source (cinfo->src at +0x18: +0 next_input_byte ... |
| 0x216DC8 | StaticInitDestroy_702D30 | Calls | (initialize, priority): gcc's __static_initialization_and_destruction_0 for the static list at 0x702D30 {+0 ... |
| 0x217A58 | Dtor_6A6570 | Calls | (list, flags): destructor of a list {+0 count, +4 head, +8 tail, +0xC vtable}: sets the vtable to 0x6A6570, ... |
| 0x219978 | CreateParts_219978 | Calls | (obj): builds obj's parts, each allocated with 0x2023C0(size, 2) and then constructed: +0 = 0x21AB30(8 byte ... |
| 0x21E088 | InitState1C0 | Calls | (cinfo): a libjpeg-style module init: allocates the 0x54-byte state (cinfo->mem->alloc_small, pool 1) as ci ... |

---

<!-- was 1203.md -->
# 1203: 30 functions (ninth decomp worker, 0x1F4210-0x220000, kit decomp-1200)

Written by hand straight from the game code (SLUS_217.31), quirks included: libgcc soft-float conversions (__floatdisf, __fixunssfdi), gcc frame.c find_fde, libjpeg pieces (request_virt_sarray/barray, jinit_phuff_decoder, h2v2 and fancy h2v1 upsampling), string interning, chunk walkers, registry/static-list helpers, constructors / destructors and two switch functions with jump tables. Names are ours (libjpeg ones follow libjpeg). Where a callee is handed a pointer into the game's own stack frame, the file also writes what the game's prologue saved there; loads and stores through pointers that may hold special addresses go through Guest, as the recompiled code does. One PS2RECOMP-QUIRK: FixunsSfDi (0x1F69B0) copies PS2Recomp's bltz on the low 32 bits of a 64-bit value (listed in RECOMP_QUIRKS.md). Tested in the cloud against the recompiled originals (clean base), 4,000 cases each: random inputs plus tailored lists and rows (decomp-1200/c12_cases.inc). All the same, calls included. Not built on the PC or run in the game.

Kit: /mnt/project-files/decomp-1200 (a decomp-c copy that uses the funcs2.json bounds). The jump tables (0x6A2B00, 0x6A2840) are copied into the test runs by the cases.

| Address | Name | Flags | What it does |
|---|---|---|---|
| 0x1F5248 | SetValueBuffer | Calls | (value, text, size): sizes value's buffer (+0x18, capacity +0x1C) for its type (+0x14, a switch with jump t ... |
| 0x1F5D00 | UpdateResource_5BEB18 | Calls | (): a switch on 0x296CF8()'s result (jump table at 0x6A2B00, 33 cases): only 1 picks the resource name 0x6A ... |
| 0x1F69B0 | FixunsSfDi | Calls | (a): libgcc's __fixunssfdi (soft float): a float to an unsigned 64-bit integer through double (0x1F8150 __e ... |
| 0x1F6B40 | FloatDiSf | Calls | (u): libgcc's __floatdisf (soft float): a 64-bit integer to a float through double: out of the exact double ... |
| 0x1FA158 | FindFde | Calls | (pc): gcc 2.9x frame.c find_fde: walks the registered objects from 0x701A50 {+0 pc_begin, +4 pc_end, +0xC f ... |
| 0x1FC3C8 | DuplicateChunks | Calls | (data): measures a chain of chunks {size, type, ..., header size at +0xC} ending in a 0 word (a chunk of ty ... |
| 0x1FC9A8 | InternString | Calls | (text): the interning table of 128 buckets at 0x5BFF10 (hash as in FindInternedString: h = (h * 7 ^ c) ^ (h ... |
| 0x1FE338 | FindInChunks | Calls | (key, owner): walks the chunks that 0x1FC700(&it, key, word 0x701A68) starts on: for each chunk of type 0 ( ... |
| 0x1FEE80 | StaticInit_701A70 | Leaf | (initialize, priority): gcc's static initialization for priority 0xFFFF: the five references at 0x701A70-0x ... |
| 0x1FF188 | Dtor_6A35D0 | Calls | (obj, flags): destructor of a class with vtable 0x6A35D0 at +4: when the current reference (word 0x701A88) ... |
| 0x200A98 | Ctor_6A3848 | Calls | (obj, value): constructor of the class with vtables 0x6A3818 (+0x14) and 0x6A3848 (+0xC): +0x10 = value, +0 ... |
| 0x201A88 | LoadAndRegisterBlock | Calls | (desc, source): reads desc's block (size at desc+4) into a new buffer (0x2023C0(size, 2), then 0x24D518(sou ... |
| 0x201B70 | ReadBlockAndRegister | Calls | (desc, stream): reads a size word, a block of that size (into a new buffer from 0x2023C0(size, 2)) and a se ... |
| 0x203948 | RemoveChildByKey | Calls | (obj, key): walks obj's child list (obj+0xC {count, head, tail}, links {item, next, prev}): the first item ... |
| 0x203DD0 | FindChildByName | Calls | (node, name): searches node's first child (+0x20) recursively, then node's own list of links {item, next} a ... |
| 0x203EA8 | FindChildByName10 | Calls | (node, name): searches node's first child (+0x20) recursively, then node's own list of links {item, next} a ... |
| 0x2053E8 | LoadFileToBuffer | Calls | (name, &size, extra): opens name (0x205110(name, &size, 1)); when it opens, the size goes to *size (if give ... |
| 0x2054D8 | ProcessPendingEntry_702D18 | Calls | (): takes the first pending entry {name, owner, loader} off the static list at 0x702D18 {count, head, tail} ... |
| 0x2055D0 | StaticInitDestroy_702D18 | Calls | (initialize, priority): gcc's __static_initialization_and_destruction_0 for the reference at 0x702D10 and t ... |
| 0x205B10 | CreateNamedEntry_6A3F00 | Calls | (name, a, b, c): unless name is in the registry already (0x2056C8, 0x205870 gives the entry found, which is ... |
| 0x205BF8 | DestroyEntryByName | Calls | (name): looks name up in the registry (0x2056C8, then 0x205870(registry, name)); a found entry's link {item ... |
| 0x20CA90 | JpegInitPhuffDecoder | Calls | (cinfo): libjpeg's jinit_phuff_decoder (jdphuff.c): the 0x50-byte entropy decoder (alloc_small, pool 1) goe ... |
| 0x20D830 | H2V2Upsample | Calls | (cinfo, comp, input_data, &output_data): libjpeg's h2v2_upsample (jdsample.c): each input row is doubled ho ... |
| 0x20D908 | H2V1FancyUpsample | Leaf | (cinfo, comp, input_data, &output_data): libjpeg's h2v1_fancy_upsample (jdsample.c): triangle-filtered 2:1 ... |
| 0x20F1E0 | JpegRequestVirtSarray | Calls | (cinfo, pool_id, pre_zero, samplesperrow, numrows, maxaccess): libjpeg's request_virt_sarray (jmemmgr.c): o ... |
| 0x20F2B0 | JpegRequestVirtBarray | Calls | (cinfo, pool_id, pre_zero, blocksperrow, numrows, maxaccess): libjpeg's request_virt_barray (jmemmgr.c): on ... |
| 0x217090 | Dtor_6A6518 | Calls | (obj, flags): destructor of a class with vtable 0x6A6518 at +0x298: the link {item, next, prev} holding obj ... |
| 0x2173B0 | ApplyWithTag | Calls | (obj, a, b, tag, c, f12 = value): when 0x2176F0 (same arguments) agrees, runs 0x2175B8(obj), copies +0x1C t ... |
| 0x21AD30 | CloneRingList | Calls | (list): copies a list {+0, +4 first node, +8 count, +0x14} into a new header (0x21B2D8(list)) with new node ... |
| 0x21B670 | WriteHeaderAndPairs | Calls | (stream, unused, base, offset): writes the record at *(base + offset) to stream: a version word 1 (from the ... |

---

<!-- was 1204.md -->
# 1204: 34 functions (ninth decomp worker, 0x1B9C40-0x1CAAE7 proposed, kit decomp-1200)

Written by hand straight from the game code (SLUS_217.31), quirks included: the Init / Update / Reset / Stop / HandleMessage / destructor families of a group of game object classes around 0x1C4000-0x1CAAE8, a 0x2C8-byte matrix copy, a transform init, and a slot-pattern matcher. Names are ours. Float math (MatchesSlotPattern, Update_1C9160, Update_1C83E8, Update_1C7B78, Update_1C6F50, Update_1C6330) uses the runtime FPU macros the recompiled code uses, marked // PS2RECOMP-QUIRK: and listed in RECOMP_QUIRKS.md. Tested in the cloud against the recompiled originals (clean base, kit now loads the real ELF image), 4,000 cases each. All the same, calls included. Not built on the PC or run in the game.

Kit: /mnt/project-files/decomp-1200. Update_1CA5E0 (0x1CA5E0, junk prefix at 0x1CA5D8) is tested with END_FIX_MORE="0x1ca5e0=0x1ca624".

| Address | Name | Flags | What it does |
|---|---|---|---|
| 0x1C47D0 | Dtor_69E5B0 | Calls | (obj, flags): destructor of the class with vtable 0x69E5B0 (+0x258): the buffer at +0x260 is freed (0x2022E ... |
| 0x1C4828 | Stop_1C4828 | Calls | (obj): runs 0x1AEF80(obj) and, with a name at +0x260, +0x264 = 0x1F3648(name, 0). |
| 0x1C4870 | SetName_1C4870 | Calls | (obj, name): with a name, +0x264 = 0x1F3648(name, 0). (v0 is left as it came without one.) |
| 0x1C4AD8 | Dtor_69E818 | Calls | (obj, flags): destructor of the class with vtable 0x69E818 (+0x258): the buffers at +0x2EC and +0x2F0 are f ... |
| 0x1C4B48 | Init_1C4B48 | Calls | (obj): runs 0x1B5D10(obj); looks up the names at +0x2EC / +0x2F0 (if set) and the ones in words 0x33986C / ... |
| 0x1C4C48 | Update_1C4C48 | Calls | (obj): runs 0x1B5830(obj); when +0x2E0 is set, hands the part at +0x2D0 a position (virtual method at vtabl ... |
| 0x1C5098 | Dtor_69EA28 | Calls | (obj, flags): destructor of the class with vtable 0x69EA28 (+0x258): only the base destructor 0x1B5C88(obj, ... |
| 0x1C50C0 | Init_1C50C0 | Calls | (obj): runs 0x1B5D10(obj), stores 0x1B25F0(+0x44's, +0x2D4's) at +0x2D0 and 0x17F698() at +0x2D8, then runs ... |
| 0x1C5128 | HandleMessage_1C5128 | Calls | (obj, message): passes the message to the base handler 0x1AE9B0 first; message 6 takes one off the count at ... |
| 0x1C61D0 | Dtor_69EC50 | Calls | (obj, flags): destructor of the class with vtable 0x69EC50 (+0x258): the five buffers at +0x284 (0x44 apart ... |
| 0x1C6280 | Stop_1C6280 | Calls | (obj): runs 0x1AEF80(obj), stops the sound at +0x3B4 (0x1B6DF0), runs 0x1C5630(obj), clears the flags of th ... |
| 0x1C6330 | Update_1C6330 | Calls | (obj, tick): while the timer (+0x3C4) runs, the time (+0x3D8) grows by dt (tick+4) and from 1.5 on 0x1AFB78 ... |
| 0x1C6D88 | Dtor_69F010 | Calls | (obj, flags): destructor of the class with vtable 0x69F010 (+0x258): its sound at +0x260 is deleted (0x1B6D ... |
| 0x1C6DF8 | Reset_1C6DF8 | Calls | (obj): clears +0x20, sets the flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0) to 1, re-a ... |
| 0x1C6EC8 | Update_1C6EC8 | Calls | (obj, on): runs 0x1AF2B8(obj, on); the part named at +0x268 is looked up with 0x1B44D0 into +0x26C and a fo ... |
| 0x1C6F50 | Update_1C6F50 | Calls | (obj, tick): runs 0x1AEFE0(obj, tick); while the timer (+0x294) runs, the time (+0x298) grows by dt (tick+4 ... |
| 0x1C7A30 | Dtor_69F2D8 | Calls | (obj, flags): destructor of the class with vtable 0x69F2D8 (+0x258): its sound at +0x260 is deleted (0x1B6D ... |
| 0x1C7AB8 | Update_1C7AB8 | Calls | (obj, on): runs 0x1AF2B8(obj, on); the parts named at +0x268 and +0x26C are looked up with 0x1B44D0 into +0 ... |
| 0x1C7B78 | Update_1C7B78 | Calls | (obj, tick): runs 0x1C7C50(obj, tick; f12 = dt at tick+4); while the timer (+0x29C) runs, the time (+0x2A0) ... |
| 0x1C8168 | Dtor_69F5C0 | Calls | (obj, flags): destructor of the class with vtable 0x69F5C0 (+0x258): its sound at +0x260 is deleted (0x1B6D ... |
| 0x1C81F0 | Stop_1C81F0 | Calls | (obj): runs 0x1AEF80(obj), stops the sound at +0x260 (if any, 0x1B6DF0(sound, 4)), clears the flags of the ... |
| 0x1C8288 | Reset_1C8288 | Calls | (obj): clears +0x20, tells the object at +0x264 to start or stop (virtual method at vtable (+0x34) +0x44, t ... |
| 0x1C8328 | Update_1C8328 | Calls | (obj, on): runs 0x1AF2B8(obj, on); the parts named at +0x28C and +0x294 are looked up with 0x1B44D0 into +0 ... |
| 0x1C83E8 | Update_1C83E8 | Calls | (obj, tick): runs 0x1C85C0(obj, tick; f12 = dt at tick+4); while the timer (+0x26C) runs, the time (+0x278) ... |
| 0x1C8F48 | Reset_1C8F48 | Calls | (obj): clears +0x20, tells the object at +0x268 to start or stop (virtual method at vtable (+0x34) +0x44, t ... |
| 0x1C9160 | Update_1C9160 | Calls | (obj, tick): per-frame update (dt = tick+4, passed on in f12). While no override is set (+0x274) and a time ... |
| 0x1CA198 | MatchesSlotPattern | Calls | (obj): when obj's slots are in use (+0x2F8), checks slots 1-4 (0x28 bytes from +0x2C4) against the table at ... |
| 0x1CA548 | Dtor_69F838 | Calls | (obj, flags): destructor of the class with vtable 0x69F838 (+0x258): its part at +0x264 is deleted (0x1B6D6 ... |
| 0x1CA5E0 | Update_1CA5E0 | Calls | (obj, arg): runs 0x1AF2B8(obj, arg) and, when obj has a part at +0x264, 0x1B6D90(part, arg). (Its funcs2 st ... |
| 0x1CA628 | InitSlots_1CA628 | Calls | (obj, source): stores source at +0x268 and fills obj's five 0x28-byte slots at +0x2C4: +0 = 0x174348(source ... |
| 0x1CA778 | Update_1CA778 | Calls | (obj, arg): runs 0x1AF040(obj, arg) and, when obj has a part at +0x264 and its mode (+0x3C4) is 1, 0x1B6E38 ... |
| 0x1CA7C8 | Shutdown_1CA7C8 | Calls | (obj): tears down obj's parts in order: 0x225070(obj+0x2B0's, 0x69F948, 7), 0x224E88(that), 0x1C9508(obj), ... |
| 0x1CA9D8 | CopyMatrix2C8 | Leaf | (-, out, obj): copies the 64 bytes at obj+0x2C8's pointer to out, both possibly unaligned (ldl/ldr, sdl/sdr ... |
| 0x1CAA60 | InitTransform_1CAA60 | Leaf | (m): sets the 4x4 float matrix at m to the identity (1.0 on the diagonal at +0, +0x14, +0x28; +0x3C is not ... |

---

<!-- was 1205.md -->
# 1205: 51 functions (ninth decomp worker, 0x1B9C40-0x1CAAE7, kit decomp-1200)

Written by hand straight from the game code (SLUS_217.31), quirks included: more of the Init / Start / Stop / Update / Reset / HandleMessage / destructor families of the game object classes at 0x1B9C40-0x1CAAE8 (vtable calls through +0x258 with the halfword this-adjust, the per-class vtable puts, freeing of owned buffers), two linked-list destructors, a 5-way jump-table dispatcher, and small getters/setters/forwarders. Names are ours. Float math (SetScaled_1C14E8, SetScaled_1C1548, StartAnim_1B9EC8) uses the runtime FPU macros the recompiled code uses, marked // PS2RECOMP-QUIRK: and listed in RECOMP_QUIRKS.md. Tested in the cloud against the recompiled originals (clean base, kit loads the real ELF image), 4,000 cases each: random inputs plus tailored lists (decomp-1200/c12_cases.inc: the list destructors, the jump table copied from the ELF, the item chains at +0x34, Event_1C4CE0's kinds and lists, Update_1C4408's flags). All the same, calls included. Not built on the PC or run in the game.

Kit: /mnt/project-files/decomp-1200.

| Address | Name | Flags | What it does |
|---|---|---|---|
| 0x1B9C40 | Dtor_69D1B0 | Calls | (obj, flags): destructor of the class with vtable 0x69D1B0 (at +0x258): the object at +0x270 (if any) is de ... |
| 0x1B9CA8 | Start_1B9CA8 | Calls | (obj): runs 0x1AEF80(obj), then 0x1B4548(+0x270's object, 0, 1, 45.0f); +0x274 = +0x278 = 1 and the floats ... |
| 0x1B9D00 | Stop_1B9D00 | Calls | (obj): +0x20 = 0; 0x1B4C98(+0x270's object); with a sound playing (+0x26C) it is stopped, 0x190318(the word ... |
| 0x1B9D48 | Start_1B9D48 | Calls | (obj, params): +0x268 = params' sound id (word 0), +0x26C = 0x1902E0(the word at 0x338B2C, that id); +0x264 ... |
| 0x1B9EA8 | Forward_1B9EA8 | Calls | (...): calls 0x1AF040 with the same arguments and returns what it returns. |
| 0x1B9EC8 | StartAnim_1B9EC8 | Calls | (obj, anim): when 0x224E88(anim) says the animation is there, 0x1B9930(obj, 1.0 / its float at +0x80) and 0 ... |
| 0x1BDCE8 | Reset_1BDCE8 | Calls | (obj, ...): the word at obj+0x2AC = 0, then the base 0x1AF388 with the same arguments. |
| 0x1BDD08 | Update_1BDD08 | Calls | (obj, arg): runs 0x1AF2B8(obj, arg) and, when obj has a part at +0x364, 0x1BEBA8(part, arg). |
| 0x1BDD50 | Stop_1BDD50 | Calls | (obj): +0x20 = 0; 0x1AF560(0); a sound handle at +0x398 is released (0x190338(the word at 0x338B2C, it)), f ... |
| 0x1BDE00 | Stop_1BDE00 | Calls | (obj): clears the state's +0x2C (state at +0x44); 0x1AF120(obj); the object at +0x27C (if any) gets its vir ... |
| 0x1BDE88 | Start_1BDE88 | Calls | (obj): 0x1AF170(obj); the object at +0x27C (if any) gets its virtual at slot +0xD0/+0xD4 with the state's + ... |
| 0x1BDF28 | HandleMessage_1BDF28 | Calls | (obj, msg): messages 0x30 and 0x31 set +0x29C and +0x298 to 1 and clear +0x2A0 (v0 = 1); anything else goes ... |
| 0x1BE428 | Dispatch_1BE428 | Calls | (obj, mode): a switch on mode (jump table at 0x69D730): 0 -> 0x1BBD18(obj), 1 -> 0x1BBEC0(obj), 2 -> 0x1BBF ... |
| 0x1BE570 | Dtor_69D6E8 | Calls | (obj, flags): destructor of a class whose vtable word is at +0x6C: puts back 0x69D6E8, and frees obj (opera ... |
| 0x1BE908 | Dtor_69D700 | Calls | (obj, flags): destructor of a class whose vtable word is at +0xF8: puts back 0x69D700, and frees obj (opera ... |
| 0x1BEC50 | Dtor_69D7E0 | Calls | (list, flags): destructor of a linked list {count, tail, head} with its vtable word at +0xC (0x69D7E0): unl ... |
| 0x1C0FE8 | Dtor_69DD20 | Calls | (list, flags): destructor of a linked list {count, tail, head} with its vtable word at +0xC (0x69DD20): unl ... |
| 0x1C1178 | Start_1C1178 | Calls | (obj): +0x20 = 0; 0x196838(obj); sets the flags of the state at +0x44 (+0x2C, +0x1E0..+0x1EC and +0x1D0 = 1 ... |
| 0x1C11E8 | Forward2C8_1C11E8 | Calls | (obj, a1): calls 0x1BF158(obj, a1, obj's word at +0x2C8). |
| 0x1C14E8 | SetScaled_1C14E8 | Calls | (obj, value f12): unless +0x308 or +0x310 is set, calls 0x1C15A8(obj, value * 300.0 * the float at +4 of wh ... |
| 0x1C1548 | SetScaled_1C1548 | Calls | (obj, value f12): unless +0x308 or +0x310 is set, calls 0x1C1608(obj, value * 300.0 * the float at +4 of wh ... |
| 0x1C2698 | Dtor_69DE18 | Calls | (obj, flags): destructor of the class with vtable 0x69DE18 (at +0x258): puts it back, then the base destruc ... |
| 0x1C26C0 | SyncParts_1C26C0 | Leaf, Void | (obj): +0x20 = 0; +0x268 = the first word of the part at +0x264 (0 without one); the floats at +0x2D8 / +0x ... |
| 0x1C3690 | Dtor_69E0F8 | Calls | (obj, flags): destructor of the class with vtable 0x69E0F8 (at +0x258): frees (0x2022E0) and clears the buf ... |
| 0x1C3740 | Start_1C3740 | Calls | (obj): +0x20 = 0; 0x10D908(the word at 0x3382F0, 0, 1, 1); the floats at +0x834 / +0x848 go to +4 of the ob ... |
| 0x1C3998 | Start_1C3998 | Calls | (obj): runs 0x1AEF80 with the same arguments; every item in the chain at +0x34 ({item, next} links) gets it ... |
| 0x1C3A60 | Reset_1C3A60 | Calls | (obj, ...): the word at obj+0x260 = 0, then the base 0x1AF388 with the same arguments. |
| 0x1C3BA8 | Dtor_69E2C8 | Calls | (obj, flags): destructor of the class with vtable 0x69E2C8 (at +0x258): the buffers at +0x264 and +0x268 ar ... |
| 0x1C3C18 | Stop_1C3C18 | Calls | (obj): +0x20 = 0; for each item in the chain at +0x34 ({item, next} links): an item with both +0x20 and +0x ... |
| 0x1C3D20 | Start_1C3D20 | Calls | (obj): runs 0x1AEFE0(obj); with an effect at +0x264 that 0x180F90() says is not busy, starts it: 0x180DF8(e ... |
| 0x1C3E68 | Stop_1C3E68 | Calls | (obj): calls the virtual at slot +0x40/+0x44 of the vtable at +0x258 (this adjusted by the halfword at +0x4 ... |
| 0x1C4178 | Dtor_69E460 | Calls | (obj, flags): destructor of the class with vtable 0x69E460 (at +0x258): puts it back, then the base destruc ... |
| 0x1C41A0 | Init_1C41A0 | Calls | (obj, ...): runs 0x1B5D10 with the same arguments; +0x2E4 = 0x1B25F0(+0x44's, +0x2E0's); 0x1C4348(obj); 0x1 ... |
| 0x1C4210 | Reset_1C4210 | Calls | (obj, ...): runs 0x1B5DE0 with the same arguments; when obj has nothing at +0x2E8, 0x10E4A8(the word at 0x3 ... |
| 0x1C4280 | Restart_1C4280 | Calls | (obj, ...): copies the start values back (float +0x2D0 = +0x2D4, word +0x2D8 = +0x2DC), then 0x1C43A0 with ... |
| 0x1C42B0 | Forward_1C42B0 | Calls | (...): calls 0x1B5830 with the same arguments and returns what it returns. |
| 0x1C4408 | Update_1C4408 | Calls | (obj, ...): runs 0x1B5FB0 with the same arguments; when obj has nothing at +0x2E8: - active (+0x20 and +0x1 ... |
| 0x1C47C0 | SetFloat26C | Leaf, Void | (obj, value): the float at obj+0x26C = value (f12). |
| 0x1C47C8 | GetFloat26C | Leaf, Void | (obj): returns the float at obj+0x26C (in f0). |
| 0x1C4868 | ClearActive_1C4868 | Leaf, Void | (obj): the word at obj+0x20 = 0. |
| 0x1C48A8 | Set264_1C48A8 | Leaf, Void | (obj, value): the word at obj+0x264 = value. |
| 0x1C4C08 | Forward_1C4C08 | Calls | (...): calls 0x1B5DE0 with the same arguments and returns what it returns. |
| 0x1C4C28 | Forward2E8_1C4C28 | Calls | (obj): calls 0x1C4E80(obj, obj's word at +0x2E8). |
| 0x1C4CE0 | Event_1C4CE0 | Calls | (obj, kind): kinds other than 0, 6 and 7 go to the base 0x1AE9B0(obj, kind). Kind 0 with +0x2DC set goes to ... |
| 0x1C5108 | Forward_1C5108 | Calls | (...): calls 0x1B5DE0 with the same arguments and returns what it returns. |
| 0x1C6328 | Set3CC_1C6328 | Leaf, Void | (obj, value): the word at obj+0x3CC = value. |
| 0x1C6F48 | Set264_1C6F48 | Leaf, Void | (obj, value): the word at obj+0x264 = value. |
| 0x1C7B70 | Set264_1C7B70 | Leaf, Void | (obj, value): the word at obj+0x264 = value. |
| 0x1C83E0 | Set264_1C83E0 | Leaf, Void | (obj, value): the word at obj+0x264 = value. |
| 0x1C8700 | Call1C8000_1_FFFF | Calls | (): calls 0x1C8000(1, 0xFFFF). |
| 0x1CAAB8 | ClearOther260 | Leaf, Void | (self, other): the word at other+0x260 = 0 (self is not used). |

---

<!-- was 1700.md -->
# Batch 1700: the EE kernel call stubs (decomp cleanup thread)

151 functions, all the same shape: `addiu v1, zero, N; syscall 0; jr ra; nop`.

- 140 in Sony's libkernel table, 0x320F00-0x321790, one every 16 bytes, in kernel call number order (two each for
  0x10 AddIntcHandler / AddIntcHandler2 and 0x12 AddDmacHandler / AddDmacHandler2).
- 11 private copies in the kernel patch / start-up code (0x326FD8 FindAddress; SetSyscall at 0x3270F0, 0x327158,
  0x327340, 0x328638; Copy (0x5A) at 0x327168, 0x327350, 0x3285E0; GetEntryAddress at 0x3271B0, 0x327398, 0x328628;
  WaitEventFlag at 0x328710), so their names carry the address.
- 0x2946F8: one more copy (0x80 GetGsDxDyOffset) in the 0x290000 code.

Each file is three lines of C through `src/kernel_call.h` (`ps2x_decomp::kernelCall`), which does what PS2Recomp's
code for the stub does: v1 = N, pc = stub + 8 (the instruction after the syscall, so a call that waits or switches
threads goes on from there as it would from the recompiled stub), `runtime->handleSyscall(rdram, ctx, 0)`, back to ra.
Flag Calls (a kernel call is never re-run by the in-game check).

Names: the kernel call numbers as PS2Recomp's dispatcher (core/src/lib/Kernel/Syscalls/Dispatcher.cpp) and
ps2sdk name them. The four alarm calls use libkernel's own numbers 0xFC SetAlarm, 0xFD ReleaseAlarm, -0xFE iSetAlarm,
-0xFF iReleaseAlarm (named by their slots in the table: 0x18, 0x19, -0x1E, -0x1F). Note: PS2Recomp's dispatcher takes
0xFC, 0xFE, -0xFD and -0xFF, so 0xFD and -0xFE would reach its TODO handler. No jal in the game calls those four stubs
directly, so this is only a note, not a known bug.

## Test

decomp-0900 kit (its kernel stand-in logs the call number in v1 and a0-a3 and gives a result that is the same in both
runs): **all 151 ALL MATCH, 4,000 cases each**. Mutants caught: WaitSema with number 0x45 instead of 0x44 (4,000 of
4,000 differ, the logged number), PollSema with v0 forced to 0 (differs). Not checked by the kit: the pc set before the
syscall (the stand-in does not look at it); it was compared by eye with the recompiled code (func_00321360: pc =
0x321368 then handleSyscall). Not run in the game.

Decomp after this batch (progress_fine.py): see the end of this file.

Decomp after this batch (all threads, progress_fine.py): 8,852 of 8,852 real functions (100.00%), 2,239,600 of 2,239,600 bytes (100.00%). That is the 8,701 game functions (all written) plus these 151 stubs, now counted.

---

<!-- was README_0303-0310.md -->
# Hand-written game functions (sho patch 0302)

Each `.cpp` here is one game function written by hand, replacing the recompiled one at the same address. They are
built into the exe; `decomp.ini` next to sho.exe chooses which run (see `include/ps2x_decomp.h` for every key).

How one is made:

1. Pick a function: `profile=1` in decomp.ini writes `build\pc\logs\decomp_profile.txt` (the hottest game functions,
   with their size and whether they are hand-written yet). Small, hot, Leaf functions first.
2. `python decomp.py new 0x1A2B30` writes a draft to `tools\recomp\decomp_drafts\`: the recompiled C++ body in a
   `PS2X_DECOMP(...)` block. It compiles as it is; it is then rewritten into plain C a step at a time.
3. Leaf functions (they call nothing) are checked: the first `check=` calls (default 8) also run the recompiled one
   on the same registers and memory and compare. A mismatch prints `[decomp] MISMATCH` in sho_run.log with the
   registers and memory that differ, and that function goes back to the recompiled one for the rest of the run.
4. `python decomp.py progress` counts the hand-written functions by number and by size; the log's first `[decomp]`
   line says the same at start.

Only main-RAM loads and stores are in the helpers (`ld32`, `st32`, ...); scratchpad and hardware registers go
through `runtime->Load32` / `Store32`. A call to another game function from hand-written code (`call(...)`) must
finish at once: a function that waits for vsync or a semaphore can't be called that way yet.

`TEMPLATE.cpp.txt` is a starting point (not built).

Memory outside main RAM: `ps2x_decomp::Guest` (0303; ld16/ld32/ld64/ldf and stores since 0304) reads and writes any guest address the way the recompiled code
does (scratchpad and hardware registers through the runtime), and `g.ram(addr, n)` gives one host pointer when the
bytes are all in main RAM.

Done so far (0303; each matched its recompiled one on 20,000 random cases in an offline test, cloud copy of
PS2Recomp's recompiler on SLUS_217.31):

| Address  | Function        | What it is |
|----------|-----------------|------------|
| 0x197100 | IdHash          | the game's case-blind name hash (menu element ids) |
| 0x197160 | StrEqual        | 1 when two strings match |
| 0x1971A0 | StrEqualNoCase  | the same, case-blind (bit 0x20 dropped) |
| 0x1971F0 | StrEqualNoCaseN | the same for at most n characters |
| 0x1F9390 | muldi3          | gcc's 64-bit multiply (`__muldi3`) |
| 0x2E1120 | LowestSetBit    | number of the lowest bit set, 32 if none |
| 0x312278 | memchr          | newlib |
| 0x312364 | memcmp          | newlib |
| 0x3123F8 | memmove         | newlib |
| 0x3124F4 | memset          | newlib (611 call sites, the game's most called function) |
| 0x31287C | strcmp          | newlib |
| 0x3129C8 | strcpy          | newlib |

0304 (25 more, same test; names with an address in them, or marked as guesses in their file, are ours until the
names list says otherwise; `Leaf | Void`: returns nothing, v0 not compared):

| Address  | Function           | What it is |
|----------|--------------------|------------|
| 0x312AE0 | strlen             | newlib |
| 0x3126DC | strchr             | newlib |
| 0x312DE0 | strncmp            | newlib |
| 0x312FA8 | strncpy            | newlib |
| 0x312268 | getreent           | newlib's `__getreent` (C library state at 0x686CCC) |
| 0x24A120 | DebugPrintf        | the debug print, empty in the retail game (218 calls) |
| 0x1E7438 | PacketAddQword     | adds 16 bytes at the packet write pointer (437 calls) |
| 0x1E73E8 | PacketBegin        | starts a packet in the buffer at 0x33E768 |
| 0x2018F0 | FindByKey16        | 16-byte-key lookup in the 64-bucket hash table at 0x5C0170 |
| 0x2264B8 | LinkIntoList731084 | links an object's node at the front of the list at 0x731084 |
| 0x24A068 | FillCurrentSlot    | fills the current slot at 0x730FC8 when empty (195 calls) |
| 0x1FEF98 | ClearRef           | zeroes an 8-byte reference (478 calls) |
| 0x1FEFE0 | SetWord            | *p = value |
| 0x1E3B20 | OffsetTableEntry   | word at block + offset[i] |
| 0x24B650 | ClearFlags20003    | clears flag bits 0x20003 at +0xC |
| 0x24A530 | GetField4          | word at +4 |
| 0x13C330 | GetPart40          | pointer at +0x40, plus 0x40 (222 calls) |
| 0x13C3C0 | GetPart30          | pointer at +0x40, plus 0x30 |
| 0x139120 | GetTable68EA90     | word i of the table at 0x68EA90 |
| 0x17E428 | GetFloat6BF9A0     | float i of the table at 0x6BF9A0 |
| 0x17E440 | SetFloat6BF9A0     | sets it |
| 0x1D65A8 | SwapGlobal6F882C   | new value in, old value out |
| 0x1D65B8 | SwapGlobal6F8830   | the same, next word |
| 0x216EA0 | GetCurrent702D34   | first word of what 0x702D34 points to, or 0 |
| 0x24CB50 | Global7310D0       | the address 0x7310D0 |

0305 (60 more, mostly small getters / setters and newlib helpers; tested with memory full of pointers so chains and
"find" paths run both ways; 4,000 random cases each):

| Address  | Function             | What it does |
|----------|----------------------|--------------|
| 0x102530 | GetFloatOf198        | the float at +4 of what obj's +0x198 points to (in f0). |
| 0x107B60 | GetField20           | the word at +0x20. |
| 0x107C30 | SetField14           | the word at +0x14 = value. |
| 0x10E8E0 | IsIdle13E8           | 1 when obj's +0x13E8 is set and +0x1354 is 0, else 0. |
| 0x10F140 | InitVtable68A2D0     | +0 = 0 and +4 = 0x68A2D0 (looks like a C++ object's table of methods); returns obj. |
| 0x125D68 | GetFloat4C           | obj+0xC00 -> +0x54 -> +0x10 -> +0 -> the float at +0x4C (in f0); 0.0 when +0xC00 is 0. |
| 0x13C350 | GetPart10            | the pointer at +0x40, plus 0x10 (see GetPart40). |
| 0x13C388 | GetPart20            | the pointer at +0x40, plus 0x20 (see GetPart40). |
| 0x146A78 | SetGlobal338484      | the word at 0x338484 = value. |
| 0x14D140 | GetPartOf8           | the pointer at +4 of what obj's +8 points to, plus 0x10; 0 when +8 is 0. |
| 0x165718 | SetSlotByte          | byte +4 of entry (byte +0x28) of the 4-byte-entry array at +0x24 = value. |
| 0x191370 | SetFieldE0           | +0xE0 = value and +0xE4 = 1 (set); returns 1. |
| 0x1B22E8 | Global33830CHas198   | 1 when the object at 0x33830C has a word set at +0x198, else 0. |
| 0x1B3888 | Global339230         | the word at 0x339230 |
| 0x1B3898 | Global339234         | the word at 0x339234 |
| 0x1D7550 | Global339CE0         | the word at 0x339CE0 |
| 0x1D75F8 | SetGlobal339CEC      | the word at 0x339CEC = 1; returns 1. |
| 0x1D9908 | Global6F8A64         | the word at 0x6F8A64 |
| 0x1D9918 | Global6F8A60         | the word at 0x6F8A60 |
| 0x1DCC38 | GetEntry14           | the word +0x14 of the entry at off + the base held at 0x33E664; 0 for off = 0. |
| 0x1DCFD0 | ClearGlobal33E668    | the word at 0x33E668 = 0. |
| 0x1E3B80 | OffsetTableEntry8    | like OffsetTableEntry, the word 8 bytes further on (block + offset[i] + 8). |
| 0x1E48B8 | SetGlobal33E72C      | the word at 0x33E72C = value. |
| 0x1EFC08 | ResetState1C         | +0x1C = 0, +0x4C = 1, +0x10 = 0; returns 1. |
| 0x1F3028 | SetGlobals33E974     | the words at 0x33E974 and 0x33E978 = a, b. |
| 0x1F3750 | Global33EAD0         | the word at 0x33EAD0 |
| 0x1F9B48 | ReadVarint           | reads a number stored 7 bits per byte, low bits first, bit 0x80 = more follow; *out = it;  |
| 0x1FF098 | QueueEntry702898     | adds an entry to the 16-byte-entry queue at 0x702898 (count at 0x5C0128): { 1, 8 bytes of  |
| 0x1FF338 | ListHasItem          | 1 when item is the +8 of a node of the list (*list, chained by +0), else 0; 0 also when *l |
| 0x203480 | ReturnTrue           | returns 1 (a stub kept by the compiler; 6 call sites). |
| 0x22AA38 | SetSlotField1C       | +0x1C of the slot at 0x730FC8 + the offset at 0x6B3EA0 = value; returns 1. |
| 0x22AA78 | SetSlotField20       | +0x20 of the slot at 0x730FC8 + the offset at 0x6B3EA0 = value; returns 1. |
| 0x247788 | GetPairAt6B416C      | the two words +8 / +0xC at base + the offset held at 0x6B416C go to *outA / *outB; returns |
| 0x24A0D8 | TakeCurrentSlot      | copies the slot at 0x730FC8 + the offset at 0x6B3F58 (8 bytes) to out and empties it (0, 0 |
| 0x24A498 | SubFromField4        | +4 -= n; returns the new value. |
| 0x24A5D0 | GetField0_24A5D0     | the word at +0x0. |
| 0x24DB70 | SetEntryById         | finds the entry with +8 = id in owner's list (+0x10, chained by +0x30), sets its +0xC/+0x1 |
| 0x2534F0 | AddToField0          | *p += n; returns the old value. |
| 0x2564C0 | SetShorts3           | p's three 16-bit values = x, y, z (z first); returns r. |
| 0x25E488 | TakeFlagC            | the entry at off + the base held at gp-0x7A08: when its +0xC is set, clears +8 and +0xC an |
| 0x25E8F8 | GetAtGpOffset        | the word at off + the base held at gp-0x79FC. |
| 0x25EC60 | SetHighByte62        | the 16-bit value at +0x62 gets b as its high byte (low byte kept); returns it. |
| 0x272698 | finite               | 1 when the double x (64 bits in a0) is neither infinite nor a NaN, else 0 (newlib's, from  |
| 0x272CA8 | finitef              | 1 when x is neither infinite nor a NaN, else 0 (newlib's, from the bits). |
| 0x272CD0 | isnanf               | 1 when x is a NaN, else 0 (newlib's __isnanf, from the bits). |
| 0x276338 | CountStride          | with head = list+0x10's word and stride = the word +8 of what list+0 points to: how many s |
| 0x276450 | SetFields18          | +0x1C = b, +0x18 = a. |
| 0x287080 | GetField0_287080     | the word at +0x0. |
| 0x2945E0 | Global67E770         | the address 0x67E770 (a game object kept there). |
| 0x297330 | GetTable680388       | word i of the 10-word table at 0x680388, 0 for i >= 10. |
| 0x29F8D8 | InitHeader           | +0xC (16-bit) = 1, +4 = 3, +8 = 8, +0x10 = 0, +0xE (16-bit) = 0; returns h. |
| 0x2AD8A8 | GetField0            | the word at +0x0. |
| 0x2DF6C8 | Clear12              | zeroes 3 words (+8, +4, +0); returns p. |
| 0x2F7F78 | FindIn7214C8         | the number (0 or 1) of the in-use entry of the 2-entry table at 0x7214C8 (36 bytes each, i |
| 0x2F87C8 | DebugPrintf2         | another empty debug print (it only saves its arguments in its own stack frame). |
| 0x304358 | GetField20_304358    | the word at +0x20. |
| 0x317420 | strrchr              | the address of the last character c in the string (c = 0: its ending 0), or 0 |
| 0x317700 | StrLen16             | the number of 16-bit characters before the ending 0 (a wide-string strlen). |
| 0x31E6E8 | tolower              | c + 0x20 when newlib's character table (0x6B11D0) marks c upper case, else c. |
| 0x324600 | ClearBit0Field10     | +0x18 = 0 and bit 0 of +0x10 cleared. |

0306 (71 bigger ones: allocators and free lists, list / tree walks, std::find / sort / heap code, newlib and libgcc
helpers (soft-float pack / unpack, ulp, lo0bits, __mcmp, scanf's %[ set), ADPCM helpers; each kept exactly as the
game's code behaves, quirks included (noted in its file); 4,000 random cases each, with tailored memory for the ones
that walk lists or need small counts). 0306 also fixes LinkIntoList731084 (0304) for a link that overlaps the object:
it now reads obj->+0xA0 again before each use, as the original does (found by the wider tests; never seen in play):

| Address  | Function             | What it does |
|----------|----------------------|--------------|
| 0x101AF0 | GetRecord64          | copies the index-th 64-byte record of the table at obj->+0xEC (count +4, records +8) to... |
| 0x1094B0 | FindSpanAtLeast      | std::find_if over 8-byte {begin, end} entries in [first, last): the first with end - be... |
| 0x109B60 | MakeHeapPairs        | std::make_heap of the 8-byte entries in [first, last), ordered by their first word (uns... |
| 0x109CE8 | SortHeapPairs        | std::sort_heap of the 8-byte entries in [first, last), ordered by their first word (uns... |
| 0x10A208 | SortPairsByKey       | std::__insertion_sort of the 8-byte entries in [first, last) by their first word (unsig... |
| 0x10A308 | FindById8            | std::find over 8-byte entries in [first, last): the first whose +0 word equals key->+4.... |
| 0x10A3D8 | FindByValue8         | std::find over 8-byte entries in [first, last): the first whose +4 word equals key->+4.... |
| 0x1377B8 | IsFree1377B8         | 1 if none of obj's busy flags is set (+0x1A34, +0x1A58, +0x1B80, bit 2 of +0xB5C, +0x18... |
| 0x1467D0 | UpdateFlag100        | sets obj->+0x100 and the mode byte (obj->+0x114)->+2 from the globals at 0x338474 / 0x3... |
| 0x151360 | TakeFreeNode2        | takes the first node of obj's free list (+0x288C head, +0x2890 count; links: next +4, p... |
| 0x162E78 | FindSameEntry2C      | of obj's entries (count at +0x648C, 0x2C bytes each from +0x100C), the first that match... |
| 0x1653C8 | AddSlot16            | the index of the first free 16-byte slot (all four words 0) among obj's slots (from +8,... |
| 0x181618 | GetRingSpace         | the free space of a packet buffer. Before it is started (ring->+0 == 0): the inline buf... |
| 0x181D48 | PackBits64           | *out (64-bit) = a << 63 | (b & ~0xF) << 32 | c << 31 | d << 28 | e << 26 | f (each of c... |
| 0x181D98 | PackWords16          | out[0] = f << 15 | g; out[1] = b << 28 | c << 26 | d << 15 | e << 14; out[2..3] = a (64... |
| 0x188BD8 | FindWordIndex        | the index of key among the words at arr (count at arr->+0x100), or -1. |
| 0x198C60 | TakeFreeNode         | takes the first node of the pool's free list (+0x18 head, +0x1C count; nodes doubly lin... |
| 0x19FEB8 | ResetTrack           | clears obj's +0x80C..+0x818 and +0x820..+0x82C, sets +0x830 = -1, +0x834 = 1 and copies... |
| 0x1AB5D0 | PushRecord12         | appends the 12-byte record rec to queue (8 slots of 16 bytes, count at +0x80). When ful... |
| 0x1BB6E0 | ShiftSlots5          | moves the 5 slot numbers at obj+0x33C..+0x34C along by one (the old values are read fir... |
| 0x1BE978 | InitOrder4           | obj->+0xE0 = up, +0xDC = 1, +0xE4 = 0, then numbers the four 0x2C-byte records: up: +0x... |
| 0x1ECDA0 | FreeAllNodes         | clears list->+8 / +0xC, moves every node of the chain at list->+0x20 (next at +0) onto... |
| 0x1ECDF8 | GetChunkItem         | items are kept 8 to a chunk (chunks chained from list->+0x20, next at +0; items of 64 b... |
| 0x1F24F8 | AllocEntry32         | takes a 32-byte entry from pool's free list (+0, next at +0) or else the next unused on... |
| 0x1F71F8 | PackDouble           | libgcc's soft-float __pack_d: the double (in v0, 64-bit) for n = {class +0, sign +4, ex... |
| 0x1F7328 | UnpackDouble         | libgcc's soft-float __unpack_d: splits the double at d into out = {class +0, sign +4, e... |
| 0x1F9BE0 | MergeByKey           | merges the sorted pointer array src = {array +0, count +4} into the sorted array dst (s... |
| 0x1F9F90 | CollectSpans         | walks a packed list of records (record size at +0, a 0 size ends it; the next record st... |
| 0x1FFB50 | MapFind              | std::map<unsigned, ...>::find: the tree's header is *map (root at header->+4); nodes: l... |
| 0x201798 | UnlinkFromBucket     | removes obj from its chain in the bucket table at 0x5C0170 (bucket obj->+0xC, next at +... |
| 0x202B60 | PagePoolFree         | frees a block of the page pool. Blocks in [pool->+0, pool->+4) are in 512-byte pages; p... |
| 0x202C30 | PagePoolBlockSize    | the block size (chunk->+8) of the page-pool block at addr (see PagePoolFree), or 0 if a... |
| 0x203170 | PoolFree             | frees a block of the small-block pool. Blocks in [pool->+0, pool->+4) are found through... |
| 0x203278 | PoolBlockSize        | the size of the small-pool block at addr (see PoolFree: hash buckets of 8 KB, entries {... |
| 0x216C70 | CacheGlyphs          | makes sure every character of text has a glyph slot. Characters are read with the font'... |
| 0x219028 | FindOrAddSequence    | list = {kind +8, chain +0xC (next +0, id u16 +4)}. *outKind = kind's low byte. Kind 0:... |
| 0x21BDA8 | HeapAllocFirst       | takes size (rounded up to 16) from the start of the first free block that is big enough... |
| 0x21BE38 | HeapAllocLast        | takes size (rounded up to 16) from the end of the last free block that is big enough (f... |
| 0x21BED0 | HeapFree             | puts block (size rounded down to 16) back on heap's address-ordered free list (heap->+0... |
| 0x22AF48 | MoveToListFront      | takes node out of the list it is in (node->+4 = its list; links at node+8: next +8, add... |
| 0x22BD80 | Expand4Bytes         | looks up each of the 4 bytes at p (shifted right by 8 - the value at gp-0x7C08) in the... |
| 0x23BF60 | ClipRect             | clips rect {x, y, w, h} (signed) to the clip rectangle at 0x704100; whatever is cut off... |
| 0x248558 | SetCurrent730FC8     | p != 0: the word at 0x730FC8 + the offset at gp-0x6EE8 = p. p == 0: the current slot (0... |
| 0x24E940 | SetHandlers4         | stores four function pointers at +8..+0x14 of the record at 0x730FC8 + the offset at gp... |
| 0x2506E0 | FindIndex16          | the index of the first 16-byte entry (array at table->+0x10, count at +4) whose +0 word... |
| 0x25C1F8 | WalkChannelTree      | walks the node tree from root->+0x1C carrying 6 words of state (from root+0x50). A node... |
| 0x2811C8 | SetState5Slot        | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the first whose +0x20 is... |
| 0x29E448 | ScanfCharset         | newlib's __sccl: fills the 256-byte table tab for a scanf %[...] set starting at fmt (a... |
| 0x29FCD8 | Lo0Bits              | newlib's lo0bits (mprec): the number of zero bits at the bottom of *y, which is shifted... |
| 0x2A0200 | BigintCompare        | newlib's __mcmp: compares two big integers (word count at +0x10, words from +0x14, lowe... |
| 0x2A03F8 | Ulp                  | newlib's ulp() (mprec): the value of one unit in the last place of the double x (64-bit... |
| 0x2AD0B8 | SetBit               | sets (on != 0) or clears bit number item->+0x20 (16-bit) in the bit array at obj->+0x5C... |
| 0x2B2CA0 | InitTransform        | t+0 = owner; position (+4..+0xC) = 0; +0x10 = 1.0; scale (+0x14..+0x1C) = 1.0; rotation... |
| 0x2B80A0 | BuildIndexList       | takes a block of 0x10 + (n + 2m) * 8 bytes from the bump pointer heap->+8: header {n +0... |
| 0x2C1BF0 | AssignToBins         | spreads the list at obj->+0x28 (next at +0, size: u16 at (node->+8)->+0x28) over 4 bins... |
| 0x2C1CB8 | MergeBinSets         | merges the one of a / b at the higher address into the lower one (see AssignToBins): th... |
| 0x2DC108 | ListNth              | list = {count +0, then the head link at +4 (next at +0)}; returns the object (link - 0x... |
| 0x2E1070 | WriteSwapped         | writes the 1-, 2- or 4-byte value at src big-endian (bytes swapped) at *cursor and move... |
| 0x2E14B0 | ArenaAlloc           | finds room for size bytes (+ a 12-byte header {next, prev, size}) aligned to align (a p... |
| 0x2E82F0 | RepackAdpcmBlocks    | converts size bytes (rounded up to 16-byte blocks) of PS2 ADPCM: each block {shift/filt... |
| 0x2E8678 | AdpcmEncodeStep      | one IMA ADPCM encoder step: the 4-bit code for sample (16-bit) given the predicted valu... |
| 0x2EDD38 | MarkMatchingKeys     | for each 16-byte entry from obj+0x18 (count desc->+4) whose key (+0, without bit 31) is... |
| 0x2F1C40 | StrIndexOf           | the index of the first c (a char) in the string s, or -1. c = 0 finds the end. |
| 0x2FDE10 | PlaceMarker          | points around pos = {x, y} for a w x h box, by obj's mode (+0x184). Mode 3: out = {x +... |
| 0x3176A8 | StrCmp16             | compares two strings of 16-bit characters (wcscmp): the difference of the first pair th... |
| 0x320198 | Lo0Bits2             | the math library's own copy of lo0bits (see 0x29FCD8 Lo0Bits): the number of zero bits... |
| 0x3206F0 | BigintCompare2       | the math library's own copy of __mcmp (see 0x2A0200 BigintCompare): compares two big in... |
| 0x3208E8 | Ulp2                 | the math library's own copy of ulp() (see 0x2A03F8 Ulp): one unit in the last place of... |
| 0x320DF0 | FindChar16N          | looks for the 16-bit character c in s (n characters): returns its address, or 0. Kept e... |
| 0x3278A8 | InsertByDeadline     | inserts node into the list headed at 0x6885A8 (next +0, prev +4), sorted by +0x20 + +0x... |
| 0x327CE0 | AllocHandle          | takes an entry from the free list at 0x6885A4 (next at +0), clears it (+0xC, +0x18 64-b... |

0307 (347 more, small ones: 292 straight-line getters / setters / initialisers / list links, written from a draft
made by a small converter from the game code and then named and read through one by one, plus 55 with branches or
loops written by hand; each kept exactly as the game's code behaves, including the value it leaves in v0 and its
64-bit register tests (sext() / reg64()); 4,000 random cases each, memory full of pointers, the globals each one
uses filled too, tailored inputs for the loops). Names are ours (guesses from what the code does); names ending in an
address are plain getters / setters / stubs with several copies in the game:

| Address  | Function             | What it does |
|----------|----------------------|--------------|
| 0x1018D8 | SetFlag4000          | bit 0x4000 of the word obj+0xEC points to is set when off is 0, cleared otherwise; retu... |
| 0x1019E0 | SetFlag1C8           | obj+0x1C8 = 1; returns 1. |
| 0x101D28 | SetField1E0          | obj+0x1E0 = the third argument; returns 1. |
| 0x102008 | SetField1E4          | obj+0x1E4 = the third argument, obj+0x2A4 = 1; returns 1. |
| 0x105568 | ClearSix_RetObj      | zeroes obj+0x28, +0x18, +0, +0x1C, +0x24, +0x20; returns obj. |
| 0x105820 | AdvanceField10By12   | obj+0x14 = 0, obj+0x10 += 12; returns the new +0x10. |
| 0x105838 | ClearFields28And10   | obj+0x28 = 0 and obj+0x10 = 0. |
| 0x106448 | ResetState4B4        | obj+0x4C4 = value, the float +0x4C0 = 1.0, +0x4BC = -1, +0, +0x4B4, +0x4B8 = 0; returns... |
| 0x106928 | SetField4B4_106928   | the word at +0x4B4 of the object = value. |
| 0x106AC0 | SetState4B8To3       | obj+0x4B8 = 3; returns 3. |
| 0x106AD0 | SetFloat4C0_106AD0   | the float at +0x4C0 of the object = the float argument (f12). |
| 0x107A68 | InitObject689BB0     | zeroes obj+0 to +0x34 except +0x2C = 1 and +0x38 = 0x689BB0 (a table of methods); retur... |
| 0x107B68 | GetFloat28_107B68    | the float at +0x28 of the object (in f0). |
| 0x107C38 | GetField18_107C38    | the word at +0x18 of the object. |
| 0x1088F8 | SetField18ClearField28 | obj+0x18 = value, obj+0x28 = 0. |
| 0x108980 | SetField18_108980    | the word at +0x18 of the object = value. |
| 0x10E900 | GetFloat10_10E900    | the float at +0x10 of the object (in f0). |
| 0x10E908 | GetFloat14_10E908    | the float at +0x14 of the object (in f0). |
| 0x10E910 | GetFloat18_10E910    | the float at +0x18 of the object (in f0). |
| 0x10E918 | GetFloat1C_10E918    | the float at +0x1C of the object (in f0). |
| 0x10EF68 | Global338300_10EF68  | the word at 0x338300. |
| 0x10F1C8 | SetIfEmpty           | when value is not 0 and *p is 0: *p = value and returns 1; else returns 0. |
| 0x113AB8 | ResetTransform       | the scale floats (+0x20, +0x40, +0x54, +0x68) = 1.0, the rest 0, +0x30 = -1, flags 0x20... |
| 0x113B28 | GetFlag19COf33830C   | +0x19C of the object held at 0x33830C, or 1 when there is none. |
| 0x113F90 | GetCurrentField88    | +0x88 of the current item: the one obj+0x1A8 points to, or else entry (obj+8) of the ta... |
| 0x126838 | GetTable338338       | the index-th word of the table at 0x338338 (index = the third argument). |
| 0x126850 | SetVectorE70         | copies 12 bytes (any alignment) from p to obj+0xE70, obj+0xE60 = 1; returns 1. |
| 0x126A20 | SetFieldF58_126A20   | the word at +0xF58 of the object = value. |
| 0x126E90 | GetPairF70           | *a = obj+0xF70, *b = obj+0xF74; returns the first. |
| 0x126EA8 | SetField1454         | obj+0x1454 = value and obj+0x1450 = 1 (set); returns 1. |
| 0x127010 | GetF6CField4         | obj->+0xF6C->+4, or 0 when +0xF6C is 0. |
| 0x137940 | IsState8             | 1 when obj+0x1B84 is 8, else 0. |
| 0x137A98 | IsState1To3Or9       | 1 when obj+0x14C0 is 1, 2, 3 or 9, else 0. |
| 0x1390E8 | GetTable68E908ByField0 | the word of the table at 0x68E908 picked by *obj. |
| 0x139108 | GetTable68E9B8       | the index-th word of the table at 0x68E9B8. |
| 0x13C340 | GetPart40_13C340     | the pointer at obj+0x40, plus 0x40 (like GetPart10 / GetPart20). |
| 0x140FF8 | SetFloat2C_140FF8    | the float at +0x2C of the object = the float argument (f12). |
| 0x1411D0 | SetField38IfState1   | obj+0x38 = value when obj+0 is 1, else 0; returns 1. |
| 0x146850 | ResetField114        | byte +2 of what obj+0x114 points to = 0, obj+0x100 = 0; returns that pointer. |
| 0x146860 | SetGlobals338474     | the words at 0x338474 / 0x338478 = a, b (v0 keeps the upper half of the address). |
| 0x14AF08 | SetCamera6BEEF0      | copies 64 bytes from p to 0x6BEEF0, sets 0x6BEF30 = 1 and 0x3384D8 = 0 (v0 keeps the up... |
| 0x14D160 | GetPart20Data        | (obj->+0x20->+4) + 0x10, or 0 when +0x20 is 0. |
| 0x14EFA0 | InitCamera14EFA0     | resets about 40 fields of obj (state 3, rate 0.01, -1.0 / 1.0 / 2.0 / 10001.0 floats, t... |
| 0x14F130 | SetFieldBC_14F130    | the word at +0xBC of the object = value. |
| 0x14F138 | SetFieldA0AndRate    | obj+0xA0 = value, the float obj+0x138 = 0.01. |
| 0x14F220 | CopyFloatTo94        | copies the float at p to obj+0x94; returns it in f0. |
| 0x14F240 | SetFieldE0_14F240    | the word at +0xE0 of the object = value. |
| 0x1500B0 | InitObject1500B0     | zeroes obj+0 to +0xA0 and puts the marker 0xDEADFACE in +0x6C, +0x70, +0x7C; returns obj. |
| 0x151F70 | ClearFieldC_Ret1     | obj+0xC = 0; returns 1. |
| 0x153F18 | SetPairC4            | obj+0xC8 = b, obj+0xC4 = a. |
| 0x158808 | SetGlobalFloat338618 | the float at 0x338618 = the float argument (v0 keeps the upper half of that address). |
| 0x158818 | SetGlobal338614_158818 | the word at 0x338614 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1590C0 | GetField8_1590C0     | the word at +8 of the object. |
| 0x1590C8 | GetField4_1590C8     | the word at +4 of the object. |
| 0x15D078 | SetWordNonZero       | *p = value; returns 1 when value (the whole register) is not 0, else 0. |
| 0x165730 | GetCurrentSlotByte   | byte +4 of slot (byte +0x28) of the table at +0x24 of p. |
| 0x165748 | GetSlotByte          | byte +4 of the 4-byte slot (b & 0xFF) of the table at p. |
| 0x1657A8 | GetByte24_1657A8     | the byte at +0x24 of the object. |
| 0x1657E0 | SetField28_1657E0    | the word at +0x28 of the object = value. |
| 0x165828 | GetCurrentSlotByte6  | byte +6 of slot (byte p+0x28) of the table at p+0x24, or 0 when p+0 is 0. |
| 0x165870 | GetField24_165870    | the word at +0x24 of the object. |
| 0x1671C8 | SetField48_1671C8    | the word at +0x48 of the object = value. |
| 0x171CD0 | InitVtable695830     | obj+0 = value, obj+4 = 0x695830 (a table of methods); returns obj. |
| 0x178960 | GetField8Then4       | obj->+8->+4. |
| 0x1789E0 | SetGlobal3384B0      | the word at 0x3384B0 = obj+0xC8 when off is 0, else 0 (v0 keeps the upper half of the a... |
| 0x17B158 | HasField14           | 1 when obj+0x14 is not 0, else 0. |
| 0x17B918 | AppendNodeB4         | puts node at the end of the list (head +0xC, tail +0x10; node links +0xB4 next, +0xB8 p... |
| 0x17B950 | UnlinkNodeB4         | takes node out of the list of AppendNodeB4; returns node's previous link. |
| 0x17E3B8 | InitObject697A18     | zeroes obj+0 to +0x48 except +0x1C = 0x68F7A8 and +0x30 = 0x697A18 (two tables of metho... |
| 0x17E5D8 | GetTable3388B8       | the index-th word of the table at 0x3388B8. |
| 0x17E808 | GetTable3388F0       | the index-th word of the table at 0x3388F0. |
| 0x17F618 | Global338980_17F618  | the word at 0x338980. |
| 0x17F628 | Global338984_17F628  | the word at 0x338984. |
| 0x17F638 | Global338988_17F638  | the word at 0x338988. |
| 0x17F648 | Global33898C_17F648  | the word at 0x33898C. |
| 0x17F658 | Global338990_17F658  | the word at 0x338990. |
| 0x17F668 | Global338994_17F668  | the word at 0x338994. |
| 0x17F678 | Global338998_17F678  | the word at 0x338998. |
| 0x17F688 | Global33899C_17F688  | the word at 0x33899C. |
| 0x17F698 | Global3389A4_17F698  | the word at 0x3389A4. |
| 0x17F790 | SetGlobal338984_17F790 | the word at 0x338984 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x17F7A0 | SetGlobal338988_17F7A0 | the word at 0x338988 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x17F7B0 | SetGlobal33898C_17F7B0 | the word at 0x33898C = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x17F7C0 | SetGlobal338990_17F7C0 | the word at 0x338990 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x181748 | IsField5CAtLeast48   | 1 when obj+0x5C >= obj+0x48 (signed), else 0. |
| 0x182B98 | SetGlobal338A10_182B98 | the word at 0x338A10 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x182BA8 | Return1_182BA8       | returns 1 (a stub). |
| 0x183EE8 | ClearField9C_183EE8  | the word at +0x9C of the object = 0. |
| 0x18C9A0 | GetField64_18C9A0    | the word at +0x64 of the object. |
| 0x191380 | ClearFieldE0E4       | obj+0xE4 = 0, obj+0xE0 = 0 (the other half of SetFieldE0). |
| 0x196A80 | GetField0_196A80     | the word at +0 of the object. |
| 0x196A88 | AddressOfField4      | p + 4 (the address of its second word). |
| 0x198008 | ResetCounters9D4     | zeroes obj+0x9DC, +0xC (byte), +8, +0x9D4, +0x9D8. |
| 0x19FF10 | HasNextNext          | *out = 1 when obj->+4->+4 is not 0, else 0; returns it. |
| 0x1A0610 | GetEntry84C          | word i of the array at obj+0x84C; i = -1 means the current one (obj+0x80C). |
| 0x1A0630 | SetEntry84C          | word i of the array at obj+0x84C = value; i = -1 means the current one (obj+0x80C). Ret... |
| 0x1A4760 | IsGlobal3390A0Set    | 1 when the word at 0x3390A0 is not 0, else 0. |
| 0x1A48A0 | AppendToArrayC       | adds value to the array at obj+0xC (count at +8); returns the address of the slot minus... |
| 0x1A4DE8 | AppendToArray4       | adds value to the array at obj+4 (count at +0); returns the address of the slot minus 4. |
| 0x1A4F50 | Return0_1A4F50       | returns 0 (a stub). |
| 0x1A5398 | Clear24_RetObj       | zeroes 6 words (+0 to +0x14); returns obj. |
| 0x1A57C0 | SetPosition0         | copies 8 bytes (any alignment) from p to obj+0, obj+0x18 = 0; v0 = those 8 bytes. |
| 0x1A57D8 | SetPosition8         | copies 8 bytes (any alignment) from p to obj+8, obj+0x18 = 0; v0 = those 8 bytes. |
| 0x1A70F0 | InitHandle           | obj+0 = 0, +0x20 (16-bit) = 0xFFFF, +4 = 0, +8 = 0; returns obj. |
| 0x1A7320 | ClearField1000       | obj+0x1000 = 0 after an empty wait loop of 256 turns (the loop does nothing here); retu... |
| 0x1A8C00 | SetField0_1A8C00     | the word at +0 of the object = value. |
| 0x1A92C8 | GetField20_1A92C8    | the word at +0x20 of the object. |
| 0x1A9590 | FindById16At0        | the node of the list (*list, chained by +0x18) whose +0 points to the 16-bit id, or 0. |
| 0x1A95C8 | ClearWord0_RetObj    | *obj = 0; returns obj. |
| 0x1A9B90 | ClearField200_RetObj | obj+0x200 = 0; returns obj. |
| 0x1A9E00 | PushFrontList        | puts node first in the list (head +0xC, tail +0x10, count +0x14; node links +4 next, +8... |
| 0x1AA128 | AppendLimited50      | adds value to the array at obj+0 (count at +0xC8) while it has fewer than 50; returns 1... |
| 0x1AA380 | ClearFieldC8_RetObj  | obj+0xC8 = 0; returns obj. |
| 0x1AA7E0 | ClearFieldC8_RetObj_1AA7E0 | obj+0xC8 = 0; returns obj (the same as 0x1AA380). |
| 0x1AB908 | ClearField40_RetObj  | obj+0x40 = 0; returns obj. |
| 0x1ACA88 | InitVtable69B820     | *obj = 0x69B820 (a C++ object's table of methods); returns obj. |
| 0x1AE3E8 | SetFieldC4_1AE3E8    | the word at +0xC4 of the object = value. |
| 0x1AE418 | GetFloat14_1AE418    | the float at +0x14 of the object (in f0). |
| 0x1B2A78 | SetField234          | obj+0x234 = value; the float +0x230 = 1.0 when value is set (also left in f0), else 0. |
| 0x1B2AB8 | SetField23C          | obj+0x23C = value, obj+0x238 = 0. |
| 0x1B2B98 | GetField210_1B2B98   | the word at +0x210 of the object. |
| 0x1B3868 | SetGlobal339230_1B3868 | the word at 0x339230 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1B3878 | SetGlobal339234_1B3878 | the word at 0x339234 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1B6E28 | SetFloatsC10         | obj+0xC = the second float argument (f13), obj+0x10 = the first (f12). |
| 0x1BE9F0 | InitObject69D7E0     | zeroes obj+0 to +0x40 except +0x28 = 0x69D7E0 (a table of methods); returns obj. |
| 0x1C7C30 | StartTimer2A4        | obj+0x2AC = c, +0x2A4 = 1, +0x2A8 = b, +0x2B0 = 0, +0x2B8 = 0; returns 1. |
| 0x1C85A0 | StartFade270         | obj+0x284 = 0, +0x274 = 1, the float +0x288 = the one at 0x339914, +0x270 = 1; returns 1. |
| 0x1CC770 | AllFive100           | 1 when the five words at obj+0x274 are all 100, else 0. |
| 0x1CDCC8 | ResetSlots278To11    | the six words obj+0x278..+0x28C = 11 (last first), +0x290..+0x298 = 0. v0 = obj+0x274, ... |
| 0x1CED80 | SetSlotIfState5      | when word i at obj+0x26C is 5 it becomes value and returns 1; else returns 0. |
| 0x1CF710 | ResetSlots290To14    | the three words obj+0x290..+0x298 = 14 (last first), +0x288, +0x278, +0x27C = 0. v0 = o... |
| 0x1D0C48 | Return1_1D0C48       | returns 1 (a stub). |
| 0x1D0C50 | Return1_1D0C50       | returns 1 (a stub). |
| 0x1D2C60 | Global339B5C_1D2C60  | the word at 0x339B5C. |
| 0x1D2C70 | InitVtable6A0DF0     | obj+0 = 0, +8 = 0x6A0DF0 (a table of methods), +4 = 0; returns obj. |
| 0x1D2E90 | GetGlobalPair339B70  | *a = the word at 0x339B70, *b = the one at 0x339B74; returns the first. |
| 0x1D65E8 | SetDword0A4          | the 64-bit word at p = 0xA4; returns 1. |
| 0x1D7560 | ResetScales339CCC    | the floats at 0x339CDC, 0x339CD0 and 0x339CCC = 1.0 (v0 keeps the upper half of the add... |
| 0x1D8188 | TestBit339D90        | bit n of the word at 0x339D90. |
| 0x1D82B8 | Global339D94_1D82B8  | the word at 0x339D94. |
| 0x1D8660 | Global6F89DC_1D8660  | the word at 0x6F89DC. |
| 0x1D8670 | SetGlobal6F89DC_1D8670 | the word at 0x6F89DC = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1D8718 | SetGlobal339D98_1D8718 | the word at 0x339D98 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1D8728 | Global339D9C_1D8728  | the word at 0x339D9C. |
| 0x1D8800 | Global339DA0_1D8800  | the word at 0x339DA0. |
| 0x1D9728 | FindIn6F89E0         | the index (0-31) of value in the 32-word table at 0x6F89E0, or -1. |
| 0x1DCE38 | SetHandler48To1DCC80 | obj+0x48 = 0x1DCC80 (a game function), and +8 of the entry at obj + the offset held at ... |
| 0x1DDB60 | GetSlotAt33E688      | the word of the slot block at 0x730FC8 at the offset held at 0x33E688. |
| 0x1DFA18 | GetAtBase33E6D0      | the word at off + the base held at 0x33E6D0. |
| 0x1E0438 | GetAtBase33E6D4      | the word at off + the base held at 0x33E6D4. |
| 0x1E0450 | GetAtBase33E6D4Plus4 | the word at off + 4 + the base held at 0x33E6D4. |
| 0x1E3B18 | GetField0_1E3B18     | the word at +0 of the object. |
| 0x1E3B38 | GetBlockEntryField4  | the word +4 of entry i of a block (block + the offset at block+8+i*4). |
| 0x1E3B50 | GetBlockEntryData    | the address +8 of entry i of a block (block + the offset at block+8+i*4). |
| 0x1E3B68 | GetBlockEntryData_1E3B68 | the same as 0x1E3B50. |
| 0x1E4778 | SetGlobalFloat33E708 | the float at 0x33E708 = the float argument (v0 keeps the upper half of that address). |
| 0x1E4788 | Global33E730_1E4788  | the word at 0x33E730. |
| 0x1E48C8 | SetGlobal33E6F4_1E48C8 | the word at 0x33E6F4 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1E48E8 | SetGlobal33E710_1E48E8 | the word at 0x33E710 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1E48F8 | SetGlobal33E700_1E48F8 | the word at 0x33E700 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1E4908 | SetGlobal33E704_1E4908 | the word at 0x33E704 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1E4928 | ReturnArg0_1E4928    | returns its argument 0 unchanged. |
| 0x1E73B8 | PushPacketBuffer     | the word at 0x33E770 = the one at 0x33E768, then 0x33E768 = value (see PacketBegin). |
| 0x1E73D0 | PopPacketBuffer      | the word at 0x33E768 = the one at 0x33E770, then 0x33E770 = 0. |
| 0x1EC058 | GetPart1CData        | (obj->+0x1C->+4) + 0x10, or 0 when either is 0. |
| 0x1EC0B8 | GetChildRoot         | with p = obj->+0x20->+0x18: p->+0x20->+0, or 0 when p is 0. |
| 0x1ED330 | GetAtBase33E7BC      | the word at off + the base held at 0x33E7BC. |
| 0x1EE0D0 | GetSlotAt33E7C0      | the word of the slot block at 0x730FC8 at the offset held at 0x33E7C0. |
| 0x1EF3C0 | SetFloat10_1EF3C0    | the float at +0x10 of the object = the float argument (f12). |
| 0x1EF3C8 | SetFloat14_1EF3C8    | the float at +0x14 of the object = the float argument (f12). |
| 0x1F0B78 | SetGlobal33E858_1F0B78 | the word at 0x33E858 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1F2330 | ResetBuffers         | zeroes obj+0, +0x804, +0x808, +0x1D0C, +0x1D10, +0x2714 to +0x2720. |
| 0x1F3018 | SetGlobal33E970_1F3018 | the word at 0x33E970 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x1F3638 | IsGlobal33EABCSet    | 1 when the word at 0x33EABC is not 0, else 0. |
| 0x1F4358 | PickBuffer           | obj+0xC when id is set, obj+0x24 is set and id is obj+0x14; else obj+8. |
| 0x1FC6F0 | SetWord_RetObj       | *obj = value; returns obj. |
| 0x201770 | LinkIntoBucket       | pushes obj onto the bucket list (obj+0xC) of the table at 0x5C0170 (the other half of U... |
| 0x203478 | ReturnArg0_203478    | returns its argument 0 unchanged. |
| 0x205728 | SetHandler28To6A3EB8 | obj+0x28 = 0x6A3EB8 (a table of methods); returns obj. |
| 0x205D50 | SetTable702D28       | the index-th word of the table at 0x702D28 = value (v0 = the table address). |
| 0x206020 | Global5C0294_206020  | the word at 0x5C0294. |
| 0x206058 | Global5C0290_206058  | the word at 0x5C0290. |
| 0x20F468 | ReturnArg2_20F468    | returns its argument 2 unchanged. |
| 0x20F4A8 | Return0_20F4A8       | returns 0 (a stub). |
| 0x216F18 | SetGlobal5C02AC_216F18 | the word at 0x5C02AC = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x217598 | ResetFont25C         | zeroes obj+0x26C, +0x25C (byte), +0x264, +0x268 and sets +0x260 = 1; returns 1 (see Cac... |
| 0x218748 | Clear48_RetObj       | zeroes 12 words (+0 to +0x2C); returns obj. |
| 0x21AB30 | ClearPair_RetObj     | obj+0 = 0, obj+4 = 0; returns obj. |
| 0x21ACA0 | GetField4_21ACA0     | the word at +4 of the object. |
| 0x21AD10 | AddScaled16          | a + b * 16. |
| 0x21AD20 | GetAt13880           | the word at p + 0x13880. |
| 0x21AF08 | ListNth10            | from list+4, follows +0x10 n times, then returns that node's +0xC. |
| 0x21AF30 | ClearPair_RetObj_21AF30 | obj+4 = 0, obj+0 = 0; returns obj. |
| 0x21AFA8 | PushFrontC           | node+0xC = the old head, head (list+0) = node, count (list+4) + 1; returns 0, or -1 whe... |
| 0x21B788 | Increment            | *p += 1; returns the new value. |
| 0x21BD90 | InitHeapBlock        | block+4 = size, block+0 = 0, heap+0xC = block; returns heap. |
| 0x21BFA8 | HeapTotal            | the sum of the sizes (+4) of the blocks on the list at heap+0xC (chained by +0). |
| 0x222E18 | SetBothVectors       | copies 12 bytes from p to obj+0xC and to obj+0; returns obj. |
| 0x225780 | GpWord7C54_225780    | the word at gp - 0x7C54. |
| 0x225788 | Return37002          | returns 0x37002 (a constant; what it means is not known yet). |
| 0x226140 | GetLow2BitsOfA0Byte3 | the low 2 bits of byte +3 of what obj+0xA0 points to. |
| 0x226568 | GetFieldA0_226568    | the word at +0xA0 of the object. |
| 0x227490 | GetSlotField4At6B3E90 | the word +4 of the slot (block 0x730FC8) at the offset held at 0x6B3E90. |
| 0x22AA58 | GetSlotField1C       | the word +0x1C of the slot (block 0x730FC8) at the offset held at 0x6B3EA0 (see SetSlot... |
| 0x22AFA0 | UnlinkIfLinked4      | when node+4 is set: clears it and takes node out of its list (+8 next, +0xC the link po... |
| 0x22B050 | SetSlotField10       | the word +0x10 of the slot (block 0x730FC8) at the offset held at 0x6B3EA0 = value; ret... |
| 0x22B070 | GetSlotField10       | the word +0x10 of the slot (block 0x730FC8) at the offset held at 0x6B3EA0. |
| 0x22B6B8 | Clear25_RetObj       | zeroes 6 words (+0 to +0x14) and the byte +0x18; returns obj. |
| 0x2315C8 | SetGlobal6B3560_Ret1 | the word at 0x6B3560 = value; returns 1. |
| 0x237800 | GetEntryEnd          | with e = p + the offset held at 0x6B416C: e+0x28 + e+0x2C + 0x58. |
| 0x2384D0 | SetWordTo90          | *p = 90; returns 1. |
| 0x238580 | GetGlobal6B3F18Into  | *out = the word at 0x6B3F18; returns 1. |
| 0x238598 | Return1_238598       | returns 1 (a stub). |
| 0x238A88 | Return1_238A88       | returns 1 (a stub). |
| 0x238C00 | SetWordTo400         | *p = 0x400; returns 1. |
| 0x238C10 | GetFreeSpace         | when the buffer held at 0x6B3F20 exists, *out = (0x100000 - the count at gp-0x7144) * 4... |
| 0x238C38 | Return1_238C38       | returns 1 (a stub). |
| 0x23A4B8 | Address5C0E58        | returns 0x5C0E58 (the address of a game table). |
| 0x247850 | Global5C1198_247850  | the word at 0x5C1198. |
| 0x2488F8 | GetSlot731010        | the word at 0x6B4188, plus 0x731010 (an address in the slot block at 0x730FC8). |
| 0x248AA0 | Return1_248AA0       | returns 1 (a stub). |
| 0x249A48 | Return1_249A48       | returns 1 (a stub). |
| 0x249A58 | Return1_249A58       | returns 1 (a stub). |
| 0x24A268 | ClearField4_24A268   | the word at +4 of the object = 0. |
| 0x24B0B8 | SetSlotHandler8      | +8 of the slot (block 0x730FC8) at the offset held at gp-0x7110 = fn, or the default 0x... |
| 0x24B0E8 | SetSlotField4At6B3F60 | the word +4 of the slot (block 0x730FC8) at the offset held at 0x6B3F60 = value; return... |
| 0x24B4B8 | GetSlotVector        | copies 12 bytes from the slot (block 0x730FC8, offset at 0x6B3F60) +0xC to out; returns 1. |
| 0x24B4F0 | SetSlotVector        | copies 12 bytes from p to the slot (block 0x730FC8, offset at 0x6B3F60) +0xC; returns 1. |
| 0x24C060 | SetGpWord7AC8_24C060 | the word at gp - 0x7AC8 = value. |
| 0x24D408 | SetVector20C         | copies 20 bytes (any alignment) from p to obj+0xC; returns obj. |
| 0x24DBB0 | SetEntryField18ById  | the entry with +8 = id in owner's list (+0x10, chained by +0x30) gets +0x18 = value; re... |
| 0x24DBE8 | SetEntryField1CById  | the entry with +8 = id in owner's list (+0x10, chained by +0x30) gets +0x1C = value; re... |
| 0x24E248 | GetEntryById         | +0 of the entry with +8 = id in owner's list (+0x10, chained by +0x30), or -1 (see SetE... |
| 0x24EE00 | Return1_24EE00       | returns 1 (a stub). |
| 0x250668 | ClearEntriesC        | +0xC of each of the obj+4 16-byte entries at obj+0x10 = 0; returns obj. |
| 0x2506B0 | GetAtBase6B41A0Plus4 | the word at off + 4 + the base held at 0x6B41A0. |
| 0x2506C8 | GetAtBase6B41A0      | the word at off + the base held at 0x6B41A0. |
| 0x255708 | SetHandler28         | obj+0x28 = fn, or the default 0x2548E0 when fn is 0; returns obj. |
| 0x255888 | LinkNode40           | puts node (p, links at +0x40/+0x44) at the front of obj's list at +8, node+0x3C = obj; ... |
| 0x2558B8 | UnlinkNode40         | takes node (+0x40 next, +0x44 the link pointing at it) out of its list, node+0x3C = 0. |
| 0x2558E0 | LinkEntry10          | puts the entry (index + the base at gp-0x7A44) at the front of obj's list at +0x10; ent... |
| 0x255918 | UnlinkEntry          | takes the entry (index + the base at gp-0x7A44) out of its list and zeroes its 3 words;... |
| 0x255950 | LinkEntry18          | puts the entry (index + the base at gp-0x7A48) at the front of obj's list at +0x18; ent... |
| 0x256560 | GetShorts3           | *x, *y, *z = p's three 16-bit values (each skipped when its pointer is 0); returns r (s... |
| 0x256C08 | IncrementHalfE       | the 16-bit count at obj+0xE += 1; returns obj. |
| 0x258158 | Clear12_RetObj       | zeroes 3 words (+8, +0, +4); returns obj. |
| 0x2581A0 | GetArrayEntry        | the index-th word of the array *obj points to. |
| 0x25C7E0 | SetHandler68         | obj+0x68 = fn, or the default 0x25C078 when fn is 0; returns obj. |
| 0x25C800 | GetField68_25C800    | the word at +0x68 of the object. |
| 0x25EC98 | GetByte62_25EC98     | the byte at +0x62 of the object. |
| 0x25EE28 | SetSlotField40       | +0x40 of the slot (block 0x730FC8) at the offset held at 0x6B4190 = value, or that slot... |
| 0x25EE58 | SetSlotField3C       | +0x3C of the slot (block 0x730FC8) at the offset held at 0x6B4190 = value, or that slot... |
| 0x25EE88 | SetSlotField44       | +0x44 of the slot (block 0x730FC8) at the offset held at 0x6B4190 = value, or that slot... |
| 0x25EFE8 | Address5C12D0        | returns 0x5C12D0 (the address of a game table). |
| 0x25FFA8 | ClearChildCAndBit0   | obj->+0x18->+0xC (16-bit) = 0 and bit 0 of obj+0x4C cleared; returns the flags. |
| 0x2601D8 | CopyFlagBit6         | p+0x2A (byte) = bit 6 of obj->+0x18->+8; returns it. |
| 0x2625C8 | GetSlot730FC8Plus20  | *out = the word at 0x730FC8, plus 0x20; returns it. |
| 0x2626B8 | CopyFlagBit6From730FCC | p+0x2A (byte) = bit 6 of word +8 of what 0x730FCC points to (v0 keeps the upper half of... |
| 0x2736B0 | SetGpWord707C_2736B0 | the word at gp - 0x707C = value. |
| 0x27F0A8 | SetHandler48         | keeps obj+0x48 in the record at obj + the offset held at gp-0x7804 (+8), then obj+0x48 ... |
| 0x27F4D8 | Return1_27F4D8       | returns 1 (a stub). |
| 0x27F4E0 | Return1_27F4E0       | returns 1 (a stub). |
| 0x281820 | Return1_281820       | returns 1 (a stub). |
| 0x281830 | Return1_281830       | returns 1 (a stub). |
| 0x281838 | Return1_281838       | returns 1 (a stub). |
| 0x282DB8 | SetAtOffset67E6E4    | the word at p + the offset held at 0x67E6E4 = value; returns p. |
| 0x282DD0 | GetAtBase67E6E4      | the word at p + the offset held at 0x67E6E4. |
| 0x282EF8 | GetField0_282EF8     | the word at +0 of the object. |
| 0x282F00 | GetField18_282F00    | the word at +0x18 of the object. |
| 0x282F08 | GetField14_282F08    | the word at +0x14 of the object. |
| 0x283940 | ReturnArg0_283940    | returns its argument 0 unchanged. |
| 0x283998 | Return1_283998       | returns 1 (a stub). |
| 0x2839A0 | Return1_2839A0       | returns 1 (a stub). |
| 0x286D58 | GetTableEntry16_286D58 | with t = base + the offset held at gp-0x776C: the address of 16-byte entry i of the arr... |
| 0x286E60 | GetTableEntry16_286E60 | with t = base + the offset held at gp-0x775C: the address of 16-byte entry i of the arr... |
| 0x286F78 | GetTableEntry16_286F78 | with t = base + the offset held at gp-0x7744: the address of 16-byte entry i of the arr... |
| 0x287088 | GetField4_287088     | the word at +4 of the object. |
| 0x289410 | IsWord1              | 1 when *p is 1, else 0. |
| 0x2972D0 | ToKseg0              | an address 0x7xxxxxxx becomes 0x8xxxxxxx (same low 28 bits); others come back unchanged... |
| 0x29C698 | SwapBuffersOff       | swaps the buffer fields back and clears flag 0x100 in obj+0; returns the flags. |
| 0x29C6D0 | SwapBuffersOn        | swaps two pairs of buffer fields and sets flag 0x100 in obj+0; returns the flags. |
| 0x29D058 | InitFile             | looks like a libio FILE (0xFBAD0000 is libio's magic): flags +0 = 0xFBAD0000 / mode, th... |
| 0x29D488 | CompareField8        | a+8 - b+8 (a sort compare by the word at +8). |
| 0x2A8240 | GetPosition40        | copies the 3 floats at obj+0x40 to out; returns out (f0 = the second one, as the code l... |
| 0x2A8B98 | GetFloat40_2A8B98    | the float at +0x40 of the object (in f0). |
| 0x2A9C68 | SetFloat4C_2A9C68    | the float at +0x4C of the object = the float argument (f12). |
| 0x2AD508 | PopFromList28        | takes the last word off the array at obj+0x28 (count at +0x2C) and returns it; 0 when e... |
| 0x2AD538 | AppendToList28       | adds value to the array at obj+0x28 (count at +0x2C); returns obj. |
| 0x2AD5A0 | AppendToList38       | adds value to the array at obj+0x38 (count at +0x3C); returns obj. |
| 0x2AD618 | GetField2C_2AD618    | the word at +0x2C of the object. |
| 0x2AD620 | GetField3C_2AD620    | the word at +0x3C of the object. |
| 0x2AD8A0 | GetField4_2AD8A0     | the word at +4 of the object. |
| 0x2B2F98 | SetField1C_RetObj    | obj+0x1C = value; returns obj. |
| 0x2B2FA8 | SetField20_RetObj    | obj+0x20 = value; returns obj. |
| 0x2B2FB8 | SetSizeC             | obj+0xC = size, and the total at obj+0x18 has the old size taken off and the new one ad... |
| 0x2B2FE8 | SetRect30            | obj+0x34 = a, +0x30 = b, +0x38 = c, +0x3C = d; returns obj. |
| 0x2B7CC8 | SetHalfB810          | the 16-bit entry (b & 0xFFFF) of the table at p+0xB810 = value; returns p. |
| 0x2B7CE8 | GetHalfB810          | the 16-bit entry (b & 0xFFFF) of the table at p+0xB810. |
| 0x2B7D08 | SetFieldC018         | p+0xC018 = value; returns p. |
| 0x2BDD88 | ResetStream2BDD88    | zeroes 26 fields of obj (+4 to +0x108); returns obj. |
| 0x2BDDF8 | PushStreamEntry      | adds value and three 0s to the arrays at obj+0xE8 / +0xC4 / +0xDC / +0xD0 (counts at +0... |
| 0x2BDE50 | AdvanceStream        | rounds obj+0x100 up to 4, adds the current entry's size to +0xF4 and one to each count;... |
| 0x2C0EB0 | Return0_2C0EB0       | returns 0 (a stub). |
| 0x2C0EB8 | InitMixer            | sets the sizes of a buffer of n bytes (n/4 words, n/2 halves) in p and obj and zeroes p... |
| 0x2D56E0 | SetGpWord74F4To70000000 | the word at gp-0x74F4 = 0x70000000 (the scratchpad address); returns it. |
| 0x2D6988 | IncrementField6C     | obj+0x6C += 1; returns obj. |
| 0x2D69A0 | GetField4_2D69A0     | the word at +4 of the object. |
| 0x2DBFA0 | InitList             | an empty list: +0 = 0, +4 and +8 = the address of +4; returns that address. |
| 0x2DBFB8 | InitList_2DBFB8      | the same as 0x2DBFA0: +0 = 0, +4 and +8 = the address of +4. |
| 0x2DBFD0 | LinkNode20           | puts node (p, links at +0x20/+0x24) at the front of the list at obj+4 and adds one to t... |
| 0x2DC640 | GpWord7440_2DC640    | the word at gp - 0x7440. |
| 0x2DDDF8 | HeaderSize           | 0x2C when h+4 is set, else 0x1C; plus h+0x14 when h+0x10 is set. |
| 0x2E01A8 | LinkIntoGpList6FD8   | puts obj (links at +0x40/+0x44) at the front of the list at gp-0x6FD8 and clears bit 0 ... |
| 0x2E1498 | IsAtEnd              | 1 when the word that obj+8 points to equals obj+0xC, else 0. |
| 0x2E88C0 | Return0_2E88C0       | returns 0 (a stub). |
| 0x2E9DD0 | GetFieldF44_2E9DD0   | the word at +0xF44 of the object. |
| 0x2EDC80 | InitTimer            | obj+8 = value, the float +0x10 = 1.0, flags +0: set 4 and clear 8, +4 = 1, +0x14 = 0, +... |
| 0x2EDCC0 | SetFieldCFlag8       | obj+0xC = value and flag 8 set in obj+0; returns the flags. |
| 0x2EDCD8 | SetField14Flag40     | obj+0x14 = value and flag 0x40 set in obj+0; returns the flags. |
| 0x2EDCF0 | SetField4Flag80      | obj+4 = value and flag 0x80 set in obj+0; returns the flags. |
| 0x2EDD08 | SetFloat10Unless1    | unless bit 0 of other+0 is set: the float obj+0x10 = f12 and flag 0x20 set in obj+0, re... |
| 0x2EE880 | GetField14_2EE880    | the word at +0x14 of the object. |
| 0x2EE888 | SetField14_RetObj    | obj+0x14 = value; returns obj. |
| 0x2EF6E0 | IncrementChild40     | obj->+0x14->+0x40 += 1; returns obj. |
| 0x2EF6F8 | GetField14_2EF6F8    | the word at +0x14 of the object. |
| 0x2F64E0 | ResetChannels71CC80  | the two 0x2010-byte entries at 0x71CC80: +0 = -1, +0xC = 0; returns 1. |
| 0x2F9C30 | SetFourFields        | obj+0xC, +0 and +8 = a, obj+4 = b. |
| 0x2F9C48 | CopyField8ToC        | obj+0xC = obj+8; returns it. |
| 0x2F9C58 | CopyFieldCTo8        | obj+8 = obj+0xC; returns it. |
| 0x305208 | PushFront10          | pushes node onto the list *head (node+0x10 = old head, *head = node); returns the old h... |
| 0x306568 | Return64_306568      | returns 64 (a stub). |
| 0x307100 | SetChild18           | obj->+0x14->+0x18 = value and returns obj; returns 0 when obj or its +0x14 is 0. |
| 0x307130 | Address686910        | returns 0x686910 (the address of a game object). |
| 0x307208 | SetField14To7FFF8    | obj+0x14 = 0x7FFF8; returns it. |
| 0x308858 | SetChild14           | obj->+0x14->+0x14 = value and returns obj; returns 0 when obj or its +0x14 is 0. |
| 0x308980 | Address6869A0        | returns 0x6869A0 (the address of a game object). |
| 0x309770 | InitSoundVoice       | fills a voice: +0 = id, +4 = 0xFFFF, +0x4C = the counter p (+1), +0x50/+0x54 and +0x58/... |
| 0x30F838 | GetField40_30F838    | the word at +0x40 of the object. |
| 0x310FE0 | GetFloat44_310FE0    | the float at +0x44 of the object (in f0). |
| 0x31E708 | toupper              | c - 0x20 when newlib's character table (0x6B11D0) marks c lower case, else c (the whole... |
| 0x3217A0 | ClearGlobal687540    | the word at 0x687540 = 0 (v0 keeps the upper half of that address). |
| 0x321A08 | ReturnMinus1_321A08  | returns -1 (a stub). |
| 0x321A10 | ReturnMinus1_321A10  | returns -1 (a stub). |
| 0x321AC8 | Return1_321AC8       | returns 1 (a stub). |
| 0x321AD0 | ResetStream          | p+0x48 (64-bit) = 0, p+4 = 0x2000; returns 0. |
| 0x3223C8 | InitList729B00       | the list header at 0x729B00: +0 = value, +4 = 0, +8 and +0xC = 0x729B10; returns 0x729B00. |
| 0x323F00 | SetGlobalPair72A02C  | the words at 0x72A030 / 0x72A02C = b, a; returns the old 0x72A02C. |

0308 (thread "Decompile more game functions in parallel": the code from 0x220000 up; 67 more, same test, 4,000
cases each with inputs tailored to the loops; names are ours; `Leaf`, compared against the recompiled ones):

| Address  | Function              | What it is |
|----------|-----------------------|------------|
| 0x238390 | SelectColorEntry      | makes i (-1..89) the current entry (word at 0x6B3F18), unless the word at 0x6B3F20 is set or i is out of range (returns 0). For i >= 0 the 24-byte entry i of the table at 0x5C0478 (see 0x2384E0 GetColorEntry) is copied to both halves of the current record at 0x703C90, then: with +0x24 bit 0x100 the u8s +0x30/+0x31 = 1, +0x1C halved (signed), +0x18 shared with the word at gp-0x7B30 (taken from it if that is set, else given to it), u8 +0x33 = 0; without it u8 +0x33 = 1 and +0x30/+0x31 = 2; u8 +0x32 = 0. Always then: the word at 0x6B3F1C = 0x500 if record +8 is 0x20, else 0x100. Returns 1. |
| 0x2384E0 | GetColorEntry         | copies 24 bytes to out: entry i of the table at 0x5C0478 (24 bytes each), or for i = -1 the one at 0x703C90. Returns 1, or 0 (nothing copied) if i is not in -1..89. |
| 0x247440 | ClearPendingQueue     | the ring queue at 0x5C1180 = {in use +0, last +4 (-1 = empty), first +8, size +0x10, entries +0x14 (12 bytes each, object +0)}: if it is in use and not empty, every entry from first through last (wrapping at size) that holds an object has the object's +0x58 (past the offset at gp-0x6F04) and the entry's object cleared; then first = last = -1. Always: the words at 0x6B4138 and 0x5C11A4 = 0. Returns 0x5C1180. |
| 0x249358 | SwapRemove8           | array = {..., entries +0xC, count +0x14} of 8-byte entries {?, owner +4}: the last entry is copied over item (unless item is the last), the moved entry's owner->+0xC is pointed at item, and the count goes down by one. Returns the new count. |
| 0x24A5B8 | ArrayAt               | the address of element i of array = {data +0, ..., element size +0xC}. |
| 0x24CE00 | SpliceCurrentLists    | r = 0x730FC8 + the offset at 0x6B4198 (the current record, see 0x24A068); a = r->+0x20 and b = r->+0x24 are ring lists (next +0, prev +4). Unless a is empty, all of a's nodes are moved to the end of b and a is made empty (an empty b is handled on its own). Then the two are swapped: r->+0x24 = a, r->+0x20 = b, r->+8 = 0, and r is returned. Quirk of the original: when a is empty, the record used for the swap is 0x730FC8 + the word at gp-0x6ED8 instead. |
| 0x24ED20 | HeapSplit             | cuts a new block nb at block + size + 0x20 off the end of block (heap blocks of 0x24EDA8 HeapInit: {owner +0, next +4, prev +8, size +0xC, flags +0x10}). If block's next is a free block (+0x10 bit 0 clear), nb takes it over: nb->next = its next and nb's size = block's size - size + its size; otherwise nb->next = block's next and its size = block's size - size - 0x20. Then block->next = nb, nb->flags = 0, nb->prev = block, nb's next->prev = nb, block's size = size, nb->owner = block->owner. Returns the owner. |
| 0x24EDA8 | HeapInit              | makes the area [heap, heap + size) one free block: the first block starts at heap + 0x27 rounded down to 32, its size is the end (rounded down to 32) minus that minus 0x20; under 32 bytes it gives up with 0. Block = {heap +0, 0 +4, 0 +8, size +0xC, 0 +0x10}; heap->+0 and +4 = the block. Returns 1. |
| 0x2597F8 | FindEdge3             | of face's three edge pointers (+4, +8, +0xC; each edge = {u16, u16}), the first whose pair is {a, b} in either order (a and b as 16-bit), or 0. |
| 0x267A30 | FindEntry14ByKey8     | array = {entries +0, count +4}; the first 0x14-byte entry whose +8 is key, or 0. |
| 0x272660 | fabs                  | the double x (a 64-bit register) with its sign bit cleared. newlib's (soft-float doubles). |
| 0x272890 | isnan                 | 1 when the double x (a 64-bit register) is a NaN, else 0. newlib's. |
| 0x272E58 | copysign              | the double x (a 64-bit register) with the sign bit of the double y. newlib's. |
| 0x280BA0 | SetState1SlotWord0    | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the +0 word of the first whose +0x20 is 1 to value. Returns obj. Quirk of the original: if neither is, value is written at address 0. |
| 0x280C48 | FindState1Slot        | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the +0 word of the first whose +0x20 is 1. Quirk of the original: if neither is, it returns the word at address 0. |
| 0x280D88 | SetState2SlotWord0    | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the +0 word of the first whose +0x20 is 2 to value. Returns obj. Quirk of the original: if neither is, value is written at address 0. |
| 0x280E98 | GetState2SlotWord4    | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word at +0x4 of the first whose +0x20 is 2. Quirk of the original: if neither is, it returns the word at address 0x4. |
| 0x280EE0 | GetState2SlotWord0    | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word at +0x0 of the first whose +0x20 is 2. Quirk of the original: if neither is, it returns the word at address 0x0. |
| 0x280F28 | GetState2SlotWordC    | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word at +0xC of the first whose +0x20 is 2. Quirk of the original: if neither is, it returns the word at address 0xC. |
| 0x281118 | GetState4SlotWord0    | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), returns the word at +0x0 of the first whose +0x20 is 4. Quirk of the original: if neither is, it returns the word at address 0x0. |
| 0x281160 | GetState4SlotPair     | of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the first whose +0x20 is 4 gives *out4 = its +4 and *out8 = its +8. Returns obj. Quirk of the original: if neither is, the words at addresses 4 and 8 are used. |
| 0x2817C8 | SetSlotMode           | r = *(obj + the offset at gp-0x77E8). If r->+0x80 is 3, the 64-bit word at r+0x68 = (r->+0x4C ? 0x58 : 0x80_00000068); otherwise the one at r+0x28 = (r->+0xC ? 0x58 : 0x80_00000068). Returns the flag word it looked at. |
| 0x29D228 | CharsAfterLastNewline | looking back from the end of the n bytes at buf, the number of bytes after the last '\n'. If there is none (or n is 0): base + n. |
| 0x29D498 | StreamTell            | the position in stream->+4's buffer: stream->+8 - (buf->+4 - (buf->+0 & 0x100 ? buf->+8 : buf->+0xC)); -1 if there is no buffer. |
| 0x29F558 | ResetStreamFrom       | unless dst == src, resets the record at dst->+0 from src's: +0 = (src->+0)->+0 (call it h), 16-bit +0x18 = 0x20, u8 +0x1A = (h ? 0 : 4), u8 +0x1B = 0, +0x1C = 6, 64-bit +0x10 = 0x11, +4, +8 and +0x20 = 0; dst->+4 = 0. Returns dst. |
| 0x2ABC88 | LayoutTables          | sets up a table header for n entries at heap->+8 (rounded up to 16) and its arrays after it (each start rounded up to 16): +0 after the header (+0x73 rounded down, then up), then n*64, n*32, n*16, n*32 bytes (+8, +0x10, +0x40, +0x50 ...), the counts at +0x38/+0x3C/+0x60 = n, the list heads (+4, +0xC, +0x14, +0x1C, +0x24, +0x2C, +0x34, +0x44, +0x4C, +0x54) = header + 0x58, +0x5C = 0; heap->+8 = the end. Returns the header. Stores in the original's order. |
| 0x2AD560 | PopFreeItem           | takes the last item of owner's free stack (pointers at owner->+0x38, count +0x3C), marks it as owner's (+0 = owner, 16-bit +4 = 0xFFFF) and returns it; 0 if the stack is empty. |
| 0x2AE1F8 | LayoutOffsets6        | with n = desc->+0x3C + 1, lays out six parts one after another from heap->+8 (each start rounded up to 16): out+0x10 = start, +0x14 after n words, +0x18 after n 12-byte, +0x1C after n 16-byte, +0x20 after n 32-byte records, +0x24 after n words; heap->+8 = the end after desc->+8 halfwords. Returns out->+0x14. |
| 0x2C0328 | PackedSize            | bytes for a block of desc->+8 16-byte items and desc->+0x10 - 1 0x28-byte records, each part rounded up to 16, plus a 0x30 header. |
| 0x2C0368 | MeshBlockSize         | the bytes needed for a mesh block described by desc (x = +0x28, y = +0x14, z = +0x10), each part rounded up to 16 and the whole too: 2x*0x60 + 4 * up16(8x) + 4 * up16(4y) + up16(4z) + 5 * 16x + 2 * up16(64 * (4x / 3)). Added up in the original's order. |
| 0x2C0748 | MeshBlockSize2        | like 0x2C0368 MeshBlockSize, for the other mesh kind (x = +0x28, w = +0x14, z = +0x10, t = +0x20 + +0x18): the parts each rounded up to 16 and the whole too, added up in the original's order. |
| 0x2C48B0 | LayoutOffsets         | lays out parts one after another from desc->+8 (each start rounded up to 16): out[0] = start, out[1] after n 0x4C-byte records, out[2] after n words, out[3] after k 16-byte items; desc->+8 = the end after m more words. Returns out[2]. |
| 0x2C5130 | LayoutSize            | bytes for desc->+0x34 = a 0x120-byte parts (+ 32 * (a + 8)) and desc->+0x38 = b 0x4C-byte and 0x60-byte records (each of those two rounded up to 16). |
| 0x2D69A8 | Record60At            | the address of the i-th 0x60-byte record of the array at table->+0. |
| 0x2DA800 | ObjectDataSize        | 0x28 bytes, plus (when the low 28 bits of obj->+0x40 are set) a part of that many bytes after an alignment of 1 << (+0x40 >> 28) (its offset, (that alignment + 0x27) rounded down to it, goes to *out, else *out = 0), plus 4 with flags bit 1, plus 8 + 12 * u16 +0xC + 8 * u16 +0xE of obj->+0x4C with flags bit 0. out = 0: the offset goes to a word on the (dead) stack instead, as the original. |
| 0x2DC010 | RingRemove            | list = {count +0, head link +4}; obj's link is at +0x20 {next +0x20, prev +0x24}. Walks the ring from the head until it finds obj or is back at the head, then (either way, as the original) takes obj out: count - 1, prev->next = next, next->prev = prev. Returns list. |
| 0x2DC0D0 | FindInRingByKey18     | walks the ring of links from list->+4 (next at +0; each link is +0x20 into its object) and returns the first object whose +0x18 is key, or 0 when the walk is back at list+4. Quirk: the first link is checked before the ring end test, so an empty ring checks the head's own "object" too. |
| 0x2E0D88 | IndexInRingByKey8     | the position (0 = first) in the ring at head (next at +4) of the first node whose +8 is key, or -1. |
| 0x2EDA08 | PoolBlockAddress      | if the word at 0x686280 is set, id itself; else the pool at 0x70E890 (block size +0x14, base +0xC, index bits u8 +8) gives base + (id & ((1 << bits) - 1)) * size. |
| 0x2F2010 | CountSlashes          | the number of '/' characters in the string s. |
| 0x2F21E0 | InitChannels71B748    | resets both 0x898-byte records of the table at 0x71B748: +0x800 and +0x804 = -1, +0x888 = 1, +0x88C..+0x894 = 0, and the 2 bytes at +0x808 = the 2 bytes at 0x6B0158. Returns 1. |
| 0x2F2240 | InitChannel71B748     | resets record i (0x898 bytes) of the table at 0x71B748 (see 0x2F21E0 InitChannels71B748): +0x800 and +0x804 = -1, +0x894 = 0, +0x888 = 1, +0x88C and +0x890 = 0, and the 2 bytes at +0x808 = the 2 bytes at 0x6B0158. Returns 1. |
| 0x2F6DB8 | HasId686340           | 1 if id is one of the 32 words at +0xD0 of record i (0x184 bytes each) of the table at 0x686340, else 0. |
| 0x2F7220 | SetSlot7214C8Pair     | entry i of the 36-byte table at 0x7214C8 gets +0x1C = a, +0x20 = b. Returns 1. |
| 0x2F7248 | SetSlot7214C8Key      | copies the 16 bytes at key (any alignment) to +8 of entry i of the 36-byte table at 0x7214C8. Returns 1. |
| 0x2F7E20 | FreeSlot7214C8        | the number (0 or 1) of the first unused entry (+0 is 0) of the 36-byte table at 0x7214C8, or -1. |
| 0x2F7FC0 | GetSlot7214C8Id       | the id (+4) of entry i of the 36-byte table at 0x7214C8, or -1 if it isn't in use (+0 is 0). |
| 0x2FB0A8 | SkipBitsHeader        | bit reader bs = {64-bit bit buffer +0 (next bit at the top), 64-bit bits used +8, read pointer +0x14, bit count +0x18, wrap-to pointer +0x1C, end +0x20}. Drops 56 bits (buffer << 56, count - 56) and refills, then 40, then 24 more while the top bit is 1; each refill loads bytes while the count is below 57 (wrapping the pointer at the end). The bits-used counter goes up by what was dropped. Returns 1. |
| 0x303470 | CountDistinctIds      | set = {count +4, groups +8 (0x28 bytes each, a pointer at +0 to {n +0x20, entries +0x24 (12 bytes each, id +0)})}: the number of different ids over all groups, ids 0 and 0xFFFFFFFF not counted. Done as the original: round after round, find the smallest id above the last one found. |
| 0x3039A8 | TotalSize28           | table->+4 * (0x28 + 4 * the word at table->+8 +4): the size of that many 0x28-byte records, each with that many words (added up one record at a time, as the original). |
| 0x304258 | WordArrayAt           | array = {in use +0, count +4, words +8}: the address of word i, or 0 if array is 0, not in use, or i >= count. |
| 0x304EA0 | FindEntry24           | array = {count +0, ..., entries +0xC}: the first 0x24-byte entry whose +0 is key, or 0. |
| 0x304FA0 | SwapRemove24          | array = {count +0, ..., entries +0xC} of 0x24-byte entries: the last entry is copied over item (unless item is the last; 32 bytes read then written, then the last word) and the count goes down by one. Returns the new count. |
| 0x305020 | IndexOfEntryC         | array = {count +0, entries +4}: the index of the first 12-byte entry whose +0 is key, or -1. |
| 0x305B38 | AssignColors          | greedy colouring. For each group (from *list, next group at +8), whose members (next at +4) each hold a chain of nodes (first at member->+0, next node +0x10, a used-colours mask at (node->+0x14)->+8): the lowest colour not in any of the group's masks is given to every node (+0x1C) and added to all of their masks. out->+0xC = the number of colours used (the highest + 1). Returns 0. |
| 0x305CD8 | CountKind1or2         | t = (obj->+8)->+0x1C->+8 = {count +0, ..., entries +0xC}: the number of 0x24-byte entries whose +4 is 1 or 2. |
| 0x3061F0 | Log2                  | the number of the highest bit set in x (floor of log2), or -1 for 0. |
| 0x307140 | SetupStreamPacket     | points dst->+0x10 at gp-0x7300 and dst->+0xC at the packet at 0x686950, then fills it from src: packet+8 = src->+0x2C, +0xC and +0 = 0, +0's low byte = the byte at +0x47 + src->u8 +0x24 of the current record (0x730FC8 + the offset at 0x6B41A8), +0x100 in +0 if src->+0x28 is 0; (gp-0x7300)+4 = 0; packet +0x18 = 0x686970, +0x10 = src->+0x28, +0x14 = src->+0x2C. Returns src->+0x28. |
| 0x308888 | SetCallback           | sets obj->+0x14's +0x18 = fn and +0x1C = arg; with fn = 0 the default (0x5C0EC0, 0x20) instead. Returns obj, or 0 if obj or obj->+0x14 is 0, or fn is set but arg is 0. |
| 0x317740 | RoundDigits           | rounds the n ASCII digits at digits to n - 1: if the last is '5' or more (as a signed char) it becomes '0' and the carry runs back over '9's (each made '0'). Returns 1, or 0 when the carry reaches a '9' at the first digit. Quirks of the original: that first '9' is left as it is, and with n = 1 the carry lands on the byte before digits. |
| 0x3177B0 | strrev                | reverses the string s in place. Returns s. |
| 0x31A268 | RoundDigits16         | 0x317740 RoundDigits for 16-bit characters (compares unsigned), same quirks. |
| 0x31A2D8 | StrRev16              | reverses the string of 16-bit characters s in place (0x3177B0 strrev's twin). Returns s. |
| 0x322A30 | DoubleToIntRounded    | the size of the double x (a 64-bit register; its sign is ignored) as an integer: 0 below 2^-53 or so, 9999 from 2^13 up. Small values are shifted right, the last two bits dropped and rounded up only when both are set. Quirks kept from the original: the shift count is taken mod 64 (an exponent of -1 shifts by 63), and a big value shifted left keeps only its low 32 bits. |
| 0x323F18 | SetHandleEntry        | h's 12-byte entry (h >= 0: table at *0x72A02C; h < 0, bit 31 dropped: table at *0x72A024; see 0x323F90 ClearHandleEntry) = {a +0, b +4, the caller's gp +8}. Returns the table's address. |
| 0x323F90 | ClearHandleEntry      | zeroes the first word of h's 12-byte entry and returns its address: h >= 0 in the table at *0x72A02C, h < 0 (bit 31 dropped) in the table at *0x72A024. |
| 0x324620 | NextRingSlot          | ring = {..., slots +0x14, count +0x18, ..., position +0x24}: k = position % count (signed), position = k + 1, returns slots + k * 64. A count of 0 runs the break the compiler put there (as the original; the remainder is then the position itself, as the EE gives). |

0309 (thread "Decompile the first simple game functions": the code from 0x100000 to 0x1A0000; 352 more. Includes
functions the game only reaches through pointer tables (virtual methods, callbacks), not just ones called directly.
272 straight-line ones from the converter (now also handling float math: the EE's add/sub/mul/div/sqrt/convert as the
runtime's FPU_* macros do them), then named one by one; the rest written by hand. Same test, 4,000 cases each, against
a recompiler with patch 0127; names are ours; all `Leaf`):

| Address  | Function                  | What it does |
|----------|---------------------------|--------------|
| 0x101718 | DoNothing_101718          | does nothing (an empty stub). |
| 0x101720 | DoNothing_101720          | does nothing (an empty stub). |
| 0x101728 | Return0_101728            | returns 0 (a stub). |
| 0x101730 | Return1_101730            | returns 1 (a stub). |
| 0x101738 | Return1_101738            | returns 1 (a stub). |
| 0x101740 | Return0_101740            | returns 0 (a stub). |
| 0x101748 | Return1_101748            | returns 1 (a stub). |
| 0x101750 | Return0_101750            | returns 0 (a stub). |
| 0x101758 | Return0_101758            | returns 0 (a stub). |
| 0x101760 | Return1_101760            | returns 1 (a stub). |
| 0x101768 | Return0_101768            | returns 0 (a stub). |
| 0x101770 | Return0_101770            | returns 0 (a stub). |
| 0x101778 | Return0_101778            | returns 0 (a stub). |
| 0x101780 | Return0_101780            | returns 0 (a stub). |
| 0x101788 | Return0_101788            | returns 0 (a stub). |
| 0x101790 | Return0_101790            | returns 0 (a stub). |
| 0x101798 | Return0_101798            | returns 0 (a stub). |
| 0x1017A0 | ReturnFloat0_1017A0       | returns 0.0 in f0 (a stub). |
| 0x1017B0 | DoNothing_1017B0          | does nothing (an empty stub). |
| 0x1017B8 | Return0_1017B8            | returns 0 (a stub). |
| 0x1017C0 | DoNothing_1017C0          | does nothing (an empty stub). |
| 0x1017C8 | DoNothing_1017C8          | does nothing (an empty stub). |
| 0x1017D0 | DoNothing_1017D0          | does nothing (an empty stub). |
| 0x1017D8 | DoNothing_1017D8          | does nothing (an empty stub). |
| 0x1017E0 | DoNothing_1017E0          | does nothing (an empty stub). |
| 0x1017E8 | DoNothing_1017E8          | does nothing (an empty stub). |
| 0x1017F0 | Return0_1017F0            | returns 0 (a stub). |
| 0x1017F8 | Return0_1017F8            | returns 0 (a stub). |
| 0x101800 | Return1_101800            | returns 1 (a stub). |
| 0x101808 | DoNothing_101808          | does nothing (an empty stub). |
| 0x101810 | Return1_101810            | returns 1 (a stub). |
| 0x101818 | DoNothing_101818          | does nothing (an empty stub). |
| 0x101820 | DoNothing_101820          | does nothing (an empty stub). |
| 0x101890 | FlipBuffersDC             | flips obj+0xDC between 0 and 1 and points obj+0x184 / +0x180 at the old / new 64-byte h... |
| 0x1019F0 | ClearFields1C8To208       | clears obj+0x1C8, +0x1F0..+0x1F8 and +0x200..+0x208; returns obj+0x1F0. |
| 0x101CF8 | GetRecord60Word24         | the word at +0x24 of record i (0x60 bytes each) of the array at obj+0xD8, or 0 for i = ... |
| 0x1024F8 | ClearCurrentSlot198       | clears three words (+0x18..+0x20) of entry obj+0x210 (size (obj+0x198)->+0x24, from +0x... |
| 0x102540 | GetFloat4Of19C            | the float +4 of obj->+0x19C (f0, returns obj->+0x19C) when obj+0xF0 and obj+0x2A4 are s... |
| 0x102578 | GetCurrentFloatC          | p = *(obj->+0x198); the float p->+0xC, or 0.0 when p is 0 (f0). Returns p. |
| 0x1025D8 | SetField210_1025D8        | the word at +0x210 of the object = value. |
| 0x102F10 | FindInList8               | the first node of the list at obj+8 (next at +4) whose +0 is key (whole register compar... |
| 0x103380 | AddRecord60Item           | record i (0x60 bytes each) of the array at obj+0xD8 holds n = +0x58 items (words at +0x... |
| 0x103430 | GetRecord60Word58         | the word at +0x58 of record value (0x60 bytes each) of the array at obj+0xD8. |
| 0x103448 | GetRecord60Word28         | word j at +0x28 of record i (0x60 bytes each) of the array at obj+0xD8; i = -1 (whole r... |
| 0x103480 | OrRecord60Half48          | ORs the 4th argument (whole register) into halfword value2 at +0x48 of record value (0x... |
| 0x1034B0 | RemoveRecord60Item        | record i (0x60 bytes each, -1 = the current one, obj+0x1A0) of the array at obj+0xD8 ho... |
| 0x1037E8 | RemoveId274               | removes the first of the obj+0x28C words at obj+0x274 equal to id (whole register compa... |
| 0x103880 | RemoveId21C               | 0x1037E8 RemoveId274 for the list of obj+0x25C words at obj+0x21C. |
| 0x1041C8 | DoNothing_1041C8          | does nothing (an empty stub). |
| 0x105560 | DoNothing_105560          | does nothing (an empty stub). |
| 0x105A10 | FindItemById60            | obj = {.., count +4, groups +8}; each 12-byte group = {n +0, .., items +8 (0x80 bytes e... |
| 0x106AD8 | SetState4B8To3If1or2      | obj+0x4B8 = 3 when it is 1 or 2; returns 3. |
| 0x107A18 | VarArgsStub107A18         | an empty varargs function: stores a1-t3 and f12/f14/f16/f18 to its frame as gcc does, a... |
| 0x107A50 | DoNothing_107A50          | does nothing (an empty stub). |
| 0x107A58 | DoNothing_107A58          | does nothing (an empty stub). |
| 0x107A60 | DoNothing_107A60          | does nothing (an empty stub). |
| 0x108670 | InitLimits6B4238          | with id = 0xFFFF (whole register) and on set, fills the floats at 0x6B4238: +0x20, +0x2... |
| 0x1086E0 | Ratio28Over40             | the float obj+0x28 / obj+0x40 (f0; returns obj+0x18) when obj+0x1C and +0x18 are set, e... |
| 0x108798 | StepFloat28               | obj+0x28 += obj+0x30 * obj+0x34 (f0 = the sum); then sets +0x22C of the object at 0x339... |
| 0x1087C8 | SelectSide                | obj = {.., side +4, a +8, b +0xC, left +0x10, right +0x14}. With +8 set: +8 = +0xC = 0 ... |
| 0x10ADB8 | SetGlobal338288_10ADB8    | the word at 0x338288 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x10E278 | ResetTransform18          | obj = {0, 0, 0.0, 0.0, 0.0, 1.0} (words +0, +4; floats +8..+0x14). |
| 0x10E398 | SetFieldCOnce             | obj+0xC = 1 if it was 0; returns 1. |
| 0x10E528 | ResetEntriesB20ById       | every one of the 64 0x1C-byte entries from obj+0xB20 whose +4 is id (whole register com... |
| 0x10E810 | FindEntry20ByPairUnset    | the first of the 64 0x2C-byte entries from obj+0x20 whose +4 and +8 are key->+4 and +8 ... |
| 0x10E880 | FindEntryB20ByPair        | the first of the 64 0x1C-byte entries from obj+0xB20 whose +0 and +4 are key[0] and key... |
| 0x10ECA8 | GetFloatByKind            | f0 = obj+0x14 for kind 1, +0x18 for 0, +0x1C for 2, else 1.0 (kind is the whole registe... |
| 0x10F0B0 | DoNothing_10F0B0          | does nothing (an empty stub). |
| 0x10FCF8 | IsPart54Flag2Clear        | 0 if obj->+0x54 is set and its +0x4C has bit 1 set, else 1. |
| 0x111838 | DoNothing_111838          | does nothing (an empty stub). |
| 0x111840 | DoNothing_111840          | does nothing (an empty stub). |
| 0x111848 | ClearTwoOut               | writes 0 to *obj and *p. |
| 0x111858 | SetFlag50_111858          | obj+0x50 = 1; returns 1. |
| 0x111868 | ClearField50_111868       | the word at +0x50 of the object = 0. |
| 0x111870 | Return0_111870            | returns 0 (a stub). |
| 0x111878 | Return0_111878            | returns 0 (a stub). |
| 0x111880 | Return0_111880            | returns 0 (a stub). |
| 0x111888 | DoNothing_111888          | does nothing (an empty stub). |
| 0x111B08 | SetField44Float48         | obj+0x44 = value, the float obj+0x48 = f12. |
| 0x1190B0 | Dot3                      | the dot product of the 3-float vectors obj and p (in f0), added up in the original's or... |
| 0x1191B0 | SetFloat230_1191B0        | the float at +0x230 of the object = the float argument (f12). |
| 0x1194D8 | SaveVecEC                 | when obj+0x280 is set, copies the 12 bytes at obj+0xEC to obj+0x274 and sets +0x284 = 1... |
| 0x1195E8 | SizeForKind1E4            | by obj+0x1E4 (signed): 0 or 1 gives 12, 2 gives 16, anything else 0. |
| 0x119F68 | ClearTwoOut_119F68        | writes 0 to *obj and *p. |
| 0x11B8D8 | HasField8C                | 1 if obj+0x8C is set, else 0. |
| 0x11C118 | GetFloats8C90             | *p = the float obj+0x8C, *q = obj+0x90 (f0 = the first). |
| 0x11C898 | Return1_11C898            | returns 1 (a stub). |
| 0x11CA50 | SetFlag50_11CA50          | obj+0x50 = 1; returns 1. |
| 0x11CA60 | ClearField50_11CA60       | the word at +0x50 of the object = 0. |
| 0x11CA68 | GetRange5AndFloat44       | *p = 5.0, *q = the float +0x44 of obj->+0x40 (f0); returns obj->+0x40. |
| 0x11D808 | Return0_11D808            | returns 0 (a stub). |
| 0x11D810 | Return0_11D810            | returns 0 (a stub). |
| 0x11D818 | DoNothing_11D818          | does nothing (an empty stub). |
| 0x11EA40 | Return1_11EA40            | returns 1 (a stub). |
| 0x11EBA8 | SetFlag50_11EBA8          | obj+0x50 = 1; returns 1. |
| 0x11EBB8 | ClearField50_11EBB8       | the word at +0x50 of the object = 0. |
| 0x11ED08 | GetFloatsD8D4             | *p = the float obj+0xD8, *q = obj+0xD4 (f0 = the first). |
| 0x1253B8 | ReturnFloat1_1253B8       | returns 1.0 in f0 (a stub). |
| 0x1253C8 | Return0_1253C8            | returns 0 (a stub). |
| 0x1253D0 | GetFieldC94_1253D0        | the word at +0xC94 of the object. |
| 0x1253D8 | GetFieldBD4_1253D8        | the word at +0xBD4 of the object. |
| 0x1253E0 | Return0_1253E0            | returns 0 (a stub). |
| 0x1253E8 | BeenGrabbedName           | the string "BeenGrabbed" (0x68BBB0). |
| 0x1253F8 | GetFieldCD8_1253F8        | the word at +0xCD8 of the object. |
| 0x125400 | Return0_125400            | returns 0 (a stub). |
| 0x125408 | GetFloatE24_125408        | the float at +0xE24 of the object (in f0). |
| 0x125410 | SquareFloatE24            | the float obj+0xE24 squared (f0). |
| 0x125420 | ClearOut3                 | zeroes the three words at obj (the second argument). |
| 0x125430 | GetRange1And1             | *obj = 1.0, *p = 1.0 (the second and third arguments). |
| 0x125448 | Return0_125448            | returns 0 (a stub). |
| 0x125480 | IsBDCPositiveAndF54Below3 | 1 if the float obj+0xBDC is above 0 and obj+0xF54 < 3 (signed), else 0. |
| 0x1254A8 | SetFlagF80                | obj+0xF80 = 1; returns 1. |
| 0x1254B8 | ClearFieldF80_1254B8      | the word at +0xF80 of the object = 0. |
| 0x1254C0 | FlagB5CBit4               | bit 4 of obj+0xB5C (0 or 1). |
| 0x1254D0 | FlagB5CBit5               | bit 5 of obj+0xB5C (0 or 1). |
| 0x1254E0 | FlagB5CBit3               | bit 3 of obj+0xB5C (0 or 1). |
| 0x1254F0 | FlagB5CBit8               | bit 8 of obj+0xB5C (0 or 1). |
| 0x125500 | FlagB5CBit7               | bit 7 of obj+0xB5C (0 or 1). |
| 0x125510 | FlagB5CBit11              | bit 11 of obj+0xB5C (0 or 1). |
| 0x125520 | FlagB5CBit10              | bit 10 of obj+0xB5C (0 or 1). |
| 0x125530 | FlagB5CBit6               | bit 6 of obj+0xB5C (0 or 1). |
| 0x125540 | GetFieldC90_125540        | the word at +0xC90 of the object. |
| 0x125548 | FlagB5CBit13              | bit 13 of obj+0xB5C (0 or 1). |
| 0x125558 | FlagB5CBit14              | bit 14 of obj+0xB5C (0 or 1). |
| 0x125568 | FlagB5CBit17              | bit 17 of obj+0xB5C (0 or 1). |
| 0x125578 | FlagB5CBit20Clear         | 1 if bit 20 of obj+0xB5C is clear, else 0. |
| 0x125590 | Return1_125590            | returns 1 (a stub). |
| 0x125598 | GetCurrentEntry98Float2C  | entry value->+0xB2C (152 bytes each) of the array at (value->+0xB24)->+8: its float +0x... |
| 0x1255E0 | GetVecE40                 | copies the 12 bytes (3 floats) at obj+0xE40 to p (any alignment). |
| 0x125600 | ReturnMinus1_125600       | returns -1 (a stub). |
| 0x125608 | GetFieldC70_125608        | the word at +0xC70 of the object. |
| 0x125610 | ReturnFloat0_125610       | returns 0.0 in f0 (a stub). |
| 0x125620 | DoNothing_125620          | does nothing (an empty stub). |
| 0x125628 | DoNothing_125628          | does nothing (an empty stub). |
| 0x125630 | Return0_125630            | returns 0 (a stub). |
| 0x125638 | Return4_125638            | returns 4 (a stub). |
| 0x125640 | Return5_125640            | returns 5 (a stub). |
| 0x125648 | DoNothing_125648          | does nothing (an empty stub). |
| 0x125650 | Return0_125650            | returns 0 (a stub). |
| 0x125658 | DoNothing_125658          | does nothing (an empty stub). |
| 0x125660 | ReturnFloat1_125660       | returns 1.0 in f0 (a stub). |
| 0x125670 | GetRangeHalfAndTwo        | *obj = 0.5, *p = 2.0 (the second and third arguments). |
| 0x126278 | PushEA8                   | appends value to the 8-word list at obj+0xE88 (count at +0xEA8) unless it is full. Retu... |
| 0x1262A0 | NotInListEA8              | 0 if value (whole register compared) is one of the obj+0xEA8 words at obj+0xE88, else 1. |
| 0x126718 | FacesDirection            | 1 if the dot product of the 3 floats at v and those at +0x30 of obj->+0x40 is 0 or more... |
| 0x126C50 | DoNothing_126C50          | does nothing (an empty stub). |
| 0x126EF8 | AddFloatBDCUpToBD8        | the float obj+0xBDC += f12, at most obj+0xBD8 (f0 = the sum before the limit). |
| 0x12B678 | Return2_12B678            | returns 2 (a stub). |
| 0x12B6E0 | GetField2BC4_12B6E0       | the word at +0x2BC4 of the object. |
| 0x12B6E8 | GetField2BCC_12B6E8       | the word at +0x2BCC of the object. |
| 0x12B6F0 | GetVec2D00                | copies the 12 bytes (3 floats) at obj+0x2D00 to p (any alignment). |
| 0x12B748 | Return1_12B748            | returns 1 (a stub). |
| 0x12B780 | ClearOut3_12B780          | zeroes the three words at obj (the second argument). |
| 0x12B790 | GetField2CF4_12B790       | the word at +0x2CF4 of the object. |
| 0x12B9A0 | GetVec2C00IfD50           | when obj+0xD50 is set, copies the 12 bytes at obj+0x2C00 to p (any alignment). |
| 0x12B9D0 | GetFloat4COf2AA8          | the float +0x4C of obj->+0x2AA8 (f0). |
| 0x12B9E0 | ReturnFloat1_12B9E0       | returns 1.0 in f0 (a stub). |
| 0x136D68 | GetField14C0_136D68       | the word at +0x14C0 of the object. |
| 0x136D80 | Return3_136D80            | returns 3 (a stub). |
| 0x136D88 | GetVec18B0                | copies the 12 bytes (3 floats) at obj+0x18B0 to p (any alignment). |
| 0x136DA8 | GetVec18C0                | copies the 12 bytes (3 floats) at obj+0x18C0 to p (any alignment). |
| 0x136DC8 | GetFloat187C_136DC8       | the float at +0x187C of the object (in f0). |
| 0x136DD0 | ReturnFloat0_136DD0       | returns 0.0 in f0 (a stub). |
| 0x136DE0 | GetField1A70_136DE0       | the word at +0x1A70 of the object. |
| 0x136DE8 | GetFloat1B28_136DE8       | the float at +0x1B28 of the object (in f0). |
| 0x136DF0 | GetFloat1B7C_136DF0       | the float at +0x1B7C of the object (in f0). |
| 0x136F80 | GetVecs18F0And1900        | copies the 12 bytes at obj+0x18F0 to p and the 12 at obj+0x1900 to q (any alignment). |
| 0x136FB8 | GetVec1890                | copies the 12 bytes (3 floats) at obj+0x1890 to p (any alignment). |
| 0x137508 | Progress150C              | with obj+0x1528 set and the float +0x152C not the float at 0x68E42C: (+0x152C - +0x150C... |
| 0x137650 | ZeroIfInsideRadius        | *px = *py = 0 when (*px)^2 + (*py)^2 < r^2, r = the float at 0x33836C (f0 = r^2). |
| 0x1376D8 | IndexOfEntry10            | obj = {.., count +4, .., entries +0x10}: the index of the first 16-byte entry whose +0 ... |
| 0x137918 | CopyFrom153C              | with p = obj->+0x153C set: obj+0x1B54 = p, obj+0x1B30 = p->+0x2D24, returns obj+0x1B2C;... |
| 0x137950 | DecreaseFloat1ABC         | when the float obj+0x1ABC is above 0 and obj+0x1B84 is not 10: +0x1ABC -= f12, and when... |
| 0x1379A0 | AddFloat1ABCUpTo1AC0      | the float obj+0x1ABC += f12, at most obj+0x1AC0 (f0 = the sum before the limit). |
| 0x1379C8 | AddFloat1ABCPercent       | clears the float obj+0x1ACC when it is above 0, then +0x1ABC += f12 / 100 * +0x1AC0, at... |
| 0x137A18 | SetFloat1AB4_137A18       | the float at +0x1AB4 of the object = the float argument (f12). |
| 0x13A2E0 | FindEntryC48              | the first 12-byte entry from obj+0x48 (obj+0x44 of them, signed) whose +0 is key (whole... |
| 0x13B088 | Return0_13B088            | returns 0 (a stub). |
| 0x13B680 | GetFieldC8_13B680         | the word at +0xC8 of the object. |
| 0x13B688 | DoNothing_13B688          | does nothing (an empty stub). |
| 0x13B690 | DoNothing_13B690          | does nothing (an empty stub). |
| 0x13B698 | DoNothing_13B698          | does nothing (an empty stub). |
| 0x13B6A0 | DoNothing_13B6A0          | does nothing (an empty stub). |
| 0x13BDE8 | ResetBlock3C              | clears the floats +0..+0x2C and +0x38 and the byte +0x34, sets +0x30 = 1; returns obj. |
| 0x13BE68 | DoNothing_13BE68          | does nothing (an empty stub). |
| 0x13C2F0 | DoNothing_13C2F0          | does nothing (an empty stub). |
| 0x13C308 | GetPart40Vec40            | copies the 12 bytes at +0x40 of obj->+0x40 to p (any alignment); returns obj->+0x40. |
| 0x13C360 | GetPart40Vec10            | copies the 12 bytes at +0x10 of obj->+0x40 to p (any alignment); returns obj->+0x40. |
| 0x13C398 | GetPart40Vec20            | copies the 12 bytes at +0x20 of obj->+0x40 to p (any alignment); returns obj->+0x40. |
| 0x13C3D0 | GetPart40Vec30            | copies the 12 bytes at +0x30 of obj->+0x40 to p (any alignment); returns obj->+0x40. |
| 0x13C3F8 | GetPart40Matrix10         | copies the 64 bytes at +0x10 of obj->+0x40 to p (any alignment); returns obj->+0x40. |
| 0x13D658 | DoNothing_13D658          | does nothing (an empty stub). |
| 0x13E818 | GetPos1A0AndAvgE0E8       | copies the 12 bytes at obj+0x1A0 to p (any alignment) and p+0xC = (obj+0xE8 + obj+0xE0)... |
| 0x13EBD0 | DoNothing_13EBD0          | does nothing (an empty stub). |
| 0x13EBD8 | DoNothing_13EBD8          | does nothing (an empty stub). |
| 0x13F608 | DoNothing_13F608          | does nothing (an empty stub). |
| 0x13F610 | DoNothing_13F610          | does nothing (an empty stub). |
| 0x13F618 | DoNothing_13F618          | does nothing (an empty stub). |
| 0x1402D0 | SetField50AndByte         | obj+0x50 = value; byte +2 of obj->+0x44 = the byte obj+0x4C, or 0 when value is 0 (whol... |
| 0x141000 | SetField34ClearField3C    | obj+0x34 = value, obj+0x3C = 0. |
| 0x1410C0 | QueueIfByte1Is1           | when byte +1 of obj is 1 and the count at 0x338428 is below 5 (signed), stores obj in t... |
| 0x146878 | DoNothing_146878          | does nothing (an empty stub). |
| 0x146A70 | DoNothing_146A70          | does nothing (an empty stub). |
| 0x148630 | IsNearPart40              | 1 if the squared distance between the points at +0x40 of a->+0x40 and of b->+0x40 is be... |
| 0x14B798 | DoNothing_14B798          | does nothing (an empty stub). |
| 0x14D290 | SetVec140Flags            | obj+0x154 = obj+0x150 = 1, then copies the 12 bytes at p to obj+0x140. |
| 0x14F208 | ClearFieldD8IfMatch       | obj+0xD8 = 0 if it is value (whole register compared); returns the old +0xD8. |
| 0x14F230 | GetFieldE8_14F230         | the word at +0xE8 of the object. |
| 0x14F238 | DoNothing_14F238          | does nothing (an empty stub). |
| 0x14F248 | AddVec7CSave88            | obj+0x7C..+0x84 += the 3 floats at p (each added as the original does), then copies the... |
| 0x1513F8 | ReleaseNode2894           | finds the node with +0 = key (whole register compared) in the in-use list at obj+0x2894... |
| 0x1515A8 | FindFreeSlotD8            | the index of the first of 48 0xD8-byte entries (from obj+0x54) whose first word is 0, o... |
| 0x151F80 | StepParityC               | obj+0xC - 1 with flags bit 0, + 1 with bit 1 (each stored), then obj+0xC = (it + 2) % 2... |
| 0x152210 | DoNothing_152210          | does nothing (an empty stub). |
| 0x152218 | DoNothing_152218          | does nothing (an empty stub). |
| 0x152240 | HasFlags120IfSlot         | 1 if entry obj->+8 (12 bytes each) of the table at 0x338500 has its +8 set and flags ha... |
| 0x152278 | DoNothing_152278          | does nothing (an empty stub). |
| 0x153808 | ResetState153808          | resets a block of fields of obj (0 mostly, +0x9C = 1, +0xA8 = 3, +0xBC = 1) and the wor... |
| 0x1564A8 | StartFadeF0               | when obj+0xDC is set and +0xE0 is not: byte +0xEB = 0xFF, +0xE0 = +0xDC = 1, byte +0xE7... |
| 0x156790 | SetVtable6929E0           | obj+0 = 0x6929E0 (its vtable); returns obj. |
| 0x156D78 | SetState338608            | for the object at 0x338608 (returns 0x340000 if none): on (whole register) and +0x4C cl... |
| 0x1586D8 | Global33861C_1586D8       | the word at 0x33861C. |
| 0x15CDD8 | SetFlag34                 | obj+0x34 = 1; returns 1. |
| 0x161660 | SortList338648            | when the word at 0x33864C is set, re-sorts the list at 0x338648 (next at +0xB4) by the ... |
| 0x1620A8 | GetTable338658Entry44     | word i at +0x44 of the table pointed to by 0x338658, or 0 when there is none. |
| 0x165478 | AllocSlot2C               | the first free (+0 is 0) 0x2C-byte slot from obj+0x100C among the obj+0x648C in use; if... |
| 0x165760 | AnyByteSet24              | 1 if any of the first (byte p+0x24) bytes at p+7, p+11, p+15 ... (every 4th) is set, el... |
| 0x1657E8 | IsActiveFlag34            | 0 if p->+0 is 0; else 1 if p->+0x10 is 0; else bit 0 of the halfword p->+0x34. |
| 0x165850 | GetField4IfField0         | p->+4 when p->+0 is set, else 0. |
| 0x165878 | OrHalf34                  | ORs the third argument (whole register) into the halfword at obj+0x34 (obj = the second... |
| 0x166FD8 | DoNothing_166FD8          | does nothing (an empty stub). |
| 0x167328 | SetFloat54AtMost1         | the float obj+0x54 = f12, at most 1.0 (f0 = 1.0). |
| 0x167350 | DoNothing_167350          | does nothing (an empty stub). |
| 0x168450 | DoNothing_168450          | does nothing (an empty stub). |
| 0x168968 | StepLevel5C               | the float obj+0x5C goes up by f12 * +0x60 (at most 1.0) when obj+0x50 is set, else down... |
| 0x1689F0 | TotalFloat68              | the sum of the float +0x68 of every node of the list at 0x3386AC (next at +0x4C), at mo... |
| 0x168A50 | TotalSize3386B4           | the word at 0x3386B4 plus +0x70 of every node of the list at 0x3386AC (next at +0x4C), ... |
| 0x168A90 | SetFloat3386B0Fixed       | the float at 0x3386B0 = f12 and the word at 0x3386B4 = (int)(f12 * 1024) (the EE's trun... |
| 0x1691F0 | VarArgsStub1691F0         | an empty varargs function: stores a2-t3 and f12/f14/f16/f18 to its frame as gcc does, a... |
| 0x169270 | DoNothing_169270          | does nothing (an empty stub). |
| 0x169938 | DoNothing_169938          | does nothing (an empty stub). |
| 0x16A060 | VarArgsStub16A060         | an empty varargs function: stores a1-t3 and f12/f14/f16/f18 to its frame as gcc does, a... |
| 0x16A470 | DoNothing_16A470          | does nothing (an empty stub). |
| 0x16C798 | DoNothing_16C798          | does nothing (an empty stub). |
| 0x16E818 | DoNothing_16E818          | does nothing (an empty stub). |
| 0x171C10 | DoNothing_171C10          | does nothing (an empty stub). |
| 0x171F50 | RemoveFromList8           | removes the first word equal to value (whole register compared; not 0) from the list of... |
| 0x1720C0 | DoNothing_1720C0          | does nothing (an empty stub). |
| 0x174380 | GetEntry18Word74          | the word at +0x74 of entry value2 (24 bytes each) of value. |
| 0x174398 | GetWord78                 | word value2 of the array at value+0x78. |
| 0x175FD8 | DoNothing_175FD8          | does nothing (an empty stub). |
| 0x175FE0 | DoNothing_175FE0          | does nothing (an empty stub). |
| 0x178A68 | SetFlag33849C             | returns obj+0xCC when it is set; else the word at 0x33849C = 0x100 (returned). Leftover... |
| 0x178B90 | DoNothing_178B90          | does nothing (an empty stub). |
| 0x178E40 | IncFieldBC                | obj+0xBC += 1; returns the new value. |
| 0x178E58 | GetField80_178E58         | the word at +0x80 of the object. |
| 0x1794C8 | DoNothing_1794C8          | does nothing (an empty stub). |
| 0x17B138 | SetFieldC4_17B138         | the word at +0xC4 of the object = value. |
| 0x17BB88 | SetField2C                | obj+0x2C = value; then value set: obj+0x30 = 1 and returns 1, value 0 (whole register):... |
| 0x17C680 | DoNothing_17C680          | does nothing (an empty stub). |
| 0x17CCB0 | ClearTable338760Once      | unless obj+8 is set (then returns 0x340000): word +0x14 of each of the ten 24-byte entr... |
| 0x17CFC0 | TakeField8                | returns obj+8 and clears it. |
| 0x17CFD8 | ClearTable338760          | zeroes words +0 and +0xC of the ten 24-byte entries at 0x338760. |
| 0x17D008 | DoNothing_17D008          | does nothing (an empty stub). |
| 0x17D120 | SetGlobal338850To1        | the word at 0x338850 = 1; returns 1. |
| 0x17E310 | InitObject17E310          | zeroes obj+0..+0x2C and +0x44..+0x50, +0x1C = 0x68F7A8, +0x30 = 0x6A32D0 then 0x697A58 ... |
| 0x17E458 | ClearTable6BF9A0          | zeroes the 18 words at 0x6BF9A0 (last first). |
| 0x17E7A8 | CompareFloat40            | t = float obj->+0x38 of the table at 0x6BF9A0. 1 if +0x40 < t (obj+0x3C set) or t < +0x... |
| 0x17F600 | Global338974_17F600       | the word at 0x338974. |
| 0x180720 | GetTable735080            | word value of the table at 0x735080. |
| 0x180740 | FindById3389EC            | the first item of the list at 0x3389EC (nodes {item, next}) whose +0x34 is id (whole re... |
| 0x180D48 | DoNothing_180D48          | does nothing (an empty stub). |
| 0x181DE8 | InitHeader50              | obj = {0, (c << 24) / (b << 16) / a, 0x50, 0}; returns 0x50. |
| 0x181E18 | InitHeader51              | obj = {0, (a << 27) / (c << 16) / b, 0x51, 0}; returns 0x51. |
| 0x181E48 | InitHeader52              | obj = {a, b, 0x52, 0}; returns 0x52. |
| 0x181E80 | InitHeader83              | obj = {value, 0, 83, 0}; returns 83. |
| 0x183EF0 | SetField9CTo3             | obj+0x9C = 3; returns 3. |
| 0x184638 | ReturnFloat0_184638       | returns 0.0 in f0 (a stub). |
| 0x184648 | ReturnFloat0_184648       | returns 0.0 in f0 (a stub). |
| 0x185B90 | DoNothing_185B90          | does nothing (an empty stub). |
| 0x187410 | GetPart24FieldC           | (obj->+0x24)->+0xC when obj+0x10 and +0x24 are set, else 0. |
| 0x1882C0 | Return0_1882C0            | returns 0 (a stub). |
| 0x1882C8 | Return0_1882C8            | returns 0 (a stub). |
| 0x1882D0 | Return0_1882D0            | returns 0 (a stub). |
| 0x1882D8 | Return0_1882D8            | returns 0 (a stub). |
| 0x1882E0 | Return1_1882E0            | returns 1 (a stub). |
| 0x189D90 | GetEntryCWordC0           | for i = obj->+0xDC below 2, the word at +0xC0 of entry i (12 bytes each) of obj; else 0... |
| 0x18B8E8 | SetMatrix50               | copies the 64 bytes at p (any alignment) to obj+0x50 and sets obj+0x90 = 1; returns 1. |
| 0x18C9D0 | GetField6C_18C9D0         | the word at +0x6C of the object. |
| 0x190250 | DoNothingWithFrame        | makes a 0x100-byte stack frame and drops it again (an empty function). |
| 0x190300 | SetPartC0Field2C          | (obj->+0xC0)->+0x2C = value when +0xC0 is set; returns +0xC0. |
| 0x191330 | GetPartE0UnlessKind11     | obj->+0xE0 when obj+0xE4 is set and +0xE0 is set with +0x54 not 0x11, else 0. |
| 0x1913D0 | DoNothing_1913D0          | does nothing (an empty stub). |
| 0x191F20 | HasFieldEC                | 1 if obj+0xEC is set, else 0. |
| 0x192130 | ClearFieldB8_192130       | the word at +0xB8 of the object = 0. |
| 0x192468 | SetGlobal338B30_192468    | the word at 0x338B30 = value. (v0 keeps the upper half of that address, as the code lea... |
| 0x194BB8 | LookupFloatById           | p = {id, float out}. Ids at obj+0x90, +0x98, +0xA0, +0xA8 go with the floats at obj+0x3... |
| 0x196A90 | DoNothing_196A90          | does nothing (an empty stub). |
| 0x199188 | DoNothing_199188          | does nothing (an empty stub). |
| 0x199440 | DoNothing_199440          | does nothing (an empty stub). |
| 0x19BB88 | MarkIfKey94_2             | with q = p->+4 set: when obj+0x94 is q->+0, obj+0x98 = 1 and obj+0x88 = 2, returns 1; e... |
| 0x19BBB8 | MarkIfKey94               | with q = p->+4 set: when obj+0x94 is q->+0, obj+0x98 = obj+0x88 = 1; returns 1. q = 0: ... |
| 0x19BD80 | GetTable339060Float       | float value (the second argument) of the table at 0x339060 (f0); returns the table addr... |
| 0x19D260 | DoNothing_19D260          | does nothing (an empty stub). |
| 0x19D298 | ChunkWorldName            | the type name "rwID_WORLD" (0x69A2C8). |
| 0x19D2A8 | ChunkWorldId              | the type id for "rwID_WORLD". |
| 0x19D2E0 | ChunkAtomicName           | the type name "rwID_ATOMIC" (0x69A2D8). |
| 0x19D2F0 | ChunkAtomicId             | the type id for "rwID_ATOMIC". |
| 0x19D328 | ChunkClumpName            | the type name "rwID_CLUMP" (0x69A2E8). |
| 0x19D338 | ChunkClumpId              | the type id for "rwID_CLUMP". |
| 0x19D370 | ChunkHanimanimationName   | the type name "rwID_HANIMANIMATION" (0x69A2F8). |
| 0x19D380 | ChunkHanimanimationId     | the type id for "rwID_HANIMANIMATION". |
| 0x19D3B8 | ChunkDmorphanimationName  | the type name "rwID_DMORPHANIMATION" (0x69A310). |
| 0x19D3C8 | ChunkDmorphanimationId    | the type id for "rwID_DMORPHANIMATION". |
| 0x19D400 | ChunkKfontName            | the type name "rwID_KFONT" (0x69A338). |
| 0x19D410 | ChunkKfontId              | the type id for "rwID_KFONT". |
| 0x19D448 | ChunkTexdictionaryName    | the type name "rwID_TEXDICTIONARY" (0x69A348). |
| 0x19D458 | ChunkTexdictionaryId      | the type id for "rwID_TEXDICTIONARY". |
| 0x19D490 | ChunkBodydefName          | the type name "rwpID_BODYDEF" (0x69A360). |
| 0x19D4A0 | ChunkBodydefId            | the type id for "rwpID_BODYDEF". |
| 0x19D4D8 | ChunkRagdolldefName       | the type name "rwpID_RAGDOLLDEF" (0x69A370). |
| 0x19D4E8 | ChunkRagdolldefId         | the type id for "rwpID_RAGDOLLDEF". |
| 0x19D520 | ChunkPolyareaName         | the type name "rwID_POLYAREA" (0x69A388). |
| 0x19D530 | ChunkPolyareaId           | the type id for "rwID_POLYAREA". |
| 0x19D568 | ChunkCbspName             | the type name "rwID_CBSP" (0x69A398). |
| 0x19D578 | ChunkCbspId               | the type id for "rwID_CBSP". |
| 0x19D5B0 | ChunkUvaName              | the type name "UVA" (0x69A3A8). |
| 0x19D5C0 | ChunkUvaId                | the type id for "UVA". |
| 0x19D5F8 | ChunkCmaName              | the type name "CMA" (0x69A3B0). |
| 0x19D608 | ChunkCmaId                | the type id for "CMA". |
| 0x19D640 | ChunkPxaName              | the type name "PXA" (0x69A3B8). |
| 0x19D650 | ChunkPxaId                | the type id for "PXA". |
| 0x19D688 | ChunkStatetransitionName  | the type name "rwID_STATETRANSITION" (0x69A3C0). |
| 0x19D698 | ChunkStatetransitionId    | the type id for "rwID_STATETRANSITION". |
| 0x19D6D0 | ChunkCombatcollisionName  | the type name "rwID_COMBATCOLLISION" (0x69A3D8). |
| 0x19D6E0 | ChunkCombatcollisionId    | the type id for "rwID_COMBATCOLLISION". |
| 0x19D718 | ChunkSplineName           | the type name "rwID_SPLINE" (0x69A3F0). |
| 0x19D728 | ChunkSplineId             | the type id for "rwID_SPLINE". |
| 0x19D760 | ChunkGenericdefName       | the type name "rwpID_GENERICDEF" (0x69A400). |
| 0x19D770 | ChunkGenericdefId         | the type id for "rwpID_GENERICDEF". |
| 0x19D7A8 | ChunkRwsName              | the type name "rwID_RWS" (0x69A418). |
| 0x19D7B8 | ChunkRwsId                | the type id for "rwID_RWS". |
| 0x19D7F0 | ChunkAinavmeshName        | the type name "rwID_AINAVMESH" (0x69A428). |
| 0x19D800 | ChunkAinavmeshId          | the type id for "rwID_AINAVMESH". |
| 0x19D838 | ChunkAudiocuesName        | the type name "rwID_AUDIOCUES" (0x69A438). |
| 0x19D848 | ChunkAudiocuesId          | the type id for "rwID_AUDIOCUES". |
| 0x19D880 | Return0_19D880            | returns 0 (a stub). |
| 0x19D888 | Return0_19D888            | returns 0 (a stub). |
| 0x19D8C0 | ChunkAssetgrouptagName    | the type name "rwID_ASSETGROUPTAG" (0x69A448). |
| 0x19D8D0 | ChunkAssetgrouptagId      | the type id for "rwID_ASSETGROUPTAG". |
| 0x19D978 | Global339078_19D978       | the word at 0x339078. |
| 0x19F0B8 | Global339084_19F0B8       | the word at 0x339084. |

0310 (thread "Decompile more game functions in parallel": 28 float-math functions and 1 integer one from
0x220000-0x29FFFF, same test, against the recompiler with the PC's CPU-math fixes (0127); floats in f12.., results
in f0; each FPU step uses the macro the recompiled code uses, through upper_fpu.h; names are ours; `Leaf`):

| Address  | Function               | What it does |
|----------|------------------------|--------------|
| 0x222D28 | BoundsOfPoints         | (box, points, n): box max (+0) and min (+0xC) = the first point (unaligned 12-byte copies), then grown by the other n - 1 points (12 bytes each). Quirk of the original: n = 0 runs 2^32 - 1 times. Returns box; f0 = the last max z read (unchanged when n <= 1). |
| 0x223938 | SetDepthScale          | (cam): from the near / far floats of the current record (0x730FC8 +0x18 / +0x1C; the range pulled in by 1/10000 of it at each end) and cam's +0x80 / +0x84 (used as they are when cam->+0x14 is 2, as 1/value otherwise): cam+0x8C = (far' - near') / (1/+0x84 - 1/+0x80) and cam+0x90 = (far' + near' - that * (1/+0x84 + 1/+0x80)) / 2. Returns cam; f0 = +0x90. |
| 0x224F70 | SphereInFrustum        | (view, sphere): tests the sphere (x, y, z, r) against the 6 planes (20 bytes each) at view+0x94. Outside any plane: counts gp-0x7C5C, returns 0. Else, when plane 1's distance is below -1 and r / -distance is below the float at gp-0x7C64 (too small on screen): counts gp-0x7C58, returns 0. Else counts gp-0x7C60 and returns 2 (inside all) or 1 (crossing a plane). f0 as the original leaves it. |
| 0x22B648 | ScaleXZ                | (v): v.x *= 0.50937 (0x3F02660D) and v.z *= 0.19421 (0x3E46DE6B), both read first. f0 = new x. |
| 0x22B680 | UnscaleXZ              | (v): the inverse of 0x22B648 ScaleXZ: v.x /= 0x3F02660D, v.z /= 0x3E46DE6B. f0 = new x. |
| 0x22B9B8 | SumAndProjectError     | (out, a, b): out[5] = a[5] + b[5], plus (when a[0] > 0 and b[0] > 0) the squared distance between a[1..4] / a[0] and b[1..4] / b[0], divided by 1/a[0] + 1/b[0]; then out[1..4] and out[0] = a + b. f0 = out[0]. The counterpart of 0x22BB08. |
| 0x22BB08 | DiffAndProjectError    | (out, a, b): out = a - b (6 floats). Then, when out[0] > 0 and b[0] > 0, out[5] -= the squared distance between b[1..4] / b[0] and out[1..4] / out[0], divided by 1/b[0] + 1/out[0]. f0 as the original leaves it. |
| 0x231570 | SetColorRange          | (wide): unless the word at 0x6B3F20 is set (then returns 0): the word at gp-0x7B34 = 0x20 and the float at 0x730FE0 = 16777215 (0x4B7FFFFF) when wide, else 0x10 and 65535 (0x477FFF00). Returns 1; f0 = the float. |
| 0x24A5D8 | ArrayElementAddr       | (arr): base (+0) + count field (+0xC) * stride (+4) (32-bit product). 8 call sites. |
| 0x24AD80 | InvertRigidMatrix      | (out, m): out = the inverse of a rotation + translation 4x4 matrix (rows 16 bytes): the 3x3 part transposed, translation = -(t . each column). Sets out+0xC to 3 (the flags word). Returns out; f0 = m[0x38] * m[0x28]. |
| 0x24B108 | TripleProduct          | (m): m = three vectors a (+0), b (+0x10), c (+0x20): returns a . (b x c) in f0 (the cross product's local copy on the stack isn't kept; v0 = m + 0x10, as the code leaves it). |
| 0x24B188 | SumSquaredDots         | (m): m = three vectors a (+0), b (+0x10), c (+0x20): (b.c)^2 + (c.a)^2 + (a.b)^2 in f0 (how far from orthogonal the three are; the dots' local copy on the stack isn't kept; v0 = m + 0x10). |
| 0x24B220 | SumSquaredUnitErrors   | (m): m = three vectors a (+0), b (+0x10), c (+0x20): (\|a\|^2 - 1)^2 + (\|b\|^2 - 1)^2 + (\|c\|^2 - 1)^2 in f0 (how far from unit length they are; the local copy on the stack isn't kept; v0 = m + 0x10). |
| 0x24E998 | Vec3NormalizeInv       | (out, v): the same as 0x24EA20 Vec3Normalize, but returns 1 / \|v\| in f0 (\|v\| itself when it is not above 0). (Its sqrt.s names its operand in the ft field, as the EE reads it: the PC's recompiler has done so since sho patch 0127; upstream PS2Recomp takes sqrt($f0) there.) |
| 0x24EA20 | Vec3Normalize          | (out, v): out = v / \|v\| (or v * \|v\| when \|v\| is not above 0, as the original); returns \|v\| in f0. 120 call sites. |
| 0x257128 | SetRangeAllSame        | (obj, src): copies the 16 bytes at src (any alignment) to obj+0x18, then u8 obj+3 = 1 if the floats at +0x18, +0x1C and +0x20 are all equal, else 0. Returns obj; f0 = the last float compared. |
| 0x2625E0 | BoxOutsidePlanes       | (box, result): *result = 2, then for each of the 6 planes (20 bytes each: normal, d, three selector bytes at +0x10..0x12) from (*0x730FC8 + *0x6B4170 + 0x60): picks per axis the max or min corner of the box (corners at box+0x60 and box+0x6C, 12 bytes apart: selector 0 picks +0x6C) and stops with *result = 1 at the first plane where normal . corner - d > 0. f0 = the last plane value. |
| 0x26C2C8 | ceilf                  | (x): (newlib s_ceilf.c, here with the EE's float add/compare): result in f0. |
| 0x26C4A8 | floorf                 | (x): (newlib s_floorf.c, here with the EE's float add/compare): result in f0. 11 call sites. |
| 0x271810 | __kernel_cosf          | (x, y): (newlib kf_cos.c, with the EE's float math): cos on [-pi/4, pi/4], x in f12, tail y in f13. Result in f0. |
| 0x2722B8 | __kernel_sinf          | (x, y, iy): (newlib kf_sin.c, with the EE's float math): sin on [-pi/4, pi/4], x in f12, tail y in f13, iy in a0 (0 = y is 0). Result in f0. |
| 0x280BF0 | SetState1SlotNegFloatC | (obj, f12): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the float at +0xC of the first whose +0x20 is 1 to -f12 (also left in f0). Returns obj. Quirk of the original: if neither is, it is written at address 0xC. |
| 0x280C90 | GetState1SlotNegFloatC | (obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), minus the float at +0xC of the first whose +0x20 is 1 (in f0; v0 = that slot). Quirk of the original: if neither is, minus the float at address 0xC (v0 = 0). |
| 0x280E48 | SetState2SlotFloat8    | (obj, f12): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the float at +8 of the first whose +0x20 is 2 to f12. Returns obj. Quirk of the original: if neither is, f12 is written at address 8. |
| 0x280F70 | GetState2SlotFloat8    | (obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the float at +8 of the first whose +0x20 is 2 (in f0; v0 = that slot). Quirk of the original: if neither is, the float at address 8 (v0 = 0). |
| 0x287C68 | SplitBezier2D          | (curve, left, right): splits a cubic 2D Bezier (4 points of 8 bytes) at t = 1/2 by de Casteljau into left and right (4 points each), in the original's order of loads and stores (they may overlap). v0 = the last 8 bytes copied; f0 = the last midpoint x. |
| 0x28E9A8 | ScaleBiasColors4       | (out, c1, c2, c3, c0, scale, bias): four RGBA float colours, each channel * scale + bias clamped to 0..255, to out+0 (c0), +0x18 (c3), +0x30 (c1) and +0x48 (c2); then the c0 result as 4 bytes at out+0x60 (truncated). Returns out; f0 = the alpha byte's integer bits, as the original leaves it. |
| 0x28F1F0 | SetupEdgePair          | (obj, p, q, r, s): copies s (two floats, unaligned 8-byte copy) to +0x10 and r - s to +0x28, p to +0x40 and q - p to +0x58; bit 1 of the word at +0x64 is set when any of the four differences is not 0, else cleared. Returns obj; f0 = the +0x28 float (the +0x2C one when +0x28 is 0). |
| 0x2931D0 | QuatRotateVectors      | (out, v, n, q): out[i] = q * v[i] * q^-1 for n 3-float vectors, as (w^2 - \|u\|^2) v + 2 (u . v) u + 2 w (u x v) with q = (u, w), in the original's order. Returns out; f0 as the original leaves it. |

---

<!-- was README_05xx.md -->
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

---

<!-- was base-0003.md -->
# Base patch 0003: hand-written functions can call game code that waits (first decomp thread, 2026-11-17)

## The problem it fixes

PS2Recomp switches guest threads by throwing `EeDispatcherTransfer` up to the scheduler and later going on from
the thread's `pc`. Recompiled code can be resumed that way, but a hand-written C function can't: its C frame (locals,
where it was) is lost when the throw goes through it. So until now `ps2x_decomp::call()` could only call functions
that "finish at once", and every function whose call tree reached a `jalr` or a waiting syscall (WaitSema,
SleepThread, WaitEventFlag, vsync waits, RPC/IPU callbacks) had to stay recompiled. That ruled out most of the game.

## What it does

- `ps2x_decomp::call()` (decomp/runtime/ps2x_decomp.cpp) catches the switch. It then calls the new
  `EeScheduler::waitInPlace(thread, depth)`, which runs the scheduler loop on top of the hand-written frame. When
  this thread is picked again at the same invocation depth, it returns. `call()` then goes on from the thread's pc,
  function by function, until the callee returns. To the hand-written code, the call just took a while, the same
  as on the real PS2.
- While waiting in place, checkpoints work as normal (`g_ps2xNoYield` is 0), so other threads, interrupts and
  callbacks run as usual. Afterwards the old value comes back.
- A thread that is waiting in place further down the host stack is not picked by `selectReady()` until the
  waits above it have finished, because its frame is underneath them. Two hand-written functions in two threads
  that each wait for the other would hang here (the real PS2 would not). It prints one warning
  ("... waits behind a hand-written function ..."). I don't know of any case in this game where this happens.
- If the thread ends while waiting (ExitThread, TerminateThread, DeleteThread), or the game stops, `waitInPlace`
  throws and the hand-written frame unwinds with the rest, as recompiled frames do.
- The `g_ps2xNoYield` +1/-1 in `call()` and in the checker is now a scope guard. Before this, a switch that
  unwound through it left checkpoints off for good, a latent bug.
- The checker: if the recompiled version waits or switches threads while it is being checked, it has run for
  real. The checker says so, stops checking that function, and lets the game carry on.
- `GuestThread::invocations` is now a `std::deque` (it was a `std::vector`), so the context a hand-written function
  holds stays put when callbacks are pushed on top of it.

## Rule for decomp threads from now on

Any function may be hand-written, and any of its callees may wait or switch threads, including calls through
pointers (`jalr`) and vtables. Still kept recompiled: functions that contain a `syscall` instruction themselves
(155 in the game, the libkernel stubs and a few others). Their syscall could wait inside the hand-written frame
itself, where nothing catches it. `test/callable_survey.py` lists what is left, per thread range.

The kit (decomp-test/kit600 and the others) fakes every call, so nothing changes in how functions are tested.

## Tested

- Cloud: three new PS2Recomp kernel tests (`ps2xTest`, "decomp 0003: ..."), and all pass. In them, a hand-written
  function's callee waits on a semaphore while a lower-priority thread signals it; runs an RPC-style callback
  invocation; and exits the thread. The tests check the trace order, the returned v0, and that `g_ps2xNoYield` is
  back to 1 inside and 0 afterwards.
- The full ps2xTest suite: 447 of 449 pass. The same 2 tests fail without 0003 (a VU comment-format recompiler
  test and MulMatrix), so 0003 didn't cause them.
- `ps2x_decomp.cpp` compiles against the patched headers. The test uses a copy of the `call()` loop, not the file
  itself.
- **Not run in the game yet** (the PC is off). The first PC build with 0003 should play past the title screen and
  into the game once with `checks` on, and look for "waits behind" or "didn't come back" lines in the log.

---

<!-- was third-retest-1118.md -->
# Third decomp thread: re-test with the game's data loaded (2026-11-18)

The decomp-c test kit used to leave RAM outside the test window as zeros, so functions reading the game's constant
tables (floats, lookup tables, strings) were tested against 0. The kit's harness.cpp now loads the ELF's PT_LOAD
segments (code and data, .bss zeroed) into RAM before testing; cases still overwrite the window and their regions.
It also takes FROM=addr and SKIP=decimal,list, to resume long runs.

All 766 functions of batches 0400-0467 (kit decomp-c) were run again with it: 763 matched straight away. Fixed:

| Function | Batch | Problem | Fix |
|---|---|---|---|
| 0x1B24A0 PickTrack_1B24A0 | 0412 | a junk callee argument pointing into the stack hashed the prologue's register saves, which the hand-written code did not write | Frame + prologue saves |
| 0x1C5630 LoadSlots_1C5630 | 0415 | same | Frame + prologue saves |
| 0x1EC260 CloneNode_1EC260 | 0416 | test input only: random child pointers reached real data and recursed without end | the case now builds leaf children |

Batches 0412, 0415 and 0416 then passed run_kits.sh (ALL MATCH). Cloud only: not built on the PC or run in the game.


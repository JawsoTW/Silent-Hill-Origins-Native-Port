# Entries that are not functions

Made by the decomp cleanup thread (patch block 1700) on 2026-11-19. The two function lists the test kits use, `funcs.json` (function starts from jal targets) and `decomp-test/funcs2.json` (the finer split), also hold entries that are not functions. They are left in those two files, because the kits need the boundaries, but they are no longer counted or listed anywhere else: not in FUNCTIONS.md, not in REMAINING.md and not in the progress line (progress_fine.py / real_funcs.json).

- **426 dead delay-slot fragments.** The entry holds only (instruction, nop) pairs or nops: the delay-slot tail of the function just before it (its epilogue split off by the list maker). The function it belongs to is in the "belongs to" column; it is written in every case except where that says "(not written)".
- **213 fragments only.** Code with no jump or return: it runs on into the next entry, so it is part of a longer function, not one of its own.
- **2 not function starts.** 0x324394 is the body of SifInitRpc (0x324390), 0x328980 is the exception vector code that is copied into the kernel (second worker).

The 139 + 15 = 154 that REMAINING.md (sixth worker, 16:15) called "not work" are the ones of these that no written function was within 16 bytes of; the rest were already hidden by that 16-byte rule. All of them are listed here.

Also not counted before: the 151 kernel call stubs (0x320F00-0x321790 and 11 private copies). They are written now (batch 1700) and count as functions from now on; see notes/1700.md.

The same rows are in NOT_FUNCTIONS.csv.

| Address | Instructions | Kind | In list | Belongs to | First instructions |
|---|---:|---|---|---|---|
| 0x101828 | 22 | allpad | funcs2.json | 0x101820 DoNothing_101820 | `lw $v0, 0x4($v1) ; nop ; lw $v0, 0x4($v1)` |
| 0x101888 | 2 | allpad | funcs2.json | 0x101880 DoNothing_101880 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x101A18 | 2 | allpad | funcs2.json | 0x1019F0 ClearFields1C8To208 | `sw $v0, 0x1CC($a0) ; nop` |
| 0x102570 | 2 | allpad | funcs2.json | 0x102540 GetFloat4Of19C | `lwc1 $f0, 0xC($v0) ; nop` |
| 0x102E58 | 2 | allpad | funcs2.json | 0x102D98 NewPool_102D98 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x103478 | 2 | allpad | funcs2.json | 0x103448 GetRecord60Word28 | `lhu $v0, 0x48($v1) ; nop` |
| 0x1042C8 | 6 | allpad | funcs2.json | 0x104218 Construct_104218 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1063B0 | 2 | allpad | funcs2.json | 0x1062F0 ReleaseObjectData_1062F0 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x106818 | 2 | allpad | funcs2.json | 0x106760 FindEntry78ByName | `addiu $sp, $sp, 0x80 ; nop` |
| 0x107268 | 2 | allpad | funcs2.json | 0x107070 LoadModel_107070 | `addiu $sp, $sp, 0xA0 ; nop` |
| 0x1081E8 | 2 | allpad | funcs2.json | 0x107F58 UpdateBounds_107F58 | `sw $zero, 0x8($a0) ; nop` |
| 0x1086D0 | 3 | fragment | funcs2.json | 0x108670 InitLimits6B4238 | `sw $zero, 0x38($a0) ; nop ; addiu $sp, $sp, 0x10` |
| 0x10BB80 | 2 | allpad | funcs2.json | 0x10BB60 StaticDestructors_10BB60 | `addiu $sp, $sp, 0x100 ; nop` |
| 0x10E2A0 | 39 | fragment | funcs2.json | 0x10E278 ResetTransform18 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x10E6B0 | 3 | fragment | funcs2.json | 0x10E570 StartVoice_10E570 | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0x10` |
| 0x10E808 | 2 | allpad | funcs2.json | 0x10E760 SetVolumeAll_10E760 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x10E8D8 | 2 | allpad | funcs2.json | 0x10E880 FindEntryB20ByPair | `addiu $sp, $sp, 0x50 ; nop` |
| 0x10F278 | 2 | allpad | funcs2.json | 0x10F248 CallOnMain3_10F248 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x113A58 | 7 | fragment | funcs2.json | 0x113900 StaticInit_113900 | `lw $v0, 0x0($v1) ; nop ; nop` |
| 0x113AB0 | 2 | allpad | funcs2.json | 0x113A78 CreateSingleton_113A78 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x113F80 | 3 | fragment | funcs2.json | 0x113EB0 StepFade_113EB0 | `swc1 $f2, 0x8($a0) ; nop ; add.s $f0, $f0, $f2` |
| 0x114AB0 | 2 | allpad | funcs2.json | 0x114A68 New114AB8_114A68 | `swc1 $f2, 0x8($a0) ; nop` |
| 0x126D90 | 2 | allpad | funcs2.json | 0x126D00 Release_126D00 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1272D8 | 2 | allpad | funcs2.json | 0x127190 FindTargetInRange_127190 | `addiu $sp, $sp, 0xB0 ; nop` |
| 0x127630 | 2 | allpad | funcs2.json | 0x1272E0 AimAtPart_1272E0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1390E0 | 2 | allpad | funcs2.json | 0x139030 Spawn_139030 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x139260 | 2 | allpad | funcs2.json | 0x1391C0 LookupIndex_1391C0 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x13A1B8 | 2 | allpad | funcs2.json | 0x13A190 CallMemset_13A190 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x13B748 | 2 | allpad | funcs2.json | 0x13B6A8 Construct_13B6A8 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x13C150 | 5 | fragment | funcs2.json | 0x13C118 FileStatics_13C118 | `addiu $v0, $v0, 0x10 ; nop ; addiu $v0, $v0, 0x10` |
| 0x13C2F8 | 3 | fragment | funcs2.json | 0x13C2F0 DoNothing_13C2F0 | `addiu $sp, $sp, 0x50 ; nop ; swc1 $f1, 0x0($a3)` |
| 0x13F360 | 2 | allpad | funcs2.json | 0x13F230 FitBounds_13F230 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1467C8 | 2 | allpad | funcs2.json | 0x146780 Create_146780 | `swc1 $f13, 0x0($v1) ; nop` |
| 0x146938 | 2 | allpad | funcs2.json | 0x146880 UpdateAll_146880 | `sw $zero, 0x0($v0) ; nop` |
| 0x146A68 | 2 | allpad | funcs2.json | 0x1469C8 ResetAll_1469C8 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x146F78 | 2 | allpad | funcs2.json | 0x146F30 New146F80_146F30 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x14AD50 | 2 | allpad | funcs2.json | 0x14AD08 New14AD58_14AD08 | `lw $v0, 0x0($v1) ; nop` |
| 0x14EDE0 | 10 | allpad | funcs2.json | 0x14EDA0 FileStatics_14EDA0 | `sw $v0, 0x10($a0) ; nop ; swc1 $f0, 0x18($a0)` |
| 0x1500A8 | 2 | allpad | funcs2.json | 0x150018 FileStatics_150018 | `lw $v0, 0x0($v1) ; nop` |
| 0x1512A0 | 2 | allpad | funcs2.json | 0x151268 FileStatics_151268 | `lw $v0, 0x0($v1) ; nop` |
| 0x151538 | 3 | fragment | funcs2.json | 0x1514A8 HandleMessage_1514A8 | `addiu $sp, $sp, 0x20 ; nop ; addu $v0, $a0, $v0` |
| 0x153730 | 2 | allpad | funcs2.json | 0x1536E8 Create_1536E8 | `addiu $sp, $sp, 0x80 ; nop` |
| 0x153C28 | 2 | allpad | funcs2.json | 0x153B18 PlaceText_153B18 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x153E30 | 2 | allpad | funcs2.json | 0x153D20 EdgeSounds_153D20 | `swc1 $f12, 0x0($v0) ; nop` |
| 0x1586D0 | 2 | allpad | funcs2.json | 0x158698 CreateSingleton_158698 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x158F90 | 2 | allpad | funcs2.json | 0x158D90 DrawQuadBatches_158D90 | `sw $a0, 0x0($t0) ; nop` |
| 0x15CAD0 | 3 | fragment | funcs2.json | 0x15C818 FitBoundsToTrail | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x30` |
| 0x15D4B8 | 9 | fragment | funcs2.json | 0x15D470 New15D4E0_15D470 | `addiu $sp, $sp, 0x30 ; nop ; nop` |
| 0x15D6A8 | 6 | allpad | funcs2.json | 0x15D688 CallDoNothing_15D688 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x90` |
| 0x15E0B0 | 8 | allpad | funcs2.json | 0x15E068 New15E268_15E068 | `sw $zero, 0x50($a0) ; nop ; addiu $sp, $sp, 0x10` |
| 0x162AC8 | 2 | allpad | funcs2.json | 0x162928 StepDriftAndSparks | `addiu $sp, $sp, 0xF0 ; nop` |
| 0x164F20 | 2 | allpad | funcs2.json | 0x164EC0 FileStatics_164EC0 | `lw $v0, 0x0($v1) ; nop` |
| 0x1653C0 | 2 | allpad | funcs2.json | 0x165290 FindHookedPlugin_165290 | `daddu $v0, $zero, $zero ; nop` |
| 0x165AB0 | 2 | allpad | funcs2.json | 0x165928 GetMatrix_165928 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x168230 | 3 | fragment | funcs2.json | 0x1681E8 New168240_1681E8 | `swc1 $f12, 0x0($v0) ; nop ; swc1 $f12, 0x0($v0)` |
| 0x168A48 | 2 | allpad | funcs2.json | 0x1689F0 TotalFloat68 | `mov.s $f0, $f1 ; nop` |
| 0x168AF8 | 3 | fragment | funcs2.json | 0x168AD8 StaticDestructors_168AD8 | `sw $a0, 0x0($v0) ; nop ; lw $v0, 0x0($v1)` |
| 0x16A058 | 2 | allpad | funcs2.json | 0x169FB8 Stop_169FB8 | `addiu $sp, $sp, 0x70 ; nop` |
| 0x16FFE8 | 2 | allpad | funcs2.json | 0x16FFA0 New16FFF0_16FFA0 | `addiu $sp, $sp, 0x90 ; nop` |
| 0x170A70 | 2 | allpad | funcs2.json | 0x1709E8 InitIds_1709E8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x171AC8 | 3 | fragment | funcs2.json | 0x171A28 Destruct_171A28 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x50` |
| 0x178B98 | 2 | allpad | funcs2.json | 0x178B90 DoNothing_178B90 | `sw $a3, 0x74($a0) ; nop` |
| 0x178E50 | 2 | allpad | funcs2.json | 0x178E40 IncFieldBC | `sw $a1, 0x80($a0) ; nop` |
| 0x179550 | 2 | allpad | funcs2.json | 0x1794D0 RenderWithFog_1794D0 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x1795D8 | 3 | fragment | funcs2.json | 0x179558 RenderPass_179558 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x17AF68 | 2 | allpad | funcs2.json | 0x17AE08 StaticRefs_17AE08 | `lw $v0, 0x0($v1) ; nop` |
| 0x17B040 | 3 | fragment | funcs2.json | 0x17AFA8 ClearList_17AFA8 | `addiu $sp, $sp, 0x80 ; nop ; addiu $sp, $sp, 0x80` |
| 0x17B0A0 | 2 | allpad | funcs2.json | 0x17B050 ForEachNodeB4Float | `addiu $sp, $sp, 0x10 ; nop` |
| 0x17B140 | 5 | fragment | funcs2.json | 0x17B138 SetFieldC4_17B138 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x60` |
| 0x17B910 | 2 | allpad | funcs2.json | 0x17B8F0 CallAppendNodeB4_17B8F0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x17BB10 | 2 | allpad | funcs2.json | 0x17BAD0 FindThenApply_17BAD0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x17CD08 | 2 | allpad | funcs2.json | 0x17CCB0 ClearTable338760Once | `addiu $sp, $sp, 0x20 ; nop` |
| 0x17CE50 | 5 | fragment | funcs2.json | 0x17CD10 StaticRefs_17CD10 | `lw $v0, 0x0($v1) ; nop ; addiu $sp, $sp, 0x10` |
| 0x17CFB0 | 4 | allpad | funcs2.json | 0x17CEA8 DestroyMessageUser_17CEA8 | `daddu $v0, $zero, $zero ; nop ; nop` |
| 0x17D118 | 2 | allpad | funcs2.json | 0x17D0D0 New17D138_17D0D0 | `sw $a0, 0x0($v0) ; nop` |
| 0x17D130 | 2 | allpad | funcs2.json | 0x17D120 SetGlobal338850To1 | `lw $v0, 0x0($v1) ; nop` |
| 0x17F5E8 | 5 | fragment | funcs2.json | 0x17F5C0 CallGetFloat18_17F5C0 | `addiu $sp, $sp, 0x10 ; nop ; lw $v0, 0x0($v1)` |
| 0x17F610 | 2 | allpad | funcs2.json | 0x17F600 Global338974_17F600 | `lw $v0, 0x0($v1) ; nop` |
| 0x17F720 | 2 | allpad | funcs2.json | 0x17F6F8 ForwardGlobal_17F6F8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x17F748 | 3 | fragment | funcs2.json | 0x17F728 Call1E48E0Ex_17F728 | `sw $a0, 0x0($v0) ; nop ; sw $a0, 0x0($v0)` |
| 0x180498 | 3 | fragment | funcs2.json | 0x180450 New17F8F0_180450 | `addiu $sp, $sp, 0x10 ; nop ; daddu $v0, $zero, $zero` |
| 0x1805C8 | 2 | allpad | funcs2.json | 0x180538 RemoveFromList3389E8 | `daddu $v0, $zero, $zero ; nop` |
| 0x180738 | 2 | allpad | funcs2.json | 0x180720 GetTable735080 | `lw $v0, 0x0($v0) ; nop` |
| 0x180BC8 | 13 | fragment | funcs2.json | 0x180B88 FileStatics_180B88 | `sltu $v0, $zero, $v0 ; nop ; addiu $sp, $sp, 0x10` |
| 0x180DA0 | 2 | allpad | funcs2.json | 0x180D50 InitOnce_180D50 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x182968 | 10 | allpad | funcs2.json | 0x182870 RestartMovieStream_182870 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x10` |
| 0x182E78 | 2 | allpad | funcs2.json | 0x182BB0 OpenStreamFile_182BB0 | `lw $v0, 0x4($v1) ; nop` |
| 0x185578 | 2 | allpad | funcs2.json | 0x185240 PumpStream_185240 | `addiu $sp, $sp, 0xB0 ; nop` |
| 0x185AF8 | 7 | fragment | funcs2.json | 0x185788 ReplaceString_185788 | `lw $v0, 0x0($v1) ; nop ; addiu $sp, $sp, 0x10` |
| 0x185BD0 | 3 | fragment | funcs2.json | 0x185B98 DeleteObject_185B98 | `daddu $v0, $zero, $zero ; nop ; daddu $v0, $zero, $zero` |
| 0x187400 | 3 | fragment | funcs2.json | 0x1873C8 CreateSingleton_1873C8 | `addiu $sp, $sp, 0x20 ; nop ; lw $v0, 0x0($v1)` |
| 0x18B830 | 7 | fragment | funcs2.json | 0x18B7A0 FindByName2C | `addiu $sp, $sp, 0x70 ; nop ; addiu $sp, $sp, 0x50` |
| 0x190228 | 2 | allpad | funcs2.json | 0x1901F0 CreateSingleton_1901F0 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1902A8 | 3 | fragment | funcs2.json | 0x190260 Reset_190260 | `daddu $v0, $a2, $zero ; nop ; addiu $sp, $sp, 0x60` |
| 0x190438 | 2 | allpad | funcs2.json | 0x1903E8 FindAndUse_1903E8 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x190FA8 | 13 | fragment | funcs2.json | 0x190F28 SumScaled1F8088 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x191078 | 2 | allpad | funcs2.json | 0x190FE0 SyncName_190FE0 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x191238 | 7 | fragment | funcs2.json | 0x1911B0 SetTarget1B88 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x194450 | 2 | allpad | funcs2.json | 0x194410 ClearPendingFlags_194410 | `swc1 $f0, 0x0($a1) ; nop` |
| 0x196A78 | 2 | allpad | funcs2.json | 0x1969E8 SetupFromKey_1969E8 | `sw $zero, 0x1C($a0) ; nop` |
| 0x196E48 | 5 | fragment | funcs2.json | 0x196D70 FindNthMatch_196D70 | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0x130` |
| 0x1970F8 | 2 | allpad | funcs2.json | 0x196F48 MovingSpheresMeet | `daddu $v0, $a0, $zero ; nop` |
| 0x197A88 | 2 | allpad | funcs2.json | 0x197A10 PathMatchesC | `addiu $sp, $sp, 0x50 ; nop` |
| 0x198A50 | 2 | allpad | funcs2.json | 0x198198 CreatePuzzleBoxes_198198 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x198B58 | 2 | allpad | funcs2.json | 0x198B00 CallSetFloat4CThenSetTreeFloat50_198B00 | `daddu $v0, $zero, $zero ; nop` |
| 0x199180 | 2 | allpad | funcs2.json | 0x199028 Remove_199028 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x1992C0 | 3 | fragment | funcs2.json | 0x199288 CreateSingleton_199288 | `addiu $sp, $sp, 0x1000 ; nop ; sw $v0, 0x5B4($a0)` |
| 0x199650 | 5 | fragment | funcs2.json | 0x1995E8 Add_1995E8 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x30` |
| 0x199688 | 2 | allpad | funcs2.json | 0x199668 Call199028_199668 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x199748 | 6 | allpad | funcs2.json | 0x199710 ReleaseAndClearC_199710 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x19AD98 | 2 | allpad | funcs2.json | 0x19AD08 HandleMessage_19AD08 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x19D130 | 2 | allpad | funcs2.json | 0x19CD28 ReadPluginChunks_19CD28 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x19F0C8 | 2 | allpad | funcs2.json | 0x19F0B8 Global339084_19F0B8 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x19FEA0 | 5 | fragment | funcs2.json | 0x19FD90 Destruct_19FD90 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x90` |
| 0x1A0338 | 2 | allpad | funcs2.json | 0x1A0278 MarkInRange_1A0278 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1A4758 | 2 | allpad | funcs2.json | 0x1A4720 VarArgsNoop_1A4720 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1A47A8 | 2 | allpad | funcs2.json | 0x1A4770 CreateGlobal_1A4770 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1A4C70 | 2 | allpad | funcs2.json | 0x1A4BA0 Choose_1A4BA0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1A4F60 | 2 | allpad | funcs2.json | 0x1A4F58 ReturnZero_1A4F58 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x1A5208 | 2 | allpad | funcs2.json | 0x1A51B8 Create_1A51B8 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1A5498 | 2 | allpad | funcs2.json | 0x1A5470 PopFront_1A5470 | `daddu $v0, $zero, $zero ; nop` |
| 0x1A54B0 | 2 | allpad | funcs2.json | 0x1A54A0 PushFront_1A54A0 | `addiu $sp, $sp, 0x80 ; nop` |
| 0x1A57B8 | 2 | allpad | funcs2.json | 0x1A5758 Compare_1A5758 | `sw $zero, 0x8($a0) ; nop` |
| 0x1A58C0 | 5 | fragment | funcs2.json | 0x1A5828 Project_1A5828 | `add.s $f0, $f12, $f2 ; nop ; sw $zero, 0x10($a0)` |
| 0x1A70E8 | 2 | allpad | funcs2.json | 0x1A70B8 DeletingDtor_69B588_1A70B8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1A7FE8 | 2 | allpad | funcs2.json | 0x1A7FB8 Reset_1A7FB8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1A87B0 | 10 | allpad | funcs2.json | 0x1A8708 InitCursor_1A8708 | `sltu $v0, $zero, $v0 ; nop ; sh $v1, 0x0($a2)` |
| 0x1A8A78 | 2 | allpad | funcs2.json | 0x1A8A58 GlobalDtors_1A8A58 | `addiu $sp, $sp, 0x90 ; nop` |
| 0x1A8BF0 | 3 | fragment | funcs2.json | 0x1A8BE0 CopyHeadToNext_1A8BE0 | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0x90` |
| 0x1A9040 | 2 | allpad | funcs2.json | 0x1A9010 DeletingDtor_69B490_1A9010 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1A9408 | 2 | allpad | funcs2.json | 0x1A9368 SumParts_1A9368 | `sw $v1, 0x20($a0) ; nop` |
| 0x1AAA58 | 6 | allpad | funcs2.json | 0x1AAA38 CallFreeAllNodes_1AAA38 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1AAB00 | 5 | fragment | funcs2.json | 0x1AAA70 SetPlaneAt_1AAA70 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1AB090 | 2 | allpad | funcs2.json | 0x1AAFD0 Flush_1AAFD0 | `sltu $v0, $zero, $v0 ; nop` |
| 0x1AB900 | 2 | allpad | funcs2.json | 0x1AB8E8 Clear3_1AB8E8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1ABFB8 | 3 | fragment | funcs2.json | 0x1ABCA8 NearestOnPath_1ABCA8 | `addiu $sp, $sp, 0xF0 ; nop ; addiu $sp, $sp, 0x90` |
| 0x1AC370 | 5 | fragment | funcs2.json | 0x1AC208 NearestOnPath_1AC208 | `sw $zero, 0x1000($a0) ; nop ; addiu $sp, $sp, 0x20` |
| 0x1ACE38 | 7 | fragment | funcs2.json | 0x1ACD10 PickAt_1ACD10 | `addiu $sp, $sp, 0x130 ; nop ; sw $zero, 0x20($a0)` |
| 0x1AE128 | 5 | fragment | funcs2.json | 0x1AE070 Destroy_1AE070 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1AE3D8 | 3 | fragment | funcs2.json | 0x1AE310 AddEntry_1AE310 | `addiu $sp, $sp, 0x10 ; nop ; sw $a3, 0x8C($a0)` |
| 0x1AE3F8 | 7 | fragment | funcs2.json | 0x1AE3F0 SetFloat18 | `addiu $sp, $sp, 0x20 ; nop ; nop` |
| 0x1AED78 | 2 | allpad | funcs2.json | 0x1AED70 Set24_1AED70 | `daddu $v0, $zero, $zero ; nop` |
| 0x1B22C8 | 7 | fragment | funcs2.json | 0x1B1E60 DrawCursorIcon_1B1E60 | `lw $v0, 0x0($v1) ; nop ; addiu $sp, $sp, 0x10` |
| 0x1B2388 | 5 | fragment | funcs2.json | 0x1B2350 CreateGlobal_1B2350 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1B29B8 | 3 | fragment | funcs2.json | 0x1B2980 Call1EFD78With5 | `addiu $sp, $sp, 0x20 ; nop ; daddu $v0, $a1, $zero` |
| 0x1B2AB0 | 2 | allpad | funcs2.json | 0x1B2A98 ResetScale230 | `swc1 $f0, 0x230($a0) ; nop` |
| 0x1B42B8 | 2 | allpad | funcs2.json | 0x1B4198 FadeColor_1B4198 | `swc1 $f12, 0x0($a0) ; nop` |
| 0x1B44C8 | 2 | allpad | funcs2.json | 0x1B4480 FindTexture_1B4480 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1C1668 | 2 | allpad | funcs2.json | 0x1C1608 MoveY_1C1608 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1CB160 | 2 | allpad | funcs2.json | 0x1CB028 DrawQuadMenu_1CB028 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1D2110 | 2 | allpad | funcs2.json | 0x1D2018 HandleSaveMenuEvent_1D2018 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x1D2D20 | 2 | allpad | funcs2.json | 0x1D2D10 SetFlag_339B60 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1D2DC8 | 2 | allpad | funcs2.json | 0x1D2DB8 GetWord_339B64 | `sw $a1, 0x0($v1) ; nop` |
| 0x1D2DF0 | 5 | fragment | funcs2.json | 0x1D2DD0 GetPair_339B68 | `lw $v0, 0x0($v1) ; nop ; lw $v0, 0x0($v1)` |
| 0x1D2F28 | 2 | allpad | funcs2.json | 0x1D2EB0 Release339B5C | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1D2FE0 | 5 | fragment | funcs2.json | 0x1D2F80 Start339B5CSlot28 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1D30E8 | 2 | allpad | funcs2.json | 0x1D3098 StartState13_339B5C | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1D3370 | 3 | fragment | funcs2.json | 0x1D3308 SendPending6F86C8Then1D2600 | `addiu $sp, $sp, 0x20 ; nop ; daddu $v0, $a3, $zero` |
| 0x1D6220 | 2 | allpad | funcs2.json | 0x1D6180 AddRecord98 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1D63F0 | 2 | allpad | funcs2.json | 0x1D6368 ClearSlots98 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1D65E0 | 2 | allpad | funcs2.json | 0x1D65D8 Field28Address_1D65D8 | `addiu $v0, $zero, 0x1 ; nop` |
| 0x1D6608 | 2 | allpad | funcs2.json | 0x1D65F8 GetWord_6F883C | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1D7548 | 2 | allpad | funcs2.json | 0x1D73E8 SetFlags_1D73E8 | `lw $v0, 0x0($v1) ; nop` |
| 0x1D7680 | 2 | allpad | funcs2.json | 0x1D7648 Register706And707 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1D76D8 | 2 | allpad | funcs2.json | 0x1D76B8 Call1D73E8Off | `addiu $sp, $sp, 0x50 ; nop` |
| 0x1D7F68 | 2 | allpad | funcs2.json | 0x1D7E98 ShowGroup6F88F0 | `sw $v0, 0x0($v1) ; nop` |
| 0x1D8278 | 6 | allpad | funcs2.json | 0x1D8240 StartupCalls1D8240 | `addiu $sp, $sp, 0x150 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1D8770 | 2 | allpad | funcs2.json | 0x1D8738 Push_6F89C8 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1D8A08 | 2 | allpad | funcs2.json | 0x1D89A0 Check2278F8Table6A19E0 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1D8BB0 | 2 | allpad | funcs2.json | 0x1D8A10 LoadStage_1D8A10 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1D8F68 | 2 | allpad | funcs2.json | 0x1D8EF8 StartTickTimer_1D8EF8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1D9018 | 7 | fragment | funcs2.json | 0x1D8F70 ReadTicks_1D8F70 | `mov.s $f0, $f13 ; nop ; mov.s $f0, $f13` |
| 0x1D93D0 | 2 | allpad | funcs2.json | 0x1D9358 OpenDevice_7310D0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1D9440 | 2 | allpad | funcs2.json | 0x1D93D8 Enter339DD0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1D9938 | 2 | allpad | funcs2.json | 0x1D9928 Addr_339DD8 | `addiu $sp, $sp, 0x70 ; nop` |
| 0x1D9F80 | 2 | allpad | funcs2.json | 0x1D9DB0 LoadNamedAsset_1D9DB0 | `addiu $sp, $sp, 0x70 ; nop` |
| 0x1DA270 | 2 | allpad | funcs2.json | 0x1DA228 Dtor6A1B38FreeBlock | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1DA6B0 | 4 | allpad | funcs2.json | 0x1DA5B8 Bilinear64_33A640 | `addiu $sp, $sp, 0x30 ; nop ; nop` |
| 0x1DA890 | 3 | fragment | funcs2.json | 0x1DA868 SetFlag4At2 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x40` |
| 0x1DB860 | 5 | fragment | funcs2.json | 0x1DB638 ApplyAnimation_1DB638 | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x50` |
| 0x1DB8D0 | 8 | allpad | funcs2.json | 0x1DB878 Call255168With1DBF78 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1DD798 | 2 | allpad | funcs2.json | 0x1DD788 Return8_1DD788 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1DDCD0 | 2 | allpad | funcs2.json | 0x1DDCA0 Call2EE858With33E690 | `addiu $sp, $sp, 0x90 ; nop` |
| 0x1DE3C8 | 5 | fragment | funcs2.json | 0x1DE368 Attach24A160With1DE650 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x40` |
| 0x1DE448 | 2 | allpad | funcs2.json | 0x1DE3E0 ForEachSetTime_1DE3E0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1DE4A8 | 12 | allpad | funcs2.json | 0x1DE450 ForEach_1DE450 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x40` |
| 0x1DE6C8 | 6 | allpad | funcs2.json | 0x1DE690 Call255168With1DE650 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1DF660 | 11 | fragment | funcs2.json | 0x1DEDE0 AimFrame_1DEDE0 | `addiu $sp, $sp, 0x10 ; nop ; lw $v0, 0x0($a0)` |
| 0x1DFA08 | 3 | fragment | funcs2.json | 0x1DF9B0 MarkSlot33E6C8Tree | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x50` |
| 0x1E0430 | 2 | allpad | funcs2.json | 0x1E02A8 GetMatrices_1E02A8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1E0480 | 5 | fragment | funcs2.json | 0x1E0468 Field8At_33E6D4 | `sw $a1, 0x0($a0) ; nop ; sw $v0, 0x4($a0)` |
| 0x1E0530 | 10 | allpad | funcs2.json | 0x1E0498 RegisterPluginA01 | `srl $v0, $v0, 31 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1E0D68 | 2 | allpad | funcs2.json | 0x1E0B18 ReadKeyBlock | `addiu $sp, $sp, 0xC80 ; nop` |
| 0x1E11D8 | 2 | allpad | funcs2.json | 0x1E0D70 DecodeQuatKeys | `addiu $sp, $sp, 0x1140 ; nop` |
| 0x1E2AB8 | 4 | allpad | funcs2.json | 0x1E2A40 ChunkHeaderSize | `lw $v0, 0x0($v1) ; nop ; nop` |
| 0x1E3870 | 3 | fragment | funcs2.json | 0x1E3788 ReadMeshKeyAt | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x50` |
| 0x1E3A38 | 2 | allpad | funcs2.json | 0x1E3880 ReadTable_1E3880 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1E4770 | 2 | allpad | funcs2.json | 0x1E45A8 SetupTextureDraw_1E45A8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1E4920 | 2 | allpad | funcs2.json | 0x1E4918 Nothing_1E4918 | `swc1 $f12, 0x0($a0) ; nop` |
| 0x1E5F88 | 3 | fragment | funcs2.json | 0x1E5E00 InitGlow_1E5E00 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1E61E0 | 2 | allpad | funcs2.json | 0x1E61C8 SetTriple_1E61C8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1E7CB0 | 2 | allpad | funcs2.json | 0x1E7CA0 SetPair_1E7CA0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1E9D88 | 2 | allpad | funcs2.json | 0x1E9C68 SetupMotion_1EC080 | `addiu $sp, $sp, 0xE0 ; nop` |
| 0x1EC018 | 2 | allpad | funcs2.json | 0x1EBFC8 TreeClearAll50 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1EC370 | 2 | allpad | funcs2.json | 0x1EC260 CloneNode_1EC260 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1EC658 | 3 | fragment | funcs2.json | 0x1EC5C0 KindRecord_1EC5C0 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1EC6A0 | 5 | fragment | funcs2.json | 0x1EC668 SetFlag10AndRestart | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1EC6F0 | 2 | allpad | funcs2.json | 0x1EC6B8 SetFlag10AndRestart_2 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1ECB88 | 2 | allpad | funcs2.json | 0x1ECA40 ReserveStreamBlocks | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1ECC38 | 2 | allpad | funcs2.json | 0x1ECB90 InitBlockPool33E7A8 | `sw $v0, 0x0($a1) ; nop` |
| 0x1ECFE0 | 2 | allpad | funcs2.json | 0x1ECE68 LoadEffectSet_1ECE68 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1ED4F0 | 5 | fragment | funcs2.json | 0x1ED478 UpdateTree_1ED478 | `daddu $v0, $zero, $zero ; nop ; addiu $sp, $sp, 0x20` |
| 0x1EF898 | 2 | allpad | funcs2.json | 0x1EF500 DrawFadeQuad | `lw $v0, 0x0($v1) ; nop` |
| 0x1EFE90 | 2 | allpad | funcs2.json | 0x1EFD78 CloseWindow_1EFD78 | `andi $v0, $v0, 0xFF ; nop` |
| 0x1F0BC8 | 2 | allpad | funcs2.json | 0x1F0B90 HandlerCall1F0158_1F0B90 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1F1070 | 2 | allpad | funcs2.json | 0x1F0F90 Destroy33E950 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1F1348 | 2 | allpad | funcs2.json | 0x1F11D8 ClipSegment_1F11D8 | `daddu $v0, $zero, $zero ; nop` |
| 0x1F1C88 | 3 | fragment | funcs2.json | 0x1F1A90 SplitByPlane_1F1A90 | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0xE0` |
| 0x1F2270 | 3 | fragment | funcs2.json | 0x1F1C98 CutByPlane | `sw $a0, 0x2720($a1) ; nop ; sw $a0, 0x271C($a1)` |
| 0x1F3548 | 5 | fragment | funcs2.json | 0x1F3310 LoadDebugConfig | `addiu $sp, $sp, 0x460 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1F3590 | 3 | fragment | funcs2.json | 0x1F3580 GetWord_33EAC4 | `sw $a0, 0x0($v0) ; nop ; lw $v0, 0x0($v1)` |
| 0x1F36B0 | 2 | allpad | funcs2.json | 0x1F3648 HashNameNoCase_1F36B8 | `lw $v0, 0x4($a0) ; nop` |
| 0x1F3740 | 3 | fragment | funcs2.json | 0x1F36B8 LookupName33EABC | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x1F3BB0 | 5 | fragment | funcs2.json | 0x1F39E0 DrawNodeTree | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0xF90` |
| 0x1F3F80 | 7 | fragment | funcs2.json | 0x1F3BC8 HandleMenuInput_1F3BC8 | `sltu $v0, $zero, $v0 ; nop ; lw $v0, 0x0($v1)` |
| 0x1F4050 | 2 | allpad | funcs2.json | 0x1F3FA0 FindNodeByName | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1F4160 | 6 | allpad | funcs2.json | 0x1F4058 StartScene_1F4058 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x1F48C8 | 2 | allpad | funcs2.json | 0x1F46D8 LoadNode_1F46D8 | `lw $v0, 0x0($v1) ; nop` |
| 0x1F4BB0 | 2 | allpad | funcs2.json | 0x1F4B88 Call1F5080Mode0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1F4D98 | 2 | allpad | funcs2.json | 0x1F4D70 Call1F5340Kind3 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1F4DC8 | 2 | allpad | funcs2.json | 0x1F4DA0 Call1F5340Kind5 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1F5518 | 2 | allpad | funcs2.json | 0x1F54A0 GetValue7Or1D7F70 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1F5680 | 2 | allpad | funcs2.json | 0x1F55D8 LoadChunkIfValid | `addiu $sp, $sp, 0x70 ; nop` |
| 0x1F8058 | 11 | fragment | funcs2.json | 0x1F7FC8 UnpackFloat | `daddu $v0, $a2, $zero ; nop ; addiu $sp, $sp, 0x60` |
| 0x1FC258 | 2 | allpad | funcs2.json | 0x1FC1D8 RegisterChunkReaders | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1FC468 | 2 | allpad | funcs2.json | 0x1FC3C8 DuplicateChunks | `addiu $sp, $sp, 0xB0 ; nop` |
| 0x1FC628 | 5 | fragment | funcs2.json | 0x1FC620 SetWord8_1FC620 | `addiu $sp, $sp, 0x30 ; nop ; sw $zero, 0x8($a2)` |
| 0x1FC6E8 | 2 | allpad | funcs2.json | 0x1FC640 FindTag40000000 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1FC838 | 2 | allpad | funcs2.json | 0x1FC738 ReadTaggedChunk_1FC738 | `addiu $v0, $zero, 0x18 ; nop` |
| 0x1FC898 | 2 | allpad | funcs2.json | 0x1FC840 Release1FF460And2042F0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1FC9A0 | 2 | allpad | funcs2.json | 0x1FC8A0 AddTextureByName_1FC8A0 | `andi $v0, $a0, 0x7F ; nop` |
| 0x1FCC90 | 2 | allpad | funcs2.json | 0x1FCBC8 GetStatic_701A58 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x1FD880 | 2 | allpad | funcs2.json | 0x1FD730 DestroyNamedSet_1FD730 | `addiu $sp, $sp, 0x70 ; nop` |
| 0x1FDE90 | 2 | allpad | funcs2.json | 0x1FDE68 SetVtable6A34E0AndCall1FC470 | `addiu $sp, $sp, 0x220 ; nop` |
| 0x1FDFB8 | 2 | allpad | funcs2.json | 0x1FDE98 CreateFromDef_1FDE98 | `sltu $v0, $zero, $v0 ; nop` |
| 0x1FE230 | 2 | allpad | funcs2.json | 0x1FE1A8 NewNodeAndInsert | `addiu $sp, $sp, 0x30 ; nop` |
| 0x1FE420 | 2 | allpad | funcs2.json | 0x1FE338 FindInChunks | `addiu $sp, $sp, 0x80 ; nop` |
| 0x1FE540 | 2 | allpad | funcs2.json | 0x1FE428 FindNamedChunk_1FE428 | `addiu $sp, $sp, 0x70 ; nop` |
| 0x1FE658 | 6 | allpad | funcs2.json | 0x1FE5A0 SetMatrixAndUpdate | `sw $v1, 0x0($a0) ; nop ; addiu $sp, $sp, 0x10` |
| 0x1FEF78 | 7 | fragment | funcs2.json | 0x1FEE80 StaticInit_701A70 | `daddu $v0, $a0, $zero ; nop ; addiu $sp, $sp, 0x10` |
| 0x1FF090 | 2 | allpad | funcs2.json | 0x1FEFF8 RegisterDeleteMessages | `addiu $sp, $sp, 0x10 ; nop` |
| 0x1FF290 | 2 | allpad | funcs2.json | 0x1FF260 Call1FECD8IfNot701A70 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x1FF458 | 2 | allpad | funcs2.json | 0x1FF3D0 AssignRef1FECD8 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x1FF560 | 7 | fragment | funcs2.json | 0x1FF508 FreeUnflaggedNodes | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x40` |
| 0x1FF618 | 2 | allpad | funcs2.json | 0x1FF5C0 Alloc_5C0134 | `ori $v0, $v0, 0xFFFF ; nop` |
| 0x1FF6F8 | 2 | allpad | funcs2.json | 0x1FF6A0 AllocTracked | `ori $v0, $v0, 0xFFFF ; nop` |
| 0x1FFB48 | 2 | allpad | funcs2.json | 0x1FFAA0 RegisterReader7FF | `addiu $sp, $sp, 0x70 ; nop` |
| 0x2000A0 | 3 | fragment | funcs2.json | 0x1FFF48 InsertUnique_1FFF48 | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x70` |
| 0x200140 | 2 | allpad | funcs2.json | 0x2000B0 InitMapHeader | `addiu $sp, $sp, 0x30 ; nop` |
| 0x200248 | 3 | fragment | funcs2.json | 0x2001E8 ReadIntoTempBuffer | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x30` |
| 0x200F38 | 2 | allpad | funcs2.json | 0x200E38 CloneModel_200E38 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x201000 | 3 | fragment | funcs2.json | 0x200FB8 Find1FE338Then2D6DC0 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x201420 | 2 | allpad | funcs2.json | 0x2012A0 PurgeUnusedKeyObjects | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2015B8 | 3 | fragment | funcs2.json | 0x201428 OpenKeyedFile_201428 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x201818 | 2 | allpad | funcs2.json | 0x2017F8 Call2002C8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x201CA8 | 2 | allpad | funcs2.json | 0x201C60 Register70F715716 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x201F50 | 2 | allpad | funcs2.json | 0x201CB0 Realloc_201CB0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x201F78 | 5 | fragment | funcs2.json | 0x201F58 Call3151C8_201F58 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x2020E0 | 2 | allpad | funcs2.json | 0x2020B8 DeletingDtor_2020B8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x202120 | 7 | fragment | funcs2.json | 0x202118 ReturnZero_202118 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x50` |
| 0x202148 | 5 | fragment | funcs2.json | 0x202140 ReturnZero_202140 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x202560 | 3 | fragment | funcs2.json | 0x202490 OperatorNewArrayTagged_202490 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x203100 | 2 | allpad | funcs2.json | 0x202FE0 InitHeap_21BD90 | `addu $v0, $a2, $v0 ; nop` |
| 0x2048B8 | 2 | allpad | funcs2.json | 0x204868 ReplaceBuffer206D58 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x204968 | 2 | allpad | funcs2.json | 0x2048C0 AddHandler_6A3C80 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2052A0 | 2 | allpad | funcs2.json | 0x205110 OpenFile_205110 | `addiu $sp, $sp, 0x170 ; nop` |
| 0x2056B0 | 5 | fragment | funcs2.json | 0x2055D0 StaticInitDestroy_702D18 | `sltu $v0, $zero, $v0 ; nop ; lw $v0, 0xC($v1)` |
| 0x205848 | 9 | fragment | funcs2.json | 0x205740 DestroyStreamItem_205740 | `addiu $sp, $sp, 0x70 ; nop ; addiu $sp, $sp, 0x40` |
| 0x2058E8 | 3 | fragment | funcs2.json | 0x205870 FindItemByName | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x70` |
| 0x205D48 | 2 | allpad | funcs2.json | 0x205CE0 SetString_5C028C | `lw $v0, 0x0($v1) ; nop` |
| 0x205F60 | 2 | allpad | funcs2.json | 0x205ED0 FindFileId | `addiu $sp, $sp, 0x20 ; nop` |
| 0x206050 | 2 | allpad | funcs2.json | 0x206030 Call2052A8With1 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x206A50 | 2 | allpad | funcs2.json | 0x206A48 Nothing_206A48 | `addiu $v0, $v0, 0x0 ; nop` |
| 0x206C28 | 2 | allpad | funcs2.json | 0x206C00 CallHook7310D4_206C00 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x206E98 | 3 | fragment | funcs2.json | 0x206E68 TerminateThenHook731098 | `daddu $v0, $v1, $zero ; nop ; addiu $sp, $sp, 0x30` |
| 0x207078 | 2 | allpad | funcs2.json | 0x207038 FindWithCountOrRemember | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2075E0 | 3 | fragment | funcs2.json | 0x2074D0 FinishDecompress_2074D0 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2076F0 | 2 | allpad | funcs2.json | 0x2075F0 StepDecoder_2075F0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x207850 | 2 | allpad | funcs2.json | 0x2076F8 StartDecompress_2076F8 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x207960 | 2 | allpad | funcs2.json | 0x207858 WriteScanlines_207858 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x209AC8 | 2 | allpad | funcs2.json | 0x2097F8 GetInterestingAppn_2097F8 | `addiu $sp, $sp, 0xC0 ; nop` |
| 0x20A370 | 2 | allpad | funcs2.json | 0x20A1D8 ResyncToRestart_20A1D8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2142C0 | 2 | allpad | funcs2.json | 0x212848 Inflate_212848 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x214338 | 3 | fragment | funcs2.json | 0x2142C8 CloseHandle24 | `addiu $sp, $sp, 0x50 ; nop ; addiu $v0, $zero, -0x2` |
| 0x216E88 | 3 | fragment | funcs2.json | 0x216DC8 StaticInitDestroy_702D30 | `sw $v1, 0x298($a0) ; nop ; addiu $v0, $v0, 0x8` |
| 0x216F00 | 2 | allpad | funcs2.json | 0x216EC0 ForEachInList_702D34 | `sw $a0, 0x0($v0) ; nop` |
| 0x216F88 | 2 | allpad | funcs2.json | 0x216F28 CreateFirstIfEmpty_702D34 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x217290 | 7 | fragment | funcs2.json | 0x217190 DrawTextAt_217190 | `addiu $sp, $sp, 0x70 ; nop ; addiu $sp, $sp, 0x40` |
| 0x217508 | 2 | allpad | funcs2.json | 0x2174A8 Call2175B8Then215DD8 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2175E0 | 6 | allpad | funcs2.json | 0x2175B8 InitState25C | `swc1 $f0, 0x2C($a1) ; nop ; nop` |
| 0x217640 | 3 | fragment | funcs2.json | 0x2175F8 Set25C_216108 | `addiu $sp, $sp, 0x10 ; nop ; sw $v0, 0x0($a1)` |
| 0x2176A0 | 2 | allpad | funcs2.json | 0x217650 SetSlotRecord_702D34 | `sw $zero, 0x10($a1) ; nop` |
| 0x218740 | 2 | allpad | funcs2.json | 0x218558 QuerySegmentBsp_218558 | `addiu $sp, $sp, 0xA0 ; nop` |
| 0x2187F0 | 2 | allpad | funcs2.json | 0x218780 Dtor_218780 | `addu $v0, $v0, $v1 ; nop` |
| 0x219BA8 | 2 | allpad | funcs2.json | 0x219B28 GetPair2191A0 | `addiu $sp, $sp, 0x80 ; nop` |
| 0x2222A8 | 2 | allpad | funcs2.json | 0x221F50 Adler32_221F50 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x222730 | 2 | allpad | funcs2.json | 0x2222B0 Crc32_2222B0 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x222760 | 2 | allpad | funcs2.json | 0x222738 CallIfSecond2222B0 | `addiu $v0, $v0, 0x0 ; nop` |
| 0x222E90 | 3 | fragment | funcs2.json | 0x222E58 PrintTo5C0400 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x10` |
| 0x222EE0 | 3 | fragment | funcs2.json | 0x222EA0 FreeDataIfOwned | `ori $v0, $v0, 0x4 ; nop ; addiu $sp, $sp, 0xB0` |
| 0x223610 | 8 | allpad | funcs2.json | 0x2233D0 TextureStreamRead2233D0 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x30` |
| 0x223930 | 2 | allpad | funcs2.json | 0x223658 TexDictionaryStreamRead223658 | `addiu $sp, $sp, 0x70 ; nop` |
| 0x225208 | 2 | allpad | funcs2.json | 0x2251C0 PrintTo5C02D0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x225380 | 2 | allpad | funcs2.json | 0x225270 CreateObject225270 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x225888 | 2 | allpad | funcs2.json | 0x225840 Query225678TypeE | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2259C8 | 7 | fragment | funcs2.json | 0x225990 Query225678Type7 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x226138 | 2 | allpad | funcs2.json | 0x2260F0 Call225EF0WithParent | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2262A8 | 2 | allpad | funcs2.json | 0x226248 NewImageObject | `addiu $sp, $sp, 0x20 ; nop` |
| 0x226798 | 2 | allpad | funcs2.json | 0x226760 Destroy24BCD0And2264B8 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x227028 | 2 | allpad | funcs2.json | 0x226FD8 FreeBuffer14 | `addiu $sp, $sp, 0xC0 ; nop` |
| 0x227A98 | 2 | allpad | funcs2.json | 0x2278F8 RegisterNamedEntry2278F8 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x227E78 | 7 | fragment | funcs2.json | 0x227DF8 CopyImageKeepFlag | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x227FD0 | 2 | allpad | funcs2.json | 0x227E98 ImageGammaCorrect227E98 | `lwc1 $f0, 0x20C($v1) ; nop` |
| 0x2282A8 | 5 | fragment | funcs2.json | 0x228200 GetVideoModeInfo | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x10` |
| 0x22AA08 | 2 | allpad | funcs2.json | 0x22A9E8 SetModuleWord18_22A9E8 | `lw $v0, 0x18($v1) ; nop` |
| 0x22AA30 | 2 | allpad | funcs2.json | 0x22AA10 SetModuleWord14_22AA10 | `lw $v0, 0x14($v1) ; nop` |
| 0x22AAB8 | 3 | fragment | funcs2.json | 0x22AA98 GetModuleWord20_22AA98 | `lw $v0, 0x20($v1) ; nop ; addiu $sp, $sp, 0x20` |
| 0x22B230 | 5 | fragment | funcs2.json | 0x22B1E8 PrintTo5C0448 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x22B268 | 2 | allpad | funcs2.json | 0x22B248 SetModuleWord2C_22B248 | `lw $v0, 0x2C($v1) ; nop` |
| 0x22B290 | 2 | allpad | funcs2.json | 0x22B270 SetModuleWord30_22B270 | `lw $v0, 0x30($v1) ; nop` |
| 0x22BEE8 | 2 | allpad | funcs2.json | 0x22BE00 InsertTrieNode22BE00 | `sw $a0, -0x4000($gp) ; nop` |
| 0x22CA08 | 2 | allpad | funcs2.json | 0x22C990 CountTreeLeaves | `addiu $sp, $sp, 0x50 ; nop` |
| 0x22DCE0 | 2 | allpad | funcs2.json | 0x22DCD8 SetByteGp7BFC | `addiu $sp, $sp, 0x10 ; nop` |
| 0x22E5F0 | 2 | allpad | funcs2.json | 0x22E3E0 QueueDisplayList22E3E0 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2315E8 | 5 | fragment | funcs2.json | 0x2315D8 SetWord6B3564 | `sw $v1, -0x4000($gp) ; nop ; sw $a1, -0x4000($gp)` |
| 0x23A500 | 2 | allpad | funcs2.json | 0x23A4C8 InitOnce22FD98 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x23AAD8 | 2 | allpad | funcs2.json | 0x23AAD0 GetWordGp7B68 | `addiu $v0, $v0, 0x0 ; nop` |
| 0x242128 | 2 | allpad | funcs2.json | 0x241F40 BeginImageUpload241F40 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x247760 | 9 | fragment | funcs2.json | 0x2474E8 ResendTextureRegs2474E8 | `lw $v0, 0x18($v1) ; nop ; lw $v0, 0x1C($v1)` |
| 0x247828 | 9 | fragment | funcs2.json | 0x2477B0 RasterTexFlags | `sw $a2, 0x18($a0) ; nop ; sw $a2, 0x0($a1)` |
| 0x247F68 | 2 | allpad | funcs2.json | 0x247CF8 PacketUploadClut247CF8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x248408 | 6 | allpad | funcs2.json | 0x248250 RunPluginFunction248250 | `addiu $sp, $sp, 0x80 ; nop ; addiu $sp, $sp, 0x60` |
| 0x248B18 | 2 | allpad | funcs2.json | 0x248AB0 ReleaseScratchState248AB0 | `sw $a1, -0x4000($gp) ; nop` |
| 0x249010 | 9 | fragment | funcs2.json | 0x249008 GetWordGp7AE4 | `sh $a1, 0x2($v0) ; nop ; addiu $sp, $sp, 0x50` |
| 0x249690 | 3 | fragment | funcs2.json | 0x249518 HeapFreeBlock249518 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x10` |
| 0x249A28 | 5 | fragment | funcs2.json | 0x2498C8 GetRasterFormatInfo2498C8 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x50` |
| 0x24B0B0 | 2 | allpad | funcs2.json | 0x24AE78 MatrixInvertAffine24AE78 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x24BF88 | 2 | allpad | funcs2.json | 0x24BE90 MatrixTransform24BE90 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x24D030 | 2 | allpad | funcs2.json | 0x24CE90 ResourcesAllocateEntry24CE90 | `lw $v0, 0x0($v1) ; nop` |
| 0x24E240 | 2 | allpad | funcs2.json | 0x24E238 ReturnFirst_24E238 | `daddu $v0, $zero, $zero ; nop` |
| 0x24F098 | 6 | allpad | funcs2.json | 0x24F038 Release6B3F88 | `sw $a1, -0x4000($gp) ; nop ; addiu $sp, $sp, 0x30` |
| 0x24F7A0 | 3 | fragment | funcs2.json | 0x24F758 IsAbsolutePath | `addiu $sp, $sp, 0x20 ; nop ; sb $a1, 0x2($t9)` |
| 0x24F8D8 | 17 | fragment | funcs2.json | 0x24F7B0 ImageAlphaKind24F7B0 | `daddu $v0, $t4, $zero ; nop ; daddu $v0, $a0, $zero` |
| 0x24F990 | 3 | fragment | funcs2.json | 0x24F928 ResetGraphicsPaths24F928 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x70` |
| 0x250630 | 2 | allpad | funcs2.json | 0x250480 CreateSubTable250480 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2506A8 | 2 | allpad | funcs2.json | 0x2506A0 GetField8_2506A0 | `addiu $v0, $zero, 0x1 ; nop` |
| 0x2523C0 | 21 | fragment | funcs2.json | 0x252300 RunSectorHook | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x70` |
| 0x252908 | 3 | fragment | funcs2.json | 0x2526B0 SetupSectorBounds | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x40` |
| 0x252A10 | 6 | allpad | funcs2.json | 0x252998 ReleasePluginList561C | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0x70` |
| 0x252BA8 | 10 | allpad | funcs2.json | 0x252B70 TestPluginBit | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x90` |
| 0x253118 | 13 | fragment | funcs2.json | 0x253048 WorldSectorPluginAttach | `lw $v0, 0x0($a0) ; nop ; addiu $sp, $sp, 0x20` |
| 0x2534E0 | 3 | fragment | funcs2.json | 0x2534B8 HasData7C | `daddu $v0, $a3, $zero ; nop ; addiu $sp, $sp, 0xA0` |
| 0x253DC8 | 3 | fragment | funcs2.json | 0x253A30 StreamReadSplitNode | `addiu $sp, $sp, 0x100 ; nop ; addiu $sp, $sp, 0x90` |
| 0x254640 | 3 | fragment | funcs2.json | 0x2545C0 DestroyArrayItems | `daddu $v0, $zero, $zero ; nop ; addiu $sp, $sp, 0x70` |
| 0x254910 | 2 | allpad | funcs2.json | 0x2548E8 DestroyAtomicCallback | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2550C8 | 5 | fragment | funcs2.json | 0x255098 RpClumpGetNumAtomics | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2559C0 | 3 | fragment | funcs2.json | 0x255988 UnlinkPluginLink | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x90` |
| 0x255FB8 | 2 | allpad | funcs2.json | 0x255F90 Call24E248With5C11E0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2560D8 | 2 | allpad | funcs2.json | 0x2560B8 DecCount3FBC | `lw $v0, 0x10($v1) ; nop` |
| 0x2564B8 | 2 | allpad | funcs2.json | 0x256498 Call256250With1 | `addiu $sp, $sp, 0xB0 ; nop` |
| 0x256940 | 2 | allpad | funcs2.json | 0x256670 BuildGeometryMesh | `addiu $sp, $sp, 0x20 ; nop` |
| 0x257648 | 3 | fragment | funcs2.json | 0x257610 PrintTo5C1228 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x50` |
| 0x2577C8 | 2 | allpad | funcs2.json | 0x257658 StreamReadLight257658 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x257E80 | 2 | allpad | funcs2.json | 0x257E48 PrintTo5C1240 | `addiu $v0, $v0, 0x0 ; nop` |
| 0x2583B8 | 2 | allpad | funcs2.json | 0x258380 FindLastIndexOf | `addiu $sp, $sp, 0x40 ; nop` |
| 0x25B320 | 20 | allpad | funcs2.json | 0x25AD00 BuildTriStripMesh | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x30` |
| 0x25B390 | 7 | fragment | funcs2.json | 0x25B370 BuildTriStripMeshOnce | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x25B7A0 | 2 | allpad | funcs2.json | 0x25B778 CallCurrentWorldHandler68 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x25C1F0 | 2 | allpad | funcs2.json | 0x25C170 ForAllListItemsUntil | `addiu $sp, $sp, 0x160 ; nop` |
| 0x25CAB0 | 2 | allpad | funcs2.json | 0x25C808 WorldCreate25C808 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x25E568 | 3 | fragment | funcs2.json | 0x25E558 GetPluginWord25E558 | `addiu $sp, $sp, 0x70 ; nop ; addiu $sp, $sp, 0x70` |
| 0x25E7E8 | 3 | fragment | funcs2.json | 0x25E7D8 GetPluginWord25E7D8 | `addiu $sp, $sp, 0xB0 ; nop ; addiu $sp, $sp, 0xB0` |
| 0x25EC90 | 2 | allpad | funcs2.json | 0x25EC78 SetLowByte62_25EC78 | `srl $v0, $v0, 8 ; nop` |
| 0x25F270 | 3 | fragment | funcs2.json | 0x25F1C0 ResetGsState25F1C0 | `lw $v0, 0x20($v1) ; nop ; lw $v0, 0x44($v1)` |
| 0x25F3A0 | 2 | allpad | funcs2.json | 0x25F310 OffsetsToPointers25F310 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x25F818 | 2 | allpad | funcs2.json | 0x25F7A8 MorphDataSize | `addiu $sp, $sp, 0x40 ; nop` |
| 0x25FD78 | 2 | allpad | funcs2.json | 0x25FD40 Call261F38WithFloats50 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x263870 | 5 | fragment | funcs2.json | 0x2637E8 OpenEngineModule2637E8 | `lw $v0, 0x58($v1) ; nop ; lw $v0, 0x54($v1)` |
| 0x26CFA8 | 2 | allpad | funcs2.json | 0x26CE80 Atan2f26CE80 | `addiu $sp, $sp, 0x80 ; nop` |
| 0x26D5D0 | 3 | fragment | funcs2.json | 0x26D4B8 Sqrtf26D4B8 | `addiu $sp, $sp, 0x70 ; nop ; addiu $sp, $sp, 0x20` |
| 0x272658 | 2 | allpad | funcs2.json | 0x2723C0 KernelTanf | `addiu $sp, $sp, 0x80 ; nop` |
| 0x272ED0 | 2 | allpad | funcs2.json | 0x272EA0 Copysignf | `addiu $sp, $sp, 0x60 ; nop` |
| 0x2734E8 | 2 | allpad | funcs2.json | 0x2734D0 GetField10Int | `addiu $sp, $sp, 0x10 ; nop` |
| 0x273558 | 2 | allpad | funcs2.json | 0x2734F0 InitFileSystemState | `sw $a1, 0x2C($v1) ; nop` |
| 0x275150 | 2 | allpad | funcs2.json | 0x2750B0 SetNameCopy | `sw $a1, 0x48($a0) ; nop` |
| 0x275CB0 | 3 | fragment | funcs2.json | 0x275930 AnimInterpolatorAddTime | `addiu $sp, $sp, 0xA0 ; nop ; sw $a1, -0x3FF0($gp)` |
| 0x276228 | 3 | fragment | funcs2.json | 0x276200 FreeAndReturn1 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x30` |
| 0x276828 | 16 | allpad | funcs2.json | 0x276700 RegisterPlugin11D | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x276B48 | 9 | fragment | funcs2.json | 0x276B30 ClearPluginSlot_276B30 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0xC0` |
| 0x27D708 | 5 | fragment | funcs2.json | 0x27D6D8 RecordSize | `addiu $sp, $sp, 0x120 ; nop ; addiu $sp, $sp, 0x1F0` |
| 0x27DAF8 | 3 | fragment | funcs2.json | 0x27D720 RecordListsStreamRead | `addiu $sp, $sp, 0xA0 ; nop ; addiu $sp, $sp, 0x40` |
| 0x27DBA8 | 18 | allpad | funcs2.json | 0x27DB08 FreeEntryTable | `addiu $sp, $sp, 0x60 ; nop ; lw $v0, 0x0($a1)` |
| 0x27E168 | 5 | fragment | funcs2.json | 0x27DF50 PluginArray40StreamWrite | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0x150` |
| 0x27E420 | 2 | allpad | funcs2.json | 0x27E380 ClearPluginEntry | `addu $v0, $v0, $a1 ; nop` |
| 0x27F1B0 | 3 | fragment | funcs2.json | 0x27F108 GetOrCreatePluginArray | `daddu $v0, $zero, $zero ; nop ; lwc1 $f0, 0x4($v1)` |
| 0x280AB0 | 2 | allpad | funcs2.json | 0x280858 MatFXSetBumpMapTexture | `sw $a1, -0x3FE8($gp) ; nop` |
| 0x280B78 | 2 | allpad | funcs2.json | 0x280B18 InitPluginFlag77E0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x282DB0 | 2 | allpad | funcs2.json | 0x282CB8 RegisterPlugin116 | `sw $a1, -0x3FF4($gp) ; nop` |
| 0x282E88 | 2 | allpad | funcs2.json | 0x282E70 GetPluginSlot67E6E8 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x283C00 | 2 | allpad | funcs2.json | 0x283A78 StreamReadTextBlock283A78 | `addiu $sp, $sp, 0x90 ; nop` |
| 0x285DE8 | 3 | fragment | funcs2.json | 0x2859C0 SplineFindPosition | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0x70` |
| 0x286E50 | 3 | fragment | funcs2.json | 0x286D88 CountUsedPluginEntries_286D88 | `addu $v0, $v1, $v0 ; nop ; daddu $v0, $v1, $zero` |
| 0x286F58 | 7 | fragment | funcs2.json | 0x286E90 CountUsedPluginEntries_286E90 | `addu $v0, $v1, $v0 ; nop ; daddu $v0, $v1, $zero` |
| 0x287070 | 3 | fragment | funcs2.json | 0x286FA8 CountUsedPluginEntries_286FA8 | `addu $v0, $v1, $v0 ; nop ; daddu $v0, $v1, $zero` |
| 0x2870A8 | 2 | allpad | funcs2.json | 0x287090 GetArrayEntry_287090 | `lwc1 $f0, 0x0($a1) ; nop` |
| 0x2870C8 | 5 | fragment | funcs2.json | 0x2870B0 GetArrayEntry_2870B0 | `sw $a2, 0x0($a1) ; nop ; swc1 $f12, 0x0($a1)` |
| 0x287540 | 11 | fragment | funcs2.json | 0x287520 CallAtOffset286970 | `addiu $sp, $sp, 0xF0 ; nop ; addiu $sp, $sp, 0xB0` |
| 0x287808 | 3 | fragment | funcs2.json | 0x287680 UpdateViewMatrix287680 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x10` |
| 0x287848 | 2 | allpad | funcs2.json | 0x287818 TakePendingLevel | `lw $v0, 0x724($v1) ; nop` |
| 0x287940 | 3 | fragment | funcs2.json | 0x287920 GetCurrentLevelEntry | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2879F0 | 2 | allpad | funcs2.json | 0x287950 GetLevelScaleSquared | `addiu $sp, $sp, 0x10 ; nop` |
| 0x287C60 | 2 | allpad | funcs2.json | 0x2879F8 PathClose | `addiu $sp, $sp, 0xB0 ; nop` |
| 0x288A20 | 2 | allpad | funcs2.json | 0x2888C0 ReadObjectFromStream2888C0 | `sw $a1, -0x3FF4($gp) ; nop` |
| 0x288D28 | 9 | fragment | funcs2.json | 0x288CA8 ListStreamSize | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x50` |
| 0x289120 | 3 | fragment | funcs2.json | 0x288DA8 PathExtendBBox | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x50` |
| 0x2893B8 | 21 | fragment | funcs2.json | 0x289298 BuildShapeFromDesc | `addiu $sp, $sp, 0x20 ; nop ; sw $a1, -0x3FF4($gp)` |
| 0x289AB0 | 7 | fragment | funcs2.json | 0x289A20 DispatchByType289A20 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x50` |
| 0x28B640 | 2 | allpad | funcs2.json | 0x28AF48 ReadShapeEntries | `addiu $sp, $sp, 0x90 ; nop` |
| 0x28B690 | 3 | fragment | funcs2.json | 0x28B648 FindIndexOf | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x60` |
| 0x28B6A8 | 11 | fragment | funcs2.json | 0x28B6A0 GetFieldB4_28B6A0 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x30` |
| 0x28B768 | 2 | allpad | funcs2.json | 0x28B6D8 ForEachRecord110 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x28D298 | 5 | fragment | funcs2.json | 0x28D288 IncrementField04 | `addiu $sp, $sp, 0x70 ; nop ; addiu $sp, $sp, 0x30` |
| 0x28E848 | 3 | fragment | funcs2.json | 0x28E5B0 CreatePolygonFromPoints | `sw $a1, -0x3FEC($gp) ; nop ; sw $a1, -0x3FF4($gp)` |
| 0x28E998 | 3 | fragment | funcs2.json | 0x28E858 TriangulateShape | `addiu $sp, $sp, 0x20 ; nop ; sw $zero, 0x7E4($v0)` |
| 0x28EF60 | 2 | allpad | funcs2.json | 0x28ED88 MaterialFromStreamData | `sw $a1, -0x3FF4($gp) ; nop` |
| 0x28F368 | 2 | allpad | funcs2.json | 0x28F338 SizeWithChild68 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x28F420 | 2 | allpad | funcs2.json | 0x28F370 StreamReadObject70 | `addiu $sp, $sp, 0x1B0 ; nop` |
| 0x28FC00 | 17 | fragment | funcs2.json | 0x28FBD8 PassTo308990 | `addiu $sp, $sp, 0x160 ; nop ; addiu $sp, $sp, 0x50` |
| 0x28FD80 | 13 | fragment | funcs2.json | 0x28FC48 FindOrLoadNamed28FC48 | `sw $a1, -0x3FB4($gp) ; nop ; sw $a1, -0x3FAC($gp)` |
| 0x28FDD8 | 2 | allpad | funcs2.json | 0x28FDB8 CallVirtual138 | `swc1 $f12, 0xC($v0) ; nop` |
| 0x28FDF0 | 9 | fragment | funcs2.json | 0x28FDE0 TestFlag10Bit1 | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x60` |
| 0x2907F0 | 2 | allpad | funcs2.json | 0x2906C8 TextObjectSetText | `addiu $sp, $sp, 0x60 ; nop` |
| 0x290E08 | 5 | fragment | funcs2.json | 0x290CA8 WriteNamedEntry290CA8 | `addiu $sp, $sp, 0x40 ; nop ; lw $v0, 0x0($v1)` |
| 0x290E58 | 5 | fragment | funcs2.json | 0x290E20 Set0C0From28FC48 | `swc1 $f12, 0xBC($v0) ; nop ; addiu $sp, $sp, 0x30` |
| 0x292D18 | 2 | allpad | funcs2.json | 0x2917A8 BoxTriangleOverlap | `addiu $sp, $sp, 0x70 ; nop` |
| 0x293068 | 2 | allpad | funcs2.json | 0x292EA8 AccumulateTexelDensity | `addiu $sp, $sp, 0x60 ; nop` |
| 0x2939B8 | 2 | allpad | funcs2.json | 0x2938C0 PadInit | `addiu $sp, $sp, 0x40 ; nop` |
| 0x293F08 | 2 | allpad | funcs2.json | 0x293E90 PadGetState | `sb $v1, 0x0($a1) ; nop` |
| 0x294020 | 3 | fragment | funcs2.json | 0x293FC8 PortSlotStatus | `sb $v1, 0x0($a1) ; nop ; addiu $sp, $sp, 0xB0` |
| 0x2943C0 | 7 | fragment | funcs2.json | 0x2942E8 PadSetActDirect | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x294448 | 2 | allpad | funcs2.json | 0x2943E0 SifRequest12 | `addiu $sp, $sp, 0x80 ; nop` |
| 0x295C98 | 2 | allpad | funcs2.json | 0x295BB0 DmaSendGifPacket295BB0 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x296E80 | 2 | allpad | funcs2.json | 0x296DB0 SoundRpcSendValue | `addiu $sp, $sp, 0x10 ; nop` |
| 0x296F20 | 2 | allpad | funcs2.json | 0x296EF0 SifRpcRequest9 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2970E8 | 2 | allpad | funcs2.json | 0x296F60 IopTransfer296F60 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2972C8 | 2 | allpad | funcs2.json | 0x297258 DmaChannelStop297258 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x297610 | 2 | allpad | funcs2.json | 0x297438 DmaPutEnv297438 | `sw $a0, 0x0($v1) ; nop` |
| 0x2976F8 | 3 | fragment | funcs2.json | 0x297680 SetChannelBuffer | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x297740 | 2 | allpad | funcs2.json | 0x297708 QueryFlagOrCall297258 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2977E0 | 3 | fragment | funcs2.json | 0x297748 DmaChannelClearStr297748 | `andi $v0, $v0, 0x1 ; nop ; sqc2 $vf9, 0x0($a0)` |
| 0x297838 | 40 | allpad | funcs2.json | 0x2977F0 Vu0MulMatrixVectors | `sqc2 $vf6, 0x0($a0) ; nop ; nop` |
| 0x29E668 | 2 | allpad | funcs2.json | 0x29E550 IoPadn29E550 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2A2C40 | 2 | allpad | funcs2.json | 0x2A2B70 CloseStream | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2A9C60 | 2 | allpad | funcs2.json | 0x2A9C38 CallMethod04 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2A9C78 | 2 | allpad | funcs2.json | 0x2A9C70 SetHalf5A | `addiu $v0, $v0, 0x58 ; nop` |
| 0x2A9E78 | 2 | allpad | funcs2.json | 0x2A9DE8 SetTreeFloat50 | `sw $a1, 0x40($a0) ; nop` |
| 0x2AA238 | 2 | allpad | funcs2.json | 0x2AA1C8 InitTransform | `addiu $sp, $sp, 0xE0 ; nop` |
| 0x2AA348 | 2 | allpad | funcs2.json | 0x2AA240 GetExtentAlong | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2AB9F8 | 5 | fragment | funcs2.json | 0x2AB8C0 AddContactPoint | `addiu $sp, $sp, 0x160 ; nop ; addiu $sp, $sp, 0x30` |
| 0x2ABA30 | 2 | allpad | funcs2.json | 0x2ABA10 LoadAtGpOffset2ABA10 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2ABA58 | 13 | fragment | funcs2.json | 0x2ABA38 LoadAtGpOffset2ABA38 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x30` |
| 0x2AD820 | 2 | allpad | funcs2.json | 0x2AD690 InitMeshWork | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2AD938 | 2 | allpad | funcs2.json | 0x2AD8B0 TableAdd2AD8B0 | `addiu $sp, $sp, 0x60 ; nop` |
| 0x2AD998 | 2 | allpad | funcs2.json | 0x2AD940 TableRemove2AD940 | `daddu $v0, $zero, $zero ; nop` |
| 0x2ADF40 | 5 | fragment | funcs2.json | 0x2ADD58 SetJointInertia | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2AE0D8 | 2 | allpad | funcs2.json | 0x2AE0D0 Return1_2AE0D0 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2AE120 | 2 | allpad | funcs2.json | 0x2AE0E0 SetValueAndInverseC | `addiu $sp, $sp, 0x90 ; nop` |
| 0x2B2AA0 | 2 | allpad | funcs2.json | 0x2B2A38 CreateObject424 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2B2B08 | 5 | fragment | funcs2.json | 0x2B2AF8 SetFloat | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x30` |
| 0x2B2B60 | 2 | allpad | funcs2.json | 0x2B2B20 Call2D2BB0IfActive | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2B2C18 | 2 | allpad | funcs2.json | 0x2B2B68 UpdateWorldStep | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2B2C40 | 23 | fragment | funcs2.json | 0x2B2C20 SetPosition4C | `sw $a1, 0x44($v0) ; nop ; sw $a1, 0x8($v0)` |
| 0x2B3010 | 3 | fragment | funcs2.json | 0x2B3000 SetPair28 | `sw $a1, 0x0($v0) ; nop ; addiu $sp, $sp, 0x20` |
| 0x2B3670 | 2 | allpad | funcs2.json | 0x2B33C0 DiagonalizeSymmetric3_2B33C0 | `max.s $f0, $f10, $f0 ; nop` |
| 0x2B4028 | 2 | allpad | funcs2.json | 0x2B39B8 PolynomialRoots_2B39B8 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2B4158 | 3 | fragment | funcs2.json | 0x2B4030 ComputeMatrixAxes | `swc1 $f1, 0x8($a0) ; nop ; swc1 $f1, 0x8($a0)` |
| 0x2B4580 | 2 | allpad | funcs2.json | 0x2B4428 MergeSpheres | `swc1 $f1, 0xC($a0) ; nop` |
| 0x2B4828 | 2 | allpad | funcs2.json | 0x2B47D0 LargestAxis | `mov.s $f0, $f3 ; nop` |
| 0x2B4978 | 11 | fragment | funcs2.json | 0x2B48B8 PerpendicularVector | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x10` |
| 0x2B5C00 | 2 | allpad | funcs2.json | 0x2B53E8 ApplySolverImpulses_2B53E8 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2B7CC0 | 2 | allpad | funcs2.json | 0x2B7C48 BoundsAroundPoint | `swc1 $f12, 0x4014($v1) ; nop` |
| 0x2B8208 | 5 | fragment | funcs2.json | 0x2B81F0 Slot16At2B81F0 | `sh $a1, 0xC($a0) ; nop ; sh $a3, 0x2($v0)` |
| 0x2C2190 | 2 | allpad | funcs2.json | 0x2C1E10 SplitContact | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2C4990 | 7 | fragment | funcs2.json | 0x2C4938 MeshDataSize | `daddu $v0, $a0, $zero ; nop ; addiu $sp, $sp, 0x10` |
| 0x2D2688 | 3 | fragment | funcs2.json | 0x2D2588 ReleaseEffectData | `addiu $sp, $sp, 0x50 ; nop ; lw $v0, 0x10($v1)` |
| 0x2D44A0 | 2 | allpad | funcs2.json | 0x2D4498 ReturnTrue2D4498 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2D4A68 | 2 | allpad | funcs2.json | 0x2D4778 LoadVu0CollisionData | `addiu $sp, $sp, 0xC0 ; nop` |
| 0x2D4ED0 | 2 | allpad | funcs2.json | 0x2D4BE8 CopyPairToScratchpad | `addiu $sp, $sp, 0x70 ; nop` |
| 0x2D55D0 | 13 | fragment | funcs2.json | 0x2D5570 PoolSize2D5570 | `sltiu $v0, $v0, 0x1 ; nop ; daddu $v0, $t2, $zero` |
| 0x2D6980 | 2 | allpad | funcs2.json | 0x2D68E8 ReleaseModelSet | `daddu $v0, $v1, $zero ; nop` |
| 0x2D6FA8 | 2 | allpad | funcs2.json | 0x2D6F48 AddCounts2D6F48 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2D71A8 | 6 | allpad | funcs2.json | 0x2D70E8 LoadEffectFile | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x40` |
| 0x2D7D60 | 9 | fragment | funcs2.json | 0x2D7C88 ReleaseModelInstanceA | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2D8330 | 2 | allpad | funcs2.json | 0x2D80F8 ReadMeshBlock2D80F8 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2D8460 | 15 | fragment | funcs2.json | 0x2D8380 ReleaseModelDataA | `addiu $sp, $sp, 0x30 ; nop ; sh $a1, 0x8($v0)` |
| 0x2D8FE8 | 5 | fragment | funcs2.json | 0x2D8F10 ReleaseModelInstanceB | `addiu $sp, $sp, 0x20 ; nop ; sw $t1, 0x3C($t4)` |
| 0x2D9080 | 2 | allpad | funcs2.json | 0x2D9000 AddCounts2D9000 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2D9388 | 2 | allpad | funcs2.json | 0x2D9088 InitTransformSet | `addiu $sp, $sp, 0x60 ; nop` |
| 0x2D9608 | 2 | allpad | funcs2.json | 0x2D9390 ReadMeshBlockChecked2D9390 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2D97B0 | 20 | allpad | funcs2.json | 0x2D9738 LoadVersionedFile2D9390 | `addiu $sp, $sp, 0x60 ; nop ; addiu $sp, $sp, 0x30` |
| 0x2D9988 | 2 | allpad | funcs2.json | 0x2D9930 FreeAllInRing7040 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2D9C38 | 2 | allpad | funcs2.json | 0x2D9BE8 CallHandlerEntry | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2D9DA0 | 7 | fragment | funcs2.json | 0x2D9D48 CallHandlerEntryFloatRef | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x2D9EB0 | 5 | fragment | funcs2.json | 0x2D9E38 QueryHandlerEntry2D9E38 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x2D9F40 | 2 | allpad | funcs2.json | 0x2D9EC8 QueryHandlerEntry2D9EC8 | `addiu $sp, $sp, 0xA0 ; nop` |
| 0x2DA438 | 2 | allpad | funcs2.json | 0x2DA2E0 InitPacketHeader | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2DAA60 | 25 | fragment | funcs2.json | 0x2DAA58 GpWord74AC_2DAA58 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2DB0D8 | 2 | allpad | funcs2.json | 0x2DB068 RunAllUntilFail2DB068 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2DB340 | 2 | allpad | funcs2.json | 0x2DB230 DestroySoundBank | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2DB3C8 | 9 | fragment | funcs2.json | 0x2DB348 FindKey16InList | `addiu $sp, $sp, 0x60 ; nop ; sw $a1, 0x1C($v0)` |
| 0x2DB588 | 2 | allpad | funcs2.json | 0x2DB3F0 SetEntryArrays2DB3F0 | `addiu $v0, $v0, 0x28 ; nop` |
| 0x2DBD48 | 10 | allpad | funcs2.json | 0x2DBAA0 CreateSoundEntries | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x30` |
| 0x2DC228 | 2 | allpad | funcs2.json | 0x2DC200 CallFreeHook | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2DC630 | 3 | fragment | funcs2.json | 0x2DC608 Call2DC590Then2DC5D0 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x2DD1A0 | 3 | fragment | funcs2.json | 0x2DD148 IsRegisteredKey | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x50` |
| 0x2DD268 | 5 | fragment | funcs2.json | 0x2DD1E8 FindHandlerFor | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x10` |
| 0x2DD2E8 | 2 | allpad | funcs2.json | 0x2DD280 AddUniqueToList | `sw $a0, -0x3FEC($gp) ; nop` |
| 0x2DD2F8 | 2 | allpad | funcs2.json | 0x2DD2F0 GpWord741C_2DD2F0 | `addiu $sp, $sp, 0x70 ; nop` |
| 0x2DD410 | 2 | allpad | funcs2.json | 0x2DD358 InitSoundGroupNode | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2DDDF0 | 2 | allpad | funcs2.json | 0x2DDDA0 ReleaseHandle | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2DE078 | 2 | allpad | funcs2.json | 0x2DDFC8 DestroySoundEmitter | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2DE138 | 2 | allpad | funcs2.json | 0x2DE0C0 SetSource28 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2DE2D8 | 2 | allpad | funcs2.json | 0x2DE298 Shutdown2DE298 | `addiu $sp, $sp, 0x90 ; nop` |
| 0x2DE7E8 | 2 | allpad | funcs2.json | 0x2DE468 CreateVoice | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2DED10 | 2 | allpad | funcs2.json | 0x2DE7F0 ReadVoiceChunk | `addiu $sp, $sp, 0x70 ; nop` |
| 0x2DF128 | 3 | fragment | funcs2.json | 0x2DED18 CreateVoiceFromRecord | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x2DF1E8 | 3 | fragment | funcs2.json | 0x2DF138 DestroySoundInstanceObject | `addiu $sp, $sp, 0xC0 ; nop ; addiu $sp, $sp, 0x30` |
| 0x2DF448 | 2 | allpad | funcs2.json | 0x2DF320 ReadHexByte | `sb $v0, 0x8($a0) ; nop` |
| 0x2DF530 | 2 | allpad | funcs2.json | 0x2DF508 Release708090 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2DF7B0 | 2 | allpad | funcs2.json | 0x2DF6E0 CopyGuid | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2E04F0 | 2 | allpad | funcs2.json | 0x2E0460 StopAllSoundChannels | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2E0BF8 | 2 | allpad | funcs2.json | 0x2E0B40 DestroySoundPool | `addiu $sp, $sp, 0x60 ; nop` |
| 0x2E0D80 | 2 | allpad | funcs2.json | 0x2E0D08 RemoveValue | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2E1490 | 2 | allpad | funcs2.json | 0x2E13C0 FreeToChunks | `sw $v0, 0x0($a3) ; nop` |
| 0x2E1790 | 2 | allpad | funcs2.json | 0x2E1758 Register708108Unless0 | `addiu $sp, $sp, 0xE0 ; nop` |
| 0x2E1848 | 2 | allpad | funcs2.json | 0x2E1798 ReadSoundHeader | `addiu $sp, $sp, 0x20 ; nop` |
| 0x2E1E60 | 3 | fragment | funcs2.json | 0x2E1DA8 CreateSoundTypeE | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x2E1EB8 | 2 | allpad | funcs2.json | 0x2E1E70 SetActiveNow | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2E2E30 | 6 | allpad | funcs2.json | 0x2E2D78 CreateSoundTypeF | `sw $v0, 0x88($a0) ; nop ; sw $v0, 0x88($a0)` |
| 0x2E3C48 | 3 | fragment | funcs2.json | 0x2E3B40 BindVoices2E3B40 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0xA0` |
| 0x2E3F30 | 8 | allpad | funcs2.json | 0x2E3F00 ContainsItem | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2E4010 | 2 | allpad | funcs2.json | 0x2E3FA0 RunAllUntilFail2E3FA0 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2E4890 | 2 | allpad | funcs2.json | 0x2E4510 PlanSoundConversion | `addiu $sp, $sp, 0xA0 ; nop` |
| 0x2E89E8 | 3 | fragment | funcs2.json | 0x2E89C8 Init708590With2DB230 | `addiu $sp, $sp, 0x90 ; nop ; addiu $sp, $sp, 0x80` |
| 0x2E8A40 | 3 | fragment | funcs2.json | 0x2E89F8 UnlinkAndRelease2E89F8 | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x50` |
| 0x2EB668 | 2 | allpad | funcs2.json | 0x2EB630 Send70E700 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2EB948 | 3 | fragment | funcs2.json | 0x2EB818 SetupStream2EB818 | `sw $zero, -0x3FE8($gp) ; nop ; daddu $v0, $a1, $zero` |
| 0x2ECD80 | 13 | fragment | funcs2.json | 0x2ECCB0 CreateSoundTypeH | `sh $v0, 0x58($a0) ; nop ; sh $v0, 0x58($a0)` |
| 0x2ED810 | 5 | fragment | funcs2.json | 0x2ED7E8 Check70E840With2DDFC8 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x2EDC78 | 2 | allpad | funcs2.json | 0x2EDC50 ResetFader | `sll $v0, $t0, 2 ; nop` |
| 0x2EE190 | 7 | fragment | funcs2.json | 0x2EE028 FindFreeRun2EE028 | `addiu $v0, $v0, 0xC ; nop ; sb $zero, 0x8($a0)` |
| 0x2EE2E8 | 2 | allpad | funcs2.json | 0x2EE1F0 SetBits | `addiu $v0, $v0, 0x18 ; nop` |
| 0x2EE800 | 2 | allpad | funcs2.json | 0x2EE498 ReadGroup | `addiu $sp, $sp, 0x70 ; nop` |
| 0x2EE878 | 2 | allpad | funcs2.json | 0x2EE858 CallField1024A4C8Return1 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2EEB00 | 2 | allpad | funcs2.json | 0x2EE898 DestroyGroupMember | `addiu $sp, $sp, 0x30 ; nop` |
| 0x2EEBB8 | 3 | fragment | funcs2.json | 0x2EEB08 FindInList2EEB08 | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x40` |
| 0x2EF718 | 2 | allpad | funcs2.json | 0x2EF700 TableWord2EF700 | `sw $a1, 0x8($a0) ; nop` |
| 0x2F0DB8 | 3 | fragment | funcs2.json | 0x2F0D28 OpenStreamChecked | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x70` |
| 0x2F1BD8 | 25 | fragment | funcs2.json | 0x2F1B98 GetOrCreate2F0F60 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x2F1D68 | 2 | allpad | funcs2.json | 0x2F1D10 PlainName2F1D10 | `addiu $sp, $sp, 0x40 ; nop` |
| 0x2F7CB0 | 2 | allpad | funcs2.json | 0x2F7B20 WriteSlotData | `addiu $sp, $sp, 0x80 ; nop` |
| 0x2F8548 | 2 | allpad | funcs2.json | 0x2F8488 QueryRpc1302 | `addiu $sp, $sp, 0x50 ; nop` |
| 0x2F8648 | 7 | fragment | funcs2.json | 0x2F8550 GetSlotState | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x50` |
| 0x2F87C0 | 2 | allpad | funcs2.json | 0x2F8668 SendRpc131C | `addiu $sp, $sp, 0x80 ; nop` |
| 0x2F88A0 | 3 | fragment | funcs2.json | 0x2F87F0 BindRpc701 | `addiu $sp, $sp, 0x30 ; nop ; sw $a0, 0x4($v1)` |
| 0x2F8C38 | 2 | allpad | funcs2.json | 0x2F88B0 McCallRpc | `addiu $sp, $sp, 0x60 ; nop` |
| 0x2F9870 | 2 | allpad | funcs2.json | 0x2F9868 Return1_2F9868 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2F98C0 | 2 | allpad | funcs2.json | 0x2F9878 StartCommand2F9010 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x2F9958 | 2 | allpad | funcs2.json | 0x2F9948 Deref40_2F9948 | `sw $a2, 0xAC($v0) ; nop` |
| 0x2F9998 | 3 | fragment | funcs2.json | 0x2F9960 SetEntry2F9960 | `addiu $sp, $sp, 0x10 ; nop ; lw $v0, 0x87C($v1)` |
| 0x2F9B38 | 9 | fragment | funcs2.json | 0x2F9AE0 ClearSix2F9AE0 | `sw $zero, 0x8C($v1) ; nop ; lw $v0, 0xE0($v1)` |
| 0x2FB0A0 | 2 | allpad | funcs2.json | 0x2FAFC8 FeedIpuHandler | `addiu $sp, $sp, 0x80 ; nop` |
| 0x303368 | 2 | allpad | funcs2.json | 0x303250 LoadObjectFromStream | `addiu $sp, $sp, 0x60 ; nop` |
| 0x303A78 | 3 | fragment | funcs2.json | 0x3039E8 BlockSize3039E8 | `addiu $sp, $sp, 0xC0 ; nop ; daddu $v0, $a3, $zero` |
| 0x304250 | 2 | allpad | funcs2.json | 0x304120 CheckStreamsIdle | `addiu $sp, $sp, 0x70 ; nop` |
| 0x304A10 | 2 | allpad | funcs2.json | 0x304878 PrepareGeometryBlock | `addiu $sp, $sp, 0x30 ; nop` |
| 0x304D70 | 7 | fragment | funcs2.json | 0x304B30 AddSlotsChained | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x20` |
| 0x306718 | 2 | allpad | funcs2.json | 0x306570 RwMatrixStreamWrite | `addiu $sp, $sp, 0x60 ; nop` |
| 0x3070F8 | 2 | allpad | funcs2.json | 0x3070A0 SetLimit3070A0 | `sq $v1, 0x0($a2) ; nop` |
| 0x308850 | 2 | allpad | funcs2.json | 0x3087A0 SetRasterLayout10 | `lw $v0, 0x1F8($v0) ; nop` |
| 0x308BD8 | 2 | allpad | funcs2.json | 0x308990 SetupDrawChain | `addiu $sp, $sp, 0xD0 ; nop` |
| 0x308FC0 | 2 | allpad | funcs2.json | 0x308E78 logf | `addiu $sp, $sp, 0x70 ; nop` |
| 0x3092F0 | 2 | allpad | funcs2.json | 0x308FC8 logf | `sh $v0, 0x0($a2) ; nop` |
| 0x3094D0 | 3 | fragment | funcs2.json | 0x3092F8 NextTreeLeaf | `sw $v1, 0x18($a0) ; nop ; sw $v0, 0x33C($a0)` |
| 0x3096A8 | 7 | fragment | funcs2.json | 0x3094E0 BeginBoxPair | `sw $v0, 0x1C8($a0) ; nop ; addiu $sp, $sp, 0x50` |
| 0x309840 | 15 | fragment | funcs2.json | 0x309820 CallField4C3099D0Return1 | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x30` |
| 0x3099C8 | 2 | allpad | funcs2.json | 0x309880 InitTransformState | `addiu $sp, $sp, 0x20 ; nop` |
| 0x309A30 | 29 | fragment | funcs2.json | 0x309A18 DecrementCount | `sw $a1, 0x3C($v0) ; nop ; nop` |
| 0x309DA0 | 2 | allpad | funcs2.json | 0x309C18 ReadSphereChunk | `addiu $sp, $sp, 0x80 ; nop` |
| 0x30C0A0 | 2 | allpad | funcs2.json | 0x30BCC0 ReadRecord60 | `addiu $sp, $sp, 0x80 ; nop` |
| 0x30D058 | 2 | allpad | funcs2.json | 0x30CD58 ReadType1CWordList | `addiu $sp, $sp, 0x30 ; nop` |
| 0x30D078 | 5 | fragment | funcs2.json | 0x30D060 Init3Words30D060 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x30D128 | 2 | allpad | funcs2.json | 0x30D090 ReadType3Word | `addiu $sp, $sp, 0x40 ; nop` |
| 0x30D1C8 | 2 | allpad | funcs2.json | 0x30D130 ReadType1Half | `addiu $sp, $sp, 0x70 ; nop` |
| 0x30D370 | 9 | fragment | funcs2.json | 0x30D1D0 ReadType4WordArray | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x312090 | 3 | fragment | funcs2.json | 0x312048 CloseStream | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x40` |
| 0x3120E0 | 2 | allpad | funcs2.json | 0x3120A0 CreateSemaphore | `addiu $sp, $sp, 0x10 ; nop` |
| 0x3133E8 | 3 | fragment | funcs2.json | 0x313390 InitFile313390 | `addiu $sp, $sp, 0x40 ; nop ; addiu $sp, $sp, 0x30` |
| 0x313488 | 3 | fragment | funcs2.json | 0x3133F8 sinit | `addiu $sp, $sp, 0x50 ; nop ; addiu $sp, $sp, 0x10` |
| 0x313C20 | 2 | allpad | funcs2.json | 0x313B58 smakebuf | `addiu $sp, $sp, 0x80 ; nop` |
| 0x314DF8 | 2 | allpad | funcs2.json | 0x314DA0 VsprintfTo | `addiu $sp, $sp, 0x80 ; nop` |
| 0x314E88 | 7 | fragment | funcs2.json | 0x314E00 sprintfWide | `addiu $sp, $sp, 0x80 ; nop ; addiu $sp, $sp, 0x70` |
| 0x315000 | 2 | allpad | funcs2.json | 0x314FA0 WithMallocLock31E1F0 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x315160 | 2 | allpad | funcs2.json | 0x315030 _findenv_r | `addiu $sp, $sp, 0x20 ; nop` |
| 0x316FE8 | 2 | allpad | funcs2.json | 0x316FB8 Call3160C0WithReent | `addiu $sp, $sp, 0x10 ; nop` |
| 0x31E738 | 2 | allpad | funcs2.json | 0x31E728 Addr6B2240 | `addiu $sp, $sp, 0x10 ; nop` |
| 0x320D88 | 2 | allpad | funcs2.json | 0x320CC8 ratio320CC8 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x321C10 | 2 | allpad | funcs2.json | 0x321B90 WritebackDCache | `and $a0, $a0, $v0 ; nop` |
| 0x321D40 | 2 | allpad | funcs2.json | 0x321CC0 InvalidateDCache | `and $a0, $a0, $v0 ; nop` |
| 0x322158 | 2 | allpad | funcs2.json | 0x3220C0 iWakeupThreadDeferred | `addiu $sp, $sp, 0x20 ; nop` |
| 0x323C38 | 3 | fragment | funcs2.json | 0x323C20 Table72A1C0 | `sw $a1, 0x0($a0) ; nop ; addiu $v0, $v0, 0xD8` |
| 0x324394 | 102 | notfn | funcs2.json | 0x324390 SifInitRpc | `sd $ra, 0x30($sp) ; sd $s2, 0x20($sp) ; sd $s1, 0x10($sp)` |
| 0x324870 | 2 | allpad | funcs2.json | 0x3247A0 SendRequestC | `addiu $sp, $sp, 0x90 ; nop` |
| 0x324DF8 | 5 | fragment | funcs2.json | 0x324DB8 OwnerMatches324DB8 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x40` |
| 0x324E80 | 2 | allpad | funcs2.json | 0x324E10 CreateSemas75E8 | `addiu $sp, $sp, 0x30 ; nop` |
| 0x326418 | 11 | fragment | funcs2.json | 0x326090 sceIoctl | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x326600 | 9 | fragment | funcs2.json | 0x326448 sceStdioGetstat | `addiu $sp, $sp, 0xE0 ; nop ; addiu $sp, $sp, 0x10` |
| 0x3267B8 | 3 | fragment | funcs2.json | 0x326798 Forward326798To326720 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x30` |
| 0x326958 | 3 | fragment | funcs2.json | 0x3268C8 Tag4Differs72D6A8 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x10` |
| 0x326BB0 | 9 | fragment | funcs2.json | 0x326B90 Call326968WithFrame | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x70` |
| 0x326FE8 | 2 | allpad | funcs2.json | 0x326FD8 FindAddress_326FD8 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x327678 | 2 | allpad | funcs2.json | 0x327520 InitTimer0Alarms | `andi $v0, $v0, 0x3 ; nop` |
| 0x327710 | 2 | allpad | funcs2.json | 0x327680 EnsureTimer0Running | `addiu $sp, $sp, 0x20 ; nop` |
| 0x327D98 | 3 | fragment | funcs2.json | 0x327D50 WithInterruptsOff327CE0 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x40` |
| 0x327EA8 | 11 | fragment | funcs2.json | 0x327E58 WithInterruptsOff327DA8 | `addiu $sp, $sp, 0x30 ; nop ; addiu $sp, $sp, 0x30` |
| 0x3280C0 | 3 | fragment | funcs2.json | 0x328050 TimeToCycles | `addiu $sp, $sp, 0x10 ; nop ; addiu $sp, $sp, 0x10` |
| 0x3284C8 | 2 | allpad | funcs2.json | 0x328480 SendRequest1 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x328528 | 2 | allpad | funcs2.json | 0x328500 Call321750Code4 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x3285A0 | 3 | fragment | funcs2.json | 0x328568 SendRequest6 | `addiu $sp, $sp, 0x20 ; nop ; addiu $sp, $sp, 0x20` |
| 0x3285D8 | 2 | allpad | funcs2.json | 0x3285B0 Call321750Code10 | `addiu $sp, $sp, 0x20 ; nop` |
| 0x328980 | 87 | notfn | funcs2.json | 0x328760 InitTlb | `lui $at, 0x0 ; lw $at, 0x0($at) ; lui $sp, 0x0` |

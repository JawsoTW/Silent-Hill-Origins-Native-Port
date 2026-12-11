static bool vu0_A_dd0(Core &c, bool hwVf0)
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
    case 0x428u: goto S8;
    case 0x458u: goto S9;
    case 0x4b8u: goto S10;
    case 0x4c8u: goto S11;
    case 0x528u: goto S12;
    case 0x538u: goto S13;
    case 0x5b0u: goto S14;
    case 0x5f8u: goto S15;
    case 0x618u: goto S16;
    case 0x780u: goto S17;
    case 0x7d8u: goto S18;
    case 0x830u: goto S19;
    case 0x840u: goto S20;
    case 0x858u: goto S21;
    case 0x918u: goto S22;
    case 0xad0u: goto S23;
    case 0xc80u: goto S24;
    case 0xd10u: goto S25;
    case 0xd20u: goto S26;
    case 0xd50u: goto S27;
    case 0xd80u: goto S28;
    default: return false; // a jump the translation doesn't know
    }
S4:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S29;
S5:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S30;
S6:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S31;
S7:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S32;
S8:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S33;
S9:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S34;
S10:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S35;
S11:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S36;
S12:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S37;
S13:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S38;
S14:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S39;
S15:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S40;
S16:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S41;
S17:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S42;
S18:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S43;
S19:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S44;
S20:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S45;
S21:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S46;
S22:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S47;
S23:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S48;
S24:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S49;
S25:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S50;
S26:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S51;
S27:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S52;
S28:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S53;
S29:
    VU0N_COV(0x258u);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S54;
S30:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S55;
S31:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S56;
S32:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S57;
S33:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S58;
S34:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S59;
S35:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S60;
S36:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S61;
    goto S62;
S37:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S63;
S38:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S64;
    goto S65;
S39:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S66;
S40:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S67;
S41:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S68;
    goto S69;
S42:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S70;
S43:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S71;
S44:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S72;
    case 0x270u: goto S73;
    case 0x2c0u: goto S74;
    case 0x300u: goto S75;
    case 0x428u: goto S76;
    case 0x458u: goto S77;
    case 0x4b8u: goto S78;
    case 0x4c8u: goto S79;
    case 0x528u: goto S80;
    case 0x538u: goto S81;
    case 0x5b0u: goto S82;
    case 0x5f8u: goto S83;
    case 0x618u: goto S84;
    case 0x780u: goto S85;
    case 0x7d8u: goto S86;
    case 0x830u: goto S87;
    case 0x840u: goto S88;
    case 0x858u: goto S89;
    case 0x918u: goto S90;
    case 0xad0u: goto S91;
    case 0xc80u: goto S92;
    case 0xd10u: goto S93;
    case 0xd20u: goto S94;
    case 0xd50u: goto S95;
    case 0xd80u: goto S96;
    default: return false; // a jump the translation doesn't know
    }
S45:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S97;
S46:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S98;
S47:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S99;
S48:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S100;
S49:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S101;
S50:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S102;
S51:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S103;
S52:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S104;
S53:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S105;
S54:
    VU0N_COV(0x260u);
    // 0x260  MADDAy.xy ACC, vf22, vf27y | JR vi15
    o = Out{};
    c.execUpper(0x019BB0BDu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S106;
S55:
    VU0N_COV(0x280u);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S107;
S56:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S108;
S57:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S109;
S58:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S110;
S59:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S111;
S60:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S112;
S61:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    goto S113;
S62:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S114;
S63:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S112;
S64:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    goto S115;
S65:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    goto S116;
S66:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S117;
S67:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S118;
S68:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S119;
S69:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S120;
S70:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S121;
S71:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S122;
S72:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S123;
S73:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S124;
S74:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S125;
S75:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S126;
S76:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S127;
S77:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S128;
S78:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S129;
S79:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S130;
S80:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S131;
S81:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S132;
S82:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S133;
S83:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S134;
S84:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S135;
S85:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S42;
S86:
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
    goto S43;
S87:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S136;
S88:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S137;
S89:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S138;
S90:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S139;
S91:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S140;
S92:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S141;
S93:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S142;
S94:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S143;
S95:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S144;
S96:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S145;
S97:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S146;
    case 0x270u: goto S147;
    case 0x2c0u: goto S148;
    case 0x300u: goto S149;
    case 0x428u: goto S150;
    case 0x458u: goto S151;
    case 0x4b8u: goto S152;
    case 0x4c8u: goto S153;
    case 0x528u: goto S154;
    case 0x538u: goto S155;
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
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S171;
S99:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S172;
S100:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S173;
S101:
    VU0N_COV(0xc90u);
    commitC(0);
    // 0xc90  ABS.xyzw vf0, vf27 | FCAND vi1, 0x000001
    o = Out{};
    c.execUpper(0x01E0D9FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x24000001u, M, 4096u, gs_, mem_, 0x01E0D9FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(0);
    goto S174;
S102:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S175;
S103:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S176;
S104:
    VU0N_COV(0xd60u);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    goto S177;
S105:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    goto S178;
S106:
    VU0N_COV(0x268u);
    // 0x268  MADDAz.xy ACC, vf22, vf27z | NOP
    o = Out{};
    c.execUpper(0x019BB0BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S179;
    case 0x270u: goto S180;
    case 0x2c0u: goto S181;
    case 0x300u: goto S182;
    case 0x428u: goto S183;
    case 0x458u: goto S184;
    case 0x4b8u: goto S185;
    case 0x4c8u: goto S186;
    case 0x528u: goto S187;
    case 0x538u: goto S188;
    case 0x5b0u: goto S189;
    case 0x5f8u: goto S190;
    case 0x618u: goto S191;
    case 0x780u: goto S192;
    case 0x7d8u: goto S193;
    case 0x830u: goto S194;
    case 0x840u: goto S195;
    case 0x858u: goto S196;
    case 0x918u: goto S197;
    case 0xad0u: goto S198;
    case 0xc80u: goto S199;
    case 0xd10u: goto S200;
    case 0xd20u: goto S201;
    case 0xd50u: goto S202;
    case 0xd80u: goto S203;
    default: return false; // a jump the translation doesn't know
    }
S107:
    VU0N_COV(0x288u);
    // 0x288  MADDAy.x ACC, vf31, vf24y | NOP
    o = Out{};
    c.execUpper(0x0118F8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S204;
S108:
    VU0N_COV(0x2d8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x2d8  MINIy.x vf25, vf24, vf24y | NOP
    o = Out{};
    c.execUpper(0x0118C655u);
    goto S205;
S109:
    VU0N_COV(0x318u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x318  ABS.xyz vf24, vf25 | NOP
    o = Out{};
    c.execUpper(0x01D8C9FDu);
    goto S206;
S110:
    VU0N_COV(0x440u);
    // 0x440  ADDx.xyzw vf30, vf11, vf0x | ISUBIU vi13, vi2, 0x1
    bkn = S.vi[13];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x120D1001u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S207;
S111:
    VU0N_COV(0x470u);
    // 0x470  ADDx.xyzw vf30, vf11, vf0x | IBEQ vi5, vi0, 0x4d8
    o = Out{};
    c.execUpper(0x01E05F80u);
    tk = (int16_t)0 == (int16_t)S.vi[5];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S208;
S112:
    VU0N_COV(0x348u);
    // 0x348  MSUBw.x vf0, vf2, vf0w | MOVE.xyzw vf24, vf24
    o = Out{};
    c.execUpper(0x0100100Fu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F8C33Cu, M, 4096u, gs_, mem_, 0x0100100Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S209;
S113:
    VU0N_COV(0x4b0u);
    // 0x4b0  NOP | LQ.xyzw vf21, 32(vi8)
    o = Out{};
    c.execLower(0x01F54020u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S210;
    case 0x270u: goto S211;
    case 0x2c0u: goto S212;
    case 0x300u: goto S213;
    case 0x428u: goto S214;
    case 0x458u: goto S215;
    case 0x4b8u: goto S216;
    case 0x4c8u: goto S217;
    case 0x528u: goto S218;
    case 0x538u: goto S219;
    case 0x5b0u: goto S220;
    case 0x5f8u: goto S221;
    case 0x618u: goto S222;
    case 0x780u: goto S223;
    case 0x7d8u: goto S224;
    case 0x830u: goto S225;
    case 0x840u: goto S226;
    case 0x858u: goto S227;
    case 0x918u: goto S228;
    case 0xad0u: goto S229;
    case 0xc80u: goto S230;
    case 0xd10u: goto S231;
    case 0xd20u: goto S232;
    case 0xd50u: goto S233;
    case 0xd80u: goto S234;
    default: return false; // a jump the translation doesn't know
    }
S114:
    VU0N_COV(0x4e0u);
    // 0x4e0  ADDx.xyzw vf30, vf6, vf0x | IBEQ vi7, vi0, 0x548
    o = Out{};
    c.execUpper(0x01E03780u);
    tk = (int16_t)0 == (int16_t)S.vi[7];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S235;
S115:
    VU0N_COV(0x520u);
    // 0x520  NOP | LQ.xyzw vf21, 64(vi8)
    o = Out{};
    c.execLower(0x01F54040u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S210;
    case 0x270u: goto S211;
    case 0x2c0u: goto S212;
    case 0x300u: goto S213;
    case 0x428u: goto S214;
    case 0x458u: goto S215;
    case 0x4b8u: goto S216;
    case 0x4c8u: goto S217;
    case 0x528u: goto S218;
    case 0x538u: goto S219;
    case 0x5b0u: goto S220;
    case 0x5f8u: goto S221;
    case 0x618u: goto S222;
    case 0x780u: goto S223;
    case 0x7d8u: goto S224;
    case 0x830u: goto S225;
    case 0x840u: goto S226;
    case 0x858u: goto S227;
    case 0x918u: goto S228;
    case 0xad0u: goto S229;
    case 0xc80u: goto S230;
    case 0xd10u: goto S231;
    case 0xd20u: goto S232;
    case 0xd50u: goto S233;
    case 0xd80u: goto S234;
    default: return false; // a jump the translation doesn't know
    }
S116:
    VU0N_COV(0x550u);
    // 0x550  NOP | ISUBIU vi8, vi4, 0x1
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12082001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S236;
    goto S237;
S117:
    VU0N_COV(0x5c8u);
    // 0x5c8  ADDx.xyzw vf31, vf12, vf0x | LQ.xyzw vf27, 80(vi0)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x01FB0050u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S238;
S118:
    VU0N_COV(0x610u);
    commitF(2);
    // 0x610  MULq.xyzw vf14, vf14, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0739Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S239;
S119:
    VU0N_COV(0x570u);
    // 0x570  ADDx.xyzw vf31, vf7, vf0x | LQ.xyzw vf25, 64(vi9)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x01F94840u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S240;
S120:
    VU0N_COV(0x630u);
    // 0x630  NOP | IBGTZ vi8, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[8] > 0;
    goto S241;
S121:
    VU0N_COV(0x798u);
    // 0x798  ADDx.xyz vf5, vf15, vf0x | MOVE.xyzw vf27, vf8
    o = Out{};
    c.execUpper(0x01C07940u);
    c.execLower(0x81FB433Cu, M, 4096u, gs_, mem_, 0x01C07940u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S242;
S122:
    VU0N_COV(0x7f0u);
    // 0x7f0  ADDx.xyz vf10, vf15, vf0x | IADD vi5, vi13, vi0
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01C07A80u);
    c.execLower(0x80006970u, M, 4096u, gs_, mem_, 0x01C07A80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S243;
S123:
    VU0N_COV(0x258u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S124:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S244;
S125:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S245;
S126:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S246;
S127:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S247;
S128:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S248;
S129:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S249;
S130:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S250;
    goto S251;
S131:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S252;
S132:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S253;
    goto S254;
S133:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S255;
S134:
    VU0N_COV(0x600u);
    commitF(2);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S256;
S135:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S257;
    goto S258;
S136:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S259;
    case 0x270u: goto S260;
    case 0x2c0u: goto S261;
    case 0x300u: goto S262;
    case 0x428u: goto S263;
    case 0x458u: goto S264;
    case 0x4b8u: goto S265;
    case 0x4c8u: goto S266;
    case 0x528u: goto S267;
    case 0x538u: goto S268;
    case 0x5b0u: goto S269;
    case 0x5f8u: goto S270;
    case 0x618u: goto S271;
    case 0x780u: goto S272;
    case 0x7d8u: goto S273;
    case 0x830u: goto S274;
    case 0x840u: goto S275;
    case 0x858u: goto S276;
    case 0x918u: goto S277;
    case 0xad0u: goto S278;
    case 0xc80u: goto S279;
    case 0xd10u: goto S280;
    case 0xd20u: goto S281;
    case 0xd50u: goto S282;
    case 0xd80u: goto S283;
    default: return false; // a jump the translation doesn't know
    }
S137:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S284;
S138:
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
    goto S285;
S139:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S286;
S140:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S287;
S141:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S288;
S142:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S289;
S143:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S290;
S144:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S291;
S145:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S292;
S146:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S293;
S147:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S294;
S148:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S295;
S149:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S296;
S150:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S297;
S151:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S298;
S152:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S299;
S153:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    goto S300;
S154:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S301;
S155:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    goto S302;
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
    goto S303;
S157:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S304;
S158:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S305;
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
    goto S42;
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
    goto S43;
S161:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S306;
S162:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S307;
S163:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S308;
S164:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S309;
S165:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S310;
S166:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S311;
S167:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S312;
S168:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S313;
S169:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S314;
S170:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S315;
S171:
    VU0N_COV(0x870u);
    // 0x870  MADDx.xyzw vf14, vf29, vf31x | IADDI vi12, vi0, 2
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01FFEB88u);
    c.execLower(0x800C00B2u, M, 4096u, gs_, mem_, 0x01FFEB88u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S316;
S172:
    VU0N_COV(0x930u);
    commitF(0);
    // 0x930  MULAx.xyzw ACC, vf24, vf21x | SQ.xyzw vf27, 56(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x03E0D838u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S317;
S173:
    VU0N_COV(0xae8u);
    // 0xae8  NOP | FCSET vi1, 0x000000
    o = Out{};
    c.execLower(0x22000000u, M, 4096u, gs_, mem_, 0x000002FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S318;
S174:
    VU0N_COV(0xc98u);
    // 0xc98  ADDx.yz vf2, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x00C80080u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S319;
S175:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S320;
S176:
    VU0N_COV(0xd38u);
    // 0xd38  MADDAx.xyzw ACC, vf27, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E7D8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S321;
S177:
    VU0N_COV(0xd68u);
    // 0xd68  MINI.xyzw vf1, vf1, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E5086Fu);
    goto S322;
S178:
    VU0N_COV(0xd98u);
    // 0xd98  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S323;
S179:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S324;
S180:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S325;
S181:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S326;
S182:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S327;
S183:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S328;
S184:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S329;
S185:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S330;
S186:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    goto S331;
S187:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S332;
S188:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    goto S333;
S189:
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
    goto S334;
S190:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S335;
S191:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S336;
S192:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S337;
S193:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S338;
S194:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S339;
S195:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S340;
S196:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S341;
S197:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S342;
S198:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S343;
S199:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S344;
S200:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S345;
S201:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S346;
S202:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S347;
S203:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S348;
S204:
    VU0N_COV(0x290u);
    // 0x290  MADDz.x vf24, vf31, vf24z | NOP
    o = Out{};
    c.execUpper(0x0118FE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S349;
S205:
    VU0N_COV(0x2e0u);
    // 0x2e0  MAXx.y vf25, vf24, vf24x | NOP
    o = Out{};
    c.execUpper(0x0098C650u);
    goto S350;
S206:
    VU0N_COV(0x320u);
    // 0x320  MULAx.xy ACC, vf26, vf24x | NOP
    o = Out{};
    c.execUpper(0x0198D1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S351;
S207:
    VU0N_COV(0x448u);
    // 0x448  ADDx.xyzw vf31, vf12, vf0x | BAL vi15, 0x220
    o = Out{};
    c.execUpper(0x01E067C0u);
    S.vi[15] = 139;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S352;
S208:
    VU0N_COV(0x478u);
    // 0x478  NOP | IADD vi8, vi5, vi5
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x80052A30u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (tk) goto S353;
    goto S354;
S209:
    VU0N_COV(0x350u);
    // 0x350  ADDAy.y ACC, vf0, vf14y | IADDIU vi10, vi0, 0x88
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x008E003Du);
    c.execLower(0x100A0088u, M, 4096u, gs_, mem_, 0x008E003Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S355;
S210:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S29;
S211:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S212:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S213:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S32;
S214:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S356;
S215:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S357;
S216:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S358;
S217:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S359;
S218:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S360;
S219:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S361;
S220:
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
    goto S39;
S221:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S362;
S222:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S363;
S223:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S364;
S224:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S365;
S225:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S366;
S226:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S45;
S227:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S46;
S228:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S47;
S229:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S367;
S230:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S368;
S231:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S369;
S232:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S370;
S233:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S371;
S234:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S372;
S235:
    VU0N_COV(0x4e8u);
    // 0x4e8  NOP | IADD vi8, vi7, vi7
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x80073A30u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S373;
    goto S374;
S236:
    VU0N_COV(0x640u);
    // 0x640  NOP | IBGTZ vi1, 0x740
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[1] > 0;
    goto S375;
S237:
    VU0N_COV(0x558u);
    // 0x558  NOP | IBEQ vi6, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[6];
    goto S376;
S238:
    VU0N_COV(0x5d0u);
    // 0x5d0  NOP | FMAND vi10, vi10
    o = Out{};
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S377;
S239:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S240:
    VU0N_COV(0x578u);
    // 0x578  NOP | LQ.xyzw vf27, 48(vi0)
    o = Out{};
    c.execLower(0x01FB0030u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S378;
S241:
    VU0N_COV(0x638u);
    // 0x638  NOP | ISUBIU vi8, vi8, 0x1
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S379;
    goto S236;
S242:
    VU0N_COV(0x7a0u);
    // 0x7a0  ADDx.xyz vf6, vf16, vf0x | MOVE.xyzw vf28, vf9
    o = Out{};
    c.execUpper(0x01C08180u);
    c.execLower(0x81FC4B3Cu, M, 4096u, gs_, mem_, 0x01C08180u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S380;
S243:
    VU0N_COV(0x7f8u);
    // 0x7f8  MULAx.xyzw ACC, vf22, vf24x | MOVE.xyz vf11, vf16
    o = Out{};
    c.execUpper(0x01F8B1BCu);
    c.execLower(0x81CB833Cu, M, 4096u, gs_, mem_, 0x01F8B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S381;
S244:
    VU0N_COV(0x280u);
    commitF(2);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S107;
S245:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S108;
S246:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S109;
S247:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S110;
S248:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S111;
S249:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S250:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S113;
S251:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S114;
S252:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S253:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S115;
S254:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S116;
S255:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S117;
S256:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S382;
S257:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S119;
S258:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S120;
S259:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S123;
S260:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S124;
S261:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S125;
S262:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S263:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S127;
S264:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S265:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S129;
S266:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S267:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S131;
S268:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S132;
S269:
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
    goto S133;
S270:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S134;
S271:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S135;
S272:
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
    goto S42;
S273:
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
    goto S43;
S274:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S136;
S275:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S137;
S276:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S138;
S277:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S139;
S278:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S140;
S279:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S141;
S280:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S142;
S281:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S143;
S282:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S144;
S283:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S145;
S284:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S146;
    case 0x270u: goto S147;
    case 0x2c0u: goto S148;
    case 0x300u: goto S149;
    case 0x428u: goto S150;
    case 0x458u: goto S151;
    case 0x4b8u: goto S152;
    case 0x4c8u: goto S153;
    case 0x528u: goto S154;
    case 0x538u: goto S155;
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
S285:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S171;
S286:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S172;
S287:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S173;
S288:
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
    goto S174;
S289:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S290:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S176;
S291:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S292:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S178;
S293:
    VU0N_COV(0x258u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S294:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S244;
S295:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S245;
S296:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S246;
S297:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S247;
S298:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S248;
S299:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S249;
S300:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S250;
    goto S251;
S301:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S252;
S302:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S253;
    goto S254;
S303:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S255;
S304:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S383;
S305:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S257;
    goto S258;
S306:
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
    case 0x250u: goto S259;
    case 0x270u: goto S260;
    case 0x2c0u: goto S261;
    case 0x300u: goto S262;
    case 0x428u: goto S263;
    case 0x458u: goto S264;
    case 0x4b8u: goto S265;
    case 0x4c8u: goto S266;
    case 0x528u: goto S267;
    case 0x538u: goto S268;
    case 0x5b0u: goto S269;
    case 0x5f8u: goto S270;
    case 0x618u: goto S271;
    case 0x780u: goto S272;
    case 0x7d8u: goto S273;
    case 0x830u: goto S274;
    case 0x840u: goto S275;
    case 0x858u: goto S276;
    case 0x918u: goto S277;
    case 0xad0u: goto S278;
    case 0xc80u: goto S279;
    case 0xd10u: goto S280;
    case 0xd20u: goto S281;
    case 0xd50u: goto S282;
    case 0xd80u: goto S283;
    default: return false; // a jump the translation doesn't know
    }
S307:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S284;
S308:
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
    goto S285;
S309:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S286;
S310:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S287;
S311:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S288;
S312:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S289;
S313:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S290;
S314:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S291;
S315:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S292;
S316:
    VU0N_COV(0x878u);
    // 0x878  MULAx.xyzw ACC, vf22, vf24x | NOP
    o = Out{};
    c.execUpper(0x01F8B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S384;
S317:
    VU0N_COV(0x938u);
    // 0x938  MADDAy.xyzw ACC, vf25, vf21y | SQ.xyzw vf28, 57(vi0)
    o = Out{};
    c.execUpper(0x01F5C8BDu);
    c.execLower(0x03E0E039u, M, 4096u, gs_, mem_, 0x01F5C8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S385;
S318:
    VU0N_COV(0xaf0u);
    // 0xaf0  MULAx.xyzw ACC, vf24, vf21x | LQ.xyzw vf24, 3(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x01F80003u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S386;
S319:
    VU0N_COV(0xca0u);
    // 0xca0  ADDw.x vf2, vf6, vf7w | FCAND vi1, 0x000004
    o = Out{};
    c.execUpper(0x01073083u);
    c.execLower(0x24000004u, M, 4096u, gs_, mem_, 0x01073083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S387;
    goto S388;
S320:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    goto S389;
S321:
    VU0N_COV(0xd40u);
    // 0xd40  MADDw.xyzw vf2, vf6, vf0w | B 0x810
    o = Out{};
    c.execUpper(0x01E0308Bu);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S390;
S322:
    VU0N_COV(0xd70u);
    // 0xd70  ADDw.xyzw vf2, vf2, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E71083u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S391;
S323:
    VU0N_COV(0xda0u);
    // 0xda0  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S392;
S324:
    VU0N_COV(0x258u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S325:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S393;
S326:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S394;
S327:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S395;
S328:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S396;
S329:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S397;
S330:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S398;
S331:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S399;
    goto S400;
S332:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S401;
S333:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S402;
    goto S403;
S334:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S404;
S335:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S405;
S336:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S406;
    goto S407;
S337:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S408;
S338:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S409;
S339:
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
    case 0x250u: goto S259;
    case 0x270u: goto S260;
    case 0x2c0u: goto S261;
    case 0x300u: goto S262;
    case 0x428u: goto S263;
    case 0x458u: goto S264;
    case 0x4b8u: goto S265;
    case 0x4c8u: goto S266;
    case 0x528u: goto S267;
    case 0x538u: goto S268;
    case 0x5b0u: goto S269;
    case 0x5f8u: goto S270;
    case 0x618u: goto S271;
    case 0x780u: goto S272;
    case 0x7d8u: goto S273;
    case 0x830u: goto S274;
    case 0x840u: goto S275;
    case 0x858u: goto S276;
    case 0x918u: goto S277;
    case 0xad0u: goto S278;
    case 0xc80u: goto S279;
    case 0xd10u: goto S280;
    case 0xd20u: goto S281;
    case 0xd50u: goto S282;
    case 0xd80u: goto S283;
    default: return false; // a jump the translation doesn't know
    }
S340:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S410;
S341:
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
    goto S411;
S342:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S412;
S343:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S413;
S344:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S414;
S345:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S415;
S346:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S416;
S347:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S417;
S348:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S418;
S349:
    VU0N_COV(0x298u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x298  ABS.xyzw vf24, vf24 | NOP
    o = Out{};
    c.execUpper(0x01F8C1FDu);
    goto S419;
S350:
    VU0N_COV(0x2e8u);
    // 0x2e8  MINIz.x vf25, vf25, vf24z | NOP
    o = Out{};
    c.execUpper(0x0118CE56u);
    goto S420;
S351:
    VU0N_COV(0x328u);
    // 0x328  MADDAy.xy ACC, vf26, vf24y | NOP
    o = Out{};
    c.execUpper(0x0198D0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S421;
S352:
    VU0N_COV(0x450u);
    // 0x450  ADD.x vf2, vf23, vf0 | IADDIU vi14, vi0, 0x40
    bkn = S.vi[14];
    o = Out{};
    c.execUpper(0x0100B8A8u);
    c.execLower(0x100E0040u, M, 4096u, gs_, mem_, 0x0100B8A8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S422;
S353:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S423;
S354:
    VU0N_COV(0x480u);
    // 0x480  NOP | IADD vi8, vi8, vi4
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x80044230u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S424;
S355:
    VU0N_COV(0x358u);
    // 0x358  MSUBw.xyzw vf0, vf22, vf15w | NOP
    o = Out{};
    c.execUpper(0x01EFB00Fu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S425;
S356:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S426;
S357:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S427;
S358:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S428;
S359:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S429;
    goto S430;
S360:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S431;
S361:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S432;
    goto S433;
S362:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S434;
S363:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S435;
    goto S436;
S364:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S437;
S365:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S438;
S366:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S439;
    case 0x270u: goto S440;
    case 0x2c0u: goto S441;
    case 0x300u: goto S442;
    case 0x428u: goto S443;
    case 0x458u: goto S444;
    case 0x4b8u: goto S445;
    case 0x4c8u: goto S446;
    case 0x528u: goto S447;
    case 0x538u: goto S448;
    case 0x5b0u: goto S449;
    case 0x5f8u: goto S450;
    case 0x618u: goto S451;
    case 0x780u: goto S452;
    case 0x7d8u: goto S453;
    case 0x830u: goto S454;
    case 0x840u: goto S455;
    case 0x858u: goto S456;
    case 0x918u: goto S457;
    case 0xad0u: goto S458;
    case 0xc80u: goto S459;
    case 0xd10u: goto S460;
    case 0xd20u: goto S461;
    case 0xd50u: goto S462;
    case 0xd80u: goto S463;
    default: return false; // a jump the translation doesn't know
    }
S367:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S464;
S368:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S465;
S369:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S466;
S370:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S467;
S371:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S468;
S372:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S469;
S373:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(1);
    goto S470;
S374:
    VU0N_COV(0x4f0u);
    // 0x4f0  NOP | IADD vi8, vi8, vi6
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x80064230u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S471;
S375:
    VU0N_COV(0x648u);
    // 0x648  ADD.xyzw vf24, vf5, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E02E28u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S472;
    goto S473;
S376:
    VU0N_COV(0x560u);
    // 0x560  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S474;
    goto S68;
S377:
    VU0N_COV(0x5d8u);
    // 0x5d8  NOP | IBNE vi10, vi0, 0x618
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[10];
    commitF(1);
    goto S475;
S378:
    VU0N_COV(0x580u);
    commitF(1);
    commitF(0);
    // 0x580  OPMULA.xyz ACC, vf24, vf25 | LQ.xyzw vf28, 49(vi0)
    o = Out{};
    c.execUpper(0x01D9C2FEu);
    c.execLower(0x01FC0031u, M, 4096u, gs_, mem_, 0x01D9C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S476;
S379:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S119;
S380:
    VU0N_COV(0x7a8u);
    // 0x7a8  ADDx.xyz vf7, vf17, vf0x | MOVE.xyzw vf29, vf10
    o = Out{};
    c.execUpper(0x01C089C0u);
    c.execLower(0x81FD533Cu, M, 4096u, gs_, mem_, 0x01C089C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S477;
S381:
    VU0N_COV(0x800u);
    // 0x800  MADDAy.xyzw ACC, vf22, vf24y | MOVE.xyz vf12, vf17
    o = Out{};
    c.execUpper(0x01F8B0BDu);
    c.execLower(0x81CC8B3Cu, M, 4096u, gs_, mem_, 0x01F8B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S478;
S382:
    VU0N_COV(0x610u);
    // 0x610  MULq.xyzw vf14, vf14, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0739Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S479;
S383:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S118;
S384:
    VU0N_COV(0x880u);
    // 0x880  MADDAy.xyzw ACC, vf22, vf24y | FMAND vi10, vi10
    o = Out{};
    c.execUpper(0x01F8B0BDu);
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x01F8B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S480;
S385:
    VU0N_COV(0x940u);
    // 0x940  MADDz.xyz vf24, vf26, vf21z | SQ.xyzw vf29, 58(vi0)
    o = Out{};
    c.execUpper(0x01D5D60Au);
    c.execLower(0x03E0E83Au, M, 4096u, gs_, mem_, 0x01D5D60Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S481;
S386:
    VU0N_COV(0xaf8u);
    // 0xaf8  MADDAy.xyzw ACC, vf25, vf21y | IADD vi12, vi0, vi0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01F5C8BDu);
    c.execLower(0x80000330u, M, 4096u, gs_, mem_, 0x01F5C8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S482;
S387:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S483;
S388:
    VU0N_COV(0xca8u);
    // 0xca8  ADDx.xz vf2, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01480080u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S484;
S389:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    S.pc = 0x830u; return true;
S390:
    VU0N_COV(0xd48u);
    commitF(1);
    commitF(0);
    // 0xd48  SUB.xyzw vf1, vf1, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2086Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S485;
S391:
    VU0N_COV(0xd78u);
    // 0xd78  SUBw.xyzw vf1, vf1, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E70847u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S486;
S392:
    VU0N_COV(0xda8u);
    // 0xda8  MADDAx.xyzw ACC, vf27, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E7D8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S487;
S393:
    VU0N_COV(0x280u);
    commitF(2);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S107;
S394:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S108;
S395:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S109;
S396:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S110;
S397:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S111;
S398:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S399:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S113;
S400:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S114;
S401:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S402:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S115;
S403:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S116;
S404:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S117;
S405:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S118;
S406:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S119;
S407:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S120;
S408:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S121;
S409:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S122;
S410:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S146;
    case 0x270u: goto S147;
    case 0x2c0u: goto S148;
    case 0x300u: goto S149;
    case 0x428u: goto S150;
    case 0x458u: goto S151;
    case 0x4b8u: goto S152;
    case 0x4c8u: goto S153;
    case 0x528u: goto S154;
    case 0x538u: goto S155;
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
S411:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S171;
S412:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S172;
S413:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S173;
S414:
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
    goto S174;
S415:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S416:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S176;
S417:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S418:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S178;
S419:
    VU0N_COV(0x2a0u);
    // 0x2a0  ADDAx.xy ACC, vf0, vf25x | NOP
    o = Out{};
    c.execUpper(0x0199003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S488;
S420:
    VU0N_COV(0x2f0u);
    // 0x2f0  MAXz.y vf25, vf25, vf24z | JR vi15
    o = Out{};
    c.execUpper(0x0098CE52u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S489;
S421:
    VU0N_COV(0x330u);
    // 0x330  MADDAz.xy ACC, vf26, vf24z | JR vi15
    o = Out{};
    c.execUpper(0x0198D0BEu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S490;
S422:
    VU0N_COV(0x220u);
    // 0x220  NOP | ILW.x vi11, 112(vi12)
    o = Out{};
    c.execLower(0x090B6070u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S491;
S423:
    VU0N_COV(0x4e0u);
    // 0x4e0  ADDx.xyzw vf30, vf6, vf0x | IBEQ vi7, vi0, 0x548
    o = Out{};
    c.execUpper(0x01E03780u);
    tk = (int16_t)0 == (int16_t)S.vi[7];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S235;
S424:
    VU0N_COV(0x488u);
    // 0x488  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S492;
S425:
    VU0N_COV(0x360u);
    commitF(2);
    // 0x360  ADD.xyzw vf0, vf24, vf24 | FMAND vi11, vi10
    o = Out{};
    c.execUpper(0x01F8C028u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x340B5000u, M, 4096u, gs_, mem_, 0x01F8C028u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    goto S493;
S426:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S110;
S427:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S111;
S428:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S429:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    if (++loops > kLoopLimit) return false;
    goto S113;
S430:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S114;
S431:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S432:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    if (++loops > kLoopLimit) return false;
    goto S115;
S433:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    if (++loops > kLoopLimit) return false;
    goto S116;
S434:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S494;
S435:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S119;
S436:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S120;
S437:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S121;
S438:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S122;
S439:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S495;
S440:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S496;
S441:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S497;
S442:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S498;
S443:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S127;
S444:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S128;
S445:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S129;
S446:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S130;
S447:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S131;
S448:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S132;
S449:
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
    goto S499;
S450:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S134;
S451:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S135;
S452:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S42;
S453:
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
    goto S43;
S454:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S136;
S455:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S500;
S456:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S501;
S457:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S502;
S458:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S140;
S459:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S141;
S460:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S142;
S461:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S143;
S462:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S144;
S463:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S145;
S464:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S173;
S465:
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
    goto S174;
S466:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S175;
S467:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S176;
S468:
    VU0N_COV(0xd60u);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S469:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    if (++loops > kLoopLimit) return false;
    goto S178;
S470:
    VU0N_COV(0x550u);
    // 0x550  NOP | ISUBIU vi8, vi4, 0x1
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12082001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S236;
    goto S237;
S471:
    VU0N_COV(0x4f8u);
    // 0x4f8  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S503;
S472:
    VU0N_COV(0x740u);
    // 0x740  MULAw.y ACC, vf23, vf12w | ILW.x vi15, 128(vi2)
    o = Out{};
    c.execUpper(0x008CB9BFu);
    c.execLower(0x090F1080u, M, 4096u, gs_, mem_, 0x008CB9BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S504;
S473:
    VU0N_COV(0x650u);
    // 0x650  SUBw.x vf2, vf0, vf0w | IBGTZ vi4, 0x6d8
    o = Out{};
    c.execUpper(0x01000087u);
    tk = (int16_t)S.vi[4] > 0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S505;
S474:
    VU0N_COV(0x640u);
    // 0x640  NOP | IBGTZ vi1, 0x740
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[1] > 0;
    if (++loops > kLoopLimit) return false;
    goto S375;
S475:
    VU0N_COV(0x5e0u);
    // 0x5e0  NOP | LQ.xyzw vf28, 81(vi0)
    o = Out{};
    c.execLower(0x01FC0051u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S506;
    goto S507;
S476:
    VU0N_COV(0x588u);
    // 0x588  OPMSUB.xyz vf21, vf25, vf24 | LQ.xyzw vf29, 50(vi0)
    o = Out{};
    c.execUpper(0x01D8CD6Eu);
    c.execLower(0x01FD0032u, M, 4096u, gs_, mem_, 0x01D8CD6Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S508;
S477:
    VU0N_COV(0x7b0u);
    // 0x7b0  ADD.xyzw vf21, vf1, vf0 | MOVE.xyzw vf30, vf11
    o = Out{};
    c.execUpper(0x01E00D68u);
    c.execLower(0x81FE5B3Cu, M, 4096u, gs_, mem_, 0x01E00D68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S509;
S478:
    VU0N_COV(0x808u);
    // 0x808  MADDz.w vf8, vf22, vf24z | NOP
    o = Out{};
    c.execUpper(0x0038B20Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S510;
S479:
    VU0N_COV(0x340u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S480:
    VU0N_COV(0x888u);
    // 0x888  MADDz.xyzw vf24, vf22, vf24z | IBNE vi10, vi0, 0x8f0
    o = Out{};
    c.execUpper(0x01F8B60Au);
    tk = (int16_t)0 != (int16_t)S.vi[10];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S511;
S481:
    VU0N_COV(0x948u);
    // 0x948  MULAx.xyzw ACC, vf22, vf31x | LQ.xyzw vf26, 4(vi0)
    o = Out{};
    c.execUpper(0x01FFB1BCu);
    c.execLower(0x01FA0004u, M, 4096u, gs_, mem_, 0x01FFB1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S512;
S482:
    VU0N_COV(0xb00u);
    // 0xb00  MADDz.xyz vf24, vf26, vf21z | IADDI vi11, vi0, 4
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01D5D60Au);
    c.execLower(0x800B0132u, M, 4096u, gs_, mem_, 0x01D5D60Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S513;
S483:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S514;
S484:
    VU0N_COV(0xcb0u);
    // 0xcb0  ADDw.y vf2, vf6, vf7w | FCAND vi1, 0x000010
    o = Out{};
    c.execUpper(0x00873083u);
    c.execLower(0x24000010u, M, 4096u, gs_, mem_, 0x00873083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S515;
    goto S516;
S485:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S517;
S486:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S518;
S487:
    VU0N_COV(0xdb0u);
    // 0xdb0  MADDAy.xyzw ACC, vf28, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E7E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S519;
S488:
    VU0N_COV(0x2a8u);
    // 0x2a8  MADDAy.xy ACC, vf22, vf25y | NOP
    o = Out{};
    c.execUpper(0x0199B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S520;
S489:
    VU0N_COV(0x2f8u);
    // 0x2f8  ADDA.xy ACC, vf0, vf25 | NOP
    o = Out{};
    c.execUpper(0x019902BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S521;
    case 0x270u: goto S522;
    case 0x2c0u: goto S523;
    case 0x300u: goto S524;
    case 0x428u: goto S525;
    case 0x458u: goto S526;
    case 0x4b8u: goto S527;
    case 0x4c8u: goto S528;
    case 0x528u: goto S529;
    case 0x538u: goto S530;
    case 0x5b0u: goto S531;
    case 0x5f8u: goto S532;
    case 0x618u: goto S533;
    case 0x780u: goto S534;
    case 0x7d8u: goto S535;
    case 0x830u: goto S536;
    case 0x840u: goto S537;
    case 0x858u: goto S538;
    case 0x918u: goto S539;
    case 0xad0u: goto S540;
    case 0xc80u: goto S541;
    case 0xd10u: goto S542;
    case 0xd20u: goto S543;
    case 0xd50u: goto S544;
    case 0xd80u: goto S545;
    default: return false; // a jump the translation doesn't know
    }
S490:
    VU0N_COV(0x338u);
    // 0x338  MADDAw.xy ACC, vf22, vf25w | NOP
    o = Out{};
    c.execUpper(0x0199B0BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S179;
    case 0x270u: goto S180;
    case 0x2c0u: goto S181;
    case 0x300u: goto S182;
    case 0x428u: goto S183;
    case 0x458u: goto S184;
    case 0x4b8u: goto S185;
    case 0x4c8u: goto S186;
    case 0x528u: goto S187;
    case 0x538u: goto S188;
    case 0x5b0u: goto S189;
    case 0x5f8u: goto S190;
    case 0x618u: goto S191;
    case 0x780u: goto S192;
    case 0x7d8u: goto S193;
    case 0x830u: goto S194;
    case 0x840u: goto S195;
    case 0x858u: goto S196;
    case 0x918u: goto S197;
    case 0xad0u: goto S198;
    case 0xc80u: goto S199;
    case 0xd10u: goto S200;
    case 0xd20u: goto S201;
    case 0xd50u: goto S202;
    case 0xd80u: goto S203;
    default: return false; // a jump the translation doesn't know
    }
S491:
    VU0N_COV(0x228u);
    // 0x228  NOP | SQ.xyzw vf27, 16(vi14)
    o = Out{};
    c.execLower(0x03EED810u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S546;
S492:
    VU0N_COV(0x490u);
    // 0x490  NOP | LQ.xyzw vf27, 80(vi0)
    o = Out{};
    c.execLower(0x01FB0050u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S547;
S493:
    VU0N_COV(0x368u);
    // 0x368  SUB.xyzw vf25, vf0, vf21 | IBNE vi11, vi0, 0x388
    o = Out{};
    c.execUpper(0x01F5066Cu);
    tk = (int16_t)0 != (int16_t)S.vi[11];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S548;
S494:
    VU0N_COV(0x610u);
    // 0x610  MULq.xyzw vf14, vf14, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0739Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S549;
S495:
    VU0N_COV(0x258u);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S496:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S55;
S497:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S56;
S498:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S57;
S499:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S66;
S500:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S97;
S501:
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
    goto S98;
S502:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S99;
S503:
    VU0N_COV(0x500u);
    // 0x500  NOP | LQ.xyzw vf27, 48(vi0)
    o = Out{};
    c.execLower(0x01FB0030u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S550;
S504:
    VU0N_COV(0x748u);
    // 0x748  MSUBAw.y ACC, vf23, vf7w | MOVE.xyzw vf27, vf3
    o = Out{};
    c.execUpper(0x0087B8FFu);
    c.execLower(0x81FB1B3Cu, M, 4096u, gs_, mem_, 0x0087B8FFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S551;
S505:
    VU0N_COV(0x658u);
    // 0x658  MUL.xyzw vf26, vf5, vf5 | MR32.xyzw vf1, vf0
    o = Out{};
    c.execUpper(0x01E52EAAu);
    c.execLower(0x81E1033Du, M, 4096u, gs_, mem_, 0x01E52EAAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S552;
    goto S553;
S506:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S554;
S507:
    VU0N_COV(0x5e8u);
    // 0x5e8  NOP | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 191;
    goto S555;
S508:
    VU0N_COV(0x590u);
    commitF(1);
    commitF(0);
    // 0x590  MUL.xyzw vf24, vf21, vf21 | ILW.x vi15, 120(vi2)
    o = Out{};
    c.execUpper(0x01F5AE2Au);
    c.execLower(0x090F1078u, M, 4096u, gs_, mem_, 0x01F5AE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S556;
S509:
    VU0N_COV(0x7b8u);
    // 0x7b8  MULAx.xyzw ACC, vf22, vf24x | MOVE.xyzw vf31, vf12
    o = Out{};
    c.execUpper(0x01F8B1BCu);
    c.execLower(0x81FF633Cu, M, 4096u, gs_, mem_, 0x01F8B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S557;
S510:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S558;
S511:
    VU0N_COV(0x890u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x890  CLIPw.xyz vf24, vf25w | FMAND vi11, vi11
    o = Out{};
    c.execUpper(0x01D9C1FFu);
    c.execLower(0x340B5800u, M, 4096u, gs_, mem_, 0x01D9C1FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (tk) goto S559;
    goto S560;
S512:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf22, vf31y | IADDIU vi4, vi0, 0x80
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01FFB0BDu);
    c.execLower(0x10040080u, M, 4096u, gs_, mem_, 0x01FFB0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S561;
S513:
    VU0N_COV(0xb08u);
    // 0xb08  NOP | IADDI vi4, vi0, 2
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x800400B2u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S562;
S514:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S515:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S563;
S516:
    VU0N_COV(0xcb8u);
    // 0xcb8  ADDx.xy vf2, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01880080u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S564;
S517:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    goto S565;
S518:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S565;
S519:
    VU0N_COV(0xdb8u);
    // 0xdb8  MADDAz.xyzw ACC, vf29, vf7z | NOP
    o = Out{};
    c.execUpper(0x01E7E8BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S566;
S520:
    VU0N_COV(0x2b0u);
    // 0x2b0  MADDAz.xy ACC, vf22, vf25z | JR vi15
    o = Out{};
    c.execUpper(0x0199B0BEu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S567;
S521:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S568;
S522:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S569;
S523:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S570;
S524:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S571;
S525:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S572;
S526:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S573;
S527:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S574;
S528:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S575;
S529:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S576;
S530:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S577;
S531:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S578;
S532:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S579;
S533:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S580;
S534:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S581;
S535:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S582;
S536:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S583;
S537:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S584;
S538:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S585;
S539:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S586;
S540:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S587;
S541:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S588;
S542:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S589;
S543:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S590;
S544:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S591;
S545:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S592;
S546:
    VU0N_COV(0x230u);
    // 0x230  NOP | SQ.xyzw vf28, 17(vi14)
    o = Out{};
    c.execLower(0x03EEE011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S593;
S547:
    VU0N_COV(0x498u);
    // 0x498  NOP | LQ.xyzw vf28, 81(vi0)
    o = Out{};
    c.execLower(0x01FC0051u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S594;
S548:
    VU0N_COV(0x370u);
    // 0x370  NOP | FMAND vi11, vi10
    o = Out{};
    c.execLower(0x340B5000u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S595;
    goto S596;
S549:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S550:
    VU0N_COV(0x508u);
    // 0x508  NOP | LQ.xyzw vf28, 49(vi0)
    o = Out{};
    c.execLower(0x01FC0031u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S597;
S551:
    VU0N_COV(0x750u);
    // 0x750  MADDAx.y ACC, vf23, vf2x | MOVE.xyzw vf28, vf4
    o = Out{};
    c.execUpper(0x0082B8BCu);
    c.execLower(0x81FC233Cu, M, 4096u, gs_, mem_, 0x0082B8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S598;
S552:
    VU0N_COV(0x6d8u);
    commitF(2);
    // 0x6d8  ABS.xyz vf25, vf24 | NOP
    o = Out{};
    c.execUpper(0x01D9C1FDu);
    commitF(1);
    goto S599;
S553:
    VU0N_COV(0x660u);
    // 0x660  ADD.xyzw vf24, vf10, vf0 | IBGTZ vi6, 0x6d8
    o = Out{};
    c.execUpper(0x01E05628u);
    tk = (int16_t)S.vi[6] > 0;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S600;
S554:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S601;
    goto S602;
S555:
    VU0N_COV(0x5f0u);
    // 0x5f0  NOP | LQ.xyzw vf29, 82(vi0)
    o = Out{};
    c.execLower(0x01FD0052u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S603;
    case 0x270u: goto S604;
    case 0x2c0u: goto S605;
    case 0x300u: goto S606;
    case 0x428u: goto S607;
    case 0x458u: goto S608;
    case 0x4b8u: goto S609;
    case 0x4c8u: goto S610;
    case 0x528u: goto S611;
    case 0x538u: goto S612;
    case 0x5b0u: goto S613;
    case 0x5f8u: goto S614;
    case 0x618u: goto S615;
    case 0x780u: goto S616;
    case 0x7d8u: goto S617;
    case 0x830u: goto S618;
    case 0x840u: goto S619;
    case 0x858u: goto S620;
    case 0x918u: goto S621;
    case 0xad0u: goto S622;
    case 0xc80u: goto S623;
    case 0xd10u: goto S624;
    case 0xd20u: goto S625;
    case 0xd50u: goto S626;
    case 0xd80u: goto S627;
    default: return false; // a jump the translation doesn't know
    }
S556:
    VU0N_COV(0x598u);
    commitF(0);
    // 0x598  MULAx.w ACC, vf0, vf24x | MOVE.xyzw vf31, vf7
    o = Out{};
    c.execUpper(0x003801BCu);
    c.execLower(0x81FF3B3Cu, M, 4096u, gs_, mem_, 0x003801BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S628;
S557:
    VU0N_COV(0x7c0u);
    // 0x7c0  MADDAy.xyzw ACC, vf22, vf24y | IADDIU vi14, vi0, 0x40
    bkn = S.vi[14];
    o = Out{};
    c.execUpper(0x01F8B0BDu);
    c.execLower(0x100E0040u, M, 4096u, gs_, mem_, 0x01F8B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S629;
S558:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S630;
S559:
    VU0N_COV(0x8f0u);
    // 0x8f0  ADDAx.xyzw ACC, vf30, vf0x | IBEQ vi11, vi0, 0x908
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    tk = (int16_t)0 == (int16_t)S.vi[11];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S631;
S560:
    VU0N_COV(0x898u);
    // 0x898  ADDAx.xyzw ACC, vf22, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S632;
S561:
    VU0N_COV(0x958u);
    // 0x958  MADDz.xyz vf31, vf22, vf31z | IADDIU vi5, vi0, 0x44
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01DFB7CAu);
    c.execLower(0x10050044u, M, 4096u, gs_, mem_, 0x01DFB7CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S633;
S562:
    VU0N_COV(0xb10u);
    commitF(1);
    commitF(0);
    // 0xb10  CLIPw.xyz vf24, vf24w | MOVE.xyzw vf25, vf25
    o = Out{};
    c.execUpper(0x01D8C1FFu);
    c.execLower(0x81F9CB3Cu, M, 4096u, gs_, mem_, 0x01D8C1FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S634;
S563:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S635;
S564:
    VU0N_COV(0xcc0u);
    // 0xcc0  ADDw.z vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x00473083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S636;
    goto S637;
S565:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S566:
    VU0N_COV(0xdc0u);
    // 0xdc0  MADDw.xyzw vf2, vf6, vf0w | B 0x810
    o = Out{};
    c.execUpper(0x01E0308Bu);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S638;
S567:
    VU0N_COV(0x2b8u);
    // 0x2b8  MADDAx.xy ACC, vf26, vf24x | NOP
    o = Out{};
    c.execUpper(0x0198D0BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S179;
    case 0x270u: goto S180;
    case 0x2c0u: goto S181;
    case 0x300u: goto S182;
    case 0x428u: goto S183;
    case 0x458u: goto S184;
    case 0x4b8u: goto S185;
    case 0x4c8u: goto S186;
    case 0x528u: goto S187;
    case 0x538u: goto S188;
    case 0x5b0u: goto S189;
    case 0x5f8u: goto S190;
    case 0x618u: goto S191;
    case 0x780u: goto S192;
    case 0x7d8u: goto S193;
    case 0x830u: goto S194;
    case 0x840u: goto S195;
    case 0x858u: goto S196;
    case 0x918u: goto S197;
    case 0xad0u: goto S198;
    case 0xc80u: goto S199;
    case 0xd10u: goto S200;
    case 0xd20u: goto S201;
    case 0xd50u: goto S202;
    case 0xd80u: goto S203;
    default: return false; // a jump the translation doesn't know
    }
S568:
    VU0N_COV(0x258u);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S569:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S393;
S570:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S394;
S571:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S395;
S572:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S396;
S573:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S397;
S574:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S398;
S575:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S399;
    goto S400;
S576:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S401;
S577:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S402;
    goto S403;
S578:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S404;
S579:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S405;
S580:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S406;
    goto S407;
S581:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S408;
S582:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S409;
S583:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S259;
    case 0x270u: goto S260;
    case 0x2c0u: goto S261;
    case 0x300u: goto S262;
    case 0x428u: goto S263;
    case 0x458u: goto S264;
    case 0x4b8u: goto S265;
    case 0x4c8u: goto S266;
    case 0x528u: goto S267;
    case 0x538u: goto S268;
    case 0x5b0u: goto S269;
    case 0x5f8u: goto S270;
    case 0x618u: goto S271;
    case 0x780u: goto S272;
    case 0x7d8u: goto S273;
    case 0x830u: goto S274;
    case 0x840u: goto S275;
    case 0x858u: goto S276;
    case 0x918u: goto S277;
    case 0xad0u: goto S278;
    case 0xc80u: goto S279;
    case 0xd10u: goto S280;
    case 0xd20u: goto S281;
    case 0xd50u: goto S282;
    case 0xd80u: goto S283;
    default: return false; // a jump the translation doesn't know
    }
S584:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S410;
S585:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    if (++loops > kLoopLimit) return false;
    goto S411;
S586:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S412;
S587:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S413;
S588:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S414;
S589:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S415;
S590:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S416;
S591:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    if (++loops > kLoopLimit) return false;
    goto S417;
S592:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    if (++loops > kLoopLimit) return false;
    goto S418;
S593:
    VU0N_COV(0x238u);
    // 0x238  NOP | SQ.xyzw vf29, 18(vi14)
    o = Out{};
    c.execLower(0x03EEE812u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S639;
S594:
    VU0N_COV(0x4a0u);
    // 0x4a0  NOP | LQ.xyzw vf29, 82(vi0)
    o = Out{};
    c.execLower(0x01FD0052u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S640;
S595:
    VU0N_COV(0x388u);
    // 0x388  SUBAy.x ACC, vf14, vf13y | NOP
    o = Out{};
    c.execUpper(0x010D707Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S641;
S596:
    VU0N_COV(0x378u);
    // 0x378  NOP | IBEQ vi11, vi0, 0x3e0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[11];
    commitF(1);
    goto S642;
S597:
    VU0N_COV(0x510u);
    // 0x510  NOP | LQ.xyzw vf29, 50(vi0)
    o = Out{};
    c.execLower(0x01FD0032u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S643;
S598:
    VU0N_COV(0x758u);
    // 0x758  MADD.y vf2, vf22, vf2 | MOVE.xyzw vf29, vf5
    o = Out{};
    c.execUpper(0x0082B0A9u);
    c.execLower(0x81FD2B3Cu, M, 4096u, gs_, mem_, 0x0082B0A9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S644;
S599:
    VU0N_COV(0x6e0u);
    commitF(0);
    // 0x6e0  OPMULA.xyz ACC, vf25, vf22 | IADDIU vi10, vi0, 0xd8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01D6CAFEu);
    c.execLower(0x100A00D8u, M, 4096u, gs_, mem_, 0x01D6CAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S645;
S600:
    VU0N_COV(0x668u);
    // 0x668  MUL.xyzw vf26, vf10, vf10 | NOP
    o = Out{};
    c.execUpper(0x01EA56AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S646;
    goto S647;
S601:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S648;
S602:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S649;
S603:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S650;
S604:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S30;
S605:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S651;
S606:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S652;
S607:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S653;
S608:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S654;
S609:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S655;
S610:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S656;
S611:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S657;
S612:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S658;
S613:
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
    goto S39;
S614:
    VU0N_COV(0x5f8u);
    commitQ();
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S40;
S615:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S659;
S616:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S660;
S617:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S661;
S618:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S44;
S619:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S662;
S620:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S46;
S621:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S663;
S622:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S664;
S623:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S665;
S624:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S666;
S625:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S667;
S626:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S668;
S627:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S669;
S628:
    VU0N_COV(0x5a0u);
    // 0x5a0  MADDAy.w ACC, vf22, vf24y | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x0038B0BDu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 182;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S670;
S629:
    VU0N_COV(0x7c8u);
    // 0x7c8  MADDz.w vf3, vf22, vf24z | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x0038B0CAu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 251;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S671;
S630:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S631:
    VU0N_COV(0x8f8u);
    // 0x8f8  ADD.xyzw vf13, vf21, vf0 | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB68u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S672;
    goto S673;
S632:
    VU0N_COV(0x8a0u);
    // 0x8a0  MSUB.w vf24, vf24, vf24 | NOP
    o = Out{};
    c.execUpper(0x0038C62Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S674;
S633:
    VU0N_COV(0x960u);
    // 0x960  OPMULA.xyz ACC, vf24, vf22 | IADDIU vi6, vi0, 0x20
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x01D6C2FEu);
    c.execLower(0x10060020u, M, 4096u, gs_, mem_, 0x01D6C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S675;
S634:
    VU0N_COV(0xb18u);
    commitC(0);
    // 0xb18  SUB.xyzw vf0, vf25, vf25 | FCGET vi10
    o = Out{};
    c.execUpper(0x01F9C82Cu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x380A0000u, M, 4096u, gs_, mem_, 0x01F9C82Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S676;
S635:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S636:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S677;
S637:
    VU0N_COV(0xcc8u);
    // 0xcc8  ADDx.xyzw vf2, vf0, vf8x | FCAND vi1, 0x000002
    o = Out{};
    c.execUpper(0x01E80080u);
    c.execLower(0x24000002u, M, 4096u, gs_, mem_, 0x01E80080u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S678;
S638:
    VU0N_COV(0xdc8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xdc8  SUB.xyzw vf1, vf1, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2086Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S485;
S639:
    VU0N_COV(0x240u);
    // 0x240  NOP | JR vi11
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    goto S679;
S640:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    goto S680;
S641:
    VU0N_COV(0x390u);
    // 0x390  MSUBw.x vf0, vf2, vf0w | MOVE.xyzw vf24, vf24
    o = Out{};
    c.execUpper(0x0100100Fu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F8C33Cu, M, 4096u, gs_, mem_, 0x0100100Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    goto S681;
S642:
    VU0N_COV(0x380u);
    // 0x380  MADD.xy vf2, vf0, vf0 | MOVE.xyzw vf1, vf21
    o = Out{};
    c.execUpper(0x018000A9u);
    c.execLower(0x81E1AB3Cu, M, 4096u, gs_, mem_, 0x018000A9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (tk) goto S682;
    goto S683;
S643:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    goto S684;
S644:
    VU0N_COV(0x760u);
    // 0x760  SUBAw.x ACC, vf2, vf7w | MOVE.xyzw vf30, vf6
    o = Out{};
    c.execUpper(0x0107107Fu);
    c.execLower(0x81FE333Cu, M, 4096u, gs_, mem_, 0x0107107Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S685;
S645:
    VU0N_COV(0x6e8u);
    // 0x6e8  OPMSUB.xyz vf25, vf22, vf25 | IADDIU vi11, vi0, 0x40
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01D9B66Eu);
    c.execLower(0x100B0040u, M, 4096u, gs_, mem_, 0x01D9B66Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S686;
S646:
    VU0N_COV(0x6d8u);
    commitF(2);
    commitF(1);
    // 0x6d8  ABS.xyz vf25, vf24 | NOP
    o = Out{};
    c.execUpper(0x01D9C1FDu);
    commitF(0);
    goto S687;
S647:
    VU0N_COV(0x670u);
    // 0x670  SUB.xyzw vf1, vf6, vf11 | NOP
    o = Out{};
    c.execUpper(0x01EB306Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S688;
S648:
    VU0N_COV(0x570u);
    // 0x570  ADDx.xyzw vf31, vf7, vf0x | LQ.xyzw vf25, 64(vi9)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x01F94840u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S689;
S649:
    VU0N_COV(0x630u);
    // 0x630  NOP | IBGTZ vi8, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[8] > 0;
    goto S690;
S650:
    VU0N_COV(0x258u);
    commitF(0);
    commitQ();
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S651:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S691;
S652:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S692;
S653:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S693;
S654:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S694;
S655:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S695;
S656:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S696;
    goto S697;
S657:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S698;
S658:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S699;
    goto S700;
S659:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S701;
    goto S702;
S660:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S703;
S661:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S704;
S662:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S705;
S663:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S706;
S664:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S707;
S665:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S708;
S666:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S709;
S667:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S710;
S668:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S711;
S669:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S712;
S670:
    VU0N_COV(0x5a8u);
    // 0x5a8  MADDz.w vf21, vf22, vf24z | NOP
    o = Out{};
    c.execUpper(0x0038B54Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S713;
    case 0x270u: goto S714;
    case 0x2c0u: goto S715;
    case 0x300u: goto S716;
    case 0x428u: goto S717;
    case 0x458u: goto S718;
    case 0x4b8u: goto S719;
    case 0x4c8u: goto S720;
    case 0x528u: goto S721;
    case 0x538u: goto S722;
    case 0x5b0u: goto S723;
    case 0x5f8u: goto S724;
    case 0x618u: goto S725;
    case 0x780u: goto S726;
    case 0x7d8u: goto S727;
    case 0x830u: goto S728;
    case 0x840u: goto S729;
    case 0x858u: goto S730;
    case 0x918u: goto S731;
    case 0xad0u: goto S732;
    case 0xc80u: goto S733;
    case 0xd10u: goto S734;
    case 0xd20u: goto S735;
    case 0xd50u: goto S736;
    case 0xd80u: goto S737;
    default: return false; // a jump the translation doesn't know
    }
S671:
    VU0N_COV(0x7d0u);
    // 0x7d0  NOP | IADDI vi13, vi0, 1
    bkn = S.vi[13];
    o = Out{};
    c.execLower(0x800D0072u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    switch (jt) {
    case 0x250u: goto S738;
    case 0x270u: goto S739;
    case 0x2c0u: goto S740;
    case 0x300u: goto S741;
    case 0x428u: goto S742;
    case 0x458u: goto S743;
    case 0x4b8u: goto S744;
    case 0x4c8u: goto S745;
    case 0x528u: goto S746;
    case 0x538u: goto S747;
    case 0x5b0u: goto S748;
    case 0x5f8u: goto S749;
    case 0x618u: goto S750;
    case 0x780u: goto S751;
    case 0x7d8u: goto S752;
    case 0x830u: goto S753;
    case 0x840u: goto S754;
    case 0x858u: goto S755;
    case 0x918u: goto S756;
    case 0xad0u: goto S757;
    case 0xc80u: goto S758;
    case 0xd10u: goto S759;
    case 0xd20u: goto S760;
    case 0xd50u: goto S761;
    case 0xd80u: goto S762;
    default: return false; // a jump the translation doesn't know
    }
S672:
    VU0N_COV(0x908u);
    // 0x908  ADDx.xyzw vf18, vf14, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E07480u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S763;
S673:
    VU0N_COV(0x900u);
    // 0x900  MSUBx.xyzw vf14, vf29, vf31x | NOP
    o = Out{};
    c.execUpper(0x01FFEB8Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S764;
S674:
    VU0N_COV(0x8a8u);
    // 0x8a8  ADDAx.xyzw ACC, vf21, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0A83Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitC(0);
    goto S765;
S675:
    VU0N_COV(0x968u);
    // 0x968  OPMSUB.xyz vf25, vf22, vf24 | IADD vi10, vi0, vi0
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01D8B66Eu);
    c.execLower(0x800002B0u, M, 4096u, gs_, mem_, 0x01D8B66Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S766;
S676:
    VU0N_COV(0xb20u);
    // 0xb20  SUB.xyzw vf18, vf0, vf0 | LQ.xyzw vf26, 152(vi10)
    o = Out{};
    c.execUpper(0x01E004ACu);
    c.execLower(0x01FA5098u, M, 4096u, gs_, mem_, 0x01E004ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S767;
S677:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S768;
S678:
    VU0N_COV(0xcd0u);
    // 0xcd0  SUBx.yz vf1, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x00C80044u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S769;
S679:
    VU0N_COV(0x248u);
    // 0x248  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S4;
    case 0x270u: goto S5;
    case 0x2c0u: goto S6;
    case 0x300u: goto S7;
    case 0x428u: goto S8;
    case 0x458u: goto S9;
    case 0x4b8u: goto S10;
    case 0x4c8u: goto S11;
    case 0x528u: goto S12;
    case 0x538u: goto S13;
    case 0x5b0u: goto S14;
    case 0x5f8u: goto S15;
    case 0x618u: goto S16;
    case 0x780u: goto S17;
    case 0x7d8u: goto S18;
    case 0x830u: goto S19;
    case 0x840u: goto S20;
    case 0x858u: goto S21;
    case 0x918u: goto S22;
    case 0xad0u: goto S23;
    case 0xc80u: goto S24;
    case 0xd10u: goto S25;
    case 0xd20u: goto S26;
    case 0xd50u: goto S27;
    case 0xd80u: goto S28;
    default: return false; // a jump the translation doesn't know
    }
S680:
    VU0N_COV(0x4b0u);
    // 0x4b0  NOP | LQ.xyzw vf21, 32(vi8)
    o = Out{};
    c.execLower(0x01F54020u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S770;
    case 0x270u: goto S771;
    case 0x2c0u: goto S772;
    case 0x300u: goto S773;
    case 0x428u: goto S774;
    case 0x458u: goto S775;
    case 0x4b8u: goto S776;
    case 0x4c8u: goto S777;
    case 0x528u: goto S778;
    case 0x538u: goto S779;
    case 0x5b0u: goto S780;
    case 0x5f8u: goto S781;
    case 0x618u: goto S782;
    case 0x780u: goto S783;
    case 0x7d8u: goto S784;
    case 0x830u: goto S785;
    case 0x840u: goto S786;
    case 0x858u: goto S787;
    case 0x918u: goto S788;
    case 0xad0u: goto S789;
    case 0xc80u: goto S790;
    case 0xd10u: goto S791;
    case 0xd20u: goto S792;
    case 0xd50u: goto S793;
    case 0xd80u: goto S794;
    default: return false; // a jump the translation doesn't know
    }
S681:
    VU0N_COV(0x398u);
    // 0x398  SUBAx.y ACC, vf0, vf14x | NOP
    o = Out{};
    c.execUpper(0x008E007Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S795;
S682:
    VU0N_COV(0x3e0u);
    commitF(0);
    // 0x3e0  SUBAw.x ACC, vf2, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x0107107Fu);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S796;
S683:
    VU0N_COV(0x388u);
    // 0x388  SUBAy.x ACC, vf14, vf13y | NOP
    o = Out{};
    c.execUpper(0x010D707Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S797;
S684:
    VU0N_COV(0x520u);
    // 0x520  NOP | LQ.xyzw vf21, 64(vi8)
    o = Out{};
    c.execLower(0x01F54040u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S770;
    case 0x270u: goto S771;
    case 0x2c0u: goto S772;
    case 0x300u: goto S773;
    case 0x428u: goto S774;
    case 0x458u: goto S775;
    case 0x4b8u: goto S776;
    case 0x4c8u: goto S777;
    case 0x528u: goto S778;
    case 0x538u: goto S779;
    case 0x5b0u: goto S780;
    case 0x5f8u: goto S781;
    case 0x618u: goto S782;
    case 0x780u: goto S783;
    case 0x7d8u: goto S784;
    case 0x830u: goto S785;
    case 0x840u: goto S786;
    case 0x858u: goto S787;
    case 0x918u: goto S788;
    case 0xad0u: goto S789;
    case 0xc80u: goto S790;
    case 0xd10u: goto S791;
    case 0xd20u: goto S792;
    case 0xd50u: goto S793;
    case 0xd80u: goto S794;
    default: return false; // a jump the translation doesn't know
    }
S685:
    VU0N_COV(0x768u);
    // 0x768  MSUBw.x vf2, vf22, vf12w | IADDIU vi14, vi0, 0x20
    bkn = S.vi[14];
    o = Out{};
    c.execUpper(0x010CB08Fu);
    c.execLower(0x100E0020u, M, 4096u, gs_, mem_, 0x010CB08Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S798;
S686:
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
    goto S799;
S687:
    VU0N_COV(0x6e0u);
    // 0x6e0  OPMULA.xyz ACC, vf25, vf22 | IADDIU vi10, vi0, 0xd8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01D6CAFEu);
    c.execLower(0x100A00D8u, M, 4096u, gs_, mem_, 0x01D6CAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S645;
S688:
    VU0N_COV(0x678u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x678  MUL.xyzw vf24, vf1, vf1 | NOP
    o = Out{};
    c.execUpper(0x01E10E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S800;
S689:
    VU0N_COV(0x578u);
    // 0x578  NOP | LQ.xyzw vf27, 48(vi0)
    o = Out{};
    c.execLower(0x01FB0030u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S801;
S690:
    VU0N_COV(0x638u);
    // 0x638  NOP | ISUBIU vi8, vi8, 0x1
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S802;
    goto S803;
S691:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    commitQ();
    goto S804;
S692:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    commitQ();
    goto S805;
S693:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S806;
S694:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S807;
S695:
    VU0N_COV(0x340u);
    commitF(0);
    commitQ();
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S696:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    goto S808;
S697:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S809;
S698:
    VU0N_COV(0x340u);
    commitF(0);
    commitQ();
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S699:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    goto S810;
S700:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    goto S811;
S701:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S812;
S702:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S813;
S703:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S814;
S704:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S815;
S705:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S816;
    case 0x270u: goto S817;
    case 0x2c0u: goto S818;
    case 0x300u: goto S819;
    case 0x428u: goto S820;
    case 0x458u: goto S821;
    case 0x4b8u: goto S822;
    case 0x4c8u: goto S823;
    case 0x528u: goto S824;
    case 0x538u: goto S825;
    case 0x5b0u: goto S826;
    case 0x5f8u: goto S827;
    case 0x618u: goto S828;
    case 0x780u: goto S829;
    case 0x7d8u: goto S830;
    case 0x830u: goto S831;
    case 0x840u: goto S832;
    case 0x858u: goto S833;
    case 0x918u: goto S834;
    case 0xad0u: goto S835;
    case 0xc80u: goto S836;
    case 0xd10u: goto S837;
    case 0xd20u: goto S838;
    case 0xd50u: goto S839;
    case 0xd80u: goto S840;
    default: return false; // a jump the translation doesn't know
    }
S706:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S841;
S707:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    commitQ();
    goto S842;
S708:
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
    goto S174;
S709:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S843;
S710:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S844;
S711:
    VU0N_COV(0xd60u);
    commitQ();
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S712:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    goto S845;
S713:
    VU0N_COV(0x250u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S29;
S714:
    VU0N_COV(0x270u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S715:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S846;
S716:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S847;
S717:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S848;
S718:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S849;
S719:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S850;
S720:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    goto S851;
S721:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S852;
S722:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    goto S853;
S723:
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
    goto S39;
S724:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S854;
S725:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S855;
S726:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S856;
S727:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S857;
S728:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S858;
S729:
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
    goto S45;
S730:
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
    goto S46;
S731:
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
    goto S47;
S732:
    VU0N_COV(0xad0u);
    commitF(2);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S859;
S733:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S860;
S734:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S861;
S735:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S862;
S736:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S863;
S737:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S864;
S738:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S865;
S739:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S866;
S740:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S867;
S741:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S868;
S742:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S869;
S743:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S870;
S744:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S871;
S745:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(1);
    goto S872;
S746:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S873;
S747:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(1);
    goto S874;
S748:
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
    goto S875;
S749:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S876;
S750:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(1);
    goto S877;
S751:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S878;
S752:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S879;
S753:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S880;
S754:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S881;
S755:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S882;
S756:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S883;
S757:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S884;
S758:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(1);
    goto S885;
S759:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S886;
S760:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(1);
    goto S887;
S761:
    VU0N_COV(0xd50u);
    commitF(1);
    commitF(0);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S52;
S762:
    VU0N_COV(0xd80u);
    commitF(1);
    commitF(0);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S53;
S763:
    VU0N_COV(0x910u);
    // 0x910  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x250u: goto S888;
    case 0x270u: goto S889;
    case 0x2c0u: goto S890;
    case 0x300u: goto S891;
    case 0x428u: goto S892;
    case 0x458u: goto S893;
    case 0x4b8u: goto S894;
    case 0x4c8u: goto S895;
    case 0x528u: goto S896;
    case 0x538u: goto S897;
    case 0x5b0u: goto S898;
    case 0x5f8u: goto S899;
    case 0x618u: goto S900;
    case 0x780u: goto S901;
    case 0x7d8u: goto S902;
    case 0x830u: goto S903;
    case 0x840u: goto S904;
    case 0x858u: goto S905;
    case 0x918u: goto S906;
    case 0xad0u: goto S907;
    case 0xc80u: goto S908;
    case 0xd10u: goto S909;
    case 0xd20u: goto S910;
    case 0xd50u: goto S911;
    case 0xd80u: goto S912;
    default: return false; // a jump the translation doesn't know
    }
S764:
    VU0N_COV(0x908u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x908  ADDx.xyzw vf18, vf14, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E07480u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S913;
S765:
    VU0N_COV(0x8b0u);
    // 0x8b0  MSUBx.xyzw vf13, vf29, vf24x | FCAND vi1, 0x000012
    o = Out{};
    c.execUpper(0x01F8EB4Cu);
    c.execLower(0x24000012u, M, 4096u, gs_, mem_, 0x01F8EB4Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S914;
S766:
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
    goto S915;
S767:
    VU0N_COV(0xb28u);
    commitF(1);
    commitF(0);
    // 0xb28  NOP | MTIR vi10, vf26x
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x800AD3FCu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S916;
S768:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S769:
    VU0N_COV(0xcd8u);
    // 0xcd8  SUBw.x vf1, vf6, vf7w | FCAND vi1, 0x000008
    o = Out{};
    c.execUpper(0x01073047u);
    c.execLower(0x24000008u, M, 4096u, gs_, mem_, 0x01073047u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S917;
    goto S918;
S770:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S29;
S771:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S30;
S772:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S31;
S773:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S32;
S774:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S356;
S775:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S357;
S776:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S358;
S777:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S359;
S778:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S360;
S779:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S361;
S780:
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
    goto S39;
S781:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S362;
S782:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S363;
S783:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S364;
S784:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S365;
S785:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S919;
S786:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S45;
S787:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S46;
S788:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S47;
S789:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S367;
S790:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S368;
S791:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S369;
S792:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S370;
S793:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S371;
S794:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S372;
S795:
    VU0N_COV(0x3a0u);
    // 0x3a0  MSUBw.xyzw vf0, vf22, vf15w | NOP
    o = Out{};
    c.execUpper(0x01EFB00Fu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S920;
S796:
    VU0N_COV(0x3e8u);
    // 0x3e8  MSUBw.x vf2, vf22, vf12w | NOP
    o = Out{};
    c.execUpper(0x010CB08Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S921;
S797:
    VU0N_COV(0x390u);
    commitF(1);
    // 0x390  MSUBw.x vf0, vf2, vf0w | MOVE.xyzw vf24, vf24
    o = Out{};
    c.execUpper(0x0100100Fu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F8C33Cu, M, 4096u, gs_, mem_, 0x0100100Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(1);
    goto S922;
S798:
    VU0N_COV(0x770u);
    // 0x770  SUB.xyzw vf21, vf0, vf1 | JALR vi15, vi15
    o = Out{};
    c.execUpper(0x01E1056Cu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu; S.vi[15] = 240;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S923;
S799:
    VU0N_COV(0x6f8u);
    // 0x6f8  SUBz.w vf26, vf22, vf26z | IBEQ vi10, vi11, 0x728
    o = Out{};
    c.execUpper(0x003AB686u);
    tk = (int16_t)S.vi[11] == (int16_t)S.vi[10];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S924;
S800:
    VU0N_COV(0x680u);
    // 0x680  MUL.xyzw vf25, vf1, vf11 | NOP
    o = Out{};
    c.execUpper(0x01EB0E6Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S925;
S801:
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
    goto S476;
S802:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S119;
S803:
    VU0N_COV(0x640u);
    // 0x640  NOP | IBGTZ vi1, 0x740
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[1] > 0;
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S375;
S804:
    VU0N_COV(0x2d8u);
    commitF(1);
    commitF(0);
    // 0x2d8  MINIy.x vf25, vf24, vf24y | NOP
    o = Out{};
    c.execUpper(0x0118C655u);
    if (++loops > kLoopLimit) return false;
    goto S205;
S805:
    VU0N_COV(0x318u);
    commitF(1);
    commitF(0);
    // 0x318  ABS.xyz vf24, vf25 | NOP
    o = Out{};
    c.execUpper(0x01D8C9FDu);
    if (++loops > kLoopLimit) return false;
    goto S206;
S806:
    VU0N_COV(0x440u);
    // 0x440  ADDx.xyzw vf30, vf11, vf0x | ISUBIU vi13, vi2, 0x1
    bkn = S.vi[13];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x120D1001u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S207;
S807:
    VU0N_COV(0x470u);
    // 0x470  ADDx.xyzw vf30, vf11, vf0x | IBEQ vi5, vi0, 0x4d8
    o = Out{};
    c.execUpper(0x01E05F80u);
    tk = (int16_t)0 == (int16_t)S.vi[5];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S208;
S808:
    VU0N_COV(0x4b0u);
    // 0x4b0  NOP | LQ.xyzw vf21, 32(vi8)
    o = Out{};
    c.execLower(0x01F54020u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitQ();
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S210;
    case 0x270u: goto S211;
    case 0x2c0u: goto S212;
    case 0x300u: goto S213;
    case 0x428u: goto S214;
    case 0x458u: goto S215;
    case 0x4b8u: goto S216;
    case 0x4c8u: goto S217;
    case 0x528u: goto S218;
    case 0x538u: goto S219;
    case 0x5b0u: goto S220;
    case 0x5f8u: goto S221;
    case 0x618u: goto S222;
    case 0x780u: goto S223;
    case 0x7d8u: goto S224;
    case 0x830u: goto S225;
    case 0x840u: goto S226;
    case 0x858u: goto S227;
    case 0x918u: goto S228;
    case 0xad0u: goto S229;
    case 0xc80u: goto S230;
    case 0xd10u: goto S231;
    case 0xd20u: goto S232;
    case 0xd50u: goto S233;
    case 0xd80u: goto S234;
    default: return false; // a jump the translation doesn't know
    }
S809:
    VU0N_COV(0x4e0u);
    // 0x4e0  ADDx.xyzw vf30, vf6, vf0x | IBEQ vi7, vi0, 0x548
    o = Out{};
    c.execUpper(0x01E03780u);
    tk = (int16_t)0 == (int16_t)S.vi[7];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S235;
S810:
    VU0N_COV(0x520u);
    // 0x520  NOP | LQ.xyzw vf21, 64(vi8)
    o = Out{};
    c.execLower(0x01F54040u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitQ();
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S210;
    case 0x270u: goto S211;
    case 0x2c0u: goto S212;
    case 0x300u: goto S213;
    case 0x428u: goto S214;
    case 0x458u: goto S215;
    case 0x4b8u: goto S216;
    case 0x4c8u: goto S217;
    case 0x528u: goto S218;
    case 0x538u: goto S219;
    case 0x5b0u: goto S220;
    case 0x5f8u: goto S221;
    case 0x618u: goto S222;
    case 0x780u: goto S223;
    case 0x7d8u: goto S224;
    case 0x830u: goto S225;
    case 0x840u: goto S226;
    case 0x858u: goto S227;
    case 0x918u: goto S228;
    case 0xad0u: goto S229;
    case 0xc80u: goto S230;
    case 0xd10u: goto S231;
    case 0xd20u: goto S232;
    case 0xd50u: goto S233;
    case 0xd80u: goto S234;
    default: return false; // a jump the translation doesn't know
    }
S811:
    VU0N_COV(0x550u);
    // 0x550  NOP | ISUBIU vi8, vi4, 0x1
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12082001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitQ();
    if (++loops > kLoopLimit) return false;
    if (tk) goto S236;
    goto S237;
S812:
    VU0N_COV(0x570u);
    // 0x570  ADDx.xyzw vf31, vf7, vf0x | LQ.xyzw vf25, 64(vi9)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x01F94840u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S240;
S813:
    VU0N_COV(0x630u);
    // 0x630  NOP | IBGTZ vi8, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[8] > 0;
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S241;
S814:
    VU0N_COV(0x798u);
    // 0x798  ADDx.xyz vf5, vf15, vf0x | MOVE.xyzw vf27, vf8
    o = Out{};
    c.execUpper(0x01C07940u);
    c.execLower(0x81FB433Cu, M, 4096u, gs_, mem_, 0x01C07940u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S242;
S815:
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
    goto S243;
S816:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S293;
S817:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S294;
S818:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S295;
S819:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S296;
S820:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S297;
S821:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S298;
S822:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S299;
S823:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S300;
S824:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S301;
S825:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S302;
S826:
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
    if (++loops > kLoopLimit) return false;
    goto S499;
S827:
    VU0N_COV(0x5f8u);
    commitF(2);
    commitQ();
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S926;
S828:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S305;
S829:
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
    goto S42;
S830:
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
    goto S43;
S831:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S306;
S832:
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
    goto S307;
S833:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S308;
S834:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S309;
S835:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S310;
S836:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S311;
S837:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S312;
S838:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S313;
S839:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S314;
S840:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S315;
S841:
    VU0N_COV(0x930u);
    commitF(0);
    commitQ();
    // 0x930  MULAx.xyzw ACC, vf24, vf21x | SQ.xyzw vf27, 56(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x03E0D838u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S317;
S842:
    VU0N_COV(0xae8u);
    // 0xae8  NOP | FCSET vi1, 0x000000
    o = Out{};
    c.execLower(0x22000000u, M, 4096u, gs_, mem_, 0x000002FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(1);
    goto S927;
S843:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S320;
S844:
    VU0N_COV(0xd38u);
    commitQ();
    // 0xd38  MADDAx.xyzw ACC, vf27, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E7D8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S321;
S845:
    VU0N_COV(0xd98u);
    // 0xd98  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitQ();
    if (++loops > kLoopLimit) return false;
    goto S323;
S846:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S928;
S847:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S929;
S848:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S930;
S849:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S931;
S850:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S932;
S851:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S933;
    goto S934;
S852:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S935;
S853:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S936;
    goto S937;
S854:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S938;
S855:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S939;
    goto S940;
S856:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S941;
S857:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S942;
S858:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S943;
    case 0x270u: goto S944;
    case 0x2c0u: goto S945;
    case 0x300u: goto S946;
    case 0x428u: goto S947;
    case 0x458u: goto S948;
    case 0x4b8u: goto S949;
    case 0x4c8u: goto S950;
    case 0x528u: goto S951;
    case 0x538u: goto S952;
    case 0x5b0u: goto S953;
    case 0x5f8u: goto S954;
    case 0x618u: goto S955;
    case 0x780u: goto S956;
    case 0x7d8u: goto S957;
    case 0x830u: goto S958;
    case 0x840u: goto S959;
    case 0x858u: goto S960;
    case 0x918u: goto S961;
    case 0xad0u: goto S962;
    case 0xc80u: goto S963;
    case 0xd10u: goto S964;
    case 0xd20u: goto S965;
    case 0xd50u: goto S966;
    case 0xd80u: goto S967;
    default: return false; // a jump the translation doesn't know
    }
S859:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S100;
S860:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S968;
S861:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S969;
S862:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S970;
S863:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S971;
S864:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S972;
S865:
    VU0N_COV(0x258u);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S866:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S55;
S867:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S56;
S868:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S57;
S869:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S58;
S870:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S59;
S871:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S60;
S872:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S61;
    goto S62;
S873:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S63;
S874:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S64;
    goto S65;
S875:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S66;
S876:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S67;
S877:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S68;
    goto S69;
S878:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S70;
S879:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S71;
S880:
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
    case 0x250u: goto S72;
    case 0x270u: goto S73;
    case 0x2c0u: goto S74;
    case 0x300u: goto S75;
    case 0x428u: goto S76;
    case 0x458u: goto S77;
    case 0x4b8u: goto S78;
    case 0x4c8u: goto S79;
    case 0x528u: goto S80;
    case 0x538u: goto S81;
    case 0x5b0u: goto S82;
    case 0x5f8u: goto S83;
    case 0x618u: goto S84;
    case 0x780u: goto S85;
    case 0x7d8u: goto S86;
    case 0x830u: goto S87;
    case 0x840u: goto S88;
    case 0x858u: goto S89;
    case 0x918u: goto S90;
    case 0xad0u: goto S91;
    case 0xc80u: goto S92;
    case 0xd10u: goto S93;
    case 0xd20u: goto S94;
    case 0xd50u: goto S95;
    case 0xd80u: goto S96;
    default: return false; // a jump the translation doesn't know
    }
S881:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S97;
S882:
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
    goto S98;
S883:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S99;
S884:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S100;
S885:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S101;
S886:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S102;
S887:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S103;
S888:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S495;
S889:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S496;
S890:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S497;
S891:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S498;
S892:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S973;
S893:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S974;
S894:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S975;
S895:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(1);
    goto S976;
S896:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S977;
S897:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(1);
    goto S978;
S898:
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
    if (++loops > kLoopLimit) return false;
    goto S499;
S899:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S926;
S900:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(1);
    goto S979;
S901:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S42;
S902:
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
    goto S43;
S903:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S980;
S904:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S500;
S905:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S501;
S906:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S502;
S907:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S981;
S908:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(1);
    goto S982;
S909:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S983;
S910:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(1);
    goto S984;
S911:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(1);
    goto S985;
S912:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(1);
    goto S986;
S913:
    VU0N_COV(0x910u);
    // 0x910  NOP | NOP
    o = Out{};
    switch (jt) {
    case 0x250u: goto S987;
    case 0x270u: goto S988;
    case 0x2c0u: goto S989;
    case 0x300u: goto S990;
    case 0x428u: goto S991;
    case 0x458u: goto S992;
    case 0x4b8u: goto S993;
    case 0x4c8u: goto S994;
    case 0x528u: goto S995;
    case 0x538u: goto S996;
    case 0x5b0u: goto S997;
    case 0x5f8u: goto S998;
    case 0x618u: goto S999;
    case 0x780u: goto S1000;
    case 0x7d8u: goto S1001;
    case 0x830u: goto S1002;
    case 0x840u: goto S1003;
    case 0x858u: goto S1004;
    case 0x918u: goto S1005;
    case 0xad0u: goto S1006;
    case 0xc80u: goto S1007;
    case 0xd10u: goto S1008;
    case 0xd20u: goto S1009;
    case 0xd50u: goto S1010;
    case 0xd80u: goto S1011;
    default: return false; // a jump the translation doesn't know
    }
S914:
    VU0N_COV(0x8b8u);
    // 0x8b8  ADDAx.xyzw ACC, vf30, vf0x | IBNE vi1, vi0, 0x8f0
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1012;
S915:
    VU0N_COV(0x978u);
    // 0x978  CLIPw.xyz vf31, vf26w | IBNE vi4, vi0, 0x990
    o = Out{};
    c.execUpper(0x01DAF9FFu);
    tk = (int16_t)0 != (int16_t)S.vi[4];
    cl[nc++ & 7u] = o.workingClip;
    goto S1013;
S916:
    VU0N_COV(0xb30u);
    // 0xb30  ADDA.xyzw ACC, vf0, vf30 | LQ.xyzw vf25, 216(vi10)
    o = Out{};
    c.execUpper(0x01FE02BCu);
    c.execLower(0x01F950D8u, M, 4096u, gs_, mem_, 0x01FE02BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1014;
S917:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S1015;
S918:
    VU0N_COV(0xce0u);
    // 0xce0  SUBx.xz vf1, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01480044u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1016;
S919:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S72;
    case 0x270u: goto S73;
    case 0x2c0u: goto S74;
    case 0x300u: goto S75;
    case 0x428u: goto S76;
    case 0x458u: goto S77;
    case 0x4b8u: goto S78;
    case 0x4c8u: goto S79;
    case 0x528u: goto S80;
    case 0x538u: goto S81;
    case 0x5b0u: goto S82;
    case 0x5f8u: goto S83;
    case 0x618u: goto S84;
    case 0x780u: goto S85;
    case 0x7d8u: goto S86;
    case 0x830u: goto S87;
    case 0x840u: goto S88;
    case 0x858u: goto S89;
    case 0x918u: goto S90;
    case 0xad0u: goto S91;
    case 0xc80u: goto S92;
    case 0xd10u: goto S93;
    case 0xd20u: goto S94;
    case 0xd50u: goto S95;
    case 0xd80u: goto S96;
    default: return false; // a jump the translation doesn't know
    }
S920:
    VU0N_COV(0x3a8u);
    commitF(2);
    // 0x3a8  ADD.xyzw vf0, vf24, vf24 | FMAND vi11, vi10
    o = Out{};
    c.execUpper(0x01F8C028u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x340B5000u, M, 4096u, gs_, mem_, 0x01F8C028u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(2);
    goto S1017;
S921:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    goto S1018;
S922:
    VU0N_COV(0x398u);
    // 0x398  SUBAx.y ACC, vf0, vf14x | NOP
    o = Out{};
    c.execUpper(0x008E007Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1019;
S923:
    VU0N_COV(0x778u);
    // 0x778  ADDx.xyzw vf31, vf7, vf0x | IADD vi13, vi0, vi0
    bkn = S.vi[13];
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x80000370u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S1020;
    case 0x270u: goto S1021;
    case 0x2c0u: goto S1022;
    case 0x300u: goto S1023;
    case 0x428u: goto S1024;
    case 0x458u: goto S1025;
    case 0x4b8u: goto S1026;
    case 0x4c8u: goto S1027;
    case 0x528u: goto S1028;
    case 0x538u: goto S1029;
    case 0x5b0u: goto S1030;
    case 0x5f8u: goto S1031;
    case 0x618u: goto S1032;
    case 0x780u: goto S1033;
    case 0x7d8u: goto S1034;
    case 0x830u: goto S1035;
    case 0x840u: goto S1036;
    case 0x858u: goto S1037;
    case 0x918u: goto S1038;
    case 0xad0u: goto S1039;
    case 0xc80u: goto S1040;
    case 0xd10u: goto S1041;
    case 0xd20u: goto S1042;
    case 0xd50u: goto S1043;
    case 0xd80u: goto S1044;
    default: return false; // a jump the translation doesn't know
    }
S924:
    VU0N_COV(0x700u);
    // 0x700  NOP | IADDIU vi10, vi0, 0x22
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A0022u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1045;
    goto S1046;
S925:
    VU0N_COV(0x688u);
    commitF(1);
    // 0x688  ADDAx.x ACC, vf0, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1047;
S926:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S67;
S927:
    VU0N_COV(0xaf0u);
    // 0xaf0  MULAx.xyzw ACC, vf24, vf21x | LQ.xyzw vf24, 3(vi0)
    o = Out{};
    c.execUpper(0x01F5C1BCu);
    c.execLower(0x01F80003u, M, 4096u, gs_, mem_, 0x01F5C1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S386;
S928:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S108;
S929:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S109;
S930:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S110;
S931:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S111;
S932:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S933:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S113;
S934:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S114;
S935:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S936:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S115;
S937:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S116;
S938:
    VU0N_COV(0x608u);
    commitF(2);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S494;
S939:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S119;
S940:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S120;
S941:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S121;
S942:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S122;
S943:
    VU0N_COV(0x250u);
    commitF(2);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S495;
S944:
    VU0N_COV(0x270u);
    commitF(2);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S496;
S945:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S125;
S946:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S947:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S127;
S948:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S949:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S129;
S950:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S951:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S131;
S952:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S132;
S953:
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
    goto S499;
S954:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S134;
S955:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S135;
S956:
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
    goto S42;
S957:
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
    goto S43;
S958:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S136;
S959:
    VU0N_COV(0x840u);
    commitF(2);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S500;
S960:
    VU0N_COV(0x858u);
    commitF(2);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S501;
S961:
    VU0N_COV(0x918u);
    commitF(2);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S502;
S962:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S140;
S963:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S141;
S964:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S142;
S965:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S143;
S966:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S144;
S967:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S145;
S968:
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
    goto S174;
S969:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S970:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S176;
S971:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S972:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S178;
S973:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S58;
S974:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S59;
S975:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S60;
S976:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S61;
    goto S62;
S977:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S63;
S978:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S64;
    goto S65;
S979:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S68;
    goto S69;
S980:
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
    case 0x250u: goto S72;
    case 0x270u: goto S73;
    case 0x2c0u: goto S74;
    case 0x300u: goto S75;
    case 0x428u: goto S76;
    case 0x458u: goto S77;
    case 0x4b8u: goto S78;
    case 0x4c8u: goto S79;
    case 0x528u: goto S80;
    case 0x538u: goto S81;
    case 0x5b0u: goto S82;
    case 0x5f8u: goto S83;
    case 0x618u: goto S84;
    case 0x780u: goto S85;
    case 0x7d8u: goto S86;
    case 0x830u: goto S87;
    case 0x840u: goto S88;
    case 0x858u: goto S89;
    case 0x918u: goto S90;
    case 0xad0u: goto S91;
    case 0xc80u: goto S92;
    case 0xd10u: goto S93;
    case 0xd20u: goto S94;
    case 0xd50u: goto S95;
    case 0xd80u: goto S96;
    default: return false; // a jump the translation doesn't know
    }
S981:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S100;
S982:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S101;
S983:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S102;
S984:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S103;
S985:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S104;
S986:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S105;
S987:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S495;
S988:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S496;
S989:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S497;
S990:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S498;
S991:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S973;
S992:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S974;
S993:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S975;
S994:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S976;
S995:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S977;
S996:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S978;
S997:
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
    goto S499;
S998:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S926;
S999:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S979;
S1000:
    VU0N_COV(0x780u);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S42;
S1001:
    VU0N_COV(0x7d8u);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S43;
S1002:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S980;
S1003:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S500;
S1004:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S501;
S1005:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S502;
S1006:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S981;
S1007:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S982;
S1008:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S983;
S1009:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S984;
S1010:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S985;
S1011:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S986;
S1012:
    VU0N_COV(0x8c0u);
    // 0x8c0  MSUBx.xyzw vf15, vf29, vf31x | NOP
    o = Out{};
    c.execUpper(0x01FFEBCCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S1048;
    goto S1049;
S1013:
    VU0N_COV(0x980u);
    // 0x980  NOP | FMAND vi5, vi5
    o = Out{};
    c.execLower(0x34052800u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1050;
    goto S1051;
S1014:
    VU0N_COV(0xb38u);
    // 0xb38  NOP | IBLTZ vi10, 0xb68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[10] < 0;
    goto S1052;
S1015:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S1053;
S1016:
    VU0N_COV(0xce8u);
    // 0xce8  SUBw.y vf1, vf6, vf7w | FCAND vi1, 0x000020
    o = Out{};
    c.execUpper(0x00873047u);
    c.execLower(0x24000020u, M, 4096u, gs_, mem_, 0x00873047u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S1054;
    goto S1055;
S1017:
    VU0N_COV(0x3b0u);
    // 0x3b0  NOP | IBNE vi11, vi0, 0x3d0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[11];
    commitF(1);
    goto S1056;
S1018:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S514;
S1019:
    VU0N_COV(0x3a0u);
    // 0x3a0  MSUBw.xyzw vf0, vf22, vf15w | NOP
    o = Out{};
    c.execUpper(0x01EFB00Fu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    if (++loops > kLoopLimit) return false;
    goto S920;
S1020:
    VU0N_COV(0x250u);
    commitF(2);
    commitF(1);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S29;
S1021:
    VU0N_COV(0x270u);
    commitF(2);
    commitF(1);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S30;
S1022:
    VU0N_COV(0x2c0u);
    commitF(2);
    commitF(1);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S31;
S1023:
    VU0N_COV(0x300u);
    commitF(2);
    commitF(1);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S32;
S1024:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1057;
S1025:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1058;
S1026:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1059;
S1027:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    goto S1060;
S1028:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1061;
S1029:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    goto S1062;
S1030:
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
    goto S39;
S1031:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1063;
S1032:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S1064;
S1033:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1065;
S1034:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1066;
S1035:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1067;
S1036:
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
    goto S45;
S1037:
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
    goto S46;
S1038:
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
    goto S47;
S1039:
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
    goto S48;
S1040:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S1068;
S1041:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1069;
S1042:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S1070;
S1043:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S1071;
S1044:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S1072;
S1045:
    VU0N_COV(0x728u);
    commitF(1);
    commitF(0);
    // 0x728  OPMULA.xyz ACC, vf24, vf1 | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01C1C2FEu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01C1C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    goto S1073;
S1046:
    VU0N_COV(0x708u);
    // 0x708  NOP | FMAND vi10, vi10
    o = Out{};
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S1074;
S1047:
    VU0N_COV(0x690u);
    // 0x690  MADDAy.x ACC, vf22, vf24y | NOP
    o = Out{};
    c.execUpper(0x0118B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1075;
S1048:
    VU0N_COV(0x8f0u);
    // 0x8f0  ADDAx.xyzw ACC, vf30, vf0x | IBEQ vi11, vi0, 0x908
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    tk = (int16_t)0 == (int16_t)S.vi[11];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1076;
S1049:
    VU0N_COV(0x8c8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x8c8  ADDx.xyzw vf18, vf15, vf0x | IBNE vi11, vi0, 0x8e0
    o = Out{};
    c.execUpper(0x01E07C80u);
    tk = (int16_t)0 != (int16_t)S.vi[11];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1077;
S1050:
    VU0N_COV(0x990u);
    // 0x990  NOP | IBEQ vi5, vi0, 0x9a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[5];
    goto S1078;
S1051:
    VU0N_COV(0x988u);
    // 0x988  NOP | IADDIU vi10, vi10, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A5008u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1079;
S1052:
    VU0N_COV(0xb40u);
    commitF(0);
    // 0xb40  MADDAx.xyzw ACC, vf14, vf25x | NOP
    o = Out{};
    c.execUpper(0x01F970BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S1080;
    goto S1081;
S1053:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S1054:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S1082;
S1055:
    VU0N_COV(0xcf0u);
    // 0xcf0  SUBx.xy vf1, vf0, vf8x | IBNE vi1, vi0, 0x810
    o = Out{};
    c.execUpper(0x01880044u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1083;
S1056:
    VU0N_COV(0x3b8u);
    // 0x3b8  NOP | FMAND vi11, vi10
    o = Out{};
    c.execLower(0x340B5000u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1084;
    goto S1085;
S1057:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1086;
S1058:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1087;
S1059:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S1088;
S1060:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1089;
    goto S1090;
S1061:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S1091;
S1062:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1092;
    goto S1093;
S1063:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1094;
S1064:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1095;
    goto S1096;
S1065:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1097;
S1066:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1098;
S1067:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S1099;
    case 0x270u: goto S1100;
    case 0x2c0u: goto S1101;
    case 0x300u: goto S1102;
    case 0x428u: goto S1103;
    case 0x458u: goto S1104;
    case 0x4b8u: goto S1105;
    case 0x4c8u: goto S1106;
    case 0x528u: goto S1107;
    case 0x538u: goto S1108;
    case 0x5b0u: goto S1109;
    case 0x5f8u: goto S1110;
    case 0x618u: goto S1111;
    case 0x780u: goto S1112;
    case 0x7d8u: goto S1113;
    case 0x830u: goto S1114;
    case 0x840u: goto S1115;
    case 0x858u: goto S1116;
    case 0x918u: goto S1117;
    case 0xad0u: goto S1118;
    case 0xc80u: goto S1119;
    case 0xd10u: goto S1120;
    case 0xd20u: goto S1121;
    case 0xd50u: goto S1122;
    case 0xd80u: goto S1123;
    default: return false; // a jump the translation doesn't know
    }
S1068:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1124;
S1069:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1125;
S1070:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1126;
S1071:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S1127;
S1072:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S1128;
S1073:
    VU0N_COV(0x730u);
    // 0x730  OPMSUB.xyz vf1, vf1, vf24 | NOP
    o = Out{};
    c.execUpper(0x01D8086Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1129;
S1074:
    VU0N_COV(0x710u);
    // 0x710  SUBy.w vf26, vf22, vf26y | IBEQ vi10, vi0, 0x728
    o = Out{};
    c.execUpper(0x003AB685u);
    tk = (int16_t)0 == (int16_t)S.vi[10];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1130;
S1075:
    VU0N_COV(0x698u);
    // 0x698  MADDz.x vf2, vf22, vf24z | NOP
    o = Out{};
    c.execUpper(0x0118B08Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1131;
S1076:
    VU0N_COV(0x8f8u);
    // 0x8f8  ADD.xyzw vf13, vf21, vf0 | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB68u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S1132;
    goto S1133;
S1077:
    VU0N_COV(0x8d0u);
    // 0x8d0  NOP | RSQRT Q, vf0w, vf24w
    o = Out{};
    c.execLower(0x81F803BEu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    if (tk) goto S1134;
    goto S1135;
S1078:
    VU0N_COV(0x998u);
    // 0x998  NOP | FMAND vi6, vi6
    o = Out{};
    c.execLower(0x34063000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitC(0);
    if (tk) goto S1136;
    goto S1137;
S1079:
    VU0N_COV(0x990u);
    // 0x990  NOP | IBEQ vi5, vi0, 0x9a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[5];
    commitC(0);
    goto S1138;
S1080:
    VU0N_COV(0xb68u);
    // 0xb68  ADDAx.xyzw ACC, vf22, vf0x | IBEQ vi12, vi11, 0xbf0
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    tk = (int16_t)S.vi[11] == (int16_t)S.vi[12];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1139;
S1081:
    VU0N_COV(0xb48u);
    // 0xb48  MADDAy.xyzw ACC, vf15, vf25y | IADDI vi12, vi12, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01F978BDu);
    c.execLower(0x800C6072u, M, 4096u, gs_, mem_, 0x01F978BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1140;
S1082:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S1141;
S1083:
    VU0N_COV(0xcf8u);
    // 0xcf8  SUBw.z vf1, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x00473047u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (tk) goto S1142;
    goto S1143;
S1084:
    VU0N_COV(0x3d0u);
    // 0x3d0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    commitF(0);
    goto S1144;
S1085:
    VU0N_COV(0x3c0u);
    // 0x3c0  NOP | IBEQ vi11, vi0, 0x3e0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[11];
    commitF(0);
    goto S1145;
S1086:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S110;
S1087:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S111;
S1088:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1089:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S113;
S1090:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S114;
S1091:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1092:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S115;
S1093:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S116;
S1094:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S118;
S1095:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S119;
S1096:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S120;
S1097:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S121;
S1098:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S122;
S1099:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S123;
S1100:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S124;
S1101:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S125;
S1102:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S1103:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S127;
S1104:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S1105:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S129;
S1106:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S1107:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S131;
S1108:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S132;
S1109:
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
    goto S133;
S1110:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S134;
S1111:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S135;
S1112:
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
    goto S42;
S1113:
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
    goto S43;
S1114:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S136;
S1115:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S137;
S1116:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S138;
S1117:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S139;
S1118:
    VU0N_COV(0xad0u);
    commitF(2);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S981;
S1119:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S141;
S1120:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S142;
S1121:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S143;
S1122:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S144;
S1123:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S145;
S1124:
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
    goto S174;
S1125:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S1126:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S176;
S1127:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S1128:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S178;
S1129:
    VU0N_COV(0x738u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0x738  MULq.xyzw vf1, vf1, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E0085Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E0085Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1146;
S1130:
    VU0N_COV(0x718u);
    // 0x718  NOP | MR32.xyzw vf1, vf1
    o = Out{};
    c.execLower(0x81E10B3Du, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1147;
    goto S1148;
S1131:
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
    goto S1149;
S1132:
    VU0N_COV(0x908u);
    // 0x908  ADDx.xyzw vf18, vf14, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E07480u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S763;
S1133:
    VU0N_COV(0x900u);
    // 0x900  MSUBx.xyzw vf14, vf29, vf31x | NOP
    o = Out{};
    c.execUpper(0x01FFEB8Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S764;
S1134:
    VU0N_COV(0x8e0u);
    // 0x8e0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S1150;
S1135:
    VU0N_COV(0x8d8u);
    // 0x8d8  ADDx.xyzw vf18, vf14, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E07480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1151;
S1136:
    VU0N_COV(0x9a8u);
    // 0x9a8  NOP | IBNE vi6, vi0, 0x9c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[6];
    goto S1152;
S1137:
    VU0N_COV(0x9a0u);
    // 0x9a0  NOP | IADDIU vi10, vi10, 0x4
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A5004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1153;
S1138:
    VU0N_COV(0x998u);
    // 0x998  NOP | FMAND vi6, vi6
    o = Out{};
    c.execLower(0x34063000u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S1136;
    goto S1137;
S1139:
    VU0N_COV(0xb70u);
    // 0xb70  MSUB.xyzw vf26, vf24, vf24 | LQ.xyzw vf25, 2(vi12)
    o = Out{};
    c.execUpper(0x01F8C6ADu);
    c.execLower(0x01F96002u, M, 4096u, gs_, mem_, 0x01F8C6ADu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S1154;
    goto S1155;
S1140:
    VU0N_COV(0xb50u);
    // 0xb50  MADDz.xyzw vf17, vf16, vf25z | MR32.xyzw vf26, vf26
    o = Out{};
    c.execUpper(0x01F9844Au);
    c.execLower(0x81FAD33Du, M, 4096u, gs_, mem_, 0x01F9844Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1156;
S1141:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S1142:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    goto S1157;
S1143:
    VU0N_COV(0xd00u);
    // 0xd00  SUBx.xyzw vf1, vf0, vf8x | B 0x810
    o = Out{};
    c.execUpper(0x01E80044u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1158;
S1144:
    VU0N_COV(0x3d8u);
    // 0x3d8  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S4;
    case 0x270u: goto S5;
    case 0x2c0u: goto S6;
    case 0x300u: goto S7;
    case 0x428u: goto S8;
    case 0x458u: goto S9;
    case 0x4b8u: goto S10;
    case 0x4c8u: goto S11;
    case 0x528u: goto S12;
    case 0x538u: goto S13;
    case 0x5b0u: goto S14;
    case 0x5f8u: goto S15;
    case 0x618u: goto S16;
    case 0x780u: goto S17;
    case 0x7d8u: goto S18;
    case 0x830u: goto S19;
    case 0x840u: goto S20;
    case 0x858u: goto S21;
    case 0x918u: goto S22;
    case 0xad0u: goto S23;
    case 0xc80u: goto S24;
    case 0xd10u: goto S25;
    case 0xd20u: goto S26;
    case 0xd50u: goto S27;
    case 0xd80u: goto S28;
    default: return false; // a jump the translation doesn't know
    }
S1145:
    VU0N_COV(0x3c8u);
    // 0x3c8  MADD.xy vf2, vf0, vf0 | MOVE.xyzw vf1, vf25
    o = Out{};
    c.execUpper(0x018000A9u);
    c.execLower(0x81E1CB3Cu, M, 4096u, gs_, mem_, 0x018000A9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    if (tk) goto S682;
    goto S1159;
S1146:
    VU0N_COV(0x740u);
    // 0x740  MULAw.y ACC, vf23, vf12w | ILW.x vi15, 128(vi2)
    o = Out{};
    c.execUpper(0x008CB9BFu);
    c.execLower(0x090F1080u, M, 4096u, gs_, mem_, 0x008CB9BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1160;
S1147:
    VU0N_COV(0x728u);
    commitF(0);
    // 0x728  OPMULA.xyz ACC, vf24, vf1 | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01C1C2FEu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01C1C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    if (++loops > kLoopLimit) return false;
    goto S1073;
S1148:
    VU0N_COV(0x720u);
    commitF(0);
    // 0x720  SUBx.w vf26, vf22, vf26x | MR32.xyzw vf1, vf1
    o = Out{};
    c.execUpper(0x003AB684u);
    c.execLower(0x81E10B3Du, M, 4096u, gs_, mem_, 0x003AB684u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1161;
S1149:
    VU0N_COV(0x6a8u);
    // 0x6a8  MADDAy.y ACC, vf22, vf25y | NOP
    o = Out{};
    c.execUpper(0x0099B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1162;
S1150:
    VU0N_COV(0x8e8u);
    commitF(0);
    commitQ();
    // 0x8e8  MULq.xyzw vf13, vf13, vf0 | WAITQ
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S1163;
    case 0x270u: goto S1164;
    case 0x2c0u: goto S1165;
    case 0x300u: goto S1166;
    case 0x428u: goto S1167;
    case 0x458u: goto S1168;
    case 0x4b8u: goto S1169;
    case 0x4c8u: goto S1170;
    case 0x528u: goto S1171;
    case 0x538u: goto S1172;
    case 0x5b0u: goto S1173;
    case 0x5f8u: goto S1174;
    case 0x618u: goto S1175;
    case 0x780u: goto S1176;
    case 0x7d8u: goto S1177;
    case 0x830u: goto S1178;
    case 0x840u: goto S1179;
    case 0x858u: goto S1180;
    case 0x918u: goto S1181;
    case 0xad0u: goto S1182;
    case 0xc80u: goto S1183;
    case 0xd10u: goto S1184;
    case 0xd20u: goto S1185;
    case 0xd50u: goto S1186;
    case 0xd80u: goto S1187;
    default: return false; // a jump the translation doesn't know
    }
S1151:
    VU0N_COV(0x8e0u);
    // 0x8e0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    commitF(1);
    goto S1188;
S1152:
    VU0N_COV(0x9b0u);
    // 0x9b0  NOP | FCAND vi1, 0x00003f
    o = Out{};
    c.execLower(0x2400003Fu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1189;
    goto S1190;
S1153:
    VU0N_COV(0x9a8u);
    // 0x9a8  NOP | IBNE vi6, vi0, 0x9c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[6];
    if (++loops > kLoopLimit) return false;
    goto S1152;
S1154:
    VU0N_COV(0xbf0u);
    // 0xbf0  ADD.xyzw vf13, vf27, vf0 | FCAND vi1, 0x000003
    o = Out{};
    c.execUpper(0x01E0DB68u);
    c.execLower(0x24000003u, M, 4096u, gs_, mem_, 0x01E0DB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1191;
S1155:
    VU0N_COV(0xb78u);
    // 0xb78  NOP | IBEQ vi12, vi4, 0xb98
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] == (int16_t)S.vi[12];
    commitF(2);
    goto S1192;
S1156:
    VU0N_COV(0xb58u);
    // 0xb58  MADDAz.xyzw ACC, vf16, vf25z | IBNE vi12, vi11, 0xb28
    o = Out{};
    c.execUpper(0x01F980BEu);
    tk = (int16_t)S.vi[11] != (int16_t)S.vi[12];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1193;
S1157:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(1);
    goto S1194;
S1158:
    VU0N_COV(0xd08u);
    // 0xd08  NOP | NOP
    o = Out{};
    commitF(2);
    goto S1195;
S1159:
    VU0N_COV(0x3d0u);
    // 0x3d0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S1196;
S1160:
    VU0N_COV(0x748u);
    // 0x748  MSUBAw.y ACC, vf23, vf7w | MOVE.xyzw vf27, vf3
    o = Out{};
    c.execUpper(0x0087B8FFu);
    c.execLower(0x81FB1B3Cu, M, 4096u, gs_, mem_, 0x0087B8FFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1197;
S1161:
    VU0N_COV(0x728u);
    commitF(0);
    // 0x728  OPMULA.xyz ACC, vf24, vf1 | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01C1C2FEu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01C1C2FEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    if (++loops > kLoopLimit) return false;
    goto S1073;
S1162:
    VU0N_COV(0x6b0u);
    // 0x6b0  MADDz.y vf2, vf22, vf25z | NOP
    o = Out{};
    c.execUpper(0x0099B08Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1198;
S1163:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1199;
S1164:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1200;
S1165:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1201;
S1166:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1202;
S1167:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1203;
S1168:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1204;
S1169:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1205;
S1170:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S1206;
S1171:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S576;
S1172:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S1207;
S1173:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1208;
S1174:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1209;
S1175:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S1210;
S1176:
    VU0N_COV(0x780u);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S42;
S1177:
    VU0N_COV(0x7d8u);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S43;
S1178:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S583;
S1179:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S584;
S1180:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1211;
S1181:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1212;
S1182:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1213;
S1183:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S1214;
S1184:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1215;
S1185:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S1216;
S1186:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S1217;
S1187:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S1218;
S1188:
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
    case 0x250u: goto S1163;
    case 0x270u: goto S1164;
    case 0x2c0u: goto S1165;
    case 0x300u: goto S1166;
    case 0x428u: goto S1167;
    case 0x458u: goto S1168;
    case 0x4b8u: goto S1169;
    case 0x4c8u: goto S1170;
    case 0x528u: goto S1171;
    case 0x538u: goto S1172;
    case 0x5b0u: goto S1173;
    case 0x5f8u: goto S1174;
    case 0x618u: goto S1175;
    case 0x780u: goto S1176;
    case 0x7d8u: goto S1177;
    case 0x830u: goto S1178;
    case 0x840u: goto S1179;
    case 0x858u: goto S1180;
    case 0x918u: goto S1181;
    case 0xad0u: goto S1182;
    case 0xc80u: goto S1183;
    case 0xd10u: goto S1184;
    case 0xd20u: goto S1185;
    case 0xd50u: goto S1186;
    case 0xd80u: goto S1187;
    default: return false; // a jump the translation doesn't know
    }
S1189:
    VU0N_COV(0x9c0u);
    // 0x9c0  ADD.xyzw vf14, vf27, vf0 | ILW.x vi4, 136(vi10)
    o = Out{};
    c.execUpper(0x01E0DBA8u);
    c.execLower(0x09045088u, M, 4096u, gs_, mem_, 0x01E0DBA8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1219;
S1190:
    VU0N_COV(0x9b8u);
    // 0x9b8  NOP | IADDIU vi10, vi10, 0x2
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x100A5002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1220;
S1191:
    VU0N_COV(0xbf8u);
    // 0xbf8  NOP | IBNE vi1, vi0, 0xc20
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    commitF(2);
    goto S1221;
S1192:
    VU0N_COV(0xb80u);
    // 0xb80  ADDAx.xyzw ACC, vf21, vf0x | FCAND vi1, 0x000003
    o = Out{};
    c.execUpper(0x01E0A83Cu);
    c.execLower(0x24000003u, M, 4096u, gs_, mem_, 0x01E0A83Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (tk) goto S1222;
    goto S1223;
S1193:
    VU0N_COV(0xb60u);
    commitF(2);
    commitF(1);
    // 0xb60  MADD.xyzw vf18, vf18, vf22 | SQ.xyzw vf17, 55(vi12)
    o = Out{};
    c.execUpper(0x01F694A9u);
    c.execLower(0x03EC8837u, M, 4096u, gs_, mem_, 0x01F694A9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (tk) goto S1224;
    goto S1225;
S1194:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S389;
S1195:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(1);
    goto S1226;
S1196:
    VU0N_COV(0x3d8u);
    // 0x3d8  NOP | NOP
    o = Out{};
    switch (jt) {
    case 0x250u: goto S1227;
    case 0x270u: goto S1228;
    case 0x2c0u: goto S1229;
    case 0x300u: goto S1230;
    case 0x428u: goto S1231;
    case 0x458u: goto S1232;
    case 0x4b8u: goto S1233;
    case 0x4c8u: goto S1234;
    case 0x528u: goto S1235;
    case 0x538u: goto S1236;
    case 0x5b0u: goto S1237;
    case 0x5f8u: goto S1238;
    case 0x618u: goto S1239;
    case 0x780u: goto S1240;
    case 0x7d8u: goto S1241;
    case 0x830u: goto S1242;
    case 0x840u: goto S1243;
    case 0x858u: goto S1244;
    case 0x918u: goto S1245;
    case 0xad0u: goto S1246;
    case 0xc80u: goto S1247;
    case 0xd10u: goto S1248;
    case 0xd20u: goto S1249;
    case 0xd50u: goto S1250;
    case 0xd80u: goto S1251;
    default: return false; // a jump the translation doesn't know
    }
S1197:
    VU0N_COV(0x750u);
    // 0x750  MADDAx.y ACC, vf23, vf2x | MOVE.xyzw vf28, vf4
    o = Out{};
    c.execUpper(0x0082B8BCu);
    c.execLower(0x81FC233Cu, M, 4096u, gs_, mem_, 0x0082B8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S598;
S1198:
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
    goto S1252;
S1199:
    VU0N_COV(0x258u);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S1200:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1253;
S1201:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1254;
S1202:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1255;
S1203:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1256;
S1204:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1257;
S1205:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S398;
S1206:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1258;
    goto S1259;
S1207:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1260;
    goto S1261;
S1208:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S404;
S1209:
    VU0N_COV(0x600u);
    commitF(1);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1262;
S1210:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1263;
    goto S1264;
S1211:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1265;
S1212:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1266;
S1213:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1267;
S1214:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1268;
S1215:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1269;
S1216:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1270;
S1217:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S1271;
S1218:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S1272;
S1219:
    VU0N_COV(0x9c8u);
    // 0x9c8  ADD.xyzw vf15, vf28, vf0 | ILW.z vi6, 136(vi10)
    o = Out{};
    c.execUpper(0x01E0E3E8u);
    c.execLower(0x08465088u, M, 4096u, gs_, mem_, 0x01E0E3E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1273;
S1220:
    VU0N_COV(0x9c0u);
    // 0x9c0  ADD.xyzw vf14, vf27, vf0 | ILW.x vi4, 136(vi10)
    o = Out{};
    c.execUpper(0x01E0DBA8u);
    c.execLower(0x09045088u, M, 4096u, gs_, mem_, 0x01E0DBA8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S1219;
S1221:
    VU0N_COV(0xc00u);
    commitF(1);
    // 0xc00  MULz.xyzw vf18, vf18, vf25z | FCAND vi1, 0x00000c
    o = Out{};
    c.execUpper(0x01F9949Au);
    c.execLower(0x2400000Cu, M, 4096u, gs_, mem_, 0x01F9949Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (tk) goto S1274;
    goto S1275;
S1222:
    VU0N_COV(0xb98u);
    // 0xb98  MSUBx.xyzw vf13, vf27, vf24x | IBEQ vi1, vi0, 0xbc8
    o = Out{};
    c.execUpper(0x01F8DB4Cu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1276;
S1223:
    VU0N_COV(0xb88u);
    // 0xb88  ADD.xyzw vf13, vf21, vf0 | JR vi15
    o = Out{};
    c.execUpper(0x01E0AB68u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1277;
S1224:
    VU0N_COV(0xb28u);
    // 0xb28  NOP | MTIR vi10, vf26x
    bkn = S.vi[10];
    o = Out{};
    c.execLower(0x800AD3FCu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1278;
S1225:
    VU0N_COV(0xb68u);
    // 0xb68  ADDAx.xyzw ACC, vf22, vf0x | IBEQ vi12, vi11, 0xbf0
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    tk = (int16_t)S.vi[11] == (int16_t)S.vi[12];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1279;
S1226:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    commitF(0);
    goto S1280;
S1227:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S29;
S1228:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S30;
S1229:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S31;
S1230:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S32;
S1231:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S33;
S1232:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S34;
S1233:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S35;
S1234:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S36;
S1235:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S37;
S1236:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S38;
S1237:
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
    if (++loops > kLoopLimit) return false;
    goto S39;
S1238:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S40;
S1239:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S41;
S1240:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S42;
S1241:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S43;
S1242:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S44;
S1243:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S45;
S1244:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S46;
S1245:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S47;
S1246:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S48;
S1247:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S49;
S1248:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S50;
S1249:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S51;
S1250:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S52;
S1251:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S53;
S1252:
    VU0N_COV(0x6c0u);
    // 0x6c0  MULq.xyzw vf1, vf1, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0085Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1281;
S1253:
    VU0N_COV(0x280u);
    commitF(2);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S107;
S1254:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S108;
S1255:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S109;
S1256:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S110;
S1257:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S111;
S1258:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S113;
S1259:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S114;
S1260:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S115;
S1261:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S116;
S1262:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S382;
S1263:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S119;
S1264:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S120;
S1265:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S171;
S1266:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S172;
S1267:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S173;
S1268:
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
    goto S174;
S1269:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S1270:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S176;
S1271:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S1272:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S178;
S1273:
    VU0N_COV(0x9d0u);
    // 0x9d0  ADD.xyzw vf16, vf29, vf0 | IBEQ vi1, vi0, 0xa38
    o = Out{};
    c.execUpper(0x01E0EC28u);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1282;
S1274:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1283;
S1275:
    VU0N_COV(0xc08u);
    // 0xc08  ADD.xyzw vf13, vf28, vf0 | IBNE vi1, vi0, 0xc20
    o = Out{};
    c.execUpper(0x01E0E368u);
    tk = (int16_t)0 != (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1284;
S1276:
    VU0N_COV(0xba0u);
    // 0xba0  MULx.w vf13, vf22, vf26x | FCAND vi1, 0x00000c
    o = Out{};
    c.execUpper(0x003AB358u);
    c.execLower(0x2400000Cu, M, 4096u, gs_, mem_, 0x003AB358u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S1285;
    goto S1286;
S1277:
    VU0N_COV(0xb90u);
    // 0xb90  MULz.xyzw vf18, vf18, vf25z | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execUpper(0x01F9949Au);
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x01F9949Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S1287;
    case 0x270u: goto S1288;
    case 0x2c0u: goto S1289;
    case 0x300u: goto S1290;
    case 0x428u: goto S1291;
    case 0x458u: goto S1292;
    case 0x4b8u: goto S1293;
    case 0x4c8u: goto S1294;
    case 0x528u: goto S1295;
    case 0x538u: goto S1296;
    case 0x5b0u: goto S1297;
    case 0x5f8u: goto S1298;
    case 0x618u: goto S1299;
    case 0x780u: goto S1300;
    case 0x7d8u: goto S1301;
    case 0x830u: goto S1302;
    case 0x840u: goto S1303;
    case 0x858u: goto S1304;
    case 0x918u: goto S1305;
    case 0xad0u: goto S1306;
    case 0xc80u: goto S1307;
    case 0xd10u: goto S1308;
    case 0xd20u: goto S1309;
    case 0xd50u: goto S1310;
    case 0xd80u: goto S1311;
    default: return false; // a jump the translation doesn't know
    }
S1278:
    VU0N_COV(0xb30u);
    // 0xb30  ADDA.xyzw ACC, vf0, vf30 | LQ.xyzw vf25, 216(vi10)
    o = Out{};
    c.execUpper(0x01FE02BCu);
    c.execLower(0x01F950D8u, M, 4096u, gs_, mem_, 0x01FE02BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1312;
S1279:
    VU0N_COV(0xb70u);
    // 0xb70  MSUB.xyzw vf26, vf24, vf24 | LQ.xyzw vf25, 2(vi12)
    o = Out{};
    c.execUpper(0x01F8C6ADu);
    c.execLower(0x01F96002u, M, 4096u, gs_, mem_, 0x01F8C6ADu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (tk) goto S1313;
    goto S1314;
S1280:
    VU0N_COV(0x820u);
    // 0x820  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S389;
S1281:
    VU0N_COV(0x6c8u);
    // 0x6c8  NOP | B 0x740
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S1315;
S1282:
    VU0N_COV(0x9d8u);
    commitF(2);
    // 0x9d8  ADDx.xyzw vf13, vf30, vf0x | LQ.xyzw vf18, 56(vi4)
    o = Out{};
    c.execUpper(0x01E0F340u);
    c.execLower(0x01F22038u, M, 4096u, gs_, mem_, 0x01E0F340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (tk) goto S1316;
    goto S1317;
S1283:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IBEQ vi1, vi0, 0xc40
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    goto S1318;
S1284:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | NOP
    o = Out{};
    if (tk) goto S1319;
    goto S1320;
S1285:
    VU0N_COV(0xbc8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xbc8  NOP | RSQRT Q, vf0w, vf13w
    o = Out{};
    c.execLower(0x81ED03BEu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S1321;
S1286:
    VU0N_COV(0xba8u);
    // 0xba8  MSUBy.xyzw vf13, vf28, vf24y | IBEQ vi1, vi0, 0xbc8
    o = Out{};
    c.execUpper(0x01F8E34Du);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1322;
S1287:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1323;
S1288:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1324;
S1289:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1325;
S1290:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1326;
S1291:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1327;
S1292:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1328;
S1293:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S129;
S1294:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    goto S1329;
S1295:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1330;
S1296:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    goto S1331;
S1297:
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
    goto S1332;
S1298:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S134;
S1299:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    goto S1333;
S1300:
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
    goto S42;
S1301:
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
    goto S43;
S1302:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1334;
S1303:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1335;
S1304:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1336;
S1305:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1337;
S1306:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S140;
S1307:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    goto S1338;
S1308:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1339;
S1309:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    goto S1340;
S1310:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    goto S1341;
S1311:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    goto S1342;
S1312:
    VU0N_COV(0xb38u);
    // 0xb38  NOP | IBLTZ vi10, 0xb68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[10] < 0;
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S1052;
S1313:
    VU0N_COV(0xbf0u);
    // 0xbf0  ADD.xyzw vf13, vf27, vf0 | FCAND vi1, 0x000003
    o = Out{};
    c.execUpper(0x01E0DB68u);
    c.execLower(0x24000003u, M, 4096u, gs_, mem_, 0x01E0DB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S1191;
S1314:
    VU0N_COV(0xb78u);
    // 0xb78  NOP | IBEQ vi12, vi4, 0xb98
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] == (int16_t)S.vi[12];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S1192;
S1315:
    VU0N_COV(0x6d0u);
    // 0x6d0  NOP | NOP
    o = Out{};
    commitF(1);
    goto S1343;
S1316:
    VU0N_COV(0xa38u);
    // 0xa38  NOP | IADD vi7, vi6, vi14
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x800E31F0u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S1344;
S1317:
    VU0N_COV(0x9e0u);
    // 0x9e0  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S1345;
S1318:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S1346;
    goto S1347;
S1319:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S1348;
S1320:
    VU0N_COV(0xc18u);
    // 0xc18  ADD.xyzw vf13, vf29, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0EB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1349;
S1321:
    VU0N_COV(0xbd0u);
    // 0xbd0  NOP | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1350;
S1322:
    VU0N_COV(0xbb0u);
    // 0xbb0  MULy.w vf13, vf22, vf26y | NOP
    o = Out{};
    c.execUpper(0x003AB359u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S1285;
    goto S1351;
S1323:
    VU0N_COV(0x258u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S1324:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1352;
S1325:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1353;
S1326:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1354;
S1327:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1355;
S1328:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1356;
S1329:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1357;
    goto S1358;
S1330:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S252;
S1331:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1359;
    goto S1360;
S1332:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1361;
S1333:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1362;
    goto S1363;
S1334:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S1364;
    case 0x270u: goto S1365;
    case 0x2c0u: goto S1366;
    case 0x300u: goto S1367;
    case 0x428u: goto S1368;
    case 0x458u: goto S1369;
    case 0x4b8u: goto S1370;
    case 0x4c8u: goto S1371;
    case 0x528u: goto S1372;
    case 0x538u: goto S1373;
    case 0x5b0u: goto S1374;
    case 0x5f8u: goto S1375;
    case 0x618u: goto S1376;
    case 0x780u: goto S1377;
    case 0x7d8u: goto S1378;
    case 0x830u: goto S1379;
    case 0x840u: goto S1380;
    case 0x858u: goto S1381;
    case 0x918u: goto S1382;
    case 0xad0u: goto S1383;
    case 0xc80u: goto S1384;
    case 0xd10u: goto S1385;
    case 0xd20u: goto S1386;
    case 0xd50u: goto S1387;
    case 0xd80u: goto S1388;
    default: return false; // a jump the translation doesn't know
    }
S1335:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S284;
S1336:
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
    goto S1389;
S1337:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S1390;
S1338:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1391;
S1339:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1392;
S1340:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1393;
S1341:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S1394;
S1342:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S1395;
S1343:
    VU0N_COV(0x740u);
    // 0x740  MULAw.y ACC, vf23, vf12w | ILW.x vi15, 128(vi2)
    o = Out{};
    c.execUpper(0x008CB9BFu);
    c.execLower(0x090F1080u, M, 4096u, gs_, mem_, 0x008CB9BFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1396;
S1344:
    VU0N_COV(0xa40u);
    // 0xa40  NOP | LQ.xyzw vf24, 0(vi7)
    o = Out{};
    c.execLower(0x01F83800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1397;
S1345:
    VU0N_COV(0x9e8u);
    // 0x9e8  NOP | IBEQ vi1, vi0, 0xa08
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    goto S1398;
S1346:
    VU0N_COV(0xc40u);
    // 0xc40  NOP | IBNE vi13, vi0, 0xc68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[13];
    goto S1399;
S1347:
    VU0N_COV(0xc38u);
    // 0xc38  SUB.xyzw vf13, vf0, vf13 | NOP
    o = Out{};
    c.execUpper(0x01ED036Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1400;
S1348:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IBEQ vi1, vi0, 0xc40
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    commitF(0);
    goto S1401;
S1349:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | FCAND vi1, 0x00002a
    o = Out{};
    c.execLower(0x2400002Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S1402;
S1350:
    VU0N_COV(0xbd8u);
    // 0xbd8  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1403;
S1351:
    VU0N_COV(0xbb8u);
    // 0xbb8  MSUBz.xyzw vf13, vf29, vf24z | NOP
    o = Out{};
    c.execUpper(0x01F8EB4Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1404;
S1352:
    VU0N_COV(0x280u);
    commitF(2);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S107;
S1353:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S108;
S1354:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S109;
S1355:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S110;
S1356:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S111;
S1357:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S113;
S1358:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S114;
S1359:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S115;
S1360:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S116;
S1361:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S117;
S1362:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S119;
S1363:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S120;
S1364:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S123;
S1365:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S124;
S1366:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S125;
S1367:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S1368:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S127;
S1369:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S1370:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S129;
S1371:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S1372:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S131;
S1373:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S132;
S1374:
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
    goto S133;
S1375:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S134;
S1376:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S135;
S1377:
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
    goto S42;
S1378:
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
    goto S43;
S1379:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S136;
S1380:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S137;
S1381:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S138;
S1382:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S139;
S1383:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S140;
S1384:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S141;
S1385:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S142;
S1386:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S143;
S1387:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S144;
S1388:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S145;
S1389:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S171;
S1390:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S172;
S1391:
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
    goto S174;
S1392:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S1393:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S176;
S1394:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S1395:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S178;
S1396:
    VU0N_COV(0x748u);
    // 0x748  MSUBAw.y ACC, vf23, vf7w | MOVE.xyzw vf27, vf3
    o = Out{};
    c.execUpper(0x0087B8FFu);
    c.execLower(0x81FB1B3Cu, M, 4096u, gs_, mem_, 0x0087B8FFu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1405;
S1397:
    VU0N_COV(0xa48u);
    commitF(0);
    // 0xa48  MUL.xyzw vf25, vf24, vf21 | ILW.y vi5, 136(vi10)
    o = Out{};
    c.execUpper(0x01F5C66Au);
    c.execLower(0x08855088u, M, 4096u, gs_, mem_, 0x01F5C66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1406;
S1398:
    VU0N_COV(0x9f0u);
    // 0x9f0  NOP | IADDI vi12, vi0, 3
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x800C00F2u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (tk) goto S1407;
    goto S1408;
S1399:
    VU0N_COV(0xc48u);
    // 0xc48  NOP | LQ.xyzw vf17, 59(vi0)
    o = Out{};
    c.execLower(0x01F1003Bu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1409;
    goto S1410;
S1400:
    VU0N_COV(0xc40u);
    // 0xc40  NOP | IBNE vi13, vi0, 0xc68
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[13];
    goto S1411;
S1401:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S1346;
    goto S1347;
S1402:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IBEQ vi1, vi0, 0xc40
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[1];
    goto S1412;
S1403:
    VU0N_COV(0xbe0u);
    // 0xbe0  MULz.xyzw vf18, vf18, vf25z | JR vi15
    o = Out{};
    c.execUpper(0x01F9949Au);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1413;
S1404:
    VU0N_COV(0xbc0u);
    // 0xbc0  MULz.w vf13, vf22, vf26z | NOP
    o = Out{};
    c.execUpper(0x003AB35Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S1285;
S1405:
    VU0N_COV(0x750u);
    // 0x750  MADDAx.y ACC, vf23, vf2x | MOVE.xyzw vf28, vf4
    o = Out{};
    c.execUpper(0x0082B8BCu);
    c.execLower(0x81FC233Cu, M, 4096u, gs_, mem_, 0x0082B8BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S598;
S1406:
    VU0N_COV(0xa50u);
    commitF(0);
    // 0xa50  MULAx.xyzw ACC, vf22, vf25x | LQ.xyzw vf26, 6(vi0)
    o = Out{};
    c.execUpper(0x01F9B1BCu);
    c.execLower(0x01FA0006u, M, 4096u, gs_, mem_, 0x01F9B1BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1414;
S1407:
    VU0N_COV(0xa08u);
    // 0xa08  NOP | IBEQ vi13, vi0, 0xa28
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[13];
    goto S1415;
S1408:
    VU0N_COV(0x9f8u);
    // 0x9f8  SUB.xyzw vf13, vf0, vf13 | ISUBIU vi13, vi13, 0x1
    bkn = S.vi[13];
    o = Out{};
    c.execUpper(0x01ED036Cu);
    c.execLower(0x120D6801u, M, 4096u, gs_, mem_, 0x01ED036Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1416;
S1409:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf14, 58(vi0)
    o = Out{};
    c.execLower(0x01EE003Au, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1417;
S1410:
    VU0N_COV(0xc50u);
    // 0xc50  NOP | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1418;
S1411:
    VU0N_COV(0xc48u);
    // 0xc48  NOP | LQ.xyzw vf17, 59(vi0)
    o = Out{};
    c.execLower(0x01F1003Bu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1419;
    goto S1420;
S1412:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | LQ.xyzw vf15, 57(vi0)
    o = Out{};
    c.execLower(0x01EF0039u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S1346;
    goto S1347;
S1413:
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
    case 0x250u: goto S1163;
    case 0x270u: goto S1164;
    case 0x2c0u: goto S1165;
    case 0x300u: goto S1166;
    case 0x428u: goto S1167;
    case 0x458u: goto S1168;
    case 0x4b8u: goto S1169;
    case 0x4c8u: goto S1170;
    case 0x528u: goto S1171;
    case 0x538u: goto S1172;
    case 0x5b0u: goto S1173;
    case 0x5f8u: goto S1174;
    case 0x618u: goto S1175;
    case 0x780u: goto S1176;
    case 0x7d8u: goto S1177;
    case 0x830u: goto S1178;
    case 0x840u: goto S1179;
    case 0x858u: goto S1180;
    case 0x918u: goto S1181;
    case 0xad0u: goto S1182;
    case 0xc80u: goto S1183;
    case 0xd10u: goto S1184;
    case 0xd20u: goto S1185;
    case 0xd50u: goto S1186;
    case 0xd80u: goto S1187;
    default: return false; // a jump the translation doesn't know
    }
S1414:
    VU0N_COV(0xa58u);
    // 0xa58  MADDAy.xyzw ACC, vf22, vf25y | ILW.x vi13, 3(vi6)
    o = Out{};
    c.execUpper(0x01F9B0BDu);
    c.execLower(0x090D3003u, M, 4096u, gs_, mem_, 0x01F9B0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1421;
S1415:
    VU0N_COV(0xa10u);
    // 0xa10  NOP | IADDI vi13, vi0, 0
    bkn = S.vi[13];
    o = Out{};
    c.execLower(0x800D0032u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1422;
    goto S1423;
S1416:
    VU0N_COV(0xa00u);
    // 0xa00  NOP | NOP
    o = Out{};
    goto S1424;
S1417:
    VU0N_COV(0xc70u);
    // 0xc70  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S1425;
S1418:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S1426;
S1419:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf14, 58(vi0)
    o = Out{};
    c.execLower(0x01EE003Au, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S1417;
S1420:
    VU0N_COV(0xc50u);
    // 0xc50  NOP | LQ.xyzw vf14, 56(vi0)
    o = Out{};
    c.execLower(0x01EE0038u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S1418;
S1421:
    VU0N_COV(0xa60u);
    // 0xa60  MADDz.w vf25, vf22, vf25z | IADDIU vi10, vi0, 0xcc
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x0039B64Au);
    c.execLower(0x100A00CCu, M, 4096u, gs_, mem_, 0x0039B64Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1427;
S1422:
    VU0N_COV(0xa28u);
    // 0xa28  ADDx.xyzw vf16, vf28, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0E400u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1428;
S1423:
    VU0N_COV(0xa18u);
    // 0xa18  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S1429;
S1424:
    VU0N_COV(0xa08u);
    // 0xa08  NOP | IBEQ vi13, vi0, 0xa28
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[13];
    goto S1430;
S1425:
    VU0N_COV(0xc78u);
    // 0xc78  NOP | LQ.xyzw vf16, 56(vi0)
    o = Out{};
    c.execLower(0x01F00038u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S1431;
    case 0x270u: goto S1432;
    case 0x2c0u: goto S1433;
    case 0x300u: goto S1434;
    case 0x428u: goto S1435;
    case 0x458u: goto S1436;
    case 0x4b8u: goto S1437;
    case 0x4c8u: goto S1438;
    case 0x528u: goto S1439;
    case 0x538u: goto S1440;
    case 0x5b0u: goto S1441;
    case 0x5f8u: goto S1442;
    case 0x618u: goto S1443;
    case 0x780u: goto S1444;
    case 0x7d8u: goto S1445;
    case 0x830u: goto S1446;
    case 0x840u: goto S1447;
    case 0x858u: goto S1448;
    case 0x918u: goto S1449;
    case 0xad0u: goto S1450;
    case 0xc80u: goto S1451;
    case 0xd10u: goto S1452;
    case 0xd20u: goto S1453;
    case 0xd50u: goto S1454;
    case 0xd80u: goto S1455;
    default: return false; // a jump the translation doesn't know
    }
S1426:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf16, 58(vi0)
    o = Out{};
    c.execLower(0x01F0003Au, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S1431;
    case 0x270u: goto S1432;
    case 0x2c0u: goto S1433;
    case 0x300u: goto S1434;
    case 0x428u: goto S1435;
    case 0x458u: goto S1436;
    case 0x4b8u: goto S1437;
    case 0x4c8u: goto S1438;
    case 0x528u: goto S1439;
    case 0x538u: goto S1440;
    case 0x5b0u: goto S1441;
    case 0x5f8u: goto S1442;
    case 0x618u: goto S1443;
    case 0x780u: goto S1444;
    case 0x7d8u: goto S1445;
    case 0x830u: goto S1446;
    case 0x840u: goto S1447;
    case 0x858u: goto S1448;
    case 0x918u: goto S1449;
    case 0xad0u: goto S1450;
    case 0xc80u: goto S1451;
    case 0xd10u: goto S1452;
    case 0xd20u: goto S1453;
    case 0xd50u: goto S1454;
    case 0xd80u: goto S1455;
    default: return false; // a jump the translation doesn't know
    }
S1427:
    VU0N_COV(0xa68u);
    // 0xa68  MADDAz.xyzw ACC, vf22, vf25z | IADDIU vi11, vi0, 0x80
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01F9B0BEu);
    c.execLower(0x100B0080u, M, 4096u, gs_, mem_, 0x01F9B0BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1456;
S1428:
    VU0N_COV(0xa30u);
    // 0xa30  ADDx.xyzw vf15, vf29, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0EBC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S1457;
    case 0x270u: goto S1458;
    case 0x2c0u: goto S1459;
    case 0x300u: goto S1460;
    case 0x428u: goto S1461;
    case 0x458u: goto S1462;
    case 0x4b8u: goto S1463;
    case 0x4c8u: goto S1464;
    case 0x528u: goto S1465;
    case 0x538u: goto S1466;
    case 0x5b0u: goto S1467;
    case 0x5f8u: goto S1468;
    case 0x618u: goto S1469;
    case 0x780u: goto S1470;
    case 0x7d8u: goto S1471;
    case 0x830u: goto S1472;
    case 0x840u: goto S1473;
    case 0x858u: goto S1474;
    case 0x918u: goto S1475;
    case 0xad0u: goto S1476;
    case 0xc80u: goto S1477;
    case 0xd10u: goto S1478;
    case 0xd20u: goto S1479;
    case 0xd50u: goto S1480;
    case 0xd80u: goto S1481;
    default: return false; // a jump the translation doesn't know
    }
S1429:
    VU0N_COV(0xa20u);
    // 0xa20  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S4;
    case 0x270u: goto S5;
    case 0x2c0u: goto S6;
    case 0x300u: goto S7;
    case 0x428u: goto S8;
    case 0x458u: goto S9;
    case 0x4b8u: goto S10;
    case 0x4c8u: goto S11;
    case 0x528u: goto S12;
    case 0x538u: goto S13;
    case 0x5b0u: goto S14;
    case 0x5f8u: goto S15;
    case 0x618u: goto S16;
    case 0x780u: goto S17;
    case 0x7d8u: goto S18;
    case 0x830u: goto S19;
    case 0x840u: goto S20;
    case 0x858u: goto S21;
    case 0x918u: goto S22;
    case 0xad0u: goto S23;
    case 0xc80u: goto S24;
    case 0xd10u: goto S25;
    case 0xd20u: goto S26;
    case 0xd50u: goto S27;
    case 0xd80u: goto S28;
    default: return false; // a jump the translation doesn't know
    }
S1430:
    VU0N_COV(0xa10u);
    // 0xa10  NOP | IADDI vi13, vi0, 0
    bkn = S.vi[13];
    o = Out{};
    c.execLower(0x800D0032u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S1422;
    goto S1423;
S1431:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1482;
S1432:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1483;
S1433:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1484;
S1434:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1485;
S1435:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1486;
S1436:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1487;
S1437:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1488;
S1438:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S1489;
S1439:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1490;
S1440:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S1491;
S1441:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1492;
S1442:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1493;
S1443:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S1494;
S1444:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1495;
S1445:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1496;
S1446:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1497;
S1447:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1498;
S1448:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1499;
S1449:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1500;
S1450:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1501;
S1451:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S1502;
S1452:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1503;
S1453:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S1504;
S1454:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S1505;
S1455:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S1506;
S1456:
    VU0N_COV(0xa70u);
    // 0xa70  MSUB.xyzw vf0, vf26, vf22 | MOVE.xyzw vf24, vf24
    o = Out{};
    c.execUpper(0x01F6D02Du);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F8C33Cu, M, 4096u, gs_, mem_, 0x01F6D02Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(3);
    goto S1507;
S1457:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1508;
S1458:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1509;
S1459:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1510;
S1460:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1511;
S1461:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1512;
S1462:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1513;
S1463:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1514;
S1464:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    goto S1515;
S1465:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1516;
S1466:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    goto S1517;
S1467:
    VU0N_COV(0x5b0u);
    // 0x5b0  SUBw.w vf0, vf21, vf23w | RSQRT Q, vf0w, vf21w
    o = Out{};
    c.execUpper(0x0037A807u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x81F503BEu, M, 4096u, gs_, mem_, 0x0037A807u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1518;
S1468:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1519;
S1469:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    goto S1520;
S1470:
    VU0N_COV(0x780u);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1521;
S1471:
    VU0N_COV(0x7d8u);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1522;
S1472:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1523;
S1473:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1524;
S1474:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1525;
S1475:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1526;
S1476:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1527;
S1477:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    goto S1528;
S1478:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1529;
S1479:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    goto S1530;
S1480:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    goto S1531;
S1481:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    goto S1532;
S1482:
    VU0N_COV(0x258u);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S1483:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1533;
S1484:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1534;
S1485:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1535;
S1486:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1536;
S1487:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1537;
S1488:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1538;
S1489:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1539;
    goto S1540;
S1490:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1541;
S1491:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1542;
    goto S1543;
S1492:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1544;
S1493:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1545;
S1494:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1546;
    goto S1547;
S1495:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1548;
S1496:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1549;
S1497:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S1550;
    case 0x270u: goto S1551;
    case 0x2c0u: goto S1552;
    case 0x300u: goto S1553;
    case 0x428u: goto S1554;
    case 0x458u: goto S1555;
    case 0x4b8u: goto S1556;
    case 0x4c8u: goto S1557;
    case 0x528u: goto S1558;
    case 0x538u: goto S1559;
    case 0x5b0u: goto S1560;
    case 0x5f8u: goto S1561;
    case 0x618u: goto S1562;
    case 0x780u: goto S1563;
    case 0x7d8u: goto S1564;
    case 0x830u: goto S1565;
    case 0x840u: goto S1566;
    case 0x858u: goto S1567;
    case 0x918u: goto S1568;
    case 0xad0u: goto S1569;
    case 0xc80u: goto S1570;
    case 0xd10u: goto S1571;
    case 0xd20u: goto S1572;
    case 0xd50u: goto S1573;
    case 0xd80u: goto S1574;
    default: return false; // a jump the translation doesn't know
    }
S1498:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1575;
S1499:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1576;
S1500:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1577;
S1501:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1578;
S1502:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1579;
S1503:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1580;
S1504:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1581;
S1505:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S1582;
S1506:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S1583;
S1507:
    VU0N_COV(0xa78u);
    // 0xa78  ADDAx.xyzw ACC, vf22, vf0x | MOVE.xyzw vf14, vf18
    o = Out{};
    c.execUpper(0x01E0B03Cu);
    c.execLower(0x81EE933Cu, M, 4096u, gs_, mem_, 0x01E0B03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1584;
S1508:
    VU0N_COV(0x258u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S1509:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1585;
S1510:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1586;
S1511:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1587;
S1512:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1588;
S1513:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1589;
S1514:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S1590;
S1515:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1591;
    goto S1592;
S1516:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S1593;
S1517:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1594;
    goto S1595;
S1518:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1596;
S1519:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1597;
S1520:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (tk) goto S1598;
    goto S1599;
S1521:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1600;
S1522:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1601;
S1523:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    switch (jt) {
    case 0x250u: goto S1602;
    case 0x270u: goto S1603;
    case 0x2c0u: goto S1604;
    case 0x300u: goto S1605;
    case 0x428u: goto S1606;
    case 0x458u: goto S1607;
    case 0x4b8u: goto S1608;
    case 0x4c8u: goto S1609;
    case 0x528u: goto S1610;
    case 0x538u: goto S1611;
    case 0x5b0u: goto S1612;
    case 0x5f8u: goto S1613;
    case 0x618u: goto S1614;
    case 0x780u: goto S1615;
    case 0x7d8u: goto S1616;
    case 0x830u: goto S1617;
    case 0x840u: goto S1618;
    case 0x858u: goto S1619;
    case 0x918u: goto S1620;
    case 0xad0u: goto S1621;
    case 0xc80u: goto S1622;
    case 0xd10u: goto S1623;
    case 0xd20u: goto S1624;
    case 0xd50u: goto S1625;
    case 0xd80u: goto S1626;
    default: return false; // a jump the translation doesn't know
    }
S1524:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1627;
S1525:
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
    goto S1628;
S1526:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S1629;
S1527:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S413;
S1528:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1630;
S1529:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1631;
S1530:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1632;
S1531:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    commitF(1);
    goto S1633;
S1532:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    commitF(1);
    goto S1634;
S1533:
    VU0N_COV(0x280u);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S107;
S1534:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S108;
S1535:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S109;
S1536:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S110;
S1537:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S111;
S1538:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1539:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    if (++loops > kLoopLimit) return false;
    goto S113;
S1540:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S114;
S1541:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1542:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    if (++loops > kLoopLimit) return false;
    goto S115;
S1543:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    if (++loops > kLoopLimit) return false;
    goto S116;
S1544:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S117;
S1545:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S118;
S1546:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S119;
S1547:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S120;
S1548:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S121;
S1549:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S122;
S1550:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S123;
S1551:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S124;
S1552:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S125;
S1553:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S126;
S1554:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S127;
S1555:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S128;
S1556:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S129;
S1557:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S130;
S1558:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S131;
S1559:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S132;
S1560:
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
    goto S133;
S1561:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S134;
S1562:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S135;
S1563:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S42;
S1564:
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
    goto S43;
S1565:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S136;
S1566:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S137;
S1567:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S138;
S1568:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S139;
S1569:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S140;
S1570:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S141;
S1571:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S142;
S1572:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S143;
S1573:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S144;
S1574:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S145;
S1575:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S146;
    case 0x270u: goto S147;
    case 0x2c0u: goto S148;
    case 0x300u: goto S149;
    case 0x428u: goto S150;
    case 0x458u: goto S151;
    case 0x4b8u: goto S152;
    case 0x4c8u: goto S153;
    case 0x528u: goto S154;
    case 0x538u: goto S155;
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
S1576:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S171;
S1577:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S172;
S1578:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S173;
S1579:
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
    goto S174;
S1580:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S175;
S1581:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S176;
S1582:
    VU0N_COV(0xd60u);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S1583:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    if (++loops > kLoopLimit) return false;
    goto S178;
S1584:
    VU0N_COV(0xa80u);
    // 0xa80  MSUBw.w vf26, vf25, vf25w | LQ.xyzw vf15, 56(vi5)
    o = Out{};
    c.execUpper(0x0039CE8Fu);
    c.execLower(0x01EF2838u, M, 4096u, gs_, mem_, 0x0039CE8Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S1635;
S1585:
    VU0N_COV(0x280u);
    commitF(2);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S107;
S1586:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S108;
S1587:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S109;
S1588:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S110;
S1589:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S111;
S1590:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1591:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S113;
S1592:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S114;
S1593:
    VU0N_COV(0x340u);
    commitF(1);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1594:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S115;
S1595:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S116;
S1596:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S117;
S1597:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S118;
S1598:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S119;
S1599:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S120;
S1600:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S121;
S1601:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyz vf9, vf14, vf0x | IADD vi4, vi12, vi0
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01C07240u);
    c.execLower(0x80006130u, M, 4096u, gs_, mem_, 0x01C07240u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S122;
S1602:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S123;
S1603:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S124;
S1604:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S125;
S1605:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S126;
S1606:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S127;
S1607:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S128;
S1608:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S129;
S1609:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S130;
S1610:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S131;
S1611:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S132;
S1612:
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
    goto S133;
S1613:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S134;
S1614:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S135;
S1615:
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
    goto S42;
S1616:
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
    goto S43;
S1617:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S136;
S1618:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S137;
S1619:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S138;
S1620:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S139;
S1621:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S140;
S1622:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S141;
S1623:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S142;
S1624:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S143;
S1625:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S144;
S1626:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S145;
S1627:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S146;
    case 0x270u: goto S147;
    case 0x2c0u: goto S148;
    case 0x300u: goto S149;
    case 0x428u: goto S150;
    case 0x458u: goto S151;
    case 0x4b8u: goto S152;
    case 0x4c8u: goto S153;
    case 0x528u: goto S154;
    case 0x538u: goto S155;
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
S1628:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S171;
S1629:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S172;
S1630:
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
    goto S174;
S1631:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S175;
S1632:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S176;
S1633:
    VU0N_COV(0xd60u);
    commitF(0);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S1634:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S178;
S1635:
    VU0N_COV(0xa88u);
    commitF(2);
    // 0xa88  ABS.xyzw vf0, vf24 | FMAND vi10, vi10
    o = Out{};
    c.execUpper(0x01E0C1FDu);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x340A5000u, M, 4096u, gs_, mem_, 0x01E0C1FDu);
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    commitF(1);
S1636:
    VU0N_COV(0xa90u);
    // 0xa90  NOP | IBNE vi10, vi11, 0xab8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[11] != (int16_t)S.vi[10];
    commitF(0);
S1637:
    VU0N_COV(0xa98u);
    // 0xa98  NOP | IADDI vi12, vi0, 2
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x800C00B2u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1638;
    goto S1639;
S1638:
    VU0N_COV(0xab8u);
    // 0xab8  ADD.xyzw vf13, vf21, vf0 | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB68u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1640;
S1639:
    VU0N_COV(0xaa0u);
    // 0xaa0  ADDAx.xyzw ACC, vf21, vf0x | RSQRT Q, vf0w, vf26w
    o = Out{};
    c.execUpper(0x01E0A83Cu);
    c.execLower(0x81FA03BEu, M, 4096u, gs_, mem_, 0x01E0A83Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    qn = o.qValue; qdi = o.qStatusDi;
    goto S1641;
S1640:
    VU0N_COV(0xac0u);
    // 0xac0  NOP | JR vi15
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    goto S1642;
S1641:
    VU0N_COV(0xaa8u);
    // 0xaa8  MSUBw.xyzw vf13, vf24, vf25w | JR vi15
    o = Out{};
    c.execUpper(0x01F9C34Fu);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1643;
S1642:
    VU0N_COV(0xac8u);
    // 0xac8  NOP | ILW.y vi13, 3(vi4)
    o = Out{};
    c.execLower(0x088D2003u, M, 4096u, gs_, mem_, 0x000002FFu);
    switch (jt) {
    case 0x250u: goto S1644;
    case 0x270u: goto S1645;
    case 0x2c0u: goto S1646;
    case 0x300u: goto S1647;
    case 0x428u: goto S1648;
    case 0x458u: goto S1649;
    case 0x4b8u: goto S1650;
    case 0x4c8u: goto S1651;
    case 0x528u: goto S1652;
    case 0x538u: goto S1653;
    case 0x5b0u: goto S1654;
    case 0x5f8u: goto S1655;
    case 0x618u: goto S1656;
    case 0x780u: goto S1657;
    case 0x7d8u: goto S1658;
    case 0x830u: goto S1659;
    case 0x840u: goto S1660;
    case 0x858u: goto S1661;
    case 0x918u: goto S1662;
    case 0xad0u: goto S1663;
    case 0xc80u: goto S1664;
    case 0xd10u: goto S1665;
    case 0xd20u: goto S1666;
    case 0xd50u: goto S1667;
    case 0xd80u: goto S1668;
    default: return false; // a jump the translation doesn't know
    }
S1643:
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
    case 0x250u: goto S1163;
    case 0x270u: goto S1164;
    case 0x2c0u: goto S1165;
    case 0x300u: goto S1166;
    case 0x428u: goto S1167;
    case 0x458u: goto S1168;
    case 0x4b8u: goto S1169;
    case 0x4c8u: goto S1170;
    case 0x528u: goto S1171;
    case 0x538u: goto S1172;
    case 0x5b0u: goto S1173;
    case 0x5f8u: goto S1174;
    case 0x618u: goto S1175;
    case 0x780u: goto S1176;
    case 0x7d8u: goto S1177;
    case 0x830u: goto S1178;
    case 0x840u: goto S1179;
    case 0x858u: goto S1180;
    case 0x918u: goto S1181;
    case 0xad0u: goto S1182;
    case 0xc80u: goto S1183;
    case 0xd10u: goto S1184;
    case 0xd20u: goto S1185;
    case 0xd50u: goto S1186;
    case 0xd80u: goto S1187;
    default: return false; // a jump the translation doesn't know
    }
S1644:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1669;
S1645:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1670;
S1646:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1671;
S1647:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1672;
S1648:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1673;
S1649:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1674;
S1650:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1675;
S1651:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    commitF(0);
    goto S1676;
S1652:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1677;
S1653:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    commitF(0);
    goto S1678;
S1654:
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
    goto S1679;
S1655:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1680;
S1656:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    commitF(0);
    goto S1681;
S1657:
    VU0N_COV(0x780u);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1682;
S1658:
    VU0N_COV(0x7d8u);
    commitF(0);
    // 0x7d8  MUL.xyzw vf24, vf13, vf18 | MTIR vi2, vf4w
    bkn = S.vi[2];
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x806223FCu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1683;
S1659:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1684;
S1660:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1685;
S1661:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1686;
S1662:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1687;
S1663:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1688;
S1664:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    commitF(0);
    goto S1689;
S1665:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1690;
S1666:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    commitF(0);
    goto S1691;
S1667:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    commitF(0);
    goto S1692;
S1668:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    commitF(0);
    goto S1693;
S1669:
    VU0N_COV(0x258u);
    commitF(0);
    // 0x258  ADDAx.xy ACC, vf0, vf27x | NOP
    o = Out{};
    c.execUpper(0x019B003Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S54;
S1670:
    VU0N_COV(0x278u);
    // 0x278  MUL.xyzw vf25, vf30, vf21 | NOP
    o = Out{};
    c.execUpper(0x01F5F66Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1694;
S1671:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1695;
S1672:
    VU0N_COV(0x308u);
    // 0x308  MADDAy.xyzw ACC, vf28, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F5E0BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1696;
S1673:
    VU0N_COV(0x430u);
    // 0x430  ADDx.xyzw vf28, vf9, vf0x | IADD vi4, vi0, vi13
    bkn = S.vi[4];
    o = Out{};
    c.execUpper(0x01E04F00u);
    c.execLower(0x800D0130u, M, 4096u, gs_, mem_, 0x01E04F00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1697;
S1674:
    VU0N_COV(0x460u);
    // 0x460  MADDz.w vf15, vf0, vf23z | IADD vi6, vi0, vi13
    bkn = S.vi[6];
    o = Out{};
    c.execUpper(0x003703CAu);
    c.execLower(0x800D01B0u, M, 4096u, gs_, mem_, 0x003703CAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S1698;
S1675:
    VU0N_COV(0x4c0u);
    // 0x4c0  NOP | LQ.xyzw vf13, 33(vi8)
    o = Out{};
    c.execLower(0x01ED4021u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1699;
S1676:
    VU0N_COV(0x4d0u);
    // 0x4d0  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1700;
    goto S1701;
S1677:
    VU0N_COV(0x530u);
    // 0x530  NOP | LQ.xyzw vf14, 65(vi8)
    o = Out{};
    c.execLower(0x01EE4041u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1702;
S1678:
    VU0N_COV(0x540u);
    // 0x540  NOP | ISUBIU vi8, vi8, 0x2
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x12084002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1703;
    goto S1704;
S1679:
    VU0N_COV(0x5b8u);
    // 0x5b8  MADDx.xyzw vf13, vf0, vf0x | ILW.x vi15, 120(vi3)
    o = Out{};
    c.execUpper(0x01E00348u);
    c.execLower(0x090F1878u, M, 4096u, gs_, mem_, 0x01E00348u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1705;
S1680:
    VU0N_COV(0x600u);
    // 0x600  MULq.xyzw vf13, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E06B5Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1706;
S1681:
    VU0N_COV(0x620u);
    // 0x620  NOP | ISUBIU vi9, vi9, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12094801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (tk) goto S1707;
    goto S1708;
S1682:
    VU0N_COV(0x788u);
    // 0x788  ADDx.xyzw vf3, vf13, vf0x | MFIR.w vf5, vi13
    o = Out{};
    c.execUpper(0x01E068C0u);
    c.execLower(0x80256BFDu, M, 4096u, gs_, mem_, 0x01E068C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1709;
S1683:
    VU0N_COV(0x7e0u);
    // 0x7e0  ADDx.xyzw vf8, vf13, vf0x | MTIR vi3, vf5w
    bkn = S.vi[3];
    o = Out{};
    c.execUpper(0x01E06A00u);
    c.execLower(0x80632BFCu, M, 4096u, gs_, mem_, 0x01E06A00u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S71;
S1684:
    VU0N_COV(0x838u);
    // 0x838  ADDx.xyzw vf18, vf30, vf0x | IADDI vi12, vi0, 0
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0F480u);
    c.execLower(0x800C0032u, M, 4096u, gs_, mem_, 0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x250u: goto S1710;
    case 0x270u: goto S1711;
    case 0x2c0u: goto S1712;
    case 0x300u: goto S1713;
    case 0x428u: goto S1714;
    case 0x458u: goto S1715;
    case 0x4b8u: goto S1716;
    case 0x4c8u: goto S1717;
    case 0x528u: goto S1718;
    case 0x538u: goto S1719;
    case 0x5b0u: goto S1720;
    case 0x5f8u: goto S1721;
    case 0x618u: goto S1722;
    case 0x780u: goto S1723;
    case 0x7d8u: goto S1724;
    case 0x830u: goto S1725;
    case 0x840u: goto S1726;
    case 0x858u: goto S1727;
    case 0x918u: goto S1728;
    case 0xad0u: goto S1729;
    case 0xc80u: goto S1730;
    case 0xd10u: goto S1731;
    case 0xd20u: goto S1732;
    case 0xd50u: goto S1733;
    case 0xd80u: goto S1734;
    default: return false; // a jump the translation doesn't know
    }
S1685:
    VU0N_COV(0x848u);
    // 0x848  ADDx.xyzw vf14, vf30, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0F380u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1735;
S1686:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf0, vf0, vf31x | IADDIU vi10, vi0, 0x8
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01FF0000u);
    if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;
    c.execLower(0x100A0008u, M, 4096u, gs_, mem_, 0x01FF0000u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;
    goto S1736;
S1687:
    VU0N_COV(0x920u);
    // 0x920  NOP | LQ.xyzw vf25, 17(vi14)
    o = Out{};
    c.execLower(0x01F97011u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S1737;
S1688:
    VU0N_COV(0xad8u);
    // 0xad8  MULy.xyzw vf15, vf28, vf31y | LQ.xyzw vf25, 21(vi14)
    o = Out{};
    c.execUpper(0x01FFE3D9u);
    c.execLower(0x01F97015u, M, 4096u, gs_, mem_, 0x01FFE3D9u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1738;
S1689:
    VU0N_COV(0xc88u);
    // 0xc88  SUBx.xyzw vf1, vf0, vf8x | NOP
    o = Out{};
    c.execUpper(0x01E80044u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1739;
S1690:
    VU0N_COV(0xd18u);
    // 0xd18  ADDw.xyzw vf2, vf6, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E73083u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1740;
S1691:
    VU0N_COV(0xd28u);
    // 0xd28  ADD.xyzw vf1, vf6, vf6 | NOP
    o = Out{};
    c.execUpper(0x01E63068u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1741;
S1692:
    VU0N_COV(0xd58u);
    // 0xd58  MINI.xyzw vf1, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E4186Fu);
    goto S1742;
S1693:
    VU0N_COV(0xd88u);
    // 0xd88  ABS.xyzw vf28, vf4 | NOP
    o = Out{};
    c.execUpper(0x01FC21FDu);
    goto S1743;
S1694:
    VU0N_COV(0x280u);
    commitF(1);
    // 0x280  MULAx.x ACC, vf31, vf24x | NOP
    o = Out{};
    c.execUpper(0x0118F9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S107;
S1695:
    VU0N_COV(0x2d0u);
    // 0x2d0  MADDz.xyzw vf24, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S108;
S1696:
    VU0N_COV(0x310u);
    // 0x310  MADDz.xyzw vf25, vf29, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F5EE4Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S109;
S1697:
    VU0N_COV(0x438u);
    // 0x438  ADDx.xyzw vf29, vf10, vf0x | IADD vi12, vi0, vi3
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E05740u);
    c.execLower(0x80030330u, M, 4096u, gs_, mem_, 0x01E05740u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1744;
S1698:
    VU0N_COV(0x468u);
    // 0x468  ADDx.xyzw vf31, vf12, vf0x | ILW.x vi9, 120(vi3)
    o = Out{};
    c.execUpper(0x01E067C0u);
    c.execLower(0x09091878u, M, 4096u, gs_, mem_, 0x01E067C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S1745;
S1699:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1700:
    VU0N_COV(0x4a8u);
    // 0x4a8  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 151;
    if (++loops > kLoopLimit) return false;
    goto S113;
S1701:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDx.xyzw vf31, vf7, vf0x | ILW.x vi9, 120(vi2)
    o = Out{};
    c.execUpper(0x01E03FC0u);
    c.execLower(0x09091078u, M, 4096u, gs_, mem_, 0x01E03FC0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S114;
S1702:
    VU0N_COV(0x340u);
    commitF(0);
    // 0x340  SUBAy.x ACC, vf13, vf14y | IADDI vi1, vi1, 1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x010E687Du);
    c.execLower(0x80010872u, M, 4096u, gs_, mem_, 0x010E687Du);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S112;
S1703:
    VU0N_COV(0x518u);
    // 0x518  NOP | JALR vi15, vi9
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[9] * 8u) & 0xFFFu; S.vi[15] = 165;
    if (++loops > kLoopLimit) return false;
    goto S115;
S1704:
    VU0N_COV(0x548u);
    // 0x548  NOP | IBEQ vi4, vi0, 0x640
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 == (int16_t)S.vi[4];
    if (++loops > kLoopLimit) return false;
    goto S116;
S1705:
    VU0N_COV(0x5c0u);
    // 0x5c0  ADDx.xyzw vf30, vf11, vf0x | IADDIU vi10, vi0, 0x10
    bkn = S.vi[10];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x100A0010u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S117;
S1706:
    VU0N_COV(0x608u);
    // 0x608  MULq.xyzw vf21, vf21, vf0 | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E0AD5Cu);
    S.vi[15] = 195;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S118;
S1707:
    VU0N_COV(0x568u);
    // 0x568  ADDx.xyzw vf30, vf6, vf0x | LQ.xyzw vf24, 32(vi8)
    o = Out{};
    c.execUpper(0x01E03780u);
    c.execLower(0x01F84020u, M, 4096u, gs_, mem_, 0x01E03780u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S119;
S1708:
    VU0N_COV(0x628u);
    // 0x628  NOP | ISUBIU vi9, vi6, 0x1
    bkn = S.vi[9];
    o = Out{};
    c.execLower(0x12093001u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S120;
S1709:
    VU0N_COV(0x790u);
    // 0x790  ADDx.xyz vf4, vf14, vf0x | ILW.x vi15, 128(vi3)
    o = Out{};
    c.execUpper(0x01C07100u);
    c.execLower(0x090F1880u, M, 4096u, gs_, mem_, 0x01C07100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S1746;
S1710:
    VU0N_COV(0x250u);
    // 0x250  MUL.xyzw vf27, vf21, vf30 | NOP
    o = Out{};
    c.execUpper(0x01FEAEEAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S123;
S1711:
    VU0N_COV(0x270u);
    // 0x270  MUL.xyzw vf24, vf29, vf21 | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5EE2Au);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5EE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S124;
S1712:
    VU0N_COV(0x2c0u);
    // 0x2c0  MULAx.xyzw ACC, vf27, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S125;
S1713:
    VU0N_COV(0x300u);
    // 0x300  MULAx.xyzw ACC, vf27, vf21x | LQ.xyzw vf26, 1(vi0)
    o = Out{};
    c.execUpper(0x01F5D9BCu);
    c.execLower(0x01FA0001u, M, 4096u, gs_, mem_, 0x01F5D9BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S126;
S1714:
    VU0N_COV(0x428u);
    // 0x428  ADDx.xyzw vf27, vf8, vf0x | IADD vi5, vi0, vi12
    bkn = S.vi[5];
    o = Out{};
    c.execUpper(0x01E046C0u);
    c.execLower(0x800C0170u, M, 4096u, gs_, mem_, 0x01E046C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S127;
S1715:
    VU0N_COV(0x458u);
    // 0x458  ADDA.w ACC, vf7, vf12 | IADD vi7, vi0, vi12
    bkn = S.vi[7];
    o = Out{};
    c.execUpper(0x002C3ABCu);
    c.execLower(0x800C01F0u, M, 4096u, gs_, mem_, 0x002C3ABCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S128;
S1716:
    VU0N_COV(0x4b8u);
    // 0x4b8  MADDx.xyzw vf14, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00388u);
    S.vi[15] = 153;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S129;
S1717:
    VU0N_COV(0x4c8u);
    // 0x4c8  NOP | IBNE vi8, vi4, 0x4a8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[4] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S130;
S1718:
    VU0N_COV(0x528u);
    // 0x528  MADDx.xyzw vf13, vf0, vf0x | BAL vi15, 0x340
    o = Out{};
    c.execUpper(0x01E00348u);
    S.vi[15] = 167;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S131;
S1719:
    VU0N_COV(0x538u);
    // 0x538  NOP | IBNE vi8, vi6, 0x518
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[6] != (int16_t)S.vi[8];
    if (++loops > kLoopLimit) return false;
    goto S132;
S1720:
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
    goto S133;
S1721:
    VU0N_COV(0x5f8u);
    // 0x5f8  MADDx.xyzw vf14, vf0, vf0x | WAITQ
    o = Out{};
    c.execUpper(0x01E00388u);
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x01E00388u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S134;
S1722:
    VU0N_COV(0x618u);
    // 0x618  NOP | IBGTZ vi9, 0x568
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[9] > 0;
    if (++loops > kLoopLimit) return false;
    goto S135;
S1723:
    VU0N_COV(0x780u);
    commitF(1);
    commitF(0);
    // 0x780  MUL.xyzw vf24, vf13, vf18 | MFIR.w vf4, vi12
    o = Out{};
    c.execUpper(0x01F26E2Au);
    c.execLower(0x802463FDu, M, 4096u, gs_, mem_, 0x01F26E2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S42;
S1724:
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
    goto S43;
S1725:
    VU0N_COV(0x830u);
    // 0x830  ADDx.xyzw vf13, vf29, vf0x | JR vi15
    o = Out{};
    c.execUpper(0x01E0EB40u);
    jt = ((uint32_t)(uint16_t)S.vi[15] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S136;
S1726:
    VU0N_COV(0x840u);
    // 0x840  ADDx.xyzw vf13, vf21, vf0x | IADDI vi12, vi0, 1
    bkn = S.vi[12];
    o = Out{};
    c.execUpper(0x01E0AB40u);
    c.execLower(0x800C0072u, M, 4096u, gs_, mem_, 0x01E0AB40u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S137;
S1727:
    VU0N_COV(0x858u);
    // 0x858  MUL.xyzw vf24, vf21, vf29 | LQ.xyzw vf25, 3(vi0)
    o = Out{};
    c.execUpper(0x01FDAE2Au);
    c.execLower(0x01F90003u, M, 4096u, gs_, mem_, 0x01FDAE2Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S138;
S1728:
    VU0N_COV(0x918u);
    // 0x918  MUL.xyzw vf31, vf30, vf21 | LQ.xyzw vf24, 16(vi14)
    o = Out{};
    c.execUpper(0x01F5F7EAu);
    c.execLower(0x01F87010u, M, 4096u, gs_, mem_, 0x01F5F7EAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S139;
S1729:
    VU0N_COV(0xad0u);
    // 0xad0  MULx.xyzw vf14, vf27, vf31x | LQ.xyzw vf24, 20(vi14)
    o = Out{};
    c.execUpper(0x01FFDB98u);
    c.execLower(0x01F87014u, M, 4096u, gs_, mem_, 0x01FFDB98u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S140;
S1730:
    VU0N_COV(0xc80u);
    // 0xc80  CLIPw.xyz vf5, vf8w | MOVE.xyzw vf27, vf27
    o = Out{};
    c.execUpper(0x01C829FFu);
    c.execLower(0x81FBDB3Cu, M, 4096u, gs_, mem_, 0x01C829FFu);
    cl[nc++ & 7u] = o.workingClip;
    if (++loops > kLoopLimit) return false;
    goto S141;
S1731:
    VU0N_COV(0xd10u);
    // 0xd10  SUBw.xyzw vf1, vf6, vf7w | B 0x810
    o = Out{};
    c.execUpper(0x01E73047u);
    /* B */
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S142;
S1732:
    VU0N_COV(0xd20u);
    // 0xd20  ABS.xyzw vf27, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FB29FDu);
    if (++loops > kLoopLimit) return false;
    goto S143;
S1733:
    VU0N_COV(0xd50u);
    // 0xd50  MAX.xyzw vf2, vf3, vf4 | NOP
    o = Out{};
    c.execUpper(0x01E418ABu);
    if (++loops > kLoopLimit) return false;
    goto S144;
S1734:
    VU0N_COV(0xd80u);
    // 0xd80  ABS.xyzw vf27, vf3 | NOP
    o = Out{};
    c.execUpper(0x01FB19FDu);
    if (++loops > kLoopLimit) return false;
    goto S145;
S1735:
    VU0N_COV(0x850u);
    // 0x850  ADDx.xyzw vf18, vf30, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0F480u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x250u: goto S146;
    case 0x270u: goto S147;
    case 0x2c0u: goto S148;
    case 0x300u: goto S149;
    case 0x428u: goto S150;
    case 0x458u: goto S151;
    case 0x4b8u: goto S152;
    case 0x4c8u: goto S153;
    case 0x528u: goto S154;
    case 0x538u: goto S155;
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
S1736:
    VU0N_COV(0x868u);
    // 0x868  ADDAx.xyzw ACC, vf30, vf0x | IADDI vi11, vi0, -16
    bkn = S.vi[11];
    o = Out{};
    c.execUpper(0x01E0F03Cu);
    c.execLower(0x800B0432u, M, 4096u, gs_, mem_, 0x01E0F03Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S171;
S1737:
    VU0N_COV(0x928u);
    // 0x928  NOP | LQ.xyzw vf26, 18(vi14)
    o = Out{};
    c.execLower(0x01FA7012u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S172;
S1738:
    VU0N_COV(0xae0u);
    // 0xae0  MULz.xyzw vf16, vf29, vf31z | LQ.xyzw vf26, 22(vi14)
    o = Out{};
    c.execUpper(0x01FFEC1Au);
    c.execLower(0x01FA7016u, M, 4096u, gs_, mem_, 0x01FFEC1Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S173;
S1739:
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
    goto S174;
S1740:
    VU0N_COV(0x810u);
    // 0x810  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S175;
S1741:
    VU0N_COV(0xd30u);
    // 0xd30  ADDAw.xyzw ACC, vf0, vf7w | NOP
    o = Out{};
    c.execUpper(0x01E7003Fu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S176;
S1742:
    VU0N_COV(0xd60u);
    // 0xd60  MAX.xyzw vf2, vf2, vf5 | NOP
    o = Out{};
    c.execUpper(0x01E510ABu);
    if (++loops > kLoopLimit) return false;
    goto S177;
S1743:
    VU0N_COV(0xd90u);
    // 0xd90  ABS.xyzw vf29, vf5 | NOP
    o = Out{};
    c.execUpper(0x01FD29FDu);
    if (++loops > kLoopLimit) return false;
    goto S178;
S1744:
    VU0N_COV(0x440u);
    // 0x440  ADDx.xyzw vf30, vf11, vf0x | ISUBIU vi13, vi2, 0x1
    bkn = S.vi[13];
    o = Out{};
    c.execUpper(0x01E05F80u);
    c.execLower(0x120D1001u, M, 4096u, gs_, mem_, 0x01E05F80u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S207;
S1745:
    VU0N_COV(0x470u);
    // 0x470  ADDx.xyzw vf30, vf11, vf0x | IBEQ vi5, vi0, 0x4d8
    o = Out{};
    c.execUpper(0x01E05F80u);
    tk = (int16_t)0 == (int16_t)S.vi[5];
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S208;
S1746:
    VU0N_COV(0x798u);
    // 0x798  ADDx.xyz vf5, vf15, vf0x | MOVE.xyzw vf27, vf8
    o = Out{};
    c.execUpper(0x01C07940u);
    c.execLower(0x81FB433Cu, M, 4096u, gs_, mem_, 0x01C07940u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S242;
}

static bool vu0_A_df0(Core &c, bool hwVf0)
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

static bool vu0_A_e68(Core &c, bool hwVf0)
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

static const Program kPrograms_A[] = {
    {0xdd0u, vu0_A_dd0},
    {0xdf0u, vu0_A_df0},
    {0xe68u, vu0_A_e68},
};

static bool vu0_B_c08(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S1:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
S2:
    VU0N_COV(0xc18u);
    // 0xc18  NOP | IADDIU vi4, vi0, 0x40
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x10040040u, M, 4096u, gs_, mem_, 0x000002FFu);
S3:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | IADDIU vi5, vi0, 0x20
    bkn = S.vi[5];
    o = Out{};
    c.execLower(0x10050020u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
S4:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IADDIU vi6, vi0, 0x10
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x10060010u, M, 4096u, gs_, mem_, 0x000002FFu);
S5:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | IADDIU vi7, vi0, 0xc0
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x100700C0u, M, 4096u, gs_, mem_, 0x000002FFu);
S6:
    VU0N_COV(0xc38u);
    // 0xc38  NOP | IADDIU vi8, vi0, 0xe0
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x100800E0u, M, 4096u, gs_, mem_, 0x000002FFu);
S7:
    VU0N_COV(0xc40u);
    // 0xc40  NOP | IADD vi2, vi0, vi0
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x800000B0u, M, 4096u, gs_, mem_, 0x000002FFu);
S8:
    VU0N_COV(0xc48u);
    // 0xc48  NOP | JR vi10
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[10] * 8u) & 0xFFFu;
S9:
    VU0N_COV(0xc50u);
    // 0xc50  SUBw.x vf9, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01004247u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x0u: goto S10;
    case 0x18u: goto S11;
    case 0x2e0u: goto S12;
    case 0x330u: goto S13;
    case 0x380u: goto S14;
    case 0x620u: goto S15;
    case 0x698u: goto S16;
    case 0x710u: goto S17;
    case 0x7a8u: goto S18;
    case 0x820u: goto S19;
    case 0x8a0u: goto S20;
    case 0xc08u: goto S21;
    case 0xc58u: goto S22;
    default: return false; // a jump the translation doesn't know
    }
S10:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S23;
S11:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S24;
S12:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    goto S25;
S13:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S26;
S14:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S27;
S15:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S28;
S16:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S29;
S17:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S30;
S18:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S31;
S19:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S32;
S20:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S33;
S21:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S34;
S22:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S35;
S23:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    goto S36;
S24:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    goto S37;
S25:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    if (tk) goto S38;
    goto S39;
S26:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S40;
S27:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S41;
S28:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    goto S42;
S29:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    goto S43;
S30:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    goto S44;
S31:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    if (tk) goto S45;
    goto S46;
S32:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    if (tk) goto S47;
    goto S48;
S33:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    if (tk) goto S49;
    goto S50;
S34:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S51;
S35:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S52;
S36:
    VU0N_COV(0x10u);
    // 0x010  NOP | IADDIU vi1, vi1, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x10010801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S53;
S37:
    VU0N_COV(0x28u);
    // 0x028  NOP | IBEQ vi1, vi12, 0x0b0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    commitF(0);
    goto S54;
S38:
    VU0N_COV(0x370u);
    // 0x370  NOP | BAL vi11, 0xb88
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 112;
    commitF(0);
    goto S55;
S39:
    VU0N_COV(0x2f0u);
    // 0x2f0  NOP | IBNE vi9, vi0, 0x320
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    goto S56;
S40:
    VU0N_COV(0x340u);
    // 0x340  NOP | NOP
    o = Out{};
    commitF(0);
    if (tk) goto S57;
    goto S58;
S41:
    VU0N_COV(0x390u);
    // 0x390  NOP | NOP
    o = Out{};
    commitF(0);
    if (tk) goto S59;
    goto S60;
S42:
    VU0N_COV(0x630u);
    // 0x630  NOP | NOP
    o = Out{};
    commitF(0);
    goto S61;
S43:
    VU0N_COV(0x6a8u);
    // 0x6a8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S62;
S44:
    VU0N_COV(0x720u);
    // 0x720  NOP | NOP
    o = Out{};
    commitF(0);
    goto S63;
S45:
    VU0N_COV(0x810u);
    // 0x810  NOP | BAL vi11, 0xa20
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 260;
    commitF(0);
    goto S64;
S46:
    VU0N_COV(0x7b8u);
    // 0x7b8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S65;
S47:
    VU0N_COV(0x890u);
    // 0x890  NOP | BAL vi11, 0x990
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 276;
    commitF(0);
    goto S66;
S48:
    VU0N_COV(0x830u);
    // 0x830  NOP | NOP
    o = Out{};
    commitF(0);
    goto S67;
S49:
    VU0N_COV(0x910u);
    // 0x910  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S68;
S50:
    VU0N_COV(0x8b0u);
    // 0x8b0  NOP | NOP
    o = Out{};
    commitF(0);
    goto S69;
S51:
    VU0N_COV(0xc18u);
    // 0xc18  NOP | IADDIU vi4, vi0, 0x40
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x10040040u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S3;
S52:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf11, 2(vi0)
    o = Out{};
    c.execLower(0x01EB0002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S70;
S53:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S1;
S54:
    VU0N_COV(0x30u);
    // 0x030  NOP | NOP
    o = Out{};
    if (tk) goto S71;
    goto S72;
S55:
    VU0N_COV(0x378u);
    // 0x378  NOP | NOP
    o = Out{};
    goto S73;
S56:
    VU0N_COV(0x2f8u);
    // 0x2f8  NOP | NOP
    o = Out{};
    if (tk) goto S74;
    goto S75;
S57:
    VU0N_COV(0x370u);
    // 0x370  NOP | BAL vi11, 0xb88
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 112;
    if (++loops > kLoopLimit) return false;
    goto S55;
S58:
    VU0N_COV(0x348u);
    // 0x348  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S76;
S59:
    VU0N_COV(0x3c0u);
    // 0x3c0  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S77;
S60:
    VU0N_COV(0x398u);
    // 0x398  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S78;
S61:
    VU0N_COV(0x638u);
    // 0x638  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S79;
S62:
    VU0N_COV(0x6b0u);
    // 0x6b0  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S80;
S63:
    VU0N_COV(0x728u);
    // 0x728  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S81;
S64:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    goto S82;
S65:
    VU0N_COV(0x7c0u);
    // 0x7c0  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S83;
S66:
    VU0N_COV(0x898u);
    // 0x898  NOP | NOP
    o = Out{};
    goto S84;
S67:
    VU0N_COV(0x838u);
    // 0x838  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S85;
S68:
    VU0N_COV(0x918u);
    // 0x918  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S86;
S69:
    VU0N_COV(0x8b8u);
    // 0x8b8  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S87;
S70:
    VU0N_COV(0xc70u);
    // 0xc70  NOP | LQ.xyzw vf14, 3(vi0)
    o = Out{};
    c.execLower(0x01EE0003u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S88;
S71:
    VU0N_COV(0xb0u);
    // 0x0b0  NOP | LQ.xyzw vf22, 0(vi0)
    o = Out{};
    c.execLower(0x01F60000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S89;
S72:
    VU0N_COV(0x38u);
    // 0x038  NOP | IADDIU vi12, vi0, 0x2
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S90;
S73:
    VU0N_COV(0xb88u);
    // 0xb88  NOP | DIV Q, vf20y, vf18y
    o = Out{};
    c.execLower(0x80B2A3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S91;
S74:
    VU0N_COV(0x320u);
    // 0x320  NOP | BAL vi11, 0xb48
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 102;
    goto S92;
S75:
    VU0N_COV(0x300u);
    // 0x300  NOP | SQ.xyzw vf23, 3(vi0)
    o = Out{};
    c.execLower(0x03E0B803u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S93;
S76:
    VU0N_COV(0x350u);
    // 0x350  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S94;
S77:
    VU0N_COV(0x3c8u);
    // 0x3c8  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S95;
S78:
    VU0N_COV(0x3a0u);
    // 0x3a0  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S96;
S79:
    VU0N_COV(0x640u);
    // 0x640  NOP | IBNE vi9, vi0, 0x688
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S97;
S80:
    VU0N_COV(0x6b8u);
    // 0x6b8  NOP | IBNE vi9, vi0, 0x700
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S98;
S81:
    VU0N_COV(0x730u);
    // 0x730  NOP | IBNE vi9, vi0, 0x798
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S99;
S82:
    VU0N_COV(0xa20u);
    // 0xa20  ADDx.z vf13, vf8, vf20x | MOVE.z vf14, vf20
    o = Out{};
    c.execUpper(0x00544340u);
    c.execLower(0x804EA33Cu, M, 4096u, gs_, mem_, 0x00544340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S100;
S83:
    VU0N_COV(0x7c8u);
    // 0x7c8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S101;
S84:
    VU0N_COV(0x990u);
    // 0x990  ADDy.z vf13, vf8, vf20y | MR32.xy vf14, vf19
    o = Out{};
    c.execUpper(0x00544341u);
    c.execLower(0x818E9B3Du, M, 4096u, gs_, mem_, 0x00544341u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S102;
S85:
    VU0N_COV(0x840u);
    // 0x840  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S103;
S86:
    VU0N_COV(0x920u);
    // 0x920  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S104;
S87:
    VU0N_COV(0x8c0u);
    // 0x8c0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S105;
S88:
    VU0N_COV(0xc78u);
    // 0xc78  NOP | LQ.xyzw vf15, 4(vi0)
    o = Out{};
    c.execLower(0x01EF0004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S106;
S89:
    VU0N_COV(0xb8u);
    // 0x0b8  ADDx.xyzw vf1, vf2, vf0x | MOVE.xyzw vf4, vf2
    o = Out{};
    c.execUpper(0x01E01040u);
    c.execLower(0x81E4133Cu, M, 4096u, gs_, mem_, 0x01E01040u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S107;
S90:
    VU0N_COV(0x40u);
    // 0x040  NOP | NOP
    o = Out{};
    goto S108;
S91:
    VU0N_COV(0xb90u);
    // 0xb90  ADDy.x vf13, vf8, vf17y | NOP
    o = Out{};
    c.execUpper(0x01114341u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S109;
S92:
    VU0N_COV(0x328u);
    // 0x328  NOP | NOP
    o = Out{};
    goto S110;
S93:
    VU0N_COV(0x308u);
    // 0x308  ADDx.xyzw vf6, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01180u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01180u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S111;
S94:
    VU0N_COV(0x358u);
    // 0x358  ADDx.x vf22, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x01104580u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S112;
S95:
    VU0N_COV(0x3d0u);
    // 0x3d0  SUB.xy vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x018005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S113;
S96:
    VU0N_COV(0x3a8u);
    // 0x3a8  ADD.x vf22, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x010845A8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S114;
S97:
    VU0N_COV(0x648u);
    // 0x648  NOP | NOP
    o = Out{};
    if (tk) goto S115;
    goto S116;
S98:
    VU0N_COV(0x6c0u);
    // 0x6c0  NOP | NOP
    o = Out{};
    if (tk) goto S117;
    goto S118;
S99:
    VU0N_COV(0x738u);
    // 0x738  NOP | NOP
    o = Out{};
    if (tk) goto S119;
    goto S120;
S100:
    VU0N_COV(0xa28u);
    // 0xa28  ADDz.y vf14, vf8, vf19z | MOVE.x vf13, vf17
    o = Out{};
    c.execUpper(0x00934382u);
    c.execLower(0x810D8B3Cu, M, 4096u, gs_, mem_, 0x00934382u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S121;
S101:
    VU0N_COV(0x7d0u);
    // 0x7d0  NOP | NOP
    o = Out{};
    if (tk) goto S122;
    goto S123;
S102:
    VU0N_COV(0x998u);
    // 0x998  ADDz.z vf14, vf8, vf20z | MR32.xy vf13, vf18
    o = Out{};
    c.execUpper(0x00544382u);
    c.execLower(0x818D933Du, M, 4096u, gs_, mem_, 0x00544382u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S124;
S103:
    VU0N_COV(0x848u);
    // 0x848  NOP | NOP
    o = Out{};
    if (tk) goto S125;
    goto S126;
S104:
    VU0N_COV(0x928u);
    // 0x928  ADD.xyz vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x01C841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S127;
S105:
    VU0N_COV(0x8c8u);
    // 0x8c8  NOP | NOP
    o = Out{};
    if (tk) goto S128;
    goto S129;
S106:
    VU0N_COV(0xc80u);
    // 0xc80  SUB.xyzw vf10, vf10, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E752ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S130;
S107:
    VU0N_COV(0xc0u);
    // 0x0c0  NOP | SQ.xyzw vf22, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S131;
S108:
    VU0N_COV(0x48u);
    // 0x048  NOP | IBEQ vi1, vi12, 0x100
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    goto S132;
S109:
    VU0N_COV(0xb98u);
    // 0xb98  ADDy.z vf13, vf8, vf19y | NOP
    o = Out{};
    c.execUpper(0x00534341u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S133;
S110:
    VU0N_COV(0xb48u);
    // 0xb48  NOP | DIV Q, vf20x, vf17x
    o = Out{};
    c.execLower(0x8011A3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S134;
S111:
    VU0N_COV(0x310u);
    // 0x310  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S135;
S112:
    VU0N_COV(0x360u);
    // 0x360  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S136;
S113:
    VU0N_COV(0x3d8u);
    // 0x3d8  SUB.zw vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x006005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S137;
S114:
    VU0N_COV(0x3b0u);
    // 0x3b0  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S138;
S115:
    VU0N_COV(0x688u);
    // 0x688  NOP | BAL vi11, 0xb88
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 211;
    goto S139;
S116:
    VU0N_COV(0x650u);
    // 0x650  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S140;
S117:
    VU0N_COV(0x700u);
    // 0x700  NOP | BAL vi11, 0xbc8
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 226;
    goto S141;
S118:
    VU0N_COV(0x6c8u);
    // 0x6c8  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S142;
S119:
    VU0N_COV(0x798u);
    // 0x798  NOP | BAL vi11, 0xab8
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 245;
    goto S143;
S120:
    VU0N_COV(0x740u);
    // 0x740  NOP | LQ.xyzw vf23, 3(vi0)
    o = Out{};
    c.execLower(0x01F70003u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S144;
S121:
    VU0N_COV(0xa30u);
    // 0xa30  ADDz.y vf13, vf8, vf17z | MOVE.x vf14, vf19
    o = Out{};
    c.execUpper(0x00914342u);
    c.execLower(0x810E9B3Cu, M, 4096u, gs_, mem_, 0x00914342u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S145;
S122:
    VU0N_COV(0x810u);
    // 0x810  NOP | BAL vi11, 0xa20
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 260;
    if (++loops > kLoopLimit) return false;
    goto S64;
S123:
    VU0N_COV(0x7d8u);
    // 0x7d8  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S146;
S124:
    VU0N_COV(0x9a0u);
    // 0x9a0  ADDy.z vf15, vf8, vf17y | NOP
    o = Out{};
    c.execUpper(0x005143C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S147;
S125:
    VU0N_COV(0x890u);
    // 0x890  NOP | BAL vi11, 0x990
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 276;
    if (++loops > kLoopLimit) return false;
    goto S66;
S126:
    VU0N_COV(0x850u);
    // 0x850  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S148;
S127:
    VU0N_COV(0x930u);
    // 0x930  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S149;
S128:
    VU0N_COV(0x910u);
    // 0x910  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S68;
S129:
    VU0N_COV(0x8d0u);
    // 0x8d0  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S150;
S130:
    VU0N_COV(0xc88u);
    // 0xc88  SUB.xyzw vf11, vf11, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E75AECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S151;
S131:
    VU0N_COV(0xc8u);
    // 0x0c8  NOP | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S152;
S132:
    VU0N_COV(0x50u);
    // 0x050  NOP | NOP
    o = Out{};
    if (tk) goto S153;
    goto S154;
S133:
    VU0N_COV(0xba0u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0xba0  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S155;
S134:
    VU0N_COV(0xb50u);
    // 0xb50  ADDx.y vf13, vf8, vf18x | NOP
    o = Out{};
    c.execUpper(0x00924340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S156;
S135:
    VU0N_COV(0x318u);
    // 0x318  ADD.xy vf22, vf16, vf8 | NOP
    o = Out{};
    c.execUpper(0x018885A8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S157;
S136:
    VU0N_COV(0x368u);
    // 0x368  ADD.y vf22, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x008845A8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S158;
S137:
    VU0N_COV(0x3e0u);
    // 0x3e0  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S159;
S138:
    VU0N_COV(0x3b8u);
    // 0x3b8  ADDy.y vf22, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x00904581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S158;
S139:
    VU0N_COV(0x690u);
    // 0x690  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S73;
S140:
    VU0N_COV(0x658u);
    // 0x658  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S160;
S141:
    VU0N_COV(0x708u);
    // 0x708  NOP | NOP
    o = Out{};
    goto S161;
S142:
    VU0N_COV(0x6d0u);
    // 0x6d0  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S162;
S143:
    VU0N_COV(0x7a0u);
    // 0x7a0  NOP | NOP
    o = Out{};
    goto S163;
S144:
    VU0N_COV(0x748u);
    // 0x748  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S164;
S145:
    VU0N_COV(0xa38u);
    // 0xa38  ADDx.z vf15, vf8, vf18x | NOP
    o = Out{};
    c.execUpper(0x005243C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S165;
S146:
    VU0N_COV(0x7e0u);
    // 0x7e0  NOP | SQ.xyzw vf23, 3(vi0)
    o = Out{};
    c.execLower(0x03E0B803u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S166;
S147:
    VU0N_COV(0x9a8u);
    // 0x9a8  ADDz.z vf21, vf8, vf17z | NOP
    o = Out{};
    c.execUpper(0x00514542u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S167;
S148:
    VU0N_COV(0x858u);
    // 0x858  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S168;
S149:
    VU0N_COV(0x938u);
    // 0x938  ADD.xyz vf23, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x01C845E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S169;
S150:
    VU0N_COV(0x8d8u);
    // 0x8d8  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S170;
S151:
    VU0N_COV(0xc90u);
    // 0xc90  SUB.xyzw vf14, vf14, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E773ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S171;
S152:
    VU0N_COV(0xd0u);
    // 0x0d0  NOP | SQ.xyzw vf8, 4(vi0)
    o = Out{};
    c.execLower(0x03E04004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S172;
S153:
    VU0N_COV(0x100u);
    // 0x100  ADDw.xyzw vf23, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01E045C3u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S173;
S154:
    VU0N_COV(0x58u);
    // 0x058  NOP | IADDIU vi12, vi0, 0x3
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0003u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S174;
S155:
    VU0N_COV(0xba8u);
    // 0xba8  ADDq.y vf16, vf8, vf0 | NOP
    o = Out{};
    c.execUpper(0x00804420u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S175;
S156:
    VU0N_COV(0xb58u);
    // 0xb58  ADDx.z vf13, vf8, vf19x | NOP
    o = Out{};
    c.execUpper(0x00534340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S176;
S157:
    VU0N_COV(0x3d8u);
    // 0x3d8  SUB.zw vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x006005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S177;
S158:
    VU0N_COV(0x3d8u);
    // 0x3d8  SUB.zw vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x006005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S178;
S159:
    VU0N_COV(0x3e8u);
    commitF(2);
    // 0x3e8  MADDAx.xyzw ACC, vf10, vf22x | NOP
    o = Out{};
    c.execUpper(0x01F650BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S179;
S160:
    VU0N_COV(0x660u);
    // 0x660  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S180;
S161:
    VU0N_COV(0xbc8u);
    // 0xbc8  NOP | DIV Q, vf20z, vf19z
    o = Out{};
    c.execLower(0x8153A3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S181;
S162:
    VU0N_COV(0x6d8u);
    // 0x6d8  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S182;
S163:
    VU0N_COV(0xab8u);
    // 0xab8  ADDx.z vf13, vf8, vf20x | MOVE.xy vf14, vf18
    o = Out{};
    c.execUpper(0x00544340u);
    c.execLower(0x818E933Cu, M, 4096u, gs_, mem_, 0x00544340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S183;
S164:
    VU0N_COV(0x750u);
    // 0x750  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S184;
S165:
    VU0N_COV(0xa40u);
    // 0xa40  ADDz.z vf21, vf8, vf18z | NOP
    o = Out{};
    c.execUpper(0x00524542u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S185;
S166:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyzw vf6, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01180u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01180u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S186;
S167:
    VU0N_COV(0x9b0u);
    // 0x9b0  ADDx.z vf22, vf8, vf20x | NOP
    o = Out{};
    c.execUpper(0x00544580u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S187;
S168:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S188;
S169:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S189;
S170:
    VU0N_COV(0x8e0u);
    // 0x8e0  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S190;
S171:
    VU0N_COV(0xc98u);
    // 0xc98  SUB.w vf15, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x002003ECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S191;
S172:
    VU0N_COV(0xd8u);
    // 0x0d8  NOP | NOP
    o = Out{};
    goto S192;
S173:
    VU0N_COV(0x108u);
    // 0x108  SUB.xyzw vf10, vf4, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E222ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S193;
S174:
    VU0N_COV(0x60u);
    // 0x060  NOP | NOP
    o = Out{};
    goto S194;
S175:
    VU0N_COV(0xbb0u);
    // 0xbb0  MULAq.xz ACC, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x014069FCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S195;
S176:
    VU0N_COV(0xb60u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0xb60  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S196;
S177:
    VU0N_COV(0x3e0u);
    // 0x3e0  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S159;
S178:
    VU0N_COV(0x3e0u);
    // 0x3e0  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S197;
S179:
    VU0N_COV(0x3f0u);
    // 0x3f0  MADDy.xyzw vf1, vf11, vf22y | NOP
    o = Out{};
    c.execUpper(0x01F65849u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S198;
S180:
    VU0N_COV(0x668u);
    // 0x668  ADD.yz vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x00C841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S199;
S181:
    VU0N_COV(0xbd0u);
    // 0xbd0  ADDz.x vf13, vf8, vf17z | NOP
    o = Out{};
    c.execUpper(0x01114342u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S200;
S182:
    VU0N_COV(0x6e0u);
    // 0x6e0  ADD.xz vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x014841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S201;
S183:
    VU0N_COV(0xac0u);
    // 0xac0  ADDy.z vf14, vf8, vf20y | MOVE.xy vf13, vf17
    o = Out{};
    c.execUpper(0x00544381u);
    c.execLower(0x818D8B3Cu, M, 4096u, gs_, mem_, 0x00544381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S202;
S184:
    VU0N_COV(0x758u);
    // 0x758  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S203;
S185:
    VU0N_COV(0xa48u);
    // 0xa48  ADDy.z vf22, vf8, vf20y | NOP
    o = Out{};
    c.execUpper(0x00544581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S204;
S186:
    VU0N_COV(0x7f0u);
    // 0x7f0  ADD.z vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x004841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S205;
S187:
    VU0N_COV(0x9b8u);
    // 0x9b8  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S206;
S188:
    VU0N_COV(0x868u);
    // 0x868  ADD.y vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x008841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S207;
S189:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S208;
S190:
    VU0N_COV(0x8e8u);
    // 0x8e8  ADD.x vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x010841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S209;
S191:
    VU0N_COV(0xca0u);
    // 0xca0  ADDAx.xyzw ACC, vf7, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0383Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S210;
S192:
    VU0N_COV(0xe0u);
    // 0x0e0  NOP | NOP
    o = Out{};
    goto S211;
S193:
    VU0N_COV(0x110u);
    commitF(1);
    commitF(0);
    // 0x110  MUL.xyzw vf22, vf10, vf10 | NOP
    o = Out{};
    c.execUpper(0x01EA55AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S212;
S194:
    VU0N_COV(0x68u);
    // 0x068  NOP | IBEQ vi1, vi12, 0x250
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    goto S213;
S195:
    VU0N_COV(0xbb8u);
    // 0xbb8  MSUBw.xz vf16, vf20, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0140A40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S214;
S196:
    VU0N_COV(0xb68u);
    // 0xb68  ADDq.x vf16, vf8, vf0 | NOP
    o = Out{};
    c.execUpper(0x01004420u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S215;
S197:
    VU0N_COV(0x3e8u);
    // 0x3e8  MADDAx.xyzw ACC, vf10, vf22x | NOP
    o = Out{};
    c.execUpper(0x01F650BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S216;
S198:
    VU0N_COV(0x3f8u);
    // 0x3f8  NOP | SQ.xyzw vf22, 4(vi0)
    o = Out{};
    c.execLower(0x03E0B004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S217;
S199:
    VU0N_COV(0x670u);
    // 0x670  ADDx.x vf7, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x011041C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S218;
S200:
    VU0N_COV(0xbd8u);
    // 0xbd8  ADDz.y vf13, vf8, vf18z | NOP
    o = Out{};
    c.execUpper(0x00924342u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S219;
S201:
    VU0N_COV(0x6e8u);
    // 0x6e8  ADDy.y vf7, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x009041C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S220;
S202:
    VU0N_COV(0xac8u);
    // 0xac8  ADDx.z vf15, vf8, vf19x | NOP
    o = Out{};
    c.execUpper(0x005343C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S221;
S203:
    VU0N_COV(0x760u);
    // 0x760  ADDx.xyzw vf4, vf6, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E03100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S222;
S204:
    VU0N_COV(0xa50u);
    // 0xa50  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S223;
S205:
    VU0N_COV(0x7f8u);
    // 0x7f8  ADD.xy vf7, vf16, vf8 | NOP
    o = Out{};
    c.execUpper(0x018881E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S224;
S206:
    VU0N_COV(0x9c0u);
    // 0x9c0  OPMSUB.xyz vf16, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD742Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S225;
S207:
    VU0N_COV(0x870u);
    // 0x870  ADDx.x vf7, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x011041C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S226;
S208:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S227;
S209:
    VU0N_COV(0x8f0u);
    // 0x8f0  ADDx.y vf7, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x009041C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S228;
S210:
    VU0N_COV(0xca8u);
    // 0xca8  MADDAx.xyzw ACC, vf10, vf15x | NOP
    o = Out{};
    c.execUpper(0x01EF50BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S229;
S211:
    VU0N_COV(0xe8u);
    // 0x0e8  NOP | NOP
    o = Out{};
    goto S230;
S212:
    VU0N_COV(0x118u);
    commitF(0);
    // 0x118  ADDy.x vf22, vf22, vf22y | NOP
    o = Out{};
    c.execUpper(0x0116B581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S231;
S213:
    VU0N_COV(0x70u);
    // 0x070  NOP | NOP
    o = Out{};
    if (tk) goto S232;
    goto S233;
S214:
    VU0N_COV(0xbc0u);
    // 0xbc0  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S234;
    case 0x18u: goto S235;
    case 0x2e0u: goto S236;
    case 0x330u: goto S237;
    case 0x380u: goto S238;
    case 0x620u: goto S239;
    case 0x698u: goto S240;
    case 0x710u: goto S241;
    case 0x7a8u: goto S242;
    case 0x820u: goto S243;
    case 0x8a0u: goto S244;
    case 0xc08u: goto S245;
    case 0xc58u: goto S246;
    default: return false; // a jump the translation doesn't know
    }
S215:
    VU0N_COV(0xb70u);
    // 0xb70  MULAq.yz ACC, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x00C069FCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S247;
S216:
    VU0N_COV(0x3f0u);
    // 0x3f0  MADDy.xyzw vf1, vf11, vf22y | NOP
    o = Out{};
    c.execUpper(0x01F65849u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S248;
S217:
    VU0N_COV(0x400u);
    // 0x400  NOP | NOP
    o = Out{};
    commitF(1);
    goto S249;
S218:
    VU0N_COV(0x678u);
    // 0x678  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S250;
S219:
    VU0N_COV(0xbe0u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0xbe0  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S251;
S220:
    VU0N_COV(0x6f0u);
    // 0x6f0  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S252;
S221:
    VU0N_COV(0xad0u);
    // 0xad0  ADDy.z vf21, vf8, vf19y | NOP
    o = Out{};
    c.execUpper(0x00534541u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S253;
S222:
    VU0N_COV(0x768u);
    // 0x768  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S254;
S223:
    VU0N_COV(0xa58u);
    // 0xa58  OPMSUB.xyz vf16, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD742Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S255;
S224:
    VU0N_COV(0x800u);
    // 0x800  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S256;
S225:
    VU0N_COV(0x9c8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x9c8  NOP | DIV Q, vf0w, vf16z
    o = Out{};
    c.execLower(0x817003BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S257;
S226:
    VU0N_COV(0x878u);
    // 0x878  ADDy.z vf7, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x005041C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S258;
S227:
    VU0N_COV(0x958u);
    // 0x958  MADDz.xyzw vf1, vf12, vf7z | NOP
    o = Out{};
    c.execUpper(0x01E7604Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S259;
S228:
    VU0N_COV(0x8f8u);
    // 0x8f8  ADDy.z vf7, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x005041C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S260;
S229:
    VU0N_COV(0xcb0u);
    // 0xcb0  MADDAy.xyzw ACC, vf11, vf15y | NOP
    o = Out{};
    c.execUpper(0x01EF58BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S261;
S230:
    VU0N_COV(0xf0u);
    // 0x0f0  NOP | NOP
    o = Out{};
    goto S262;
S231:
    VU0N_COV(0x120u);
    commitF(0);
    // 0x120  ADDz.x vf22, vf22, vf22z | NOP
    o = Out{};
    c.execUpper(0x0116B582u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S263;
S232:
    VU0N_COV(0x250u);
    // 0x250  SUB.xyzw vf10, vf4, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E222ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S264;
S233:
    VU0N_COV(0x78u);
    // 0x078  NOP | IADDIU vi12, vi0, 0x4
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S265;
S234:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S266;
S235:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S267;
S236:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S268;
S237:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S269;
S238:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S270;
S239:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S271;
S240:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S272;
S241:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S273;
S242:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S274;
S243:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S275;
S244:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S276;
S245:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S277;
S246:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S278;
S247:
    VU0N_COV(0xb78u);
    // 0xb78  MSUBw.yz vf16, vf20, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x00C0A40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S279;
S248:
    VU0N_COV(0x3f8u);
    // 0x3f8  NOP | SQ.xyzw vf22, 4(vi0)
    o = Out{};
    c.execLower(0x03E0B004u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S217;
S249:
    VU0N_COV(0x408u);
    // 0x408  NOP | NOP
    o = Out{};
    commitF(0);
    goto S280;
S250:
    VU0N_COV(0x680u);
    commitF(1);
    commitF(0);
    // 0x680  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S281;
S251:
    VU0N_COV(0xbe8u);
    // 0xbe8  ADDq.z vf16, vf8, vf0 | NOP
    o = Out{};
    c.execUpper(0x00404420u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S282;
S252:
    VU0N_COV(0x6f8u);
    commitF(1);
    commitF(0);
    // 0x6f8  NOP | MR32.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Du, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S281;
S253:
    VU0N_COV(0xad8u);
    // 0xad8  ADDz.z vf22, vf8, vf20z | NOP
    o = Out{};
    c.execUpper(0x00544582u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S283;
S254:
    VU0N_COV(0x770u);
    // 0x770  ADD.xy vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x018841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S284;
S255:
    VU0N_COV(0xa60u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xa60  NOP | DIV Q, vf0w, vf16z
    o = Out{};
    c.execLower(0x817003BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S285;
S256:
    VU0N_COV(0x808u);
    commitF(1);
    commitF(0);
    // 0x808  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S281;
S257:
    VU0N_COV(0x9d0u);
    // 0x9d0  MULx.xy vf16, vf16, vf9x | NOP
    o = Out{};
    c.execUpper(0x01898418u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S286;
S258:
    VU0N_COV(0x880u);
    // 0x880  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S287;
S259:
    VU0N_COV(0x960u);
    // 0x960  NOP | SQ.xyzw vf23, 4(vi0)
    o = Out{};
    c.execLower(0x03E0B804u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S288;
S260:
    VU0N_COV(0x900u);
    // 0x900  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S289;
S261:
    VU0N_COV(0xcb8u);
    // 0xcb8  MADDz.xyzw vf12, vf14, vf15z | NOP
    o = Out{};
    c.execUpper(0x01EF730Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S290;
S262:
    VU0N_COV(0xf8u);
    // 0x0f8  NOP | NOP
    o = Out{};
    S.pc = 0x100u; return true;
S263:
    VU0N_COV(0x128u);
    // 0x128  MUL.xyzw vf24, vf10, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2562Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S291;
S264:
    VU0N_COV(0x258u);
    // 0x258  SUB.xyzw vf11, vf5, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E22AECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S292;
S265:
    VU0N_COV(0x80u);
    // 0x080  NOP | NOP
    o = Out{};
    goto S293;
S266:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    goto S294;
S267:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    goto S295;
S268:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S57;
    goto S296;
S269:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    goto S297;
S270:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    goto S298;
S271:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    goto S299;
S272:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    goto S300;
S273:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    goto S301;
S274:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S122;
    goto S302;
S275:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S125;
    goto S303;
S276:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S128;
    goto S304;
S277:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S2;
S278:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S305;
S279:
    VU0N_COV(0xb80u);
    // 0xb80  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S306;
    case 0x18u: goto S307;
    case 0x2e0u: goto S308;
    case 0x330u: goto S309;
    case 0x380u: goto S310;
    case 0x620u: goto S311;
    case 0x698u: goto S312;
    case 0x710u: goto S313;
    case 0x7a8u: goto S314;
    case 0x820u: goto S315;
    case 0x8a0u: goto S316;
    case 0xc08u: goto S317;
    case 0xc58u: goto S318;
    default: return false; // a jump the translation doesn't know
    }
S280:
    VU0N_COV(0x410u);
    // 0x410  NOP | NOP
    o = Out{};
    goto S319;
S281:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S320;
S282:
    VU0N_COV(0xbf0u);
    // 0xbf0  MULAq.xy ACC, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x018069FCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S321;
S283:
    VU0N_COV(0xae0u);
    // 0xae0  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S322;
S284:
    VU0N_COV(0x778u);
    // 0x778  ADDz.z vf7, vf8, vf16z | NOP
    o = Out{};
    c.execUpper(0x005041C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S323;
S285:
    VU0N_COV(0xa68u);
    // 0xa68  MULx.xy vf16, vf16, vf9x | NOP
    o = Out{};
    c.execUpper(0x01898418u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S324;
S286:
    VU0N_COV(0x9d8u);
    commitF(0);
    commitQ();
    // 0x9d8  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S325;
S287:
    VU0N_COV(0x888u);
    commitF(1);
    commitF(0);
    // 0x888  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S281;
S288:
    VU0N_COV(0x968u);
    // 0x968  NOP | NOP
    o = Out{};
    commitF(1);
    goto S326;
S289:
    VU0N_COV(0x908u);
    commitF(1);
    commitF(0);
    // 0x908  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S281;
S290:
    VU0N_COV(0xcc0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xcc0  ADD.xyzw vf13, vf1, vf12 | NOP
    o = Out{};
    c.execUpper(0x01EC0B68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S327;
S291:
    VU0N_COV(0x130u);
    commitF(1);
    commitF(0);
    // 0x130  ADDy.x vf24, vf24, vf24y | NOP
    o = Out{};
    c.execUpper(0x0118C601u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S328;
S292:
    VU0N_COV(0x260u);
    // 0x260  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S329;
S293:
    VU0N_COV(0x88u);
    // 0x088  NOP | IBEQ vi1, vi12, 0x428
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    goto S330;
S294:
    VU0N_COV(0x10u);
    // 0x010  NOP | IADDIU vi1, vi1, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x10010801u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S53;
S295:
    VU0N_COV(0x28u);
    // 0x028  NOP | IBEQ vi1, vi12, 0x0b0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    if (++loops > kLoopLimit) return false;
    goto S54;
S296:
    VU0N_COV(0x2f0u);
    // 0x2f0  NOP | IBNE vi9, vi0, 0x320
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    if (++loops > kLoopLimit) return false;
    goto S56;
S297:
    VU0N_COV(0x340u);
    // 0x340  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    if (tk) goto S57;
    goto S58;
S298:
    VU0N_COV(0x390u);
    // 0x390  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    if (tk) goto S59;
    goto S60;
S299:
    VU0N_COV(0x630u);
    // 0x630  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S61;
S300:
    VU0N_COV(0x6a8u);
    // 0x6a8  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S62;
S301:
    VU0N_COV(0x720u);
    // 0x720  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S63;
S302:
    VU0N_COV(0x7b8u);
    // 0x7b8  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S65;
S303:
    VU0N_COV(0x830u);
    // 0x830  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S67;
S304:
    VU0N_COV(0x8b0u);
    // 0x8b0  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S69;
S305:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf11, 2(vi0)
    o = Out{};
    c.execLower(0x01EB0002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S70;
S306:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S331;
S307:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S332;
S308:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S333;
S309:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S334;
S310:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S335;
S311:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S336;
S312:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S337;
S313:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S338;
S314:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S339;
S315:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S340;
S316:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S341;
S317:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S342;
S318:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S343;
S319:
    VU0N_COV(0x418u);
    // 0x418  NOP | NOP
    o = Out{};
    goto S344;
S320:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S345;
S321:
    VU0N_COV(0xbf8u);
    // 0xbf8  MSUBw.xy vf16, vf20, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0180A40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S346;
S322:
    VU0N_COV(0xae8u);
    // 0xae8  OPMSUB.xyz vf16, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD742Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S347;
S323:
    VU0N_COV(0x780u);
    // 0x780  ADDz.x vf23, vf8, vf16z | NOP
    o = Out{};
    c.execUpper(0x011045C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S348;
S324:
    VU0N_COV(0xa70u);
    commitF(0);
    commitQ();
    // 0xa70  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S349;
S325:
    VU0N_COV(0x9e0u);
    // 0x9e0  MULq.xy vf16, vf16, vf0 | NOP
    o = Out{};
    c.execUpper(0x0180841Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S350;
S326:
    VU0N_COV(0x970u);
    // 0x970  NOP | NOP
    o = Out{};
    commitF(0);
    goto S351;
S327:
    VU0N_COV(0xcc8u);
    // 0xcc8  NOP | NOP
    o = Out{};
    goto S352;
S328:
    VU0N_COV(0x138u);
    commitF(0);
    // 0x138  ADDz.x vf24, vf24, vf24z | NOP
    o = Out{};
    c.execUpper(0x0118C602u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S353;
S329:
    VU0N_COV(0x268u);
    commitF(1);
    commitF(0);
    // 0x268  ADDx.y vf13, vf8, vf11x | MOVE.y vf14, vf11
    o = Out{};
    c.execUpper(0x008B4340u);
    c.execLower(0x808E5B3Cu, M, 4096u, gs_, mem_, 0x008B4340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S354;
S330:
    VU0N_COV(0x90u);
    // 0x090  NOP | NOP
    o = Out{};
    if (tk) goto S355;
    goto S356;
S331:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S294;
S332:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S295;
S333:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S57;
    goto S296;
S334:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S297;
S335:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S298;
S336:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S299;
S337:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S300;
S338:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S301;
S339:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S122;
    goto S302;
S340:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S125;
    goto S303;
S341:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S128;
    goto S304;
S342:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S2;
S343:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S305;
S344:
    VU0N_COV(0x420u);
    // 0x420  NOP | NOP
    o = Out{};
    S.pc = 0x428u; return true;
S345:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S227;
S346:
    VU0N_COV(0xc00u);
    // 0xc00  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S357;
    case 0x18u: goto S358;
    case 0x2e0u: goto S359;
    case 0x330u: goto S360;
    case 0x380u: goto S361;
    case 0x620u: goto S362;
    case 0x698u: goto S363;
    case 0x710u: goto S364;
    case 0x7a8u: goto S365;
    case 0x820u: goto S366;
    case 0x8a0u: goto S367;
    case 0xc08u: goto S368;
    case 0xc58u: goto S369;
    default: return false; // a jump the translation doesn't know
    }
S347:
    VU0N_COV(0xaf0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xaf0  NOP | DIV Q, vf0w, vf16z
    o = Out{};
    c.execLower(0x817003BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S370;
S348:
    VU0N_COV(0x788u);
    // 0x788  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S371;
S349:
    VU0N_COV(0xa78u);
    // 0xa78  MULq.xy vf16, vf16, vf0 | NOP
    o = Out{};
    c.execUpper(0x0180841Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S372;
S350:
    VU0N_COV(0x9e8u);
    // 0x9e8  NOP | NOP
    o = Out{};
    goto S373;
S351:
    VU0N_COV(0x978u);
    // 0x978  NOP | NOP
    o = Out{};
    goto S374;
S352:
    VU0N_COV(0xcd0u);
    // 0xcd0  NOP | NOP
    o = Out{};
    goto S375;
S353:
    VU0N_COV(0x140u);
    commitF(0);
    // 0x140  NOP | DIV Q, vf24x, vf22x
    o = Out{};
    c.execLower(0x8016C3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S376;
S354:
    VU0N_COV(0x270u);
    // 0x270  ADDy.x vf14, vf8, vf10y | MR32.y vf15, vf11
    o = Out{};
    c.execUpper(0x010A4381u);
    c.execLower(0x808F5B3Du, M, 4096u, gs_, mem_, 0x010A4381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S377;
S355:
    VU0N_COV(0x428u);
    // 0x428  SUB.xyzw vf10, vf4, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E222ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S378;
S356:
    VU0N_COV(0x98u);
    // 0x098  NOP | IADDIU vi2, vi0, 0x2
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x10020002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S379;
S357:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S380;
S358:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S381;
S359:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S382;
S360:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S383;
S361:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S384;
S362:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S385;
S363:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S386;
S364:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S387;
S365:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S388;
S366:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S389;
S367:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S390;
S368:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S391;
S369:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S392;
S370:
    VU0N_COV(0xaf8u);
    // 0xaf8  MULx.xy vf16, vf16, vf9x | NOP
    o = Out{};
    c.execUpper(0x01898418u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S393;
S371:
    VU0N_COV(0x790u);
    // 0x790  SUB.yzw vf23, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x00E005ECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S394;
S372:
    VU0N_COV(0xa80u);
    // 0xa80  NOP | NOP
    o = Out{};
    goto S395;
S373:
    VU0N_COV(0x9f0u);
    // 0x9f0  NOP | NOP
    o = Out{};
    goto S396;
S374:
    VU0N_COV(0x980u);
    // 0x980  NOP | NOP
    o = Out{};
    goto S397;
S375:
    VU0N_COV(0xcd8u);
    // 0xcd8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S398;
S376:
    VU0N_COV(0x148u);
    // 0x148  SUB.yzw vf16, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x00E0042Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S399;
S377:
    VU0N_COV(0x278u);
    // 0x278  ADDz.x vf15, vf8, vf10z | MOVE.x vf13, vf10
    o = Out{};
    c.execUpper(0x010A43C2u);
    c.execLower(0x810D533Cu, M, 4096u, gs_, mem_, 0x010A43C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S400;
S378:
    VU0N_COV(0x430u);
    // 0x430  SUB.xyzw vf11, vf5, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E22AECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S401;
S379:
    VU0N_COV(0xa0u);
    // 0x0a0  NOP | NOP
    o = Out{};
    goto S402;
S380:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S294;
S381:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S295;
S382:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S57;
    goto S296;
S383:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S297;
S384:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S298;
S385:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S299;
S386:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S300;
S387:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S301;
S388:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S122;
    goto S302;
S389:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S125;
    goto S303;
S390:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S128;
    goto S304;
S391:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S2;
S392:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S305;
S393:
    VU0N_COV(0xb00u);
    commitF(0);
    commitQ();
    // 0xb00  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S403;
S394:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S404;
S395:
    VU0N_COV(0xa88u);
    // 0xa88  NOP | NOP
    o = Out{};
    goto S405;
S396:
    VU0N_COV(0x9f8u);
    // 0x9f8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S406;
S397:
    VU0N_COV(0x988u);
    // 0x988  NOP | NOP
    o = Out{};
    S.pc = 0x990u; return true;
S398:
    VU0N_COV(0xce0u);
    // 0xce0  NOP | NOP
    o = Out{};
    goto S407;
S399:
    VU0N_COV(0x150u);
    commitF(0);
    commitQ();
    // 0x150  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S408;
S400:
    VU0N_COV(0x280u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x280  MULAx.xyzw ACC, vf13, vf13x | NOP
    o = Out{};
    c.execUpper(0x01ED69BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S409;
S401:
    VU0N_COV(0x438u);
    // 0x438  SUB.xyzw vf12, vf6, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2332Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S410;
S402:
    VU0N_COV(0xa8u);
    // 0x0a8  NOP | NOP
    o = Out{};
    S.pc = 0xb0u; return true;
S403:
    VU0N_COV(0xb08u);
    // 0xb08  MULq.xy vf16, vf16, vf0 | NOP
    o = Out{};
    c.execUpper(0x0180841Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S411;
S404:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S412;
S405:
    VU0N_COV(0xa90u);
    // 0xa90  NOP | NOP
    o = Out{};
    commitF(0);
    goto S413;
S406:
    VU0N_COV(0xa00u);
    // 0xa00  MULAx.z ACC, vf15, vf16x | FMAND vi9, vi7
    o = Out{};
    c.execUpper(0x005079BCu);
    c.execLower(0x34093800u, M, 4096u, gs_, mem_, 0x005079BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S414;
S407:
    VU0N_COV(0xce8u);
    // 0xce8  NOP | NOP
    o = Out{};
    S.pc = 0xcf0u; return true;
S408:
    VU0N_COV(0x158u);
    // 0x158  MULq.x vf16, vf9, vf0 | NOP
    o = Out{};
    c.execUpper(0x01004C1Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S415;
S409:
    VU0N_COV(0x288u);
    // 0x288  MADDAx.xyzw ACC, vf14, vf14x | NOP
    o = Out{};
    c.execUpper(0x01EE70BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S416;
S410:
    VU0N_COV(0x440u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x440  ADDy.z vf14, vf8, vf12y | MOVE.x vf13, vf10
    o = Out{};
    c.execUpper(0x004C4381u);
    c.execLower(0x810D533Cu, M, 4096u, gs_, mem_, 0x004C4381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S417;
S411:
    VU0N_COV(0xb10u);
    // 0xb10  NOP | NOP
    o = Out{};
    goto S418;
S412:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S227;
S413:
    VU0N_COV(0xa98u);
    // 0xa98  MULAx.z ACC, vf15, vf16x | FMAND vi9, vi7
    o = Out{};
    c.execUpper(0x005079BCu);
    c.execLower(0x34093800u, M, 4096u, gs_, mem_, 0x005079BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S419;
S414:
    VU0N_COV(0xa08u);
    // 0xa08  MADDAy.z ACC, vf21, vf16y | NOP
    o = Out{};
    c.execUpper(0x0050A8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S420;
S415:
    VU0N_COV(0x160u);
    // 0x160  NOP | LQ.xyzw vf22, 0(vi0)
    o = Out{};
    c.execLower(0x01F60000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S421;
S416:
    VU0N_COV(0x290u);
    // 0x290  MADDx.xyzw vf17, vf15, vf15x | NOP
    o = Out{};
    c.execUpper(0x01EF7C48u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S422;
S417:
    VU0N_COV(0x448u);
    // 0x448  ADDx.y vf13, vf8, vf11x | MOVE.z vf15, vf12
    o = Out{};
    c.execUpper(0x008B4340u);
    c.execLower(0x804F633Cu, M, 4096u, gs_, mem_, 0x008B4340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S423;
S418:
    VU0N_COV(0xb18u);
    // 0xb18  NOP | NOP
    o = Out{};
    goto S424;
S419:
    VU0N_COV(0xaa0u);
    // 0xaa0  MADDAy.z ACC, vf21, vf16y | NOP
    o = Out{};
    c.execUpper(0x0050A8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S425;
S420:
    VU0N_COV(0xa10u);
    // 0xa10  MSUBw.z vf16, vf22, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0040B40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S426;
S421:
    VU0N_COV(0x168u);
    // 0x168  NOP | NOP
    o = Out{};
    goto S427;
S422:
    VU0N_COV(0x298u);
    // 0x298  MULAy.xyzw ACC, vf13, vf13y | NOP
    o = Out{};
    c.execUpper(0x01ED69BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S428;
S423:
    VU0N_COV(0x450u);
    // 0x450  ADDx.z vf13, vf8, vf12x | MR32.x vf14, vf10
    o = Out{};
    c.execUpper(0x004C4340u);
    c.execLower(0x810E533Du, M, 4096u, gs_, mem_, 0x004C4340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S429;
S424:
    VU0N_COV(0xb20u);
    // 0xb20  NOP | NOP
    o = Out{};
    commitF(0);
    goto S430;
S425:
    VU0N_COV(0xaa8u);
    // 0xaa8  MSUBw.z vf16, vf22, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0040B40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S431;
S426:
    VU0N_COV(0xa18u);
    // 0xa18  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S432;
    case 0x18u: goto S433;
    case 0x2e0u: goto S434;
    case 0x330u: goto S435;
    case 0x380u: goto S436;
    case 0x620u: goto S437;
    case 0x698u: goto S438;
    case 0x710u: goto S439;
    case 0x7a8u: goto S440;
    case 0x820u: goto S441;
    case 0x8a0u: goto S442;
    case 0xc08u: goto S443;
    case 0xc58u: goto S444;
    default: return false; // a jump the translation doesn't know
    }
S427:
    VU0N_COV(0x170u);
    // 0x170  NOP | NOP
    o = Out{};
    commitF(0);
    goto S445;
S428:
    VU0N_COV(0x2a0u);
    // 0x2a0  MADDAy.xyzw ACC, vf14, vf14y | NOP
    o = Out{};
    c.execUpper(0x01EE70BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S446;
S429:
    VU0N_COV(0x458u);
    // 0x458  ADDz.x vf15, vf8, vf10z | MOVE.y vf14, vf11
    o = Out{};
    c.execUpper(0x010A43C2u);
    c.execLower(0x808E5B3Cu, M, 4096u, gs_, mem_, 0x010A43C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S447;
S430:
    VU0N_COV(0xb28u);
    // 0xb28  MULAx.z ACC, vf15, vf16x | FMAND vi9, vi7
    o = Out{};
    c.execUpper(0x005079BCu);
    c.execLower(0x34093800u, M, 4096u, gs_, mem_, 0x005079BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S448;
S431:
    VU0N_COV(0xab0u);
    // 0xab0  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S432;
    case 0x18u: goto S433;
    case 0x2e0u: goto S434;
    case 0x330u: goto S435;
    case 0x380u: goto S436;
    case 0x620u: goto S437;
    case 0x698u: goto S438;
    case 0x710u: goto S439;
    case 0x7a8u: goto S440;
    case 0x820u: goto S441;
    case 0x8a0u: goto S442;
    case 0xc08u: goto S443;
    case 0xc58u: goto S444;
    default: return false; // a jump the translation doesn't know
    }
S432:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S449;
S433:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S450;
S434:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S451;
S435:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S452;
S436:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S453;
S437:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S454;
S438:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S455;
S439:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S456;
S440:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S457;
S441:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S458;
S442:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S459;
S443:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S460;
S444:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S461;
S445:
    VU0N_COV(0x178u);
    // 0x178  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S462;
S446:
    VU0N_COV(0x2a8u);
    // 0x2a8  MADDy.xyzw vf18, vf15, vf15y | NOP
    o = Out{};
    c.execUpper(0x01EF7C89u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S463;
S447:
    VU0N_COV(0x460u);
    // 0x460  NOP | MR32.y vf15, vf11
    o = Out{};
    c.execLower(0x808F5B3Du, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S464;
S448:
    VU0N_COV(0xb30u);
    // 0xb30  MADDAy.z ACC, vf21, vf16y | NOP
    o = Out{};
    c.execUpper(0x0050A8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S465;
S449:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S294;
S450:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S295;
S451:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S57;
    goto S296;
S452:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S297;
S453:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S298;
S454:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S299;
S455:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S300;
S456:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S301;
S457:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S122;
    goto S302;
S458:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S125;
    goto S303;
S459:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S128;
    goto S304;
S460:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S2;
S461:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S305;
S462:
    VU0N_COV(0x180u);
    // 0x180  SUBx.y vf24, vf23, vf16x | NOP
    o = Out{};
    c.execUpper(0x0090BE04u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S466;
S463:
    VU0N_COV(0x2b0u);
    // 0x2b0  SUB.xyzw vf21, vf8, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2456Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S467;
S464:
    VU0N_COV(0x468u);
    commitF(1);
    // 0x468  MULAx.xyzw ACC, vf13, vf13x | NOP
    o = Out{};
    c.execUpper(0x01ED69BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S468;
S465:
    VU0N_COV(0xb38u);
    // 0xb38  MSUBw.z vf16, vf22, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0040B40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S469;
S466:
    VU0N_COV(0x188u);
    // 0x188  NOP | IBNE vi9, vi0, 0x1d8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S470;
S467:
    VU0N_COV(0x2b8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x2b8  MULAx.xyzw ACC, vf13, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F569BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S471;
S468:
    VU0N_COV(0x470u);
    // 0x470  MADDAx.xyzw ACC, vf14, vf14x | NOP
    o = Out{};
    c.execUpper(0x01EE70BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S472;
S469:
    VU0N_COV(0xb40u);
    // 0xb40  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x0u: goto S432;
    case 0x18u: goto S433;
    case 0x2e0u: goto S434;
    case 0x330u: goto S435;
    case 0x380u: goto S436;
    case 0x620u: goto S437;
    case 0x698u: goto S438;
    case 0x710u: goto S439;
    case 0x7a8u: goto S440;
    case 0x820u: goto S441;
    case 0x8a0u: goto S442;
    case 0xc08u: goto S443;
    case 0xc58u: goto S444;
    default: return false; // a jump the translation doesn't know
    }
S470:
    VU0N_COV(0x190u);
    // 0x190  NOP | NOP
    o = Out{};
    if (tk) goto S473;
    goto S474;
S471:
    VU0N_COV(0x2c0u);
    // 0x2c0  MADDAy.xyzw ACC, vf14, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F570BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S475;
S472:
    VU0N_COV(0x478u);
    // 0x478  MADDx.xyzw vf17, vf15, vf15x | NOP
    o = Out{};
    c.execUpper(0x01EF7C48u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S476;
S473:
    VU0N_COV(0x1d8u);
    // 0x1d8  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S477;
S474:
    VU0N_COV(0x198u);
    // 0x198  NOP | NOP
    o = Out{};
    commitF(0);
    goto S478;
S475:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDz.xyzw vf20, vf15, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F57D0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S479;
S476:
    VU0N_COV(0x480u);
    // 0x480  MULAy.xyzw ACC, vf13, vf13y | NOP
    o = Out{};
    c.execUpper(0x01ED69BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S480;
S477:
    VU0N_COV(0x1e0u);
    // 0x1e0  NOP | SQ.xyzw vf22, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S481;
S478:
    VU0N_COV(0x1a0u);
    // 0x1a0  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S482;
S479:
    VU0N_COV(0x2d0u);
    // 0x2d0  NOP | BAL vi11, 0xab8
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 92;
    commitF(2);
    goto S483;
S480:
    VU0N_COV(0x488u);
    // 0x488  MADDAy.xyzw ACC, vf14, vf14y | NOP
    o = Out{};
    c.execUpper(0x01EE70BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S484;
S481:
    VU0N_COV(0x1e8u);
    // 0x1e8  SUB.x vf16, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x0100042Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S485;
S482:
    VU0N_COV(0x1a8u);
    // 0x1a8  NOP | IBNE vi9, vi0, 0x1c8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S486;
S483:
    VU0N_COV(0x2d8u);
    // 0x2d8  NOP | NOP
    o = Out{};
    commitF(1);
    goto S487;
S484:
    VU0N_COV(0x490u);
    // 0x490  MADDy.xyzw vf18, vf15, vf15y | NOP
    o = Out{};
    c.execUpper(0x01EF7C89u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S488;
S485:
    VU0N_COV(0x1f0u);
    // 0x1f0  NOP | B 0x210
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(1);
    goto S489;
S486:
    VU0N_COV(0x1b0u);
    // 0x1b0  NOP | NOP
    o = Out{};
    if (tk) goto S490;
    goto S491;
S487:
    VU0N_COV(0xab8u);
    commitF(0);
    // 0xab8  ADDx.z vf13, vf8, vf20x | MOVE.xy vf14, vf18
    o = Out{};
    c.execUpper(0x00544340u);
    c.execLower(0x818E933Cu, M, 4096u, gs_, mem_, 0x00544340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S183;
S488:
    VU0N_COV(0x498u);
    // 0x498  MULAz.xyzw ACC, vf13, vf13z | NOP
    o = Out{};
    c.execUpper(0x01ED69BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S492;
S489:
    VU0N_COV(0x1f8u);
    // 0x1f8  NOP | NOP
    o = Out{};
    goto S493;
S490:
    VU0N_COV(0x1c8u);
    // 0x1c8  NOP | B 0x210
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S494;
S491:
    VU0N_COV(0x1b8u);
    // 0x1b8  NOP | B 0x200
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S495;
S492:
    VU0N_COV(0x4a0u);
    // 0x4a0  MADDAz.xyzw ACC, vf14, vf14z | NOP
    o = Out{};
    c.execUpper(0x01EE70BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S496;
S493:
    VU0N_COV(0x210u);
    // 0x210  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S497;
S494:
    VU0N_COV(0x1d0u);
    // 0x1d0  ADDw.x vf16, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01004403u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S498;
S495:
    VU0N_COV(0x1c0u);
    // 0x1c0  NOP | NOP
    o = Out{};
    goto S499;
S496:
    VU0N_COV(0x4a8u);
    // 0x4a8  MADDz.xyzw vf19, vf15, vf15z | NOP
    o = Out{};
    c.execUpper(0x01EF7CCAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S500;
S497:
    VU0N_COV(0x218u);
    // 0x218  MADDx.xyzw vf1, vf10, vf16x | NOP
    o = Out{};
    c.execUpper(0x01F05048u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S501;
S498:
    VU0N_COV(0x210u);
    // 0x210  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S502;
S499:
    VU0N_COV(0x200u);
    // 0x200  NOP | SQ.xyzw vf22, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S503;
S500:
    VU0N_COV(0x4b0u);
    // 0x4b0  SUB.xyzw vf21, vf8, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2456Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S504;
S501:
    VU0N_COV(0x220u);
    // 0x220  NOP | SQ.xyzw vf16, 4(vi0)
    o = Out{};
    c.execLower(0x03E08004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S505;
S502:
    VU0N_COV(0x218u);
    commitF(1);
    // 0x218  MADDx.xyzw vf1, vf10, vf16x | NOP
    o = Out{};
    c.execUpper(0x01F05048u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S506;
S503:
    VU0N_COV(0x208u);
    // 0x208  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S507;
S504:
    VU0N_COV(0x4b8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x4b8  MULAx.xyzw ACC, vf13, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F569BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S508;
S505:
    VU0N_COV(0x228u);
    // 0x228  NOP | NOP
    o = Out{};
    commitF(1);
    goto S509;
S506:
    VU0N_COV(0x220u);
    // 0x220  NOP | SQ.xyzw vf16, 4(vi0)
    o = Out{};
    c.execLower(0x03E08004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S510;
S507:
    VU0N_COV(0x210u);
    // 0x210  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S511;
S508:
    VU0N_COV(0x4c0u);
    // 0x4c0  MADDAy.xyzw ACC, vf14, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F570BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S512;
S509:
    VU0N_COV(0x230u);
    // 0x230  NOP | NOP
    o = Out{};
    commitF(0);
    goto S513;
S510:
    VU0N_COV(0x228u);
    // 0x228  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S509;
S511:
    VU0N_COV(0x218u);
    // 0x218  MADDx.xyzw vf1, vf10, vf16x | NOP
    o = Out{};
    c.execUpper(0x01F05048u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S514;
S512:
    VU0N_COV(0x4c8u);
    // 0x4c8  MADDz.xyzw vf20, vf15, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F57D0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S515;
S513:
    VU0N_COV(0x238u);
    // 0x238  NOP | NOP
    o = Out{};
    goto S516;
S514:
    VU0N_COV(0x220u);
    // 0x220  NOP | SQ.xyzw vf16, 4(vi0)
    o = Out{};
    c.execLower(0x03E08004u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S505;
S515:
    VU0N_COV(0x4d0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x4d0  ADDx.x vf13, vf8, vf20x | MOVE.yz vf14, vf18
    o = Out{};
    c.execUpper(0x01144340u);
    c.execLower(0x80CE933Cu, M, 4096u, gs_, mem_, 0x01144340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S517;
S516:
    VU0N_COV(0x240u);
    // 0x240  NOP | NOP
    o = Out{};
    goto S518;
S517:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDy.x vf14, vf8, vf20y | MOVE.yz vf15, vf19
    o = Out{};
    c.execUpper(0x01144381u);
    c.execLower(0x80CF9B3Cu, M, 4096u, gs_, mem_, 0x01144381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S519;
S518:
    VU0N_COV(0x248u);
    // 0x248  NOP | NOP
    o = Out{};
    S.pc = 0x250u; return true;
S519:
    VU0N_COV(0x4e0u);
    // 0x4e0  ADDz.x vf15, vf8, vf20z | MOVE.yz vf13, vf17
    o = Out{};
    c.execUpper(0x011443C2u);
    c.execLower(0x80CD8B3Cu, M, 4096u, gs_, mem_, 0x011443C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S520:
    VU0N_COV(0x4e8u);
    // 0x4e8  ADDx.y vf21, vf8, vf20x | MOVE.xz vf22, vf18
    o = Out{};
    c.execUpper(0x00944540u);
    c.execLower(0x8156933Cu, M, 4096u, gs_, mem_, 0x00944540u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S521:
    VU0N_COV(0x4f0u);
    // 0x4f0  ADDy.y vf22, vf8, vf20y | MOVE.xz vf24, vf19
    o = Out{};
    c.execUpper(0x00944581u);
    c.execLower(0x81589B3Cu, M, 4096u, gs_, mem_, 0x00944581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S522:
    VU0N_COV(0x4f8u);
    // 0x4f8  ADDz.y vf24, vf8, vf20z | MOVE.xz vf21, vf17
    o = Out{};
    c.execUpper(0x00944602u);
    c.execLower(0x81558B3Cu, M, 4096u, gs_, mem_, 0x00944602u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S523:
    VU0N_COV(0x500u);
    // 0x500  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S524:
    VU0N_COV(0x508u);
    // 0x508  OPMSUB.xyz vf28, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD772Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S525:
    VU0N_COV(0x510u);
    // 0x510  ADDx.z vf25, vf8, vf20x | MOVE.xy vf26, vf18
    o = Out{};
    c.execUpper(0x00544640u);
    c.execLower(0x819A933Cu, M, 4096u, gs_, mem_, 0x00544640u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S526:
    VU0N_COV(0x518u);
    // 0x518  OPMULA.xyz ACC, vf21, vf22 | NOP
    o = Out{};
    c.execUpper(0x01D6AAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S527:
    VU0N_COV(0x520u);
    // 0x520  OPMSUB.xyz vf29, vf22, vf21 | NOP
    o = Out{};
    c.execUpper(0x01D5B76Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S528:
    VU0N_COV(0x528u);
    // 0x528  MUL.xyzw vf28, vf28, vf15 | NOP
    o = Out{};
    c.execUpper(0x01EFE72Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S529:
    VU0N_COV(0x530u);
    // 0x530  ADDy.z vf26, vf8, vf20y | MOVE.xy vf27, vf19
    o = Out{};
    c.execUpper(0x00544681u);
    c.execLower(0x819B9B3Cu, M, 4096u, gs_, mem_, 0x00544681u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S530:
    VU0N_COV(0x538u);
    // 0x538  ADDz.z vf27, vf8, vf20z | MOVE.xy vf25, vf17
    o = Out{};
    c.execUpper(0x005446C2u);
    c.execLower(0x81998B3Cu, M, 4096u, gs_, mem_, 0x005446C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S531:
    VU0N_COV(0x540u);
    // 0x540  MUL.xyzw vf29, vf29, vf24 | NOP
    o = Out{};
    c.execUpper(0x01F8EF6Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S532:
    VU0N_COV(0x548u);
    // 0x548  OPMULA.xyz ACC, vf17, vf18 | NOP
    o = Out{};
    c.execUpper(0x01D28AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S533:
    VU0N_COV(0x550u);
    // 0x550  OPMSUB.xyz vf23, vf18, vf17 | NOP
    o = Out{};
    c.execUpper(0x01D195EEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S534:
    VU0N_COV(0x558u);
    // 0x558  OPMULA.xyz ACC, vf25, vf26 | NOP
    o = Out{};
    c.execUpper(0x01DACAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S535:
    VU0N_COV(0x560u);
    // 0x560  OPMSUB.xyz vf30, vf26, vf25 | NOP
    o = Out{};
    c.execUpper(0x01D9D7AEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S536:
    VU0N_COV(0x568u);
    // 0x568  ADDy.x vf3, vf28, vf28y | NOP
    o = Out{};
    c.execUpper(0x011CE0C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S537:
    VU0N_COV(0x570u);
    // 0x570  ADDx.y vf3, vf29, vf29x | NOP
    o = Out{};
    c.execUpper(0x009DE8C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S538:
    VU0N_COV(0x578u);
    // 0x578  MUL.xyzw vf13, vf23, vf19 | NOP
    o = Out{};
    c.execUpper(0x01F3BB6Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S539:
    VU0N_COV(0x580u);
    // 0x580  MUL.xyzw vf30, vf30, vf27 | NOP
    o = Out{};
    c.execUpper(0x01FBF7AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S540:
    VU0N_COV(0x588u);
    commitF(2);
    commitF(1);
    // 0x588  ADDy.x vf13, vf13, vf13y | NOP
    o = Out{};
    c.execUpper(0x010D6B41u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
S541:
    VU0N_COV(0x590u);
    // 0x590  ADDz.x vf3, vf3, vf28z | NOP
    o = Out{};
    c.execUpper(0x011C18C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S542:
    VU0N_COV(0x598u);
    // 0x598  ADDx.z vf3, vf30, vf30x | NOP
    o = Out{};
    c.execUpper(0x005EF0C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S543:
    VU0N_COV(0x5a0u);
    commitF(2);
    // 0x5a0  ADDz.x vf13, vf13, vf13z | NOP
    o = Out{};
    c.execUpper(0x010D6B42u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
S544:
    VU0N_COV(0x5a8u);
    // 0x5a8  ADDz.y vf3, vf3, vf29z | NOP
    o = Out{};
    c.execUpper(0x009D18C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
S545:
    VU0N_COV(0x5b0u);
    commitF(1);
    // 0x5b0  NOP | DIV Q, vf0w, vf13x
    o = Out{};
    c.execLower(0x806D03BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    commitF(0);
S546:
    VU0N_COV(0x5b8u);
    // 0x5b8  ADDy.z vf3, vf3, vf30y | NOP
    o = Out{};
    c.execUpper(0x005E18C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S547:
    VU0N_COV(0x5c0u);
    commitF(0);
    commitQ();
    // 0x5c0  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
S548:
    VU0N_COV(0x5c8u);
    // 0x5c8  MULq.xyz vf7, vf3, vf0 | NOP
    o = Out{};
    c.execUpper(0x01C019DCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S549:
    VU0N_COV(0x5d0u);
    // 0x5d0  NOP | NOP
    o = Out{};
S550:
    VU0N_COV(0x5d8u);
    // 0x5d8  NOP | NOP
    o = Out{};
S551:
    VU0N_COV(0x5e0u);
    // 0x5e0  NOP | NOP
    o = Out{};
    commitF(0);
S552:
    VU0N_COV(0x5e8u);
    // 0x5e8  NOP | FMAND vi9, vi8
    o = Out{};
    c.execLower(0x34094000u, M, 4096u, gs_, mem_, 0x000002FFu);
S553:
    VU0N_COV(0x5f0u);
    // 0x5f0  NOP | IBNE vi9, vi0, 0x610
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
S554:
    VU0N_COV(0x5f8u);
    // 0x5f8  NOP | NOP
    o = Out{};
    if (tk) goto S555;
    goto S556;
S555:
    VU0N_COV(0x610u);
    // 0x610  NOP | BAL vi11, 0xb48
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 196;
    goto S557;
S556:
    VU0N_COV(0x600u);
    // 0x600  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S558;
S557:
    VU0N_COV(0x618u);
    // 0x618  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S110;
S558:
    VU0N_COV(0x608u);
    // 0x608  NOP | IADDIU vi2, vi0, 0x1
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x10020001u, M, 4096u, gs_, mem_, 0x000002FFu);
S559:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S560:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S561:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S227;
}

static bool vu0_B_000(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
S1:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
S2:
    VU0N_COV(0x10u);
    // 0x010  NOP | IADDIU vi1, vi1, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x10010801u, M, 4096u, gs_, mem_, 0x000002FFu);
S3:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S4:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
S5:
    VU0N_COV(0xc18u);
    // 0xc18  NOP | IADDIU vi4, vi0, 0x40
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x10040040u, M, 4096u, gs_, mem_, 0x000002FFu);
S6:
    VU0N_COV(0xc20u);
    // 0xc20  NOP | IADDIU vi5, vi0, 0x20
    bkn = S.vi[5];
    o = Out{};
    c.execLower(0x10050020u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
S7:
    VU0N_COV(0xc28u);
    // 0xc28  NOP | IADDIU vi6, vi0, 0x10
    bkn = S.vi[6];
    o = Out{};
    c.execLower(0x10060010u, M, 4096u, gs_, mem_, 0x000002FFu);
S8:
    VU0N_COV(0xc30u);
    // 0xc30  NOP | IADDIU vi7, vi0, 0xc0
    bkn = S.vi[7];
    o = Out{};
    c.execLower(0x100700C0u, M, 4096u, gs_, mem_, 0x000002FFu);
S9:
    VU0N_COV(0xc38u);
    // 0xc38  NOP | IADDIU vi8, vi0, 0xe0
    bkn = S.vi[8];
    o = Out{};
    c.execLower(0x100800E0u, M, 4096u, gs_, mem_, 0x000002FFu);
S10:
    VU0N_COV(0xc40u);
    // 0xc40  NOP | IADD vi2, vi0, vi0
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x800000B0u, M, 4096u, gs_, mem_, 0x000002FFu);
S11:
    VU0N_COV(0xc48u);
    // 0xc48  NOP | JR vi10
    o = Out{};
    c.execUpper(0x000002FFu);
    jt = ((uint32_t)(uint16_t)S.vi[10] * 8u) & 0xFFFu;
S12:
    VU0N_COV(0xc50u);
    // 0xc50  SUBw.x vf9, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01004247u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    switch (jt) {
    case 0x0u: goto S13;
    case 0x18u: goto S14;
    case 0x2e0u: goto S15;
    case 0x330u: goto S16;
    case 0x380u: goto S17;
    case 0x620u: goto S18;
    case 0x698u: goto S19;
    case 0x710u: goto S20;
    case 0x7a8u: goto S21;
    case 0x820u: goto S22;
    case 0x8a0u: goto S23;
    case 0xc08u: goto S24;
    case 0xc58u: goto S25;
    default: return false; // a jump the translation doesn't know
    }
S13:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S26;
S14:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S27;
S15:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    goto S28;
S16:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S29;
S17:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S30;
S18:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S31;
S19:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S32;
S20:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S33;
S21:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S34;
S22:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S35;
S23:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S36;
S24:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S37;
S25:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S38;
S26:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    goto S39;
S27:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    goto S40;
S28:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    if (tk) goto S41;
    goto S42;
S29:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S43;
S30:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S44;
S31:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    goto S45;
S32:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    goto S46;
S33:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    goto S47;
S34:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    if (tk) goto S48;
    goto S49;
S35:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    if (tk) goto S50;
    goto S51;
S36:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    if (tk) goto S52;
    goto S53;
S37:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S54;
S38:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S55;
S39:
    VU0N_COV(0x10u);
    // 0x010  NOP | IADDIU vi1, vi1, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x10010801u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S3;
S40:
    VU0N_COV(0x28u);
    // 0x028  NOP | IBEQ vi1, vi12, 0x0b0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    commitF(0);
    goto S56;
S41:
    VU0N_COV(0x370u);
    // 0x370  NOP | BAL vi11, 0xb88
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 112;
    commitF(0);
    goto S57;
S42:
    VU0N_COV(0x2f0u);
    // 0x2f0  NOP | IBNE vi9, vi0, 0x320
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    goto S58;
S43:
    VU0N_COV(0x340u);
    // 0x340  NOP | NOP
    o = Out{};
    commitF(0);
    if (tk) goto S59;
    goto S60;
S44:
    VU0N_COV(0x390u);
    // 0x390  NOP | NOP
    o = Out{};
    commitF(0);
    if (tk) goto S61;
    goto S62;
S45:
    VU0N_COV(0x630u);
    // 0x630  NOP | NOP
    o = Out{};
    commitF(0);
    goto S63;
S46:
    VU0N_COV(0x6a8u);
    // 0x6a8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S64;
S47:
    VU0N_COV(0x720u);
    // 0x720  NOP | NOP
    o = Out{};
    commitF(0);
    goto S65;
S48:
    VU0N_COV(0x810u);
    // 0x810  NOP | BAL vi11, 0xa20
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 260;
    commitF(0);
    goto S66;
S49:
    VU0N_COV(0x7b8u);
    // 0x7b8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S67;
S50:
    VU0N_COV(0x890u);
    // 0x890  NOP | BAL vi11, 0x990
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 276;
    commitF(0);
    goto S68;
S51:
    VU0N_COV(0x830u);
    // 0x830  NOP | NOP
    o = Out{};
    commitF(0);
    goto S69;
S52:
    VU0N_COV(0x910u);
    // 0x910  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S70;
S53:
    VU0N_COV(0x8b0u);
    // 0x8b0  NOP | NOP
    o = Out{};
    commitF(0);
    goto S71;
S54:
    VU0N_COV(0xc18u);
    // 0xc18  NOP | IADDIU vi4, vi0, 0x40
    bkn = S.vi[4];
    o = Out{};
    c.execLower(0x10040040u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S6;
S55:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf11, 2(vi0)
    o = Out{};
    c.execLower(0x01EB0002u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S72;
S56:
    VU0N_COV(0x30u);
    // 0x030  NOP | NOP
    o = Out{};
    if (tk) goto S73;
    goto S74;
S57:
    VU0N_COV(0x378u);
    // 0x378  NOP | NOP
    o = Out{};
    goto S75;
S58:
    VU0N_COV(0x2f8u);
    // 0x2f8  NOP | NOP
    o = Out{};
    if (tk) goto S76;
    goto S77;
S59:
    VU0N_COV(0x370u);
    // 0x370  NOP | BAL vi11, 0xb88
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 112;
    if (++loops > kLoopLimit) return false;
    goto S57;
S60:
    VU0N_COV(0x348u);
    // 0x348  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S78;
S61:
    VU0N_COV(0x3c0u);
    // 0x3c0  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S79;
S62:
    VU0N_COV(0x398u);
    // 0x398  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S80;
S63:
    VU0N_COV(0x638u);
    // 0x638  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S81;
S64:
    VU0N_COV(0x6b0u);
    // 0x6b0  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S82;
S65:
    VU0N_COV(0x728u);
    // 0x728  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S83;
S66:
    VU0N_COV(0x818u);
    // 0x818  NOP | NOP
    o = Out{};
    goto S84;
S67:
    VU0N_COV(0x7c0u);
    // 0x7c0  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S85;
S68:
    VU0N_COV(0x898u);
    // 0x898  NOP | NOP
    o = Out{};
    goto S86;
S69:
    VU0N_COV(0x838u);
    // 0x838  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S87;
S70:
    VU0N_COV(0x918u);
    // 0x918  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S88;
S71:
    VU0N_COV(0x8b8u);
    // 0x8b8  NOP | FMOR vi9, vi9
    o = Out{};
    c.execLower(0x36094800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S89;
S72:
    VU0N_COV(0xc70u);
    // 0xc70  NOP | LQ.xyzw vf14, 3(vi0)
    o = Out{};
    c.execLower(0x01EE0003u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S90;
S73:
    VU0N_COV(0xb0u);
    // 0x0b0  NOP | LQ.xyzw vf22, 0(vi0)
    o = Out{};
    c.execLower(0x01F60000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S91;
S74:
    VU0N_COV(0x38u);
    // 0x038  NOP | IADDIU vi12, vi0, 0x2
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S92;
S75:
    VU0N_COV(0xb88u);
    // 0xb88  NOP | DIV Q, vf20y, vf18y
    o = Out{};
    c.execLower(0x80B2A3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S93;
S76:
    VU0N_COV(0x320u);
    // 0x320  NOP | BAL vi11, 0xb48
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 102;
    goto S94;
S77:
    VU0N_COV(0x300u);
    // 0x300  NOP | SQ.xyzw vf23, 3(vi0)
    o = Out{};
    c.execLower(0x03E0B803u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S95;
S78:
    VU0N_COV(0x350u);
    // 0x350  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S96;
S79:
    VU0N_COV(0x3c8u);
    // 0x3c8  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S97;
S80:
    VU0N_COV(0x3a0u);
    // 0x3a0  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S98;
S81:
    VU0N_COV(0x640u);
    // 0x640  NOP | IBNE vi9, vi0, 0x688
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S99;
S82:
    VU0N_COV(0x6b8u);
    // 0x6b8  NOP | IBNE vi9, vi0, 0x700
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S100;
S83:
    VU0N_COV(0x730u);
    // 0x730  NOP | IBNE vi9, vi0, 0x798
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S101;
S84:
    VU0N_COV(0xa20u);
    // 0xa20  ADDx.z vf13, vf8, vf20x | MOVE.z vf14, vf20
    o = Out{};
    c.execUpper(0x00544340u);
    c.execLower(0x804EA33Cu, M, 4096u, gs_, mem_, 0x00544340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S102;
S85:
    VU0N_COV(0x7c8u);
    // 0x7c8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S103;
S86:
    VU0N_COV(0x990u);
    // 0x990  ADDy.z vf13, vf8, vf20y | MR32.xy vf14, vf19
    o = Out{};
    c.execUpper(0x00544341u);
    c.execLower(0x818E9B3Du, M, 4096u, gs_, mem_, 0x00544341u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S104;
S87:
    VU0N_COV(0x840u);
    // 0x840  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S105;
S88:
    VU0N_COV(0x920u);
    // 0x920  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S106;
S89:
    VU0N_COV(0x8c0u);
    // 0x8c0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S107;
S90:
    VU0N_COV(0xc78u);
    // 0xc78  NOP | LQ.xyzw vf15, 4(vi0)
    o = Out{};
    c.execLower(0x01EF0004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S108;
S91:
    VU0N_COV(0xb8u);
    // 0x0b8  ADDx.xyzw vf1, vf2, vf0x | MOVE.xyzw vf4, vf2
    o = Out{};
    c.execUpper(0x01E01040u);
    c.execLower(0x81E4133Cu, M, 4096u, gs_, mem_, 0x01E01040u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S109;
S92:
    VU0N_COV(0x40u);
    // 0x040  NOP | NOP
    o = Out{};
    goto S110;
S93:
    VU0N_COV(0xb90u);
    // 0xb90  ADDy.x vf13, vf8, vf17y | NOP
    o = Out{};
    c.execUpper(0x01114341u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S111;
S94:
    VU0N_COV(0x328u);
    // 0x328  NOP | NOP
    o = Out{};
    goto S112;
S95:
    VU0N_COV(0x308u);
    // 0x308  ADDx.xyzw vf6, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01180u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01180u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S113;
S96:
    VU0N_COV(0x358u);
    // 0x358  ADDx.x vf22, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x01104580u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S114;
S97:
    VU0N_COV(0x3d0u);
    // 0x3d0  SUB.xy vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x018005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S115;
S98:
    VU0N_COV(0x3a8u);
    // 0x3a8  ADD.x vf22, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x010845A8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S116;
S99:
    VU0N_COV(0x648u);
    // 0x648  NOP | NOP
    o = Out{};
    if (tk) goto S117;
    goto S118;
S100:
    VU0N_COV(0x6c0u);
    // 0x6c0  NOP | NOP
    o = Out{};
    if (tk) goto S119;
    goto S120;
S101:
    VU0N_COV(0x738u);
    // 0x738  NOP | NOP
    o = Out{};
    if (tk) goto S121;
    goto S122;
S102:
    VU0N_COV(0xa28u);
    // 0xa28  ADDz.y vf14, vf8, vf19z | MOVE.x vf13, vf17
    o = Out{};
    c.execUpper(0x00934382u);
    c.execLower(0x810D8B3Cu, M, 4096u, gs_, mem_, 0x00934382u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S123;
S103:
    VU0N_COV(0x7d0u);
    // 0x7d0  NOP | NOP
    o = Out{};
    if (tk) goto S124;
    goto S125;
S104:
    VU0N_COV(0x998u);
    // 0x998  ADDz.z vf14, vf8, vf20z | MR32.xy vf13, vf18
    o = Out{};
    c.execUpper(0x00544382u);
    c.execLower(0x818D933Du, M, 4096u, gs_, mem_, 0x00544382u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S126;
S105:
    VU0N_COV(0x848u);
    // 0x848  NOP | NOP
    o = Out{};
    if (tk) goto S127;
    goto S128;
S106:
    VU0N_COV(0x928u);
    // 0x928  ADD.xyz vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x01C841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S129;
S107:
    VU0N_COV(0x8c8u);
    // 0x8c8  NOP | NOP
    o = Out{};
    if (tk) goto S130;
    goto S131;
S108:
    VU0N_COV(0xc80u);
    // 0xc80  SUB.xyzw vf10, vf10, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E752ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S132;
S109:
    VU0N_COV(0xc0u);
    // 0x0c0  NOP | SQ.xyzw vf22, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S133;
S110:
    VU0N_COV(0x48u);
    // 0x048  NOP | IBEQ vi1, vi12, 0x100
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    goto S134;
S111:
    VU0N_COV(0xb98u);
    // 0xb98  ADDy.z vf13, vf8, vf19y | NOP
    o = Out{};
    c.execUpper(0x00534341u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S135;
S112:
    VU0N_COV(0xb48u);
    // 0xb48  NOP | DIV Q, vf20x, vf17x
    o = Out{};
    c.execLower(0x8011A3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S136;
S113:
    VU0N_COV(0x310u);
    // 0x310  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S137;
S114:
    VU0N_COV(0x360u);
    // 0x360  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S138;
S115:
    VU0N_COV(0x3d8u);
    // 0x3d8  SUB.zw vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x006005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S139;
S116:
    VU0N_COV(0x3b0u);
    // 0x3b0  NOP | B 0x3d8
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S140;
S117:
    VU0N_COV(0x688u);
    // 0x688  NOP | BAL vi11, 0xb88
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 211;
    goto S141;
S118:
    VU0N_COV(0x650u);
    // 0x650  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S142;
S119:
    VU0N_COV(0x700u);
    // 0x700  NOP | BAL vi11, 0xbc8
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 226;
    goto S143;
S120:
    VU0N_COV(0x6c8u);
    // 0x6c8  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S144;
S121:
    VU0N_COV(0x798u);
    // 0x798  NOP | BAL vi11, 0xab8
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 245;
    goto S145;
S122:
    VU0N_COV(0x740u);
    // 0x740  NOP | LQ.xyzw vf23, 3(vi0)
    o = Out{};
    c.execLower(0x01F70003u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S146;
S123:
    VU0N_COV(0xa30u);
    // 0xa30  ADDz.y vf13, vf8, vf17z | MOVE.x vf14, vf19
    o = Out{};
    c.execUpper(0x00914342u);
    c.execLower(0x810E9B3Cu, M, 4096u, gs_, mem_, 0x00914342u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S147;
S124:
    VU0N_COV(0x810u);
    // 0x810  NOP | BAL vi11, 0xa20
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 260;
    if (++loops > kLoopLimit) return false;
    goto S66;
S125:
    VU0N_COV(0x7d8u);
    // 0x7d8  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S148;
S126:
    VU0N_COV(0x9a0u);
    // 0x9a0  ADDy.z vf15, vf8, vf17y | NOP
    o = Out{};
    c.execUpper(0x005143C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S149;
S127:
    VU0N_COV(0x890u);
    // 0x890  NOP | BAL vi11, 0x990
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 276;
    if (++loops > kLoopLimit) return false;
    goto S68;
S128:
    VU0N_COV(0x850u);
    // 0x850  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S150;
S129:
    VU0N_COV(0x930u);
    // 0x930  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S151;
S130:
    VU0N_COV(0x910u);
    // 0x910  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S70;
S131:
    VU0N_COV(0x8d0u);
    // 0x8d0  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S152;
S132:
    VU0N_COV(0xc88u);
    // 0xc88  SUB.xyzw vf11, vf11, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E75AECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S153;
S133:
    VU0N_COV(0xc8u);
    // 0x0c8  NOP | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S154;
S134:
    VU0N_COV(0x50u);
    // 0x050  NOP | NOP
    o = Out{};
    if (tk) goto S155;
    goto S156;
S135:
    VU0N_COV(0xba0u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0xba0  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S157;
S136:
    VU0N_COV(0xb50u);
    // 0xb50  ADDx.y vf13, vf8, vf18x | NOP
    o = Out{};
    c.execUpper(0x00924340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S158;
S137:
    VU0N_COV(0x318u);
    // 0x318  ADD.xy vf22, vf16, vf8 | NOP
    o = Out{};
    c.execUpper(0x018885A8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S159;
S138:
    VU0N_COV(0x368u);
    // 0x368  ADD.y vf22, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x008845A8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S160;
S139:
    VU0N_COV(0x3e0u);
    // 0x3e0  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S161;
S140:
    VU0N_COV(0x3b8u);
    // 0x3b8  ADDy.y vf22, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x00904581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S160;
S141:
    VU0N_COV(0x690u);
    // 0x690  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S75;
S142:
    VU0N_COV(0x658u);
    // 0x658  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S162;
S143:
    VU0N_COV(0x708u);
    // 0x708  NOP | NOP
    o = Out{};
    goto S163;
S144:
    VU0N_COV(0x6d0u);
    // 0x6d0  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S164;
S145:
    VU0N_COV(0x7a0u);
    // 0x7a0  NOP | NOP
    o = Out{};
    goto S165;
S146:
    VU0N_COV(0x748u);
    // 0x748  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S166;
S147:
    VU0N_COV(0xa38u);
    // 0xa38  ADDx.z vf15, vf8, vf18x | NOP
    o = Out{};
    c.execUpper(0x005243C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S167;
S148:
    VU0N_COV(0x7e0u);
    // 0x7e0  NOP | SQ.xyzw vf23, 3(vi0)
    o = Out{};
    c.execLower(0x03E0B803u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S168;
S149:
    VU0N_COV(0x9a8u);
    // 0x9a8  ADDz.z vf21, vf8, vf17z | NOP
    o = Out{};
    c.execUpper(0x00514542u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S169;
S150:
    VU0N_COV(0x858u);
    // 0x858  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S170;
S151:
    VU0N_COV(0x938u);
    // 0x938  ADD.xyz vf23, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x01C845E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S171;
S152:
    VU0N_COV(0x8d8u);
    // 0x8d8  NOP | SQ.xyzw vf23, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B801u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S172;
S153:
    VU0N_COV(0xc90u);
    // 0xc90  SUB.xyzw vf14, vf14, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E773ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S173;
S154:
    VU0N_COV(0xd0u);
    // 0x0d0  NOP | SQ.xyzw vf8, 4(vi0)
    o = Out{};
    c.execLower(0x03E04004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S174;
S155:
    VU0N_COV(0x100u);
    // 0x100  ADDw.xyzw vf23, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01E045C3u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S175;
S156:
    VU0N_COV(0x58u);
    // 0x058  NOP | IADDIU vi12, vi0, 0x3
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0003u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S176;
S157:
    VU0N_COV(0xba8u);
    // 0xba8  ADDq.y vf16, vf8, vf0 | NOP
    o = Out{};
    c.execUpper(0x00804420u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S177;
S158:
    VU0N_COV(0xb58u);
    // 0xb58  ADDx.z vf13, vf8, vf19x | NOP
    o = Out{};
    c.execUpper(0x00534340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S178;
S159:
    VU0N_COV(0x3d8u);
    // 0x3d8  SUB.zw vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x006005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S179;
S160:
    VU0N_COV(0x3d8u);
    // 0x3d8  SUB.zw vf22, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x006005ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S180;
S161:
    VU0N_COV(0x3e8u);
    commitF(2);
    // 0x3e8  MADDAx.xyzw ACC, vf10, vf22x | NOP
    o = Out{};
    c.execUpper(0x01F650BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S181;
S162:
    VU0N_COV(0x660u);
    // 0x660  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S182;
S163:
    VU0N_COV(0xbc8u);
    // 0xbc8  NOP | DIV Q, vf20z, vf19z
    o = Out{};
    c.execLower(0x8153A3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S183;
S164:
    VU0N_COV(0x6d8u);
    // 0x6d8  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S184;
S165:
    VU0N_COV(0xab8u);
    // 0xab8  ADDx.z vf13, vf8, vf20x | MOVE.xy vf14, vf18
    o = Out{};
    c.execUpper(0x00544340u);
    c.execLower(0x818E933Cu, M, 4096u, gs_, mem_, 0x00544340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S185;
S166:
    VU0N_COV(0x750u);
    // 0x750  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S186;
S167:
    VU0N_COV(0xa40u);
    // 0xa40  ADDz.z vf21, vf8, vf18z | NOP
    o = Out{};
    c.execUpper(0x00524542u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S187;
S168:
    VU0N_COV(0x7e8u);
    // 0x7e8  ADDx.xyzw vf6, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01180u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01180u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S188;
S169:
    VU0N_COV(0x9b0u);
    // 0x9b0  ADDx.z vf22, vf8, vf20x | NOP
    o = Out{};
    c.execUpper(0x00544580u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S189;
S170:
    VU0N_COV(0x860u);
    // 0x860  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S190;
S171:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S191;
S172:
    VU0N_COV(0x8e0u);
    // 0x8e0  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x3
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010003u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S192;
S173:
    VU0N_COV(0xc98u);
    // 0xc98  SUB.w vf15, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x002003ECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S193;
S174:
    VU0N_COV(0xd8u);
    // 0x0d8  NOP | NOP
    o = Out{};
    goto S194;
S175:
    VU0N_COV(0x108u);
    // 0x108  SUB.xyzw vf10, vf4, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E222ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S195;
S176:
    VU0N_COV(0x60u);
    // 0x060  NOP | NOP
    o = Out{};
    goto S196;
S177:
    VU0N_COV(0xbb0u);
    // 0xbb0  MULAq.xz ACC, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x014069FCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S197;
S178:
    VU0N_COV(0xb60u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0xb60  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S198;
S179:
    VU0N_COV(0x3e0u);
    // 0x3e0  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S161;
S180:
    VU0N_COV(0x3e0u);
    // 0x3e0  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S199;
S181:
    VU0N_COV(0x3f0u);
    // 0x3f0  MADDy.xyzw vf1, vf11, vf22y | NOP
    o = Out{};
    c.execUpper(0x01F65849u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S200;
S182:
    VU0N_COV(0x668u);
    // 0x668  ADD.yz vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x00C841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S201;
S183:
    VU0N_COV(0xbd0u);
    // 0xbd0  ADDz.x vf13, vf8, vf17z | NOP
    o = Out{};
    c.execUpper(0x01114342u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S202;
S184:
    VU0N_COV(0x6e0u);
    // 0x6e0  ADD.xz vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x014841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S203;
S185:
    VU0N_COV(0xac0u);
    // 0xac0  ADDy.z vf14, vf8, vf20y | MOVE.xy vf13, vf17
    o = Out{};
    c.execUpper(0x00544381u);
    c.execLower(0x818D8B3Cu, M, 4096u, gs_, mem_, 0x00544381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S204;
S186:
    VU0N_COV(0x758u);
    // 0x758  NOP | SQ.xyzw vf23, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B802u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S205;
S187:
    VU0N_COV(0xa48u);
    // 0xa48  ADDy.z vf22, vf8, vf20y | NOP
    o = Out{};
    c.execUpper(0x00544581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S206;
S188:
    VU0N_COV(0x7f0u);
    // 0x7f0  ADD.z vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x004841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S207;
S189:
    VU0N_COV(0x9b8u);
    // 0x9b8  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S208;
S190:
    VU0N_COV(0x868u);
    // 0x868  ADD.y vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x008841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S209;
S191:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S210;
S192:
    VU0N_COV(0x8e8u);
    // 0x8e8  ADD.x vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x010841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S211;
S193:
    VU0N_COV(0xca0u);
    // 0xca0  ADDAx.xyzw ACC, vf7, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0383Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S212;
S194:
    VU0N_COV(0xe0u);
    // 0x0e0  NOP | NOP
    o = Out{};
    goto S213;
S195:
    VU0N_COV(0x110u);
    commitF(1);
    commitF(0);
    // 0x110  MUL.xyzw vf22, vf10, vf10 | NOP
    o = Out{};
    c.execUpper(0x01EA55AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S214;
S196:
    VU0N_COV(0x68u);
    // 0x068  NOP | IBEQ vi1, vi12, 0x250
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    goto S215;
S197:
    VU0N_COV(0xbb8u);
    // 0xbb8  MSUBw.xz vf16, vf20, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0140A40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S216;
S198:
    VU0N_COV(0xb68u);
    // 0xb68  ADDq.x vf16, vf8, vf0 | NOP
    o = Out{};
    c.execUpper(0x01004420u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S217;
S199:
    VU0N_COV(0x3e8u);
    // 0x3e8  MADDAx.xyzw ACC, vf10, vf22x | NOP
    o = Out{};
    c.execUpper(0x01F650BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S218;
S200:
    VU0N_COV(0x3f8u);
    // 0x3f8  NOP | SQ.xyzw vf22, 4(vi0)
    o = Out{};
    c.execLower(0x03E0B004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S219;
S201:
    VU0N_COV(0x670u);
    // 0x670  ADDx.x vf7, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x011041C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S220;
S202:
    VU0N_COV(0xbd8u);
    // 0xbd8  ADDz.y vf13, vf8, vf18z | NOP
    o = Out{};
    c.execUpper(0x00924342u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S221;
S203:
    VU0N_COV(0x6e8u);
    // 0x6e8  ADDy.y vf7, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x009041C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S222;
S204:
    VU0N_COV(0xac8u);
    // 0xac8  ADDx.z vf15, vf8, vf19x | NOP
    o = Out{};
    c.execUpper(0x005343C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S223;
S205:
    VU0N_COV(0x760u);
    // 0x760  ADDx.xyzw vf4, vf6, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E03100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S224;
S206:
    VU0N_COV(0xa50u);
    // 0xa50  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S225;
S207:
    VU0N_COV(0x7f8u);
    // 0x7f8  ADD.xy vf7, vf16, vf8 | NOP
    o = Out{};
    c.execUpper(0x018881E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S226;
S208:
    VU0N_COV(0x9c0u);
    // 0x9c0  OPMSUB.xyz vf16, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD742Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S227;
S209:
    VU0N_COV(0x870u);
    // 0x870  ADDx.x vf7, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x011041C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S228;
S210:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S229;
S211:
    VU0N_COV(0x8f0u);
    // 0x8f0  ADDx.y vf7, vf8, vf16x | NOP
    o = Out{};
    c.execUpper(0x009041C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S230;
S212:
    VU0N_COV(0xca8u);
    // 0xca8  MADDAx.xyzw ACC, vf10, vf15x | NOP
    o = Out{};
    c.execUpper(0x01EF50BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S231;
S213:
    VU0N_COV(0xe8u);
    // 0x0e8  NOP | NOP
    o = Out{};
    goto S232;
S214:
    VU0N_COV(0x118u);
    commitF(0);
    // 0x118  ADDy.x vf22, vf22, vf22y | NOP
    o = Out{};
    c.execUpper(0x0116B581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S233;
S215:
    VU0N_COV(0x70u);
    // 0x070  NOP | NOP
    o = Out{};
    if (tk) goto S234;
    goto S235;
S216:
    VU0N_COV(0xbc0u);
    // 0xbc0  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S236;
    case 0x18u: goto S237;
    case 0x2e0u: goto S238;
    case 0x330u: goto S239;
    case 0x380u: goto S240;
    case 0x620u: goto S241;
    case 0x698u: goto S242;
    case 0x710u: goto S243;
    case 0x7a8u: goto S244;
    case 0x820u: goto S245;
    case 0x8a0u: goto S246;
    case 0xc08u: goto S247;
    case 0xc58u: goto S248;
    default: return false; // a jump the translation doesn't know
    }
S217:
    VU0N_COV(0xb70u);
    // 0xb70  MULAq.yz ACC, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x00C069FCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S249;
S218:
    VU0N_COV(0x3f0u);
    // 0x3f0  MADDy.xyzw vf1, vf11, vf22y | NOP
    o = Out{};
    c.execUpper(0x01F65849u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S250;
S219:
    VU0N_COV(0x400u);
    // 0x400  NOP | NOP
    o = Out{};
    commitF(1);
    goto S251;
S220:
    VU0N_COV(0x678u);
    // 0x678  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S252;
S221:
    VU0N_COV(0xbe0u);
    commitF(1);
    commitF(0);
    commitQ();
    // 0xbe0  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S253;
S222:
    VU0N_COV(0x6f0u);
    // 0x6f0  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S254;
S223:
    VU0N_COV(0xad0u);
    // 0xad0  ADDy.z vf21, vf8, vf19y | NOP
    o = Out{};
    c.execUpper(0x00534541u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S255;
S224:
    VU0N_COV(0x768u);
    // 0x768  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S256;
S225:
    VU0N_COV(0xa58u);
    // 0xa58  OPMSUB.xyz vf16, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD742Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S257;
S226:
    VU0N_COV(0x800u);
    // 0x800  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S258;
S227:
    VU0N_COV(0x9c8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x9c8  NOP | DIV Q, vf0w, vf16z
    o = Out{};
    c.execLower(0x817003BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S259;
S228:
    VU0N_COV(0x878u);
    // 0x878  ADDy.z vf7, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x005041C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S260;
S229:
    VU0N_COV(0x958u);
    // 0x958  MADDz.xyzw vf1, vf12, vf7z | NOP
    o = Out{};
    c.execUpper(0x01E7604Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S261;
S230:
    VU0N_COV(0x8f8u);
    // 0x8f8  ADDy.z vf7, vf8, vf16y | NOP
    o = Out{};
    c.execUpper(0x005041C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S262;
S231:
    VU0N_COV(0xcb0u);
    // 0xcb0  MADDAy.xyzw ACC, vf11, vf15y | NOP
    o = Out{};
    c.execUpper(0x01EF58BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S263;
S232:
    VU0N_COV(0xf0u);
    // 0x0f0  NOP | NOP
    o = Out{};
    goto S264;
S233:
    VU0N_COV(0x120u);
    commitF(0);
    // 0x120  ADDz.x vf22, vf22, vf22z | NOP
    o = Out{};
    c.execUpper(0x0116B582u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S265;
S234:
    VU0N_COV(0x250u);
    // 0x250  SUB.xyzw vf10, vf4, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E222ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S266;
S235:
    VU0N_COV(0x78u);
    // 0x078  NOP | IADDIU vi12, vi0, 0x4
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S267;
S236:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S268;
S237:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S269;
S238:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S270;
S239:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S271;
S240:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S272;
S241:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S273;
S242:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S274;
S243:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S275;
S244:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S276;
S245:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S277;
S246:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S278;
S247:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S279;
S248:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S280;
S249:
    VU0N_COV(0xb78u);
    // 0xb78  MSUBw.yz vf16, vf20, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x00C0A40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S281;
S250:
    VU0N_COV(0x3f8u);
    // 0x3f8  NOP | SQ.xyzw vf22, 4(vi0)
    o = Out{};
    c.execLower(0x03E0B004u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S219;
S251:
    VU0N_COV(0x408u);
    // 0x408  NOP | NOP
    o = Out{};
    commitF(0);
    goto S282;
S252:
    VU0N_COV(0x680u);
    commitF(1);
    commitF(0);
    // 0x680  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S283;
S253:
    VU0N_COV(0xbe8u);
    // 0xbe8  ADDq.z vf16, vf8, vf0 | NOP
    o = Out{};
    c.execUpper(0x00404420u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S284;
S254:
    VU0N_COV(0x6f8u);
    commitF(1);
    commitF(0);
    // 0x6f8  NOP | MR32.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Du, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S283;
S255:
    VU0N_COV(0xad8u);
    // 0xad8  ADDz.z vf22, vf8, vf20z | NOP
    o = Out{};
    c.execUpper(0x00544582u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S285;
S256:
    VU0N_COV(0x770u);
    // 0x770  ADD.xy vf7, vf8, vf8 | NOP
    o = Out{};
    c.execUpper(0x018841E8u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S286;
S257:
    VU0N_COV(0xa60u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xa60  NOP | DIV Q, vf0w, vf16z
    o = Out{};
    c.execLower(0x817003BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S287;
S258:
    VU0N_COV(0x808u);
    commitF(1);
    commitF(0);
    // 0x808  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S283;
S259:
    VU0N_COV(0x9d0u);
    // 0x9d0  MULx.xy vf16, vf16, vf9x | NOP
    o = Out{};
    c.execUpper(0x01898418u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S288;
S260:
    VU0N_COV(0x880u);
    // 0x880  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S289;
S261:
    VU0N_COV(0x960u);
    // 0x960  NOP | SQ.xyzw vf23, 4(vi0)
    o = Out{};
    c.execLower(0x03E0B804u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S290;
S262:
    VU0N_COV(0x900u);
    // 0x900  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S291;
S263:
    VU0N_COV(0xcb8u);
    // 0xcb8  MADDz.xyzw vf12, vf14, vf15z | NOP
    o = Out{};
    c.execUpper(0x01EF730Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S292;
S264:
    VU0N_COV(0xf8u);
    // 0x0f8  NOP | NOP
    o = Out{};
    S.pc = 0x100u; return true;
S265:
    VU0N_COV(0x128u);
    // 0x128  MUL.xyzw vf24, vf10, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2562Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S293;
S266:
    VU0N_COV(0x258u);
    // 0x258  SUB.xyzw vf11, vf5, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E22AECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S294;
S267:
    VU0N_COV(0x80u);
    // 0x080  NOP | NOP
    o = Out{};
    goto S295;
S268:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S2;
S269:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    goto S296;
S270:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S59;
    goto S297;
S271:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    goto S298;
S272:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    goto S299;
S273:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    goto S300;
S274:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    goto S301;
S275:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    goto S302;
S276:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S124;
    goto S303;
S277:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S127;
    goto S304;
S278:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S130;
    goto S305;
S279:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S5;
S280:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    goto S306;
S281:
    VU0N_COV(0xb80u);
    // 0xb80  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S307;
    case 0x18u: goto S308;
    case 0x2e0u: goto S309;
    case 0x330u: goto S310;
    case 0x380u: goto S311;
    case 0x620u: goto S312;
    case 0x698u: goto S313;
    case 0x710u: goto S314;
    case 0x7a8u: goto S315;
    case 0x820u: goto S316;
    case 0x8a0u: goto S317;
    case 0xc08u: goto S318;
    case 0xc58u: goto S319;
    default: return false; // a jump the translation doesn't know
    }
S282:
    VU0N_COV(0x410u);
    // 0x410  NOP | NOP
    o = Out{};
    goto S320;
S283:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S321;
S284:
    VU0N_COV(0xbf0u);
    // 0xbf0  MULAq.xy ACC, vf13, vf0 | NOP
    o = Out{};
    c.execUpper(0x018069FCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S322;
S285:
    VU0N_COV(0xae0u);
    // 0xae0  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S323;
S286:
    VU0N_COV(0x778u);
    // 0x778  ADDz.z vf7, vf8, vf16z | NOP
    o = Out{};
    c.execUpper(0x005041C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S324;
S287:
    VU0N_COV(0xa68u);
    // 0xa68  MULx.xy vf16, vf16, vf9x | NOP
    o = Out{};
    c.execUpper(0x01898418u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S325;
S288:
    VU0N_COV(0x9d8u);
    commitF(0);
    commitQ();
    // 0x9d8  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S326;
S289:
    VU0N_COV(0x888u);
    commitF(1);
    commitF(0);
    // 0x888  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S283;
S290:
    VU0N_COV(0x968u);
    // 0x968  NOP | NOP
    o = Out{};
    commitF(1);
    goto S327;
S291:
    VU0N_COV(0x908u);
    commitF(1);
    commitF(0);
    // 0x908  NOP | MOVE.xyz vf23, vf7
    o = Out{};
    c.execLower(0x81D73B3Cu, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S283;
S292:
    VU0N_COV(0xcc0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xcc0  ADD.xyzw vf13, vf1, vf12 | NOP
    o = Out{};
    c.execUpper(0x01EC0B68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S328;
S293:
    VU0N_COV(0x130u);
    commitF(1);
    commitF(0);
    // 0x130  ADDy.x vf24, vf24, vf24y | NOP
    o = Out{};
    c.execUpper(0x0118C601u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S329;
S294:
    VU0N_COV(0x260u);
    // 0x260  NOP | LQ.xyzw vf23, 0(vi0)
    o = Out{};
    c.execLower(0x01F70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S330;
S295:
    VU0N_COV(0x88u);
    // 0x088  NOP | IBEQ vi1, vi12, 0x428
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    goto S331;
S296:
    VU0N_COV(0x28u);
    // 0x028  NOP | IBEQ vi1, vi12, 0x0b0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[12] == (int16_t)S.vi[1];
    if (++loops > kLoopLimit) return false;
    goto S56;
S297:
    VU0N_COV(0x2f0u);
    // 0x2f0  NOP | IBNE vi9, vi0, 0x320
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    if (++loops > kLoopLimit) return false;
    goto S58;
S298:
    VU0N_COV(0x340u);
    // 0x340  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    if (tk) goto S59;
    goto S60;
S299:
    VU0N_COV(0x390u);
    // 0x390  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    if (tk) goto S61;
    goto S62;
S300:
    VU0N_COV(0x630u);
    // 0x630  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S63;
S301:
    VU0N_COV(0x6a8u);
    // 0x6a8  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S64;
S302:
    VU0N_COV(0x720u);
    // 0x720  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S65;
S303:
    VU0N_COV(0x7b8u);
    // 0x7b8  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S67;
S304:
    VU0N_COV(0x830u);
    // 0x830  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S69;
S305:
    VU0N_COV(0x8b0u);
    // 0x8b0  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S71;
S306:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf11, 2(vi0)
    o = Out{};
    c.execLower(0x01EB0002u, M, 4096u, gs_, mem_, 0x000002FFu);
    if (++loops > kLoopLimit) return false;
    goto S72;
S307:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S332;
S308:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S333;
S309:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S334;
S310:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S335;
S311:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S336;
S312:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S337;
S313:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S338;
S314:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S339;
S315:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S340;
S316:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S341;
S317:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S342;
S318:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S343;
S319:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S344;
S320:
    VU0N_COV(0x418u);
    // 0x418  NOP | NOP
    o = Out{};
    goto S345;
S321:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S346;
S322:
    VU0N_COV(0xbf8u);
    // 0xbf8  MSUBw.xy vf16, vf20, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0180A40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S347;
S323:
    VU0N_COV(0xae8u);
    // 0xae8  OPMSUB.xyz vf16, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD742Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S348;
S324:
    VU0N_COV(0x780u);
    // 0x780  ADDz.x vf23, vf8, vf16z | NOP
    o = Out{};
    c.execUpper(0x011045C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S349;
S325:
    VU0N_COV(0xa70u);
    commitF(0);
    commitQ();
    // 0xa70  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S350;
S326:
    VU0N_COV(0x9e0u);
    // 0x9e0  MULq.xy vf16, vf16, vf0 | NOP
    o = Out{};
    c.execUpper(0x0180841Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S351;
S327:
    VU0N_COV(0x970u);
    // 0x970  NOP | NOP
    o = Out{};
    commitF(0);
    goto S352;
S328:
    VU0N_COV(0xcc8u);
    // 0xcc8  NOP | NOP
    o = Out{};
    goto S353;
S329:
    VU0N_COV(0x138u);
    commitF(0);
    // 0x138  ADDz.x vf24, vf24, vf24z | NOP
    o = Out{};
    c.execUpper(0x0118C602u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S354;
S330:
    VU0N_COV(0x268u);
    commitF(1);
    commitF(0);
    // 0x268  ADDx.y vf13, vf8, vf11x | MOVE.y vf14, vf11
    o = Out{};
    c.execUpper(0x008B4340u);
    c.execLower(0x808E5B3Cu, M, 4096u, gs_, mem_, 0x008B4340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S355;
S331:
    VU0N_COV(0x90u);
    // 0x090  NOP | NOP
    o = Out{};
    if (tk) goto S356;
    goto S357;
S332:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S2;
S333:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S296;
S334:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S59;
    goto S297;
S335:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S298;
S336:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S299;
S337:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S300;
S338:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S301;
S339:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S302;
S340:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S124;
    goto S303;
S341:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S127;
    goto S304;
S342:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S130;
    goto S305;
S343:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S5;
S344:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S306;
S345:
    VU0N_COV(0x420u);
    // 0x420  NOP | NOP
    o = Out{};
    S.pc = 0x428u; return true;
S346:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S229;
S347:
    VU0N_COV(0xc00u);
    // 0xc00  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S358;
    case 0x18u: goto S359;
    case 0x2e0u: goto S360;
    case 0x330u: goto S361;
    case 0x380u: goto S362;
    case 0x620u: goto S363;
    case 0x698u: goto S364;
    case 0x710u: goto S365;
    case 0x7a8u: goto S366;
    case 0x820u: goto S367;
    case 0x8a0u: goto S368;
    case 0xc08u: goto S369;
    case 0xc58u: goto S370;
    default: return false; // a jump the translation doesn't know
    }
S348:
    VU0N_COV(0xaf0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xaf0  NOP | DIV Q, vf0w, vf16z
    o = Out{};
    c.execLower(0x817003BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S371;
S349:
    VU0N_COV(0x788u);
    // 0x788  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(2);
    goto S372;
S350:
    VU0N_COV(0xa78u);
    // 0xa78  MULq.xy vf16, vf16, vf0 | NOP
    o = Out{};
    c.execUpper(0x0180841Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S373;
S351:
    VU0N_COV(0x9e8u);
    // 0x9e8  NOP | NOP
    o = Out{};
    goto S374;
S352:
    VU0N_COV(0x978u);
    // 0x978  NOP | NOP
    o = Out{};
    goto S375;
S353:
    VU0N_COV(0xcd0u);
    // 0xcd0  NOP | NOP
    o = Out{};
    goto S376;
S354:
    VU0N_COV(0x140u);
    commitF(0);
    // 0x140  NOP | DIV Q, vf24x, vf22x
    o = Out{};
    c.execLower(0x8016C3BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    goto S377;
S355:
    VU0N_COV(0x270u);
    // 0x270  ADDy.x vf14, vf8, vf10y | MR32.y vf15, vf11
    o = Out{};
    c.execUpper(0x010A4381u);
    c.execLower(0x808F5B3Du, M, 4096u, gs_, mem_, 0x010A4381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S378;
S356:
    VU0N_COV(0x428u);
    // 0x428  SUB.xyzw vf10, vf4, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E222ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S379;
S357:
    VU0N_COV(0x98u);
    // 0x098  NOP | IADDIU vi2, vi0, 0x2
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x10020002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S380;
S358:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S381;
S359:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S382;
S360:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S383;
S361:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S384;
S362:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S385;
S363:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S386;
S364:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S387;
S365:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S388;
S366:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S389;
S367:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S390;
S368:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S391;
S369:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S392;
S370:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S393;
S371:
    VU0N_COV(0xaf8u);
    // 0xaf8  MULx.xy vf16, vf16, vf9x | NOP
    o = Out{};
    c.execUpper(0x01898418u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S394;
S372:
    VU0N_COV(0x790u);
    // 0x790  SUB.yzw vf23, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x00E005ECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S395;
S373:
    VU0N_COV(0xa80u);
    // 0xa80  NOP | NOP
    o = Out{};
    goto S396;
S374:
    VU0N_COV(0x9f0u);
    // 0x9f0  NOP | NOP
    o = Out{};
    goto S397;
S375:
    VU0N_COV(0x980u);
    // 0x980  NOP | NOP
    o = Out{};
    goto S398;
S376:
    VU0N_COV(0xcd8u);
    // 0xcd8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S399;
S377:
    VU0N_COV(0x148u);
    // 0x148  SUB.yzw vf16, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x00E0042Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S400;
S378:
    VU0N_COV(0x278u);
    // 0x278  ADDz.x vf15, vf8, vf10z | MOVE.x vf13, vf10
    o = Out{};
    c.execUpper(0x010A43C2u);
    c.execLower(0x810D533Cu, M, 4096u, gs_, mem_, 0x010A43C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S401;
S379:
    VU0N_COV(0x430u);
    // 0x430  SUB.xyzw vf11, vf5, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E22AECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S402;
S380:
    VU0N_COV(0xa0u);
    // 0x0a0  NOP | NOP
    o = Out{};
    goto S403;
S381:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S2;
S382:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S296;
S383:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S59;
    goto S297;
S384:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S298;
S385:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S299;
S386:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S300;
S387:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S301;
S388:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S302;
S389:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S124;
    goto S303;
S390:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S127;
    goto S304;
S391:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S130;
    goto S305;
S392:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S5;
S393:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S306;
S394:
    VU0N_COV(0xb00u);
    commitF(0);
    commitQ();
    // 0xb00  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S404;
S395:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S405;
S396:
    VU0N_COV(0xa88u);
    // 0xa88  NOP | NOP
    o = Out{};
    goto S406;
S397:
    VU0N_COV(0x9f8u);
    // 0x9f8  NOP | NOP
    o = Out{};
    commitF(0);
    goto S407;
S398:
    VU0N_COV(0x988u);
    // 0x988  NOP | NOP
    o = Out{};
    S.pc = 0x990u; return true;
S399:
    VU0N_COV(0xce0u);
    // 0xce0  NOP | NOP
    o = Out{};
    goto S408;
S400:
    VU0N_COV(0x150u);
    commitF(0);
    commitQ();
    // 0x150  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S409;
S401:
    VU0N_COV(0x280u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x280  MULAx.xyzw ACC, vf13, vf13x | NOP
    o = Out{};
    c.execUpper(0x01ED69BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S410;
S402:
    VU0N_COV(0x438u);
    // 0x438  SUB.xyzw vf12, vf6, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2332Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S411;
S403:
    VU0N_COV(0xa8u);
    // 0x0a8  NOP | NOP
    o = Out{};
    S.pc = 0xb0u; return true;
S404:
    VU0N_COV(0xb08u);
    // 0xb08  MULq.xy vf16, vf16, vf0 | NOP
    o = Out{};
    c.execUpper(0x0180841Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S412;
S405:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S413;
S406:
    VU0N_COV(0xa90u);
    // 0xa90  NOP | NOP
    o = Out{};
    commitF(0);
    goto S414;
S407:
    VU0N_COV(0xa00u);
    // 0xa00  MULAx.z ACC, vf15, vf16x | FMAND vi9, vi7
    o = Out{};
    c.execUpper(0x005079BCu);
    c.execLower(0x34093800u, M, 4096u, gs_, mem_, 0x005079BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S415;
S408:
    VU0N_COV(0xce8u);
    // 0xce8  NOP | NOP
    o = Out{};
    S.pc = 0xcf0u; return true;
S409:
    VU0N_COV(0x158u);
    // 0x158  MULq.x vf16, vf9, vf0 | NOP
    o = Out{};
    c.execUpper(0x01004C1Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S416;
S410:
    VU0N_COV(0x288u);
    // 0x288  MADDAx.xyzw ACC, vf14, vf14x | NOP
    o = Out{};
    c.execUpper(0x01EE70BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S417;
S411:
    VU0N_COV(0x440u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x440  ADDy.z vf14, vf8, vf12y | MOVE.x vf13, vf10
    o = Out{};
    c.execUpper(0x004C4381u);
    c.execLower(0x810D533Cu, M, 4096u, gs_, mem_, 0x004C4381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S418;
S412:
    VU0N_COV(0xb10u);
    // 0xb10  NOP | NOP
    o = Out{};
    goto S419;
S413:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    if (++loops > kLoopLimit) return false;
    goto S229;
S414:
    VU0N_COV(0xa98u);
    // 0xa98  MULAx.z ACC, vf15, vf16x | FMAND vi9, vi7
    o = Out{};
    c.execUpper(0x005079BCu);
    c.execLower(0x34093800u, M, 4096u, gs_, mem_, 0x005079BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S420;
S415:
    VU0N_COV(0xa08u);
    // 0xa08  MADDAy.z ACC, vf21, vf16y | NOP
    o = Out{};
    c.execUpper(0x0050A8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S421;
S416:
    VU0N_COV(0x160u);
    // 0x160  NOP | LQ.xyzw vf22, 0(vi0)
    o = Out{};
    c.execLower(0x01F60000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S422;
S417:
    VU0N_COV(0x290u);
    // 0x290  MADDx.xyzw vf17, vf15, vf15x | NOP
    o = Out{};
    c.execUpper(0x01EF7C48u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S423;
S418:
    VU0N_COV(0x448u);
    // 0x448  ADDx.y vf13, vf8, vf11x | MOVE.z vf15, vf12
    o = Out{};
    c.execUpper(0x008B4340u);
    c.execLower(0x804F633Cu, M, 4096u, gs_, mem_, 0x008B4340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S424;
S419:
    VU0N_COV(0xb18u);
    // 0xb18  NOP | NOP
    o = Out{};
    goto S425;
S420:
    VU0N_COV(0xaa0u);
    // 0xaa0  MADDAy.z ACC, vf21, vf16y | NOP
    o = Out{};
    c.execUpper(0x0050A8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S426;
S421:
    VU0N_COV(0xa10u);
    // 0xa10  MSUBw.z vf16, vf22, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0040B40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S427;
S422:
    VU0N_COV(0x168u);
    // 0x168  NOP | NOP
    o = Out{};
    goto S428;
S423:
    VU0N_COV(0x298u);
    // 0x298  MULAy.xyzw ACC, vf13, vf13y | NOP
    o = Out{};
    c.execUpper(0x01ED69BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S429;
S424:
    VU0N_COV(0x450u);
    // 0x450  ADDx.z vf13, vf8, vf12x | MR32.x vf14, vf10
    o = Out{};
    c.execUpper(0x004C4340u);
    c.execLower(0x810E533Du, M, 4096u, gs_, mem_, 0x004C4340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S430;
S425:
    VU0N_COV(0xb20u);
    // 0xb20  NOP | NOP
    o = Out{};
    commitF(0);
    goto S431;
S426:
    VU0N_COV(0xaa8u);
    // 0xaa8  MSUBw.z vf16, vf22, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0040B40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S432;
S427:
    VU0N_COV(0xa18u);
    // 0xa18  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S433;
    case 0x18u: goto S434;
    case 0x2e0u: goto S435;
    case 0x330u: goto S436;
    case 0x380u: goto S437;
    case 0x620u: goto S438;
    case 0x698u: goto S439;
    case 0x710u: goto S440;
    case 0x7a8u: goto S441;
    case 0x820u: goto S442;
    case 0x8a0u: goto S443;
    case 0xc08u: goto S444;
    case 0xc58u: goto S445;
    default: return false; // a jump the translation doesn't know
    }
S428:
    VU0N_COV(0x170u);
    // 0x170  NOP | NOP
    o = Out{};
    commitF(0);
    goto S446;
S429:
    VU0N_COV(0x2a0u);
    // 0x2a0  MADDAy.xyzw ACC, vf14, vf14y | NOP
    o = Out{};
    c.execUpper(0x01EE70BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S447;
S430:
    VU0N_COV(0x458u);
    // 0x458  ADDz.x vf15, vf8, vf10z | MOVE.y vf14, vf11
    o = Out{};
    c.execUpper(0x010A43C2u);
    c.execLower(0x808E5B3Cu, M, 4096u, gs_, mem_, 0x010A43C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S448;
S431:
    VU0N_COV(0xb28u);
    // 0xb28  MULAx.z ACC, vf15, vf16x | FMAND vi9, vi7
    o = Out{};
    c.execUpper(0x005079BCu);
    c.execLower(0x34093800u, M, 4096u, gs_, mem_, 0x005079BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S449;
S432:
    VU0N_COV(0xab0u);
    // 0xab0  NOP | NOP
    o = Out{};
    commitF(2);
    switch (jt) {
    case 0x0u: goto S433;
    case 0x18u: goto S434;
    case 0x2e0u: goto S435;
    case 0x330u: goto S436;
    case 0x380u: goto S437;
    case 0x620u: goto S438;
    case 0x698u: goto S439;
    case 0x710u: goto S440;
    case 0x7a8u: goto S441;
    case 0x820u: goto S442;
    case 0x8a0u: goto S443;
    case 0xc08u: goto S444;
    case 0xc58u: goto S445;
    default: return false; // a jump the translation doesn't know
    }
S433:
    VU0N_COV(0x0u);
    // 0x000  NOP | SQ.xyzw vf3, 0(vi0)
    o = Out{};
    c.execLower(0x03E01800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S450;
S434:
    VU0N_COV(0x18u);
    // 0x018  NOP | IADDIU vi12, vi0, 0x1
    bkn = S.vi[12];
    o = Out{};
    c.execLower(0x100C0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S451;
S435:
    VU0N_COV(0x2e0u);
    // 0x2e0  NOP | IBEQ vi9, vi3, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)S.vi[3] == (int16_t)S.vi[9];
    commitF(1);
    goto S452;
S436:
    VU0N_COV(0x330u);
    // 0x330  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S453;
S437:
    VU0N_COV(0x380u);
    // 0x380  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S454;
S438:
    VU0N_COV(0x620u);
    // 0x620  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S455;
S439:
    VU0N_COV(0x698u);
    // 0x698  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S456;
S440:
    VU0N_COV(0x710u);
    // 0x710  NOP | FMAND vi9, vi5
    o = Out{};
    c.execLower(0x34092800u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S457;
S441:
    VU0N_COV(0x7a8u);
    // 0x7a8  NOP | IBNE vi9, vi0, 0x810
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S458;
S442:
    VU0N_COV(0x820u);
    // 0x820  NOP | IBNE vi9, vi0, 0x890
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S459;
S443:
    VU0N_COV(0x8a0u);
    // 0x8a0  NOP | IBNE vi9, vi0, 0x910
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(1);
    goto S460;
S444:
    VU0N_COV(0xc08u);
    // 0xc08  SUB.xyzw vf8, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x01E0022Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
    goto S461;
S445:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    goto S462;
S446:
    VU0N_COV(0x178u);
    // 0x178  NOP | FMAND vi9, vi3
    o = Out{};
    c.execLower(0x34091800u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S463;
S447:
    VU0N_COV(0x2a8u);
    // 0x2a8  MADDy.xyzw vf18, vf15, vf15y | NOP
    o = Out{};
    c.execUpper(0x01EF7C89u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S464;
S448:
    VU0N_COV(0x460u);
    // 0x460  NOP | MR32.y vf15, vf11
    o = Out{};
    c.execLower(0x808F5B3Du, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    goto S465;
S449:
    VU0N_COV(0xb30u);
    // 0xb30  MADDAy.z ACC, vf21, vf16y | NOP
    o = Out{};
    c.execUpper(0x0050A8BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S466;
S450:
    VU0N_COV(0x8u);
    // 0x008  NOP | BAL vi10, 0xc08
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[10] = 3;
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S2;
S451:
    VU0N_COV(0x20u);
    // 0x020  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S296;
S452:
    VU0N_COV(0x2e8u);
    // 0x2e8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S59;
    goto S297;
S453:
    VU0N_COV(0x338u);
    // 0x338  NOP | IBNE vi9, vi0, 0x370
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S298;
S454:
    VU0N_COV(0x388u);
    // 0x388  NOP | IBNE vi9, vi0, 0x3c0
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S299;
S455:
    VU0N_COV(0x628u);
    // 0x628  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S300;
S456:
    VU0N_COV(0x6a0u);
    // 0x6a0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S301;
S457:
    VU0N_COV(0x718u);
    // 0x718  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S302;
S458:
    VU0N_COV(0x7b0u);
    // 0x7b0  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S124;
    goto S303;
S459:
    VU0N_COV(0x828u);
    // 0x828  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S127;
    goto S304;
S460:
    VU0N_COV(0x8a8u);
    // 0x8a8  NOP | NOP
    o = Out{};
    commitF(0);
    if (++loops > kLoopLimit) return false;
    if (tk) goto S130;
    goto S305;
S461:
    VU0N_COV(0xc10u);
    // 0xc10  NOP | IADDIU vi3, vi0, 0x80
    bkn = S.vi[3];
    o = Out{};
    c.execLower(0x10030080u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(1);
    if (++loops > kLoopLimit) return false;
    goto S5;
S462:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(0);
    if (++loops > kLoopLimit) return false;
    goto S306;
S463:
    VU0N_COV(0x180u);
    // 0x180  SUBx.y vf24, vf23, vf16x | NOP
    o = Out{};
    c.execUpper(0x0090BE04u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S467;
S464:
    VU0N_COV(0x2b0u);
    // 0x2b0  SUB.xyzw vf21, vf8, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2456Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S468;
S465:
    VU0N_COV(0x468u);
    commitF(1);
    // 0x468  MULAx.xyzw ACC, vf13, vf13x | NOP
    o = Out{};
    c.execUpper(0x01ED69BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S469;
S466:
    VU0N_COV(0xb38u);
    // 0xb38  MSUBw.z vf16, vf22, vf0w | JR vi11
    o = Out{};
    c.execUpper(0x0040B40Fu);
    jt = ((uint32_t)(uint16_t)S.vi[11] * 8u) & 0xFFFu;
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S470;
S467:
    VU0N_COV(0x188u);
    // 0x188  NOP | IBNE vi9, vi0, 0x1d8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S471;
S468:
    VU0N_COV(0x2b8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x2b8  MULAx.xyzw ACC, vf13, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F569BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S472;
S469:
    VU0N_COV(0x470u);
    // 0x470  MADDAx.xyzw ACC, vf14, vf14x | NOP
    o = Out{};
    c.execUpper(0x01EE70BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S473;
S470:
    VU0N_COV(0xb40u);
    // 0xb40  NOP | NOP
    o = Out{};
    commitF(2);
    if (++loops > kLoopLimit) return false;
    switch (jt) {
    case 0x0u: goto S433;
    case 0x18u: goto S434;
    case 0x2e0u: goto S435;
    case 0x330u: goto S436;
    case 0x380u: goto S437;
    case 0x620u: goto S438;
    case 0x698u: goto S439;
    case 0x710u: goto S440;
    case 0x7a8u: goto S441;
    case 0x820u: goto S442;
    case 0x8a0u: goto S443;
    case 0xc08u: goto S444;
    case 0xc58u: goto S445;
    default: return false; // a jump the translation doesn't know
    }
S471:
    VU0N_COV(0x190u);
    // 0x190  NOP | NOP
    o = Out{};
    if (tk) goto S474;
    goto S475;
S472:
    VU0N_COV(0x2c0u);
    // 0x2c0  MADDAy.xyzw ACC, vf14, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F570BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S476;
S473:
    VU0N_COV(0x478u);
    // 0x478  MADDx.xyzw vf17, vf15, vf15x | NOP
    o = Out{};
    c.execUpper(0x01EF7C48u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S477;
S474:
    VU0N_COV(0x1d8u);
    // 0x1d8  ADDx.xyzw vf4, vf2, vf0x | IADDIU vi1, vi0, 0x1
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01100u);
    c.execLower(0x10010001u, M, 4096u, gs_, mem_, 0x01E01100u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S478;
S475:
    VU0N_COV(0x198u);
    // 0x198  NOP | NOP
    o = Out{};
    commitF(0);
    goto S479;
S476:
    VU0N_COV(0x2c8u);
    // 0x2c8  MADDz.xyzw vf20, vf15, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F57D0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S480;
S477:
    VU0N_COV(0x480u);
    // 0x480  MULAy.xyzw ACC, vf13, vf13y | NOP
    o = Out{};
    c.execUpper(0x01ED69BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S481;
S478:
    VU0N_COV(0x1e0u);
    // 0x1e0  NOP | SQ.xyzw vf22, 1(vi0)
    o = Out{};
    c.execLower(0x03E0B001u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S482;
S479:
    VU0N_COV(0x1a0u);
    // 0x1a0  NOP | FMAND vi9, vi4
    o = Out{};
    c.execLower(0x34092000u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S483;
S480:
    VU0N_COV(0x2d0u);
    // 0x2d0  NOP | BAL vi11, 0xab8
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 92;
    commitF(2);
    goto S484;
S481:
    VU0N_COV(0x488u);
    // 0x488  MADDAy.xyzw ACC, vf14, vf14y | NOP
    o = Out{};
    c.execUpper(0x01EE70BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S485;
S482:
    VU0N_COV(0x1e8u);
    // 0x1e8  SUB.x vf16, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x0100042Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S486;
S483:
    VU0N_COV(0x1a8u);
    // 0x1a8  NOP | IBNE vi9, vi0, 0x1c8
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
    goto S487;
S484:
    VU0N_COV(0x2d8u);
    // 0x2d8  NOP | NOP
    o = Out{};
    commitF(1);
    goto S488;
S485:
    VU0N_COV(0x490u);
    // 0x490  MADDy.xyzw vf18, vf15, vf15y | NOP
    o = Out{};
    c.execUpper(0x01EF7C89u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S489;
S486:
    VU0N_COV(0x1f0u);
    // 0x1f0  NOP | B 0x210
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    commitF(1);
    goto S490;
S487:
    VU0N_COV(0x1b0u);
    // 0x1b0  NOP | NOP
    o = Out{};
    if (tk) goto S491;
    goto S492;
S488:
    VU0N_COV(0xab8u);
    commitF(0);
    // 0xab8  ADDx.z vf13, vf8, vf20x | MOVE.xy vf14, vf18
    o = Out{};
    c.execUpper(0x00544340u);
    c.execLower(0x818E933Cu, M, 4096u, gs_, mem_, 0x00544340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S185;
S489:
    VU0N_COV(0x498u);
    // 0x498  MULAz.xyzw ACC, vf13, vf13z | NOP
    o = Out{};
    c.execUpper(0x01ED69BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S493;
S490:
    VU0N_COV(0x1f8u);
    // 0x1f8  NOP | NOP
    o = Out{};
    goto S494;
S491:
    VU0N_COV(0x1c8u);
    // 0x1c8  NOP | B 0x210
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S495;
S492:
    VU0N_COV(0x1b8u);
    // 0x1b8  NOP | B 0x200
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S496;
S493:
    VU0N_COV(0x4a0u);
    // 0x4a0  MADDAz.xyzw ACC, vf14, vf14z | NOP
    o = Out{};
    c.execUpper(0x01EE70BEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S497;
S494:
    VU0N_COV(0x210u);
    // 0x210  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S498;
S495:
    VU0N_COV(0x1d0u);
    // 0x1d0  ADDw.x vf16, vf8, vf0w | NOP
    o = Out{};
    c.execUpper(0x01004403u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S499;
S496:
    VU0N_COV(0x1c0u);
    // 0x1c0  NOP | NOP
    o = Out{};
    goto S500;
S497:
    VU0N_COV(0x4a8u);
    // 0x4a8  MADDz.xyzw vf19, vf15, vf15z | NOP
    o = Out{};
    c.execUpper(0x01EF7CCAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S501;
S498:
    VU0N_COV(0x218u);
    // 0x218  MADDx.xyzw vf1, vf10, vf16x | NOP
    o = Out{};
    c.execUpper(0x01F05048u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S502;
S499:
    VU0N_COV(0x210u);
    // 0x210  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S503;
S500:
    VU0N_COV(0x200u);
    // 0x200  NOP | SQ.xyzw vf22, 2(vi0)
    o = Out{};
    c.execLower(0x03E0B002u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S504;
S501:
    VU0N_COV(0x4b0u);
    // 0x4b0  SUB.xyzw vf21, vf8, vf2 | NOP
    o = Out{};
    c.execUpper(0x01E2456Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
    goto S505;
S502:
    VU0N_COV(0x220u);
    // 0x220  NOP | SQ.xyzw vf16, 4(vi0)
    o = Out{};
    c.execLower(0x03E08004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S506;
S503:
    VU0N_COV(0x218u);
    commitF(1);
    // 0x218  MADDx.xyzw vf1, vf10, vf16x | NOP
    o = Out{};
    c.execUpper(0x01F05048u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
    goto S507;
S504:
    VU0N_COV(0x208u);
    // 0x208  ADDx.xyzw vf5, vf2, vf0x | IADDIU vi1, vi0, 0x2
    bkn = S.vi[1];
    o = Out{};
    c.execUpper(0x01E01140u);
    c.execLower(0x10010002u, M, 4096u, gs_, mem_, 0x01E01140u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S508;
S505:
    VU0N_COV(0x4b8u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x4b8  MULAx.xyzw ACC, vf13, vf21x | NOP
    o = Out{};
    c.execUpper(0x01F569BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S509;
S506:
    VU0N_COV(0x228u);
    // 0x228  NOP | NOP
    o = Out{};
    commitF(1);
    goto S510;
S507:
    VU0N_COV(0x220u);
    // 0x220  NOP | SQ.xyzw vf16, 4(vi0)
    o = Out{};
    c.execLower(0x03E08004u, M, 4096u, gs_, mem_, 0x000002FFu);
    goto S511;
S508:
    VU0N_COV(0x210u);
    // 0x210  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S512;
S509:
    VU0N_COV(0x4c0u);
    // 0x4c0  MADDAy.xyzw ACC, vf14, vf21y | NOP
    o = Out{};
    c.execUpper(0x01F570BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S513;
S510:
    VU0N_COV(0x230u);
    // 0x230  NOP | NOP
    o = Out{};
    commitF(0);
    goto S514;
S511:
    VU0N_COV(0x228u);
    // 0x228  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S510;
S512:
    VU0N_COV(0x218u);
    // 0x218  MADDx.xyzw vf1, vf10, vf16x | NOP
    o = Out{};
    c.execUpper(0x01F05048u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S515;
S513:
    VU0N_COV(0x4c8u);
    // 0x4c8  MADDz.xyzw vf20, vf15, vf21z | NOP
    o = Out{};
    c.execUpper(0x01F57D0Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S516;
S514:
    VU0N_COV(0x238u);
    // 0x238  NOP | NOP
    o = Out{};
    goto S517;
S515:
    VU0N_COV(0x220u);
    // 0x220  NOP | SQ.xyzw vf16, 4(vi0)
    o = Out{};
    c.execLower(0x03E08004u, M, 4096u, gs_, mem_, 0x000002FFu);
    commitF(2);
    if (++loops > kLoopLimit) return false;
    goto S506;
S516:
    VU0N_COV(0x4d0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0x4d0  ADDx.x vf13, vf8, vf20x | MOVE.yz vf14, vf18
    o = Out{};
    c.execUpper(0x01144340u);
    c.execLower(0x80CE933Cu, M, 4096u, gs_, mem_, 0x01144340u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S518;
S517:
    VU0N_COV(0x240u);
    // 0x240  NOP | NOP
    o = Out{};
    goto S519;
S518:
    VU0N_COV(0x4d8u);
    // 0x4d8  ADDy.x vf14, vf8, vf20y | MOVE.yz vf15, vf19
    o = Out{};
    c.execUpper(0x01144381u);
    c.execLower(0x80CF9B3Cu, M, 4096u, gs_, mem_, 0x01144381u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    goto S520;
S519:
    VU0N_COV(0x248u);
    // 0x248  NOP | NOP
    o = Out{};
    S.pc = 0x250u; return true;
S520:
    VU0N_COV(0x4e0u);
    // 0x4e0  ADDz.x vf15, vf8, vf20z | MOVE.yz vf13, vf17
    o = Out{};
    c.execUpper(0x011443C2u);
    c.execLower(0x80CD8B3Cu, M, 4096u, gs_, mem_, 0x011443C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S521:
    VU0N_COV(0x4e8u);
    // 0x4e8  ADDx.y vf21, vf8, vf20x | MOVE.xz vf22, vf18
    o = Out{};
    c.execUpper(0x00944540u);
    c.execLower(0x8156933Cu, M, 4096u, gs_, mem_, 0x00944540u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S522:
    VU0N_COV(0x4f0u);
    // 0x4f0  ADDy.y vf22, vf8, vf20y | MOVE.xz vf24, vf19
    o = Out{};
    c.execUpper(0x00944581u);
    c.execLower(0x81589B3Cu, M, 4096u, gs_, mem_, 0x00944581u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S523:
    VU0N_COV(0x4f8u);
    // 0x4f8  ADDz.y vf24, vf8, vf20z | MOVE.xz vf21, vf17
    o = Out{};
    c.execUpper(0x00944602u);
    c.execLower(0x81558B3Cu, M, 4096u, gs_, mem_, 0x00944602u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S524:
    VU0N_COV(0x500u);
    // 0x500  OPMULA.xyz ACC, vf13, vf14 | NOP
    o = Out{};
    c.execUpper(0x01CE6AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S525:
    VU0N_COV(0x508u);
    // 0x508  OPMSUB.xyz vf28, vf14, vf13 | NOP
    o = Out{};
    c.execUpper(0x01CD772Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S526:
    VU0N_COV(0x510u);
    // 0x510  ADDx.z vf25, vf8, vf20x | MOVE.xy vf26, vf18
    o = Out{};
    c.execUpper(0x00544640u);
    c.execLower(0x819A933Cu, M, 4096u, gs_, mem_, 0x00544640u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S527:
    VU0N_COV(0x518u);
    // 0x518  OPMULA.xyz ACC, vf21, vf22 | NOP
    o = Out{};
    c.execUpper(0x01D6AAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S528:
    VU0N_COV(0x520u);
    // 0x520  OPMSUB.xyz vf29, vf22, vf21 | NOP
    o = Out{};
    c.execUpper(0x01D5B76Eu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S529:
    VU0N_COV(0x528u);
    // 0x528  MUL.xyzw vf28, vf28, vf15 | NOP
    o = Out{};
    c.execUpper(0x01EFE72Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S530:
    VU0N_COV(0x530u);
    // 0x530  ADDy.z vf26, vf8, vf20y | MOVE.xy vf27, vf19
    o = Out{};
    c.execUpper(0x00544681u);
    c.execLower(0x819B9B3Cu, M, 4096u, gs_, mem_, 0x00544681u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S531:
    VU0N_COV(0x538u);
    // 0x538  ADDz.z vf27, vf8, vf20z | MOVE.xy vf25, vf17
    o = Out{};
    c.execUpper(0x005446C2u);
    c.execLower(0x81998B3Cu, M, 4096u, gs_, mem_, 0x005446C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S532:
    VU0N_COV(0x540u);
    // 0x540  MUL.xyzw vf29, vf29, vf24 | NOP
    o = Out{};
    c.execUpper(0x01F8EF6Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S533:
    VU0N_COV(0x548u);
    // 0x548  OPMULA.xyz ACC, vf17, vf18 | NOP
    o = Out{};
    c.execUpper(0x01D28AFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S534:
    VU0N_COV(0x550u);
    // 0x550  OPMSUB.xyz vf23, vf18, vf17 | NOP
    o = Out{};
    c.execUpper(0x01D195EEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S535:
    VU0N_COV(0x558u);
    // 0x558  OPMULA.xyz ACC, vf25, vf26 | NOP
    o = Out{};
    c.execUpper(0x01DACAFEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S536:
    VU0N_COV(0x560u);
    // 0x560  OPMSUB.xyz vf30, vf26, vf25 | NOP
    o = Out{};
    c.execUpper(0x01D9D7AEu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S537:
    VU0N_COV(0x568u);
    // 0x568  ADDy.x vf3, vf28, vf28y | NOP
    o = Out{};
    c.execUpper(0x011CE0C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S538:
    VU0N_COV(0x570u);
    // 0x570  ADDx.y vf3, vf29, vf29x | NOP
    o = Out{};
    c.execUpper(0x009DE8C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S539:
    VU0N_COV(0x578u);
    // 0x578  MUL.xyzw vf13, vf23, vf19 | NOP
    o = Out{};
    c.execUpper(0x01F3BB6Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S540:
    VU0N_COV(0x580u);
    // 0x580  MUL.xyzw vf30, vf30, vf27 | NOP
    o = Out{};
    c.execUpper(0x01FBF7AAu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S541:
    VU0N_COV(0x588u);
    commitF(2);
    commitF(1);
    // 0x588  ADDy.x vf13, vf13, vf13y | NOP
    o = Out{};
    c.execUpper(0x010D6B41u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(1);
S542:
    VU0N_COV(0x590u);
    // 0x590  ADDz.x vf3, vf3, vf28z | NOP
    o = Out{};
    c.execUpper(0x011C18C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S543:
    VU0N_COV(0x598u);
    // 0x598  ADDx.z vf3, vf30, vf30x | NOP
    o = Out{};
    c.execUpper(0x005EF0C0u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S544:
    VU0N_COV(0x5a0u);
    commitF(2);
    // 0x5a0  ADDz.x vf13, vf13, vf13z | NOP
    o = Out{};
    c.execUpper(0x010D6B42u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
S545:
    VU0N_COV(0x5a8u);
    // 0x5a8  ADDz.y vf3, vf3, vf29z | NOP
    o = Out{};
    c.execUpper(0x009D18C2u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(2);
S546:
    VU0N_COV(0x5b0u);
    commitF(1);
    // 0x5b0  NOP | DIV Q, vf0w, vf13x
    o = Out{};
    c.execLower(0x806D03BCu, M, 4096u, gs_, mem_, 0x000002FFu);
    qn = o.qValue; qdi = o.qStatusDi;
    commitF(0);
S547:
    VU0N_COV(0x5b8u);
    // 0x5b8  ADDy.z vf3, vf3, vf30y | NOP
    o = Out{};
    c.execUpper(0x005E18C1u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S548:
    VU0N_COV(0x5c0u);
    commitF(0);
    commitQ();
    // 0x5c0  NOP | WAITQ
    o = Out{};
    c.execLower(0x800003BFu, M, 4096u, gs_, mem_, 0x000002FFu);
S549:
    VU0N_COV(0x5c8u);
    // 0x5c8  MULq.xyz vf7, vf3, vf0 | NOP
    o = Out{};
    c.execUpper(0x01C019DCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S550:
    VU0N_COV(0x5d0u);
    // 0x5d0  NOP | NOP
    o = Out{};
S551:
    VU0N_COV(0x5d8u);
    // 0x5d8  NOP | NOP
    o = Out{};
S552:
    VU0N_COV(0x5e0u);
    // 0x5e0  NOP | NOP
    o = Out{};
    commitF(0);
S553:
    VU0N_COV(0x5e8u);
    // 0x5e8  NOP | FMAND vi9, vi8
    o = Out{};
    c.execLower(0x34094000u, M, 4096u, gs_, mem_, 0x000002FFu);
S554:
    VU0N_COV(0x5f0u);
    // 0x5f0  NOP | IBNE vi9, vi0, 0x610
    o = Out{};
    c.execUpper(0x000002FFu);
    tk = (int16_t)0 != (int16_t)S.vi[9];
S555:
    VU0N_COV(0x5f8u);
    // 0x5f8  NOP | NOP
    o = Out{};
    if (tk) goto S556;
    goto S557;
S556:
    VU0N_COV(0x610u);
    // 0x610  NOP | BAL vi11, 0xb48
    o = Out{};
    c.execUpper(0x000002FFu);
    S.vi[11] = 196;
    goto S558;
S557:
    VU0N_COV(0x600u);
    // 0x600  NOP | B 0x940
    o = Out{};
    c.execUpper(0x000002FFu);
    /* B */
    goto S559;
S558:
    VU0N_COV(0x618u);
    // 0x618  NOP | NOP
    o = Out{};
    if (++loops > kLoopLimit) return false;
    goto S112;
S559:
    VU0N_COV(0x608u);
    // 0x608  NOP | IADDIU vi2, vi0, 0x1
    bkn = S.vi[2];
    o = Out{};
    c.execLower(0x10020001u, M, 4096u, gs_, mem_, 0x000002FFu);
S560:
    VU0N_COV(0x940u);
    // 0x940  ADDAx.xyzw ACC, vf2, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0103Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S561:
    VU0N_COV(0x948u);
    // 0x948  MADDAx.xyzw ACC, vf10, vf7x | NOP
    o = Out{};
    c.execUpper(0x01E750BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S562:
    VU0N_COV(0x950u);
    // 0x950  MADDAy.xyzw ACC, vf11, vf7y | NOP
    o = Out{};
    c.execUpper(0x01E758BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    if (++loops > kLoopLimit) return false;
    goto S229;
}

static bool vu0_B_c58(Core &c, bool hwVf0)
{
    PROGRAM_LOCALS
S0:
    VU0N_COV(0xc58u);
    // 0xc58  NOP | LQ.xyzw vf7, 0(vi0)
    o = Out{};
    c.execLower(0x01E70000u, M, 4096u, gs_, mem_, 0x000002FFu);
S1:
    VU0N_COV(0xc60u);
    // 0xc60  NOP | LQ.xyzw vf10, 1(vi0)
    o = Out{};
    c.execLower(0x01EA0001u, M, 4096u, gs_, mem_, 0x000002FFu);
S2:
    VU0N_COV(0xc68u);
    // 0xc68  NOP | LQ.xyzw vf11, 2(vi0)
    o = Out{};
    c.execLower(0x01EB0002u, M, 4096u, gs_, mem_, 0x000002FFu);
S3:
    VU0N_COV(0xc70u);
    // 0xc70  NOP | LQ.xyzw vf14, 3(vi0)
    o = Out{};
    c.execLower(0x01EE0003u, M, 4096u, gs_, mem_, 0x000002FFu);
S4:
    VU0N_COV(0xc78u);
    // 0xc78  NOP | LQ.xyzw vf15, 4(vi0)
    o = Out{};
    c.execLower(0x01EF0004u, M, 4096u, gs_, mem_, 0x000002FFu);
S5:
    VU0N_COV(0xc80u);
    // 0xc80  SUB.xyzw vf10, vf10, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E752ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S6:
    VU0N_COV(0xc88u);
    // 0xc88  SUB.xyzw vf11, vf11, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E75AECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S7:
    VU0N_COV(0xc90u);
    // 0xc90  SUB.xyzw vf14, vf14, vf7 | NOP
    o = Out{};
    c.execUpper(0x01E773ACu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S8:
    VU0N_COV(0xc98u);
    // 0xc98  SUB.w vf15, vf0, vf0 | NOP
    o = Out{};
    c.execUpper(0x002003ECu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S9:
    VU0N_COV(0xca0u);
    // 0xca0  ADDAx.xyzw ACC, vf7, vf0x | NOP
    o = Out{};
    c.execUpper(0x01E0383Cu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S10:
    VU0N_COV(0xca8u);
    // 0xca8  MADDAx.xyzw ACC, vf10, vf15x | NOP
    o = Out{};
    c.execUpper(0x01EF50BCu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S11:
    VU0N_COV(0xcb0u);
    // 0xcb0  MADDAy.xyzw ACC, vf11, vf15y | NOP
    o = Out{};
    c.execUpper(0x01EF58BDu);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S12:
    VU0N_COV(0xcb8u);
    // 0xcb8  MADDz.xyzw vf12, vf14, vf15z | NOP
    o = Out{};
    c.execUpper(0x01EF730Au);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
    commitF(3);
S13:
    VU0N_COV(0xcc0u);
    commitF(2);
    commitF(1);
    commitF(0);
    // 0xcc0  ADD.xyzw vf13, vf1, vf12 | NOP
    o = Out{};
    c.execUpper(0x01EC0B68u);
    fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};
S14:
    VU0N_COV(0xcc8u);
    // 0xcc8  NOP | NOP
    o = Out{};
S15:
    VU0N_COV(0xcd0u);
    // 0xcd0  NOP | NOP
    o = Out{};
S16:
    VU0N_COV(0xcd8u);
    // 0xcd8  NOP | NOP
    o = Out{};
    commitF(0);
S17:
    VU0N_COV(0xce0u);
    // 0xce0  NOP | NOP
    o = Out{};
S18:
    VU0N_COV(0xce8u);
    // 0xce8  NOP | NOP
    o = Out{};
    S.pc = 0xcf0u; return true;
}

static const Program kPrograms_B[] = {
    {0xc08u, vu0_B_c08},
    {0x000u, vu0_B_000},
    {0xc58u, vu0_B_c58},
};

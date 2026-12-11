#!/usr/bin/env python3
# vu0_translate.py (sho patch 4839): translates the game's VU0 microprograms into C++.
#
# Every VU0 program the game starts (VCALLMS) runs from a cleared pipeline, and the VU's timing never depends on
# the data, only on the path through the program. So the timing is worked out here, ahead of time, the way the
# game's VU interpreter (ps2_vu1_core.cpp) works it out while it runs: stalls on registers that aren't ready, the
# 4-cycle MAC/status/clip flags, the 7/13-cycle Q, the branch that reads a VI the pair before it changed, delay
# slots, the E bit. Each pair becomes straight C++ (the instruction bodies are the interpreter's own, from
# vu0_native_core.h), and whenever a flag or Q lands is written in the code where it lands. A program point
# reached with different timing gets its own copy. Jumps through a register (JR/JALR) go to the places the game
# jumps to; anywhere else hands the program back to the interpreter.
import struct, sys, json

def u32(b, a): return struct.unpack_from('<I', b, a)[0]
DEST = lambda i: (i >> 21) & 0xF
FT = lambda i: (i >> 16) & 0x1F
FS = lambda i: (i >> 11) & 0x1F
FD = lambda i: (i >> 6) & 0x1F
VIT = lambda i: (i >> 16) & 0xF
VIS = lambda i: (i >> 11) & 0xF
VID = lambda i: (i >> 6) & 0xF
def lane(c): return 1 << (3 - c)
def IMM11(i):
    v = i & 0x7FF
    return v - 0x800 if v & 0x400 else v

class Usage:
    def __init__(s):
        s.vfRead = {}      # reg -> lanes
        s.vfWrite = (0, 0)
        s.viRead = 0; s.viWrite = 0
        s.accRead = 0; s.accWrite = 0
        s.latency = 0; s.vfLatency = 0; s.viLatency = 0
        s.pipe = None
        s.waitQ = False; s.waitP = False
        s.readsClip = False; s.writesClip = False
        s.delaysNextBranchRead = False
        s.reserved = False
    def read(s, reg, lanes):
        if lanes == 0: return
        s.vfRead[reg] = s.vfRead.get(reg, 0) | lanes
    def write(s, reg, lanes):
        if reg == 0 or lanes == 0: return
        r, l = s.vfWrite
        if r == 0: s.vfWrite = (reg, lanes)
        elif r == reg: s.vfWrite = (reg, l | lanes)

FMAC_LAT = 4
def upper_usage(u):
    s = Usage(); s.pipe = 'fmac'; s.latency = FMAC_LAT
    op = u & 0x3F; dest = DEST(u); fs = FS(u); ft = FT(u); fd = FD(u)
    s.flags = False
    if op <= 0x2F:
        s.read(fs, dest); s.write(fd, dest)
        if op <= 0x1B: s.read(ft, lane(op & 3))
        elif op >= 0x28: s.read(ft, 0xE if op == 0x2E else dest)
        if op in (8, 9, 10, 11, 12, 13, 14, 15, 0x21, 0x23, 0x25, 0x27, 0x29, 0x2D, 0x2E): s.accRead = dest
        # applyFmacDest (flags) for everything but MAX / MINI / MAXi / MINIi
        s.flags = dest != 0 and not (0x10 <= op <= 0x17 or op in (0x1D, 0x1F, 0x2B, 0x2F))
        s.writesVf0 = fd == 0 and dest != 0
        return s
    if op >= 0x3C:
        sp = (u & 3) | ((u >> 4) & 0x7C)
        writesAcc = sp <= 0x0F or 0x18 <= sp <= 0x1C or sp == 0x1E or 0x20 <= sp <= 0x2A or 0x2C <= sp <= 0x2E
        s.writesVf0 = False
        if writesAcc:
            s.read(fs, dest)
            if sp <= 0x1B: s.read(ft, lane(sp & 3))
            elif 0x28 <= sp <= 0x2E: s.read(ft, 0xE if sp == 0x2E else dest)
            s.accWrite = dest
            if 0x08 <= sp <= 0x0F or sp in (0x21, 0x23, 0x25, 0x27, 0x29, 0x2D): s.accRead = dest
            s.flags = dest != 0
        elif 0x10 <= sp <= 0x17 or sp == 0x1D:
            s.read(fs, dest); s.write(ft, dest); s.writesVf0 = ft == 0 and dest != 0
        elif sp == 0x1F:
            s.read(fs, 0xE); s.read(ft, 0x1); s.writesClip = True; s.clip = True
        elif sp not in (0x2F, 0x30):
            s.reserved = True
        return s
    s.reserved = True; s.writesVf0 = False
    return s

def lower_usage(l):
    s = Usage()
    s.kind = 'nop'
    if l == 0 or l == 0x8000033C: return s
    opHi = (l >> 25) & 0x7F
    vfT = FT(l); vfS = FS(l); viT = VIT(l); viS = VIS(l); viD = VID(l); dest = DEST(l)
    def rv(r):
        if r: s.viRead |= 1 << r
    def wv(r):
        if r: s.viWrite |= 1 << r
    s.kind = 'op'
    if opHi == 0x00: s.pipe = 'lsu'; s.latency = 4; rv(viS); s.write(vfT, dest); s.loadsVf = vfT; return s
    if opHi == 0x01: s.pipe = 'lsu'; s.latency = 1; rv(viT); s.read(vfS, dest); return s
    if opHi == 0x04: s.pipe = 'lsu'; s.latency = 4; rv(viS); wv(viT); return s
    if opHi == 0x05: s.pipe = 'lsu'; s.latency = 1; rv(viS); rv(viT); return s
    if opHi in (0x08, 0x09): s.pipe = 'ialu'; s.latency = 1; s.delaysNextBranchRead = True; rv(viS); wv(viT); return s
    if opHi in (0x10, 0x12, 0x13): s.pipe = 'ialu'; s.latency = 1; s.readsClip = True; wv(1); return s
    if opHi == 0x11: s.pipe = 'fmac'; s.latency = 4; s.writesClip = True; s.kind = 'fcset'; return s
    if opHi in (0x14, 0x16, 0x17): s.pipe = 'ialu'; s.latency = 1; wv(viT); return s
    if opHi == 0x15: s.pipe = 'fmac'; s.latency = 4; s.kind = 'fsset'; return s
    if opHi in (0x18, 0x1A, 0x1B): s.pipe = 'ialu'; s.latency = 1; rv(viS); wv(viT); return s
    if opHi == 0x1C: s.pipe = 'ialu'; s.latency = 1; s.readsClip = True; wv(viT); return s
    if opHi == 0x20: s.pipe = 'branch'; s.kind = 'B'; return s
    if opHi == 0x21: s.pipe = 'branch'; s.latency = 1; wv(viT); s.kind = 'BAL'; return s
    if opHi == 0x24: s.pipe = 'branch'; rv(viS); s.kind = 'JR'; return s
    if opHi == 0x25: s.pipe = 'branch'; s.latency = 1; rv(viS); wv(viT); s.kind = 'JALR'; return s
    if opHi in (0x28, 0x29): s.pipe = 'branch'; rv(viS); rv(viT); s.kind = 'IB'; return s
    if opHi in (0x2C, 0x2D, 0x2E, 0x2F): s.pipe = 'branch'; rv(viS); s.kind = 'IB'; return s
    if opHi != 0x40: s.reserved = True; return s
    d = l & 0x3F
    if d in (0x30, 0x31, 0x34, 0x35):
        s.pipe = 'ialu'; s.latency = 1; s.delaysNextBranchRead = True; rv(viS); rv(viT); wv(viD); return s
    if d == 0x32:
        s.pipe = 'ialu'; s.latency = 1; s.delaysNextBranchRead = True; rv(viS); wv(viT); return s
    if d < 0x3C: s.reserved = True; return s
    sp = (l & 3) | ((l >> 4) & 0x7C)
    if sp in (0x30, 0x31): s.pipe = 'fmac'; s.latency = 4; s.read(vfS, 0xF if sp == 0x31 else dest); s.write(vfT, dest); s.loadsVf = vfT
    elif sp in (0x34, 0x36): s.pipe = 'lsu'; s.latency = 4; s.viLatency = 1; s.delaysNextBranchRead = True; rv(viS); wv(viS); s.write(vfT, dest); s.loadsVf = vfT
    elif sp in (0x35, 0x37): s.pipe = 'lsu'; s.latency = 1; s.delaysNextBranchRead = True; rv(viT); wv(viT); s.read(vfS, dest)
    elif sp == 0x38: s.pipe = 'fdiv'; s.latency = 7; s.read(vfS, lane((l >> 21) & 3)); s.read(vfT, lane((l >> 23) & 3)); s.kind = 'div'
    elif sp == 0x39: s.pipe = 'fdiv'; s.latency = 7; s.read(vfT, lane((l >> 23) & 3)); s.kind = 'div'
    elif sp == 0x3A: s.pipe = 'fdiv'; s.latency = 13; s.read(vfS, lane((l >> 21) & 3)); s.read(vfT, lane((l >> 23) & 3)); s.kind = 'div'
    elif sp == 0x3B: s.pipe = 'fdiv'; s.waitQ = True
    elif sp == 0x3C: s.pipe = 'ialu'; s.latency = 1; s.delaysNextBranchRead = True; s.read(vfS, lane((l >> 21) & 3)); wv(viT)
    elif sp == 0x3D: s.pipe = 'fmac'; s.latency = 4; rv(viS); s.write(vfT, dest); s.loadsVf = vfT
    elif sp == 0x3E: s.pipe = 'lsu'; s.latency = 4; rv(viS); wv(viT)
    elif sp == 0x3F: s.pipe = 'lsu'; s.latency = 1; rv(viS); rv(viT)
    elif sp in (0x40, 0x41): s.pipe = 'fmac'; s.latency = 4; s.write(vfT, dest); s.loadsVf = vfT
    elif sp in (0x42, 0x43): s.pipe = 'ialu'; s.latency = 1; s.read(vfS, lane((l >> 21) & 3))
    elif sp in (0x68, 0x69): s.pipe = 'ialu'; s.latency = 1; wv(viT)
    else: s.reserved = True  # MFP / XGKICK / EFU: not on VU0
    return s

class Pair:
    pass

def decode(code, pc):
    p = Pair(); p.pc = pc
    p.lower = u32(code, pc); p.upper = u32(code, pc + 4)
    p.iBit = bool(p.upper & 0x80000000); p.eBit = bool(p.upper & 0x40000000)
    p.dBit = bool(p.upper & 0x10000000); p.tBit = bool(p.upper & 0x08000000)
    p.up = upper_usage(p.upper)
    p.lo = lower_usage(p.lower) if not p.iBit else lower_usage(0)
    p.shadow = 0; p.suppressed = 0
    uw = p.up.vfWrite[0]
    if uw and (p.lo.vfRead.get(uw, 0) or p.lo.vfWrite[0] == uw):
        p.shadow = uw
        if p.lo.vfWrite[0] == uw: p.suppressed = uw
    return p

# ---- the timing state at the start of a pair (all times relative to the earliest cycle it can issue)
# vf: frozenset((reg, comp, rel)), vi: frozenset((reg, rel)), acc: tuple(4), flags: tuple((rel, kind)) oldest
# first (kind F = MAC/status, C = clip), fdiv: rel or 0, br: None | (kind, target) for the pair after a branch's
# delay slot... we carry the branch as pending through the delay slot.
class St:
    __slots__ = ('pc', 'vf', 'vi', 'acc', 'flags', 'fdiv', 'br', 'ebit', 'bk')
    def key(s): return (s.pc, s.vf, s.vi, s.acc, s.flags, s.fdiv, s.br, s.ebit, s.bk)

def shift(st, n, commits):
    # time moves on n cycles: what's due by then lands (logged in order, for the code)
    def dec(x): return x - n
    vf = frozenset((r, c, t - n) for (r, c, t) in st.vf if t - n > 0)
    vi = frozenset((r, t - n) for (r, t) in st.vi if t - n > 0)
    acc = tuple(max(0, t - n) for t in st.acc)
    flags = []
    due = []
    for i, (t, k) in enumerate(st.flags):
        if t - n <= 0:
            due.append((t, i, k))
        else:
            flags.append((t - n, k))
    fdiv = st.fdiv - n if st.fdiv else 0
    # commits: flag entries by readiness (same readiness: oldest first); then Q (the interpreter commits Q after the
    # flag entries of the same cycle; they touch different status bits)
    events = []
    for (t, i, k) in due:
        younger = sum(1 for (t2, k2) in st.flags[i + 1:] if k2 == k)
        events.append((t, 0, i, k, younger))
    if st.fdiv and st.fdiv - n <= 0:
        events.append((st.fdiv, 1, 0, 'Q', 0))
        fdiv = 0
    events.sort()
    for e in events:
        commits.append((e[3], e[4]))
    ns = St(); ns.pc = st.pc; ns.vf = vf; ns.vi = vi; ns.acc = acc; ns.flags = tuple(flags); ns.fdiv = fdiv
    ns.br = st.br; ns.ebit = st.ebit; ns.bk = st.bk
    return ns

def ready_delay(st, p):
    d = 0
    vfr = {}
    for (r, c, t) in st.vf: vfr[(r, c)] = t
    vir = dict(st.vi)
    for u in (p.up, p.lo):
        for reg, lanes in u.vfRead.items():
            for c in range(4):
                if lanes & lane(c): d = max(d, vfr.get((reg, c), 0))
        for reg in range(1, 16):
            if u.viRead & (1 << reg): d = max(d, vir.get(reg, 0))
        for c in range(4):
            if u.accRead & lane(c): d = max(d, st.acc[c])
    if p.lo.pipe == 'fdiv' and st.fdiv: d = max(d, st.fdiv)
    if p.lo.waitQ and st.fdiv: d = max(d, st.fdiv)
    return d

class Gen:
    def __init__(self, name, code, entry, jr_targets, max_states=20000):
        self.name = name; self.code = code; self.entry = entry; self.jr = sorted(set(jr_targets))
        self.states = {}; self.order = []; self.out = []; self.max_states = max_states
        self.pairs = {}
    def pair(self, pc):
        if pc not in self.pairs: self.pairs[pc] = decode(self.code, pc)
        return self.pairs[pc]
    def sid(self, st):
        k = st.key()
        if k not in self.states:
            self.states[k] = len(self.states)
            self.order.append(st)
            if len(self.states) > self.max_states: raise SystemExit('%s: too many states' % self.name)
        return self.states[k]
    def run(self):
        st = St(); st.pc = self.entry; st.vf = frozenset(); st.vi = frozenset(); st.acc = (0, 0, 0, 0); st.flags = ()
        st.fdiv = 0; st.br = None; st.ebit = False; st.bk = None
        self.sid(st)
        i = 0
        self.code_for = {}
        while i < len(self.order):
            s = self.order[i]
            self.code_for[i] = self.step(s)
            i += 1
        return self
    def step(self, st):
        p = self.pair(st.pc)
        lines = []
        def L(x): lines.append(x)
        if p.iBit or p.dBit or p.tBit: raise SystemExit('%s: I/D/T bit at %#x' % (self.name, p.pc))
        if p.up.reserved or p.lo.reserved: raise SystemExit('%s: reserved at %#x' % (self.name, p.pc))
        d = ready_delay(st, p)
        commits = []
        st = shift(st, d, commits)  # stalled d cycles: what landed meanwhile
        for k, y in commits: L(commit_code(k, y))
        # ---- the pair
        lo = p.lo; up = p.up
        L('// %#05x  %s' % (p.pc, dis(p)))
        # the branch reads the VI that the pair before changed as it was before (the interpreter's branch backup)
        bk_used = st.bk is not None and lo.kind in ('IB', 'JR', 'JALR')
        writtenVi = 0
        for reg in range(1, 16):
            if lo.viWrite & (1 << reg): writtenVi = reg; break
        save_bk = writtenVi and lo.delaysNextBranchRead
        if save_bk:
            L('bkn = S.vi[%d];' % writtenVi)
        L('o = Out{};')
        if lo.kind in ('IB', 'JR', 'JALR', 'B', 'BAL'):
            if p.shadow: raise SystemExit('shadow with branch')
            L('c.execUpper(0x%08Xu);' % p.upper)
            if up.writesVf0: L('if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;')
            L(branch_code(p, st.bk if bk_used else None))
        elif p.shadow:
            r = p.shadow
            L('{ float o_[4], n_[4]; std::memcpy(o_, S.vf[%d], 16); c.execUpper(0x%08Xu); std::memcpy(n_, S.vf[%d], 16);' % (r, p.upper, r))
            L('  std::memcpy(S.vf[%d], o_, 16); c.execLower(0x%08Xu, M, 4096u, gs_, mem_, 0x%08Xu); std::memcpy(S.vf[%d], n_, 16); }' % (r, p.lower, p.upper, r))
        else:
            if (p.upper & 0x3F) != 0x3F or ((p.upper & 3) | ((p.upper >> 4) & 0x7C)) not in (0x2F, 0x30) or (p.upper & 0x3C) != 0x3C:
                if not is_upper_nop(p.upper): L('c.execUpper(0x%08Xu);' % p.upper)
            if up.writesVf0: L('if (hwVf0) S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f, S.vf[0][3] = 1.0f;')
            if lo.kind != 'nop': L('c.execLower(0x%08Xu, M, 4096u, gs_, mem_, 0x%08Xu);' % (p.lower, p.upper))
        # what the pair started that lands later
        flags = list(st.flags)
        if up.flags and lo.kind in ('fsset', 'fcset'): raise SystemExit('same-cycle flag set at %#x' % p.pc)
        if up.flags:
            L('fm[nf++ & 7u] = {o.mac, o.status, o.extraSticky};'); flags.append((FMAC_LAT, 'F'))
        if getattr(up, 'clip', False) or lo.kind == 'fcset':
            if getattr(up, 'clip', False) and lo.kind == 'fcset': raise SystemExit('clip+fcset at %#x' % p.pc)
            L('cl[nc++ & 7u] = o.workingClip;'); flags.append((FMAC_LAT, 'C'))
        if lo.kind == 'fsset': raise SystemExit('FSSET at %#x' % p.pc)
        fdiv = st.fdiv
        if lo.kind == 'div':
            L('qn = o.qValue; qdi = o.qStatusDi;'); fdiv = lo.latency
        # vf0 / vi0 stay constant
        writes0 = up.writesVf0 or getattr(lo, 'loadsVf', -1) == 0
        if writes0: L('S.vf[0][0] = S.vf[0][1] = S.vf[0][2] = 0.0f; S.vf[0][3] = 1.0f;')
        # register readiness
        vf = {(r, c): t for (r, c, t) in st.vf}
        if lo.vfWrite[0] and p.suppressed != lo.vfWrite[0]:
            lat = lo.vfLatency or lo.latency
            for c in range(4):
                if lo.vfWrite[1] & lane(c): vf[(lo.vfWrite[0], c)] = lat
        if up.vfWrite[0]:
            lat = up.vfLatency or up.latency
            for c in range(4):
                if up.vfWrite[1] & lane(c): vf[(up.vfWrite[0], c)] = lat
        vi = dict(st.vi)
        for reg in range(1, 16):
            if lo.viWrite & (1 << reg): vi[reg] = lo.viLatency or lo.latency
        acc = list(st.acc)
        for c in range(4):
            if up.accWrite & lane(c): acc[c] = 1
        # control flow
        ns = St(); ns.pc = None; ns.vf = frozenset((r, c, t) for (r, c), t in vf.items() if t > 0)
        ns.vi = frozenset((r, t) for r, t in vi.items() if t > 0); ns.acc = tuple(acc); ns.flags = tuple(flags)
        ns.fdiv = fdiv; ns.bk = writtenVi if save_bk else None
        ns.ebit = st.ebit
        nextpc = (p.pc + 8) & 0xFFF
        succ = []
        ended = False
        if st.br is not None:
            # this pair is a delay slot: the branch goes now
            if lo.kind in ('IB', 'JR', 'JALR', 'B', 'BAL'): raise SystemExit('branch in a delay slot at %#x' % p.pc)
            ns.br = None
            kind, target = st.br
            if kind == 'B': succ = [('', target)]
            elif kind == 'IB': succ = [('tk', target), ('', nextpc)]
            else: succ = [('jt', t) for t in self.jr] + [('jt?', None)]
        elif lo.kind in ('IB', 'B', 'BAL'):
            target = (p.pc + 8 + IMM11(p.lower) * 8) & 0xFFF
            ns.br = ('B' if lo.kind in ('B', 'BAL') else 'IB', target)
            succ = [('', nextpc)]
        elif lo.kind in ('JR', 'JALR'):
            ns.br = ('JR', None); succ = [('', nextpc)]
        else:
            ns.br = None; succ = [('', nextpc)]
        if st.ebit:
            ended = True
        elif p.eBit:
            ns.ebit = True
            if lo.kind in ('IB', 'JR', 'JALR', 'B', 'BAL') or st.br is not None: raise SystemExit('E bit with a branch at %#x' % p.pc)
        commits = []
        ns = shift(ns, 1, commits)  # advanceOneCycle: what's due next cycle lands before the next pair
        for k, y in commits: L(commit_code(k, y))
        if ended:
            # the program ends: everything in flight lands
            rest = []
            shift(ns, 1 << 20, rest)
            for k, y in rest: L(commit_code(k, y))
            L('S.pc = 0x%xu; return true;' % nextpc)
            return lines
        out = []
        for cond, tgt in succ:
            s2 = St(); s2.vf, s2.vi, s2.acc, s2.flags, s2.fdiv, s2.br, s2.ebit, s2.bk = ns.vf, ns.vi, ns.acc, ns.flags, ns.fdiv, ns.br, ns.ebit, ns.bk
            if tgt is None:
                out.append((cond, None, None)); continue
            s2.pc = tgt
            out.append((cond, tgt, self.sid(s2)))
        lines.append(('SUCC', out, p.pc))
        return lines

def is_upper_nop(u):
    return (u & 0x3C) == 0x3C and ((u & 3) | ((u >> 4) & 0x7C)) in (0x2F, 0x30) and (u & 0x3F) >= 0x3C

def commit_code(kind, younger):
    if kind == 'F':
        return 'commitF(%d);' % younger
    if kind == 'C':
        return 'commitC(%d);' % younger
    if kind == 'Q':
        return 'commitQ();'
    raise SystemExit('commit ' + kind)

def branch_code(p, bk):
    l = p.lower; lo = p.lo; opHi = (l >> 25) & 0x7F
    def rd(r):
        if r == 0: return '0'
        if bk == r: return 'bkn'
        return 'S.vi[%d]' % r
    if lo.kind == 'B': return '/* B */'
    if lo.kind == 'BAL':
        it = VIT(l)
        return ('S.vi[%d] = %d;' % (it, (p.pc + 16) // 8)) if it else '/* BAL */'
    if lo.kind in ('JR', 'JALR'):
        s = 'jt = ((uint32_t)(uint16_t)%s * 8u) & 0xFFFu;' % rd(VIS(l))
        if lo.kind == 'JALR' and VIT(l): s += ' S.vi[%d] = %d;' % (VIT(l), (p.pc + 16) // 8)
        return s
    a = '(int16_t)%s' % rd(VIS(l)); b = '(int16_t)%s' % rd(VIT(l))
    cond = {0x28: '%s == %s' % (a, b), 0x29: '%s != %s' % (a, b), 0x2C: '%s < 0' % a, 0x2D: '%s > 0' % a,
            0x2E: '%s <= 0' % a, 0x2F: '%s >= 0' % a}[opHi]
    return 'tk = %s;' % cond

sys.path.insert(0, __import__('os').path.dirname(__file__))
try:
    import vudis
    def dis(p):
        return (vudis.upper(p.upper) + ' | ' + vudis.lower(p.lower, p.pc)).replace('*/', '* /')
except Exception:
    def dis(p): return '%08x %08x' % (p.lower, p.upper)

def emit(g, fname):
    o = []
    o.append('static bool %s(Core &c, bool hwVf0)' % fname)
    o.append('{')
    o.append('    PROGRAM_LOCALS')
    # emit states in order; fall through when the next one follows
    n = len(g.order)
    for i in range(n):
        o.append('S%d:' % i)
        o.append('    VU0N_COV(0x%xu);' % g.order[i].pc)
        body = g.code_for[i]
        for x in body:
            if isinstance(x, tuple):
                _, succ, pc = x
                plain = [s for s in succ if s[0] == '']
                tk = [s for s in succ if s[0] == 'tk']
                jt = [s for s in succ if s[0] == 'jt']
                back = any(s[2] is not None and s[2] <= i for s in succ)
                if back: o.append('    if (++loops > kLoopLimit) return false;')
                if tk: o.append('    if (tk) goto S%d;' % tk[0][2])
                if jt:
                    o.append('    switch (jt) {')
                    for _, t, sid in jt: o.append('    case 0x%xu: goto S%d;' % (t, sid))
                    o.append('    default: return false; // a jump the translation doesn\'t know')
                    o.append('    }')
                if plain:
                    if plain[0][2] != i + 1: o.append('    goto S%d;' % plain[0][2])
            else:
                o.append('    ' + x)
    o.append('}')
    return '\n'.join(o)

if __name__ == '__main__':
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('name'); ap.add_argument('--entries', required=True)
    ap.add_argument('--jr', default=''); ap.add_argument('--out', required=True)
    a = ap.parse_args()
    code = open(a.image, 'rb').read()
    entries = [int(x, 16) for x in a.entries.split(',')]
    jr = set(int(x, 16) for x in a.jr.split(',') if x)
    # every JALR / BAL return address is a place JR can go back to
    for pc in range(0, 4096, 8):
        l = u32(code, pc); op = (l >> 25) & 0x7F
        if not (u32(code, pc + 4) & 0x80000000) and op in (0x21, 0x25): jr.add(pc + 16)
    funcs = []; stats = []
    for e in entries:
        g = Gen('%s_%03x' % (a.name, e), code, e, jr).run()
        fn = 'vu0_%s_%03x' % (a.name, e)
        funcs.append(emit(g, fn)); stats.append((e, len(g.order)))
    tab = ['static const Program kPrograms_%s[] = {' % a.name] + ['    {0x%03xu, vu0_%s_%03x},' % (e, a.name, e) for e in entries] + ['};']
    open(a.out, 'w').write('\n\n'.join(funcs) + '\n\n' + '\n'.join(tab) + '\n')
    print(a.name, stats)

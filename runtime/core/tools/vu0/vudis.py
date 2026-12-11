import struct,sys
UP_BC=['ADD','SUB','MADD','MSUB','MAX','MINI','MUL']
UP={0x1C:'MULq',0x1D:'MAXi',0x1E:'MULi',0x1F:'MINIi',0x20:'ADDq',0x21:'MADDq',0x22:'ADDi',0x23:'MADDi',0x24:'SUBq',0x25:'MSUBq',0x26:'SUBi',0x27:'MSUBi',0x28:'ADD',0x29:'MADD',0x2A:'MUL',0x2B:'MAX',0x2C:'SUB',0x2D:'MSUB',0x2E:'OPMSUB',0x2F:'MINI'}
US_BC=['ADDA','SUBA','MADDA','MSUBA']
US={0x10:'ITOF0',0x11:'ITOF4',0x12:'ITOF12',0x13:'ITOF15',0x14:'FTOI0',0x15:'FTOI4',0x16:'FTOI12',0x17:'FTOI15',0x1C:'MULAq',0x1D:'ABS',0x1E:'MULAi',0x1F:'CLIP',0x20:'ADDAq',0x21:'MADDAq',0x22:'ADDAi',0x23:'MADDAi',0x24:'SUBAq',0x25:'MSUBAq',0x26:'SUBAi',0x27:'MSUBAi',0x28:'ADDA',0x29:'MADDA',0x2A:'MULA',0x2C:'SUBA',0x2D:'MSUBA',0x2E:'OPMULA',0x2F:'NOP',0x30:'NOP'}
LO={0x00:'LQ',0x01:'SQ',0x04:'ILW',0x05:'ISW',0x08:'IADDIU',0x09:'ISUBIU',0x10:'FCEQ',0x11:'FCSET',0x12:'FCAND',0x13:'FCOR',0x14:'FSEQ',0x15:'FSSET',0x16:'FSAND',0x17:'FSOR',0x18:'FMEQ',0x1A:'FMAND',0x1B:'FMOR',0x1C:'FCGET',0x20:'B',0x21:'BAL',0x24:'JR',0x25:'JALR',0x28:'IBEQ',0x29:'IBNE',0x2C:'IBLTZ',0x2D:'IBGTZ',0x2E:'IBLEZ',0x2F:'IBGEZ'}
L1={0x30:'IADD',0x31:'ISUB',0x32:'IADDI',0x34:'IAND',0x35:'IOR'}
L2={0x30:'MOVE',0x31:'MR32',0x34:'LQI',0x35:'SQI',0x36:'LQD',0x37:'SQD',0x38:'DIV',0x39:'SQRT',0x3A:'RSQRT',0x3B:'WAITQ',0x3C:'MTIR',0x3D:'MFIR',0x3E:'ILWR',0x3F:'ISWR',0x40:'RNEXT',0x41:'RGET',0x42:'RINIT',0x43:'RXOR',0x64:'MFP',0x68:'XTOP',0x69:'XITOP',0x6C:'XGKICK'}
def dest(i):
    d=(i>>21)&15; return ''.join(c for k,c in enumerate('xyzw') if d&(8>>k))
FT=lambda i:(i>>16)&31; FS=lambda i:(i>>11)&31; FD=lambda i:(i>>6)&31
def upper(i):
    op=i&0x3F
    if op<0x1C: return '%s%s.%s vf%d, vf%d, vf%d%s'%(UP_BC[op>>2],'xyzw'[op&3],dest(i),FD(i),FS(i),FT(i),'xyzw'[op&3])
    if op in UP: return '%s.%s vf%d, vf%d, vf%d'%(UP[op],dest(i),FD(i),FS(i),FT(i))
    if op>=0x3C:
        sp=(i&3)|((i>>4)&0x7C)
        if sp<0x10: return '%s%s.%s ACC, vf%d, vf%d%s'%(US_BC[sp>>2],'xyzw'[sp&3],dest(i),FS(i),FT(i),'xyzw'[sp&3])
        if 0x18<=sp<0x1C: return 'MULA%s.%s ACC, vf%d, vf%d%s'%('xyzw'[sp&3],dest(i),FS(i),FT(i),'xyzw'[sp&3])
        if sp in US:
            n=US[sp]
            if n=='NOP': return 'NOP'
            if n.startswith(('ITOF','FTOI','ABS')): return '%s.%s vf%d, vf%d'%(n,dest(i),FT(i),FS(i))
            if n=='CLIP': return 'CLIPw.xyz vf%d, vf%dw'%(FS(i),FT(i))
            return '%s.%s ACC, vf%d, vf%d'%(n,dest(i),FS(i),FT(i))
    return 'UP?%08x'%i
def imm11(i):
    v=i&0x7FF; return v-0x800 if v&0x400 else v
def lower(i,pc):
    if i in (0,0x8000033C): return 'NOP'
    oh=(i>>25)&0x7F; it=(i>>16)&15; is_=(i>>11)&15; id_=(i>>6)&15
    if oh==0x40:
        f=i&0x3F
        if f in L1:
            n=L1[f]
            if n=='IADDI': return 'IADDI vi%d, vi%d, %d'%(it,is_,((i>>6)&31)-32 if (i>>6)&16 else (i>>6)&31)
            return '%s vi%d, vi%d, vi%d'%(n,id_,is_,it)
        if f>=0x3C:
            f2=(i&3)|((i>>4)&0x7C)
            n=L2.get(f2,'L2?%02x'%f2)
            fsf=(i>>21)&3; ftf=(i>>23)&3
            if n in('MOVE','MR32'): return '%s.%s vf%d, vf%d'%(n,dest(i),FT(i),FS(i))
            if n in('LQI','LQD'): return '%s.%s vf%d, (vi%d%s)'%(n,dest(i),FT(i),is_,'++' if n=='LQI' else '--')
            if n in('SQI','SQD'): return '%s.%s vf%d, (vi%d%s)'%(n,dest(i),FS(i),it,'++' if n=='SQI' else '--')
            if n in('DIV','RSQRT'): return '%s Q, vf%d%s, vf%d%s'%(n,FS(i),'xyzw'[fsf],FT(i),'xyzw'[ftf])
            if n=='SQRT': return 'SQRT Q, vf%d%s'%(FT(i),'xyzw'[ftf])
            if n=='WAITQ': return 'WAITQ'
            if n=='MTIR': return 'MTIR vi%d, vf%d%s'%(it,FS(i),'xyzw'[fsf])
            if n=='MFIR': return 'MFIR.%s vf%d, vi%d'%(dest(i),FT(i),is_)
            if n in('ILWR','ISWR'): return '%s.%s vi%d, (vi%d)'%(n,dest(i),it,is_)
            return '%s %08x'%(n,i)
        return 'L1?%08x'%i
    n=LO.get(oh,'LO?%02x'%oh)
    if n in('LQ',): return 'LQ.%s vf%d, %d(vi%d)'%(dest(i),FT(i),imm11(i),is_)
    if n=='SQ': return 'SQ.%s vf%d, %d(vi%d)'%(dest(i),FS(i),imm11(i),it)
    if n in('ILW','ISW'): return '%s.%s vi%d, %d(vi%d)'%(n,dest(i),it,imm11(i),is_)
    if n in('IADDIU','ISUBIU'): return '%s vi%d, vi%d, 0x%x'%(n,it,is_,((i>>10)&0x7800)|(i&0x7FF))
    if n in('B','BAL'): return '%s%s 0x%03x'%(n,' vi%d,'%it if n=='BAL' else '',(pc+8+imm11(i)*8)&0xFFF)
    if n.startswith('IB'):
        if n in('IBEQ','IBNE'): return '%s vi%d, vi%d, 0x%03x'%(n,it,is_,(pc+8+imm11(i)*8)&0xFFF)
        return '%s vi%d, 0x%03x'%(n,is_,(pc+8+imm11(i)*8)&0xFFF)
    if n in('JR','JALR'): return '%s vi%d'%(n,is_) if n=='JR' else 'JALR vi%d, vi%d'%(it,is_)
    if n.startswith(('FC','FS','FM')):
        if n in('FCSET','FCEQ','FCAND','FCOR'): return '%s vi1, 0x%06x'%(n,i&0xFFFFFF)
        if n=='FCGET': return 'FCGET vi%d'%it
        if n in('FSSET',): return 'FSSET 0x%03x'%(((i>>10)&0x800)|(i&0x7FF))
        if n in('FSEQ','FSAND','FSOR'): return '%s vi%d, 0x%03x'%(n,it,((i>>10)&0x800)|(i&0x7FF))
        return '%s vi%d, vi%d'%(n,it,is_)
    return '%s %08x'%(n,i)
if __name__=='__main__':
    code=open(sys.argv[1],'rb').read()
    for pc in range(0,len(code),8):
        lo,up=struct.unpack_from('<II',code,pc)
        if lo==0 and up==0: continue
        flags=''.join(c for b,c in ((31,'I'),(30,'E'),(29,'M'),(28,'D'),(27,'T')) if up>>b&1)
        u=upper(up&0x07FFFFFF)
        if up>>31&1:
            l='LOI %g'%struct.unpack('<f',struct.pack('<I',lo))[0]
        else: l=lower(lo,pc)
        print('%03x %-5s %-40s %s'%(pc,flags,u,l))

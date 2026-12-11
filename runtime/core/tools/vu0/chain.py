import struct,sys
d=open(sys.argv[1],'rb').read()
def w32(a): return struct.unpack_from('<I',d,a)[0]
def run(start):
    img=bytearray(4096); filled=bytearray(512)
    a=start; stack=[]; data=bytearray(); n=0
    while n<200:
        n+=1
        t0=w32(a); t1=w32(a+4); qwc=t0&0xffff; idn=(t0>>28)&7; addr=t1&0x7ffffff0
        data+=d[a+8:a+16]
        if idn==1: # cnt
            data+=d[a+16:a+16+qwc*16]; a=a+16+qwc*16
        elif idn==2: # next
            data+=d[a+16:a+16+qwc*16]; a=addr
        elif idn==3 or idn==4: # ref/refs
            data+=d[addr:addr+qwc*16]; a+=16
        elif idn==0 or idn==7: # refe/end
            if idn==0: data+=d[addr:addr+qwc*16]
            else: data+=d[a+16:a+16+qwc*16]
            break
        elif idn==5: # call
            data+=d[a+16:a+16+qwc*16]; stack.append(a+16+qwc*16); a=addr
        elif idn==6: # ret
            data+=d[a+16:a+16+qwc*16]
            if not stack: break
            a=stack.pop()
    # VIF parse
    p=0; log=[]
    while p+4<=len(data):
        w=struct.unpack_from('<I',data,p)[0]; cmd=(w>>24)&0x7f; num=(w>>16)&0xff; imm=w&0xffff; p+=4
        if cmd==0x4a:
            nn=num or 256
            p=(p+7)&~7
            for i in range(nn):
                pa=(imm+i)&511
                img[pa*8:pa*8+8]=data[p:p+8]; filled[pa]=1; p+=8
            log.append('MPG %d at %#x'%(nn,imm*8))
        elif cmd in (0,0x10,0x11,0x13,0x14,0x15,0x17,1,2,3,4,5,6,7): log.append('%02x %x'%(cmd,imm))
        elif cmd==0x20: p+=4
        elif cmd==0x30 or cmd==0x31: p+=16
        elif cmd==0x50 or cmd==0x51: p+=(num or 256)*16 if False else 0; log.append('DIRECT?')
        elif cmd>=0x60: log.append('UNPACK %x'%cmd); break
        else: log.append('?%02x'%cmd)
    return img,filled,log
for s in sys.argv[2:]:
    img,f,log=run(int(s,16)); print(s,sum(f),log[:20])
    open('/tmp/w/vu0/img_%s.bin'%s,'wb').write(img)

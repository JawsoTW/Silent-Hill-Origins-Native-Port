# port 7950: build a NEW-LETTERS atlas (same .txt layout as 2800/2801) from an open-licence (OFL) font.
# Each letter is drawn fresh from the OFL font into the box the game gives that letter (its width/height/offsets),
# on the game's baseline; only the game's layout numbers are used, never its letter shapes.
import sys, struct
from PIL import Image, ImageDraw, ImageFont
def load(path):
    d=open(path,'rb').read()
    o=d.find(bytes.fromhex('04000100'),0x4900)
    t,v,s,c=struct.unpack_from('<HHII',d,o)
    n=c&0xffff; lh=c>>16; p=o+16
    E=[struct.unpack_from('<HHbbBBIHBB',d,p+16*i) for i in range(n)]
    return lh,{e[0]:e for e in E}
def font_at(path, px, wght=None):
    f=ImageFont.truetype(path, px)
    if wght is not None:
        try:
            ax=f.get_variation_axes(); vals=[]
            for a in ax:
                nm=a.get('name',b'')
                nm=nm.decode() if isinstance(nm,bytes) else str(nm)
                if nm.lower().startswith('weight'): vals.append(max(a['minimum'],min(a['maximum'],wght)))
                elif nm.lower().startswith('optical'): vals.append(max(a['minimum'],min(a['maximum'],12)))
                else: vals.append(a['default'])
            f.set_variation_by_axes(vals)
        except Exception as ex: print('var fail',ex)
    return f
def render_cell(f, ch, e, S, capfix, ink=None, dark=1.0):
    code,adv,xoff,yoff,w,h=e[:6]
    W,H=w*S,h*S
    big=Image.new('L',(W*3,H*3)); d=ImageDraw.Draw(big)
    # pen: box at (xoff, yoff) from (pen, baseline) -> baseline sits -yoff*S below the cell top
    ox,oy=W - xoff*S, H - yoff*S
    d.text((ox,oy),ch,font=f,fill=255,anchor='ls')
    bb=big.getbbox()
    cell=Image.new('L',(W,H))
    if not bb: return cell
    g=big.crop(bb); gx0,gy0=bb[0]-W,bb[1]-H  # glyph ink pos relative to cell
    gw,gh=g.size
    # vertical: keep the font's own place on the baseline; squeeze only if it leaves the box
    sy=min(1.0,(H-2)/gh) if gh>H-2 else 1.0
    sx=min(1.0,(W-2)/gw) if gw>W-2 else 1.0
    if sx<1 or sy<1:
        g=g.resize((max(1,round(gw*sx)),max(1,round(gh*sy))),Image.LANCZOS); 
    nw,nh=g.size
    # horizontal: centre the new letter where the box centre is
    px=(W-nw)//2
    if ink is not None and nw>2:
        # port 7955: fill the same width the game's letter fills in its box (its ink span), so letters sit as close
        # together as the game's; only the span is used (two numbers a letter), not the letter's shape
        x0,x1=ink[0],ink[1]
        widen=ink[2] if len(ink)>2 else 1.0
        cx=(x0+x1)/2.0; hw=(x1-x0)/2.0*widen
        a0=max(0.0,cx-hw); a1=min(W/S,cx+hw)
        tw=max(2,round((a1-a0)*S)); g=g.resize((tw,nh),Image.LANCZOS); nw=tw; px=round(a0*S)
        px=max(0,min(W-nw,px))
    py=gy0 if sy==1.0 else 1
    py=max(0,min(H-nh,py))
    if dark!=1.0:
        g=g.point(lambda v:min(255,round(255*((v/255.0)**(1.0/dark)))))
    cell.paste(g,(px,py))
    return cell
def build(fontfile, kfont, out_png, out_txt, S=8, cap=13.0, wght=None, label='', atlasW=2048, chars=None, refch='H', inks=None, dark=1.0):
    lh,G=load(kfont)
    # size the OFL font so its capital H (Japanese: a kanji) is the game's cap height
    px=int(cap*S)
    for _ in range(4):
        f=font_at(fontfile,px,wght); bb=f.getbbox(refch,anchor='ls'); hgt=bb[3]-bb[1]
        px=max(8,round(px*cap*S/hgt))
    f=font_at(fontfile,px,wght)
    cells=[]
    for code in sorted(G):
        e=G[code]
        if e[4]==0 or e[5]==0: continue
        if chars is not None and code not in chars: continue
        if code<33 or chr(code).isspace() or code==0x3000: cells.append((code,Image.new('L',(e[4]*S,e[5]*S)))); continue
        cells.append((code,render_cell(f,chr(code),e,S,None,inks.get(code) if inks else None,dark)))
    # shelf pack
    x=y=0; rowh=0; place=[]; pad=2*S//8+2
    for code,c in cells:
        if x+c.width+pad>atlasW: x=0; y+=rowh+pad; rowh=0
        place.append((code,c,x+pad,y+pad)); x+=c.width+pad; rowh=max(rowh,c.height)
    H=y+rowh+2*pad; Hp=1
    while Hp<H: Hp*=2
    A=Image.new('L',(atlasW,Hp))
    lines=['# NEW LETTERS (port 7950): %s, drawn fresh into the game\'s letter boxes (OFL font, not the game\'s letters); code u0 v0 u1 v1'%label,'scale %d'%S,'size %d %d'%(atlasW,Hp)]
    for code,c,cx,cy in place:
        A.paste(c,(cx,cy))
        lines.append('%d %.6f %.6f %.6f %.6f'%(code,cx/atlasW,cy/Hp,(cx+c.width)/atlasW,(cy+c.height)/Hp))
    A.save(out_png,optimize=True); open(out_txt,'w',newline='\n').write('\n'.join(lines)+'\n')
    return len(place),A.size,px
if __name__=='__main__':
    print(build(*sys.argv[1:5]))

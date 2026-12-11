import sys; sys.path.insert(0,'/tmp/w')
from preview import glyphs
def inks(path):
    lh,G=glyphs(path); out={}
    for c,(e,im) in G.items():
        bb=im.getbbox()
        if bb: out[c]=(bb[0],bb[2])
    return out

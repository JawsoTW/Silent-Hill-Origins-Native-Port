#!/bin/bash
# sho-origins-native port 2203: writes the files core/cmake/ffmpeg/ holds, so CMake can build the part of
# FFmpeg the game uses (MPEG-2 decoder + parser, libswscale, libavutil) without FFmpeg's configure script and
# Makefiles (they can't work in a folder whose path has a space). Run it on Linux (x86-64) when FFmpeg's version
# changes, then make a new patch from the result:
#   bash regenerate.sh FFMPEG_TAG LLVM_MINGW_DIR      e.g. bash regenerate.sh n7.1.1 ~/llvm-mingw-20261117-ucrt-ubuntu-22.04-x86_64
# Needs git, make, gcc and llvm-mingw (Linux build) for the Windows settings. Writes:
#   files.cmake          the .c files of each library, as FFmpeg's own build compiles them
#   common/              config_components.h, libavutil/avconfig.h, libavutil/ffversion.h, libavcodec/*_list.c
#   mingw/config.h       Windows (Clang from llvm-mingw, x86-64)
#   linux/config.h       Linux x86-64 (gcc; Clang reads it the same)
set -e
TAG=${1:?FFmpeg tag}; LM=${2:?llvm-mingw dir}
HERE=$(cd "$(dirname "$0")" && pwd)
W=$(mktemp -d); trap 'rm -rf "$W"' EXIT
git clone -q --depth 1 --branch "$TAG" https://github.com/FFmpeg/FFmpeg.git "$W/src"
COMMON="--enable-static --disable-shared --disable-programs --disable-doc --disable-debug --disable-autodetect
 --disable-network --disable-everything --disable-avdevice --disable-avformat --disable-avfilter --disable-swresample
 --enable-avcodec --enable-swscale --enable-decoder=mpeg2video --enable-parser=mpegvideo --disable-x86asm"
mkdir "$W/mingw" "$W/linux"
(cd "$W/mingw" && PATH="$LM/bin:$PATH" ../src/configure --prefix=/x --cc=x86_64-w64-mingw32-clang --ar=llvm-ar \
   --nm=llvm-nm --ranlib=llvm-ranlib --target-os=mingw32 --arch=x86_64 --enable-cross-compile $COMMON >/dev/null \
   && PATH="$LM/bin:$PATH" make -j"$(nproc)" V=1 > build.log)
(cd "$W/linux" && ../src/configure --prefix=/x --enable-pic $COMMON >/dev/null && make -j"$(nproc)" V=1 > build.log)
python3 - "$W" "$HERE" "$TAG" <<'PY'
import os, re, shutil, sys
w, here, tag = sys.argv[1:]
def files(b):
    out = {}
    for line in open(os.path.join(w, b, 'build.log')):
        m = re.search(r'-DBUILDING_(\w+) .* -c -o \S+ src/(\S+\.c)\s*$', line)
        if m:
            out.setdefault(m.group(1), set()).add(m.group(2))
    return out
fm, fl = files('mingw'), files('linux')
assert fm == fl, 'the two builds compile different files: files.cmake would need one list per platform'
with open(os.path.join(here, 'files.cmake'), 'w') as f:
    f.write('# FFmpeg %s: the files its own build compiles for the MPEG-2 decoder, written by regenerate.sh\n' % tag)
    for lib in sorted(fm):
        f.write('set(PS2X_FFMPEG_%s_SOURCES\n' % lib.upper())
        f.writelines('    %s\n' % s for s in sorted(fm[lib]))
        f.write(')\n')
def clean(t):   # no build paths or compiler versions from this machine in the settings
    t = re.sub(r'(?m)^#define FFMPEG_CONFIGURATION .*$', '#define FFMPEG_CONFIGURATION "sho-origins-native port 2203 (MPEG-2 decoder only)"', t)
    t = re.sub(r'(?m)^#define (FFMPEG_DATADIR|AVCONV_DATADIR) .*$', r'#define \1 ""', t)
    return re.sub(r'(?m)^#define CC_IDENT .*$', '#define CC_IDENT "built by CMake (sho-origins-native port 2203)"', t)
for b in ('mingw', 'linux'):
    os.makedirs(os.path.join(here, b), exist_ok=True)
    open(os.path.join(here, b, 'config.h'), 'w').write(clean(open(os.path.join(w, b, 'config.h')).read()))
for g in ('config_components.h', 'libavutil/avconfig.h', 'libavutil/ffversion.h',
          'libavcodec/codec_list.c', 'libavcodec/parser_list.c', 'libavcodec/bsf_list.c'):
    a, b = (open(os.path.join(w, d, g)).read() for d in ('mingw', 'linux'))
    assert a == b, g + ' differs between the platforms'
    os.makedirs(os.path.dirname(os.path.join(here, 'common', g)), exist_ok=True)
    open(os.path.join(here, 'common', g), 'w').write(a)
print('written for', tag)
PY

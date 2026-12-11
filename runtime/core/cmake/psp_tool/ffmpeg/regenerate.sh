set -e
SRC=/home/user/deps/ffmpeg-7.1.1; LM=/home/user/deps/llvm-mingw-20261117-ucrt-ubuntu-22.04-x86_64
COMMON="--enable-static --disable-shared --disable-programs --disable-doc --disable-debug --disable-autodetect
 --disable-network --disable-everything --disable-avdevice --disable-swresample --disable-postproc
 --enable-avcodec --enable-avformat --enable-avfilter --enable-swscale
 --enable-decoder=h264 --enable-encoder=mpeg2video --enable-parser=h264 --enable-demuxer=mpegps,h264
 --enable-filter=buffer,buffersink,crop,scale,format,pad,setsar,null --disable-x86asm --disable-inline-asm"
rm -rf mingw linux; mkdir mingw linux
(cd mingw && PATH="$LM/bin:$PATH" $SRC/configure --prefix=/x --cc=x86_64-w64-mingw32-clang --ar=llvm-ar \
   --nm=llvm-nm --ranlib=llvm-ranlib --target-os=mingw32 --arch=x86_64 --enable-cross-compile $COMMON >/dev/null \
   && PATH="$LM/bin:$PATH" make -j4 V=1 > build.log 2>&1) &
(cd linux && $SRC/configure --prefix=/x --enable-pic $COMMON >/dev/null && make -j4 V=1 > build.log 2>&1) &
wait
echo built

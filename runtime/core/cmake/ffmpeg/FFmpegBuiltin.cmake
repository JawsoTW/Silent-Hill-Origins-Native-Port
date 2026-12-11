# sho-origins-native port 2203: the part of FFmpeg the game uses (the MPEG-2 decoder and parser, libswscale and
# libavutil, as static libraries linked into the executable) built by CMake itself, from FFmpeg's own sources.
# FFmpeg's configure script and Makefiles can't work in a folder whose path has a space; here the compiler is
# called the same way as for every other file, so any folder works, and no sh or make is needed. The file lists
# and the settings configure would write (config.h and friends) were made once by regenerate.sh from FFmpeg's own
# build: files.cmake, common/, mingw/config.h (Windows, Clang from llvm-mingw), linux/config.h (Linux x86-64).
# After a change of PS2X_FFMPEG_TAG run regenerate.sh again: the settings belong to one FFmpeg version.
# Defines the INTERFACE target "ffmpeg" (headers + libraries), as before. No assembly (FFmpeg's plain C code), as
# before on Windows.
set(PS2X_FFMPEG_TAG "n7.1.1" CACHE STRING "FFmpeg version (git tag) built into the executable; its settings are in cmake/ffmpeg (regenerate.sh)")
set(_ps2x_ff_here "${CMAKE_CURRENT_LIST_DIR}")
if(MINGW AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(AMD64|x86_64|amd64)$")
    set(_ps2x_ff_cfg "${_ps2x_ff_here}/mingw")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    set(_ps2x_ff_cfg "${_ps2x_ff_here}/linux")
else()
    message(FATAL_ERROR "The built-in FFmpeg has settings for Windows (llvm-mingw) and Linux on x86-64 only; "
                        "configure with -DPS2X_FFMPEG_BUILTIN=OFF to use the system's FFmpeg")
endif()

include(FetchContent)
FetchContent_Declare(ps2x_ffmpeg_src
    GIT_REPOSITORY https://github.com/FFmpeg/FFmpeg.git
    GIT_TAG ${PS2X_FFMPEG_TAG}
    GIT_SHALLOW TRUE
)
FetchContent_GetProperties(ps2x_ffmpeg_src)
if(NOT ps2x_ffmpeg_src_POPULATED)
    FetchContent_Populate(ps2x_ffmpeg_src)
endif()
set(_ps2x_ff_src "${ps2x_ffmpeg_src_SOURCE_DIR}")

include("${_ps2x_ff_here}/files.cmake")
include(CheckIncludeFile)
check_include_file(stdbit.h PS2X_HAVE_STDBIT_H)

set(_ps2x_ff_libs "")
foreach(_lib IN ITEMS avutil swscale avcodec)
    string(TOUPPER "${_lib}" _LIB)
    set(_srcs "")
    foreach(_s IN LISTS PS2X_FFMPEG_${_LIB}_SOURCES)
        list(APPEND _srcs "${_ps2x_ff_src}/${_s}")
    endforeach()
    add_library(ps2x_ff_${_lib} STATIC ${_srcs})
    set_target_properties(ps2x_ff_${_lib} PROPERTIES
        C_STANDARD 17 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
        UNITY_BUILD OFF INTERPROCEDURAL_OPTIMIZATION OFF POSITION_INDEPENDENT_CODE ON
        OUTPUT_NAME ps2x_ff_${_lib})
    # as FFmpeg's own build: its settings first (config.h, then the generated lists), then its source tree
    target_include_directories(ps2x_ff_${_lib} PRIVATE "${_ps2x_ff_cfg}" "${_ps2x_ff_here}/common" "${_ps2x_ff_src}")
    if(NOT PS2X_HAVE_STDBIT_H)
        target_include_directories(ps2x_ff_${_lib} PRIVATE "${_ps2x_ff_src}/compat/stdbit")
    endif()
    target_compile_definitions(ps2x_ff_${_lib} PRIVATE
        HAVE_AV_CONFIG_H BUILDING_${_lib} _ISOC11_SOURCE _FILE_OFFSET_BITS=64 _LARGEFILE_SOURCE
        _POSIX_C_SOURCE=200112 _XOPEN_SOURCE=600 PIC)
    if(MINGW)
        target_compile_definitions(ps2x_ff_${_lib} PRIVATE WIN32_LEAN_AND_MEAN __USE_MINGW_ANSI_STDIO=1)
        target_compile_options(ps2x_ff_${_lib} PRIVATE -U__STRICT_ANSI__)
    endif()
    # FFmpeg's own optimisation flags; warnings off (they are FFmpeg's, not ours)
    target_compile_options(ps2x_ff_${_lib} PRIVATE -O3 -fomit-frame-pointer -fno-math-errno -fno-signed-zeros -w
        $<$<C_COMPILER_ID:Clang>:-mstack-alignment=16>)
    list(APPEND _ps2x_ff_libs ps2x_ff_${_lib})
endforeach()
target_link_libraries(ps2x_ff_swscale PRIVATE ps2x_ff_avutil)
target_link_libraries(ps2x_ff_avcodec PRIVATE ps2x_ff_avutil)

add_library(ffmpeg INTERFACE)
# the game includes <libavcodec/avcodec.h> etc.; libavutil/avconfig.h is one of the generated files
target_include_directories(ffmpeg INTERFACE "${_ps2x_ff_src}" "${_ps2x_ff_here}/common")
if(MINGW)
    target_link_libraries(ffmpeg INTERFACE ps2x_ff_avcodec ps2x_ff_swscale ps2x_ff_avutil bcrypt)
else()
    target_link_libraries(ffmpeg INTERFACE ps2x_ff_avcodec ps2x_ff_swscale ps2x_ff_avutil m Threads::Threads)
endif()
message(STATUS "FFmpeg: built by CMake from source (${PS2X_FFMPEG_TAG}, MPEG-2 decoder only), linked into the executable")

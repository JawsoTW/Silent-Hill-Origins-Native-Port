# sho-origins-native port 3500: psp_tool(.exe), the PSP tools (tools\psp's Python: pak_v2, geo_port, geo_models,
# geo_compare, sound_port, audio_audit, light_port, room_light_port, movie_port, psp_import, psp_source) as one
# program, built next to launcher.exe in build\pc, so Import PSP Files, play.bat and the launcher's Play need no
# Python. Its files are byte for byte the Python tools' (SH_psp_v2.pak, psp_lighting.txt, psp_room_light.bin); the
# cutscenes (movies\STAT*.PSS) are made with FFmpeg's libraries built in here (H.264 decoder, MPEG-2 encoder, the
# MPEG-PS demuxer, crop / scale / pad), from the same FFmpeg source as the game's MPEG-2 decoder (port 2203), with
# their own settings in cmake/psp_tool/ffmpeg (regenerate.sh). zlib and zstd: the game's release sources (port 3302),
# here with their compressors too. PS2X_BUILD_PSP_TOOL=OFF: not built.
option(PS2X_BUILD_PSP_TOOL "Build psp_tool (port 3500) next to the game" ON)
if(NOT PS2X_BUILD_PSP_TOOL OR PS2X_IS_VITA OR PS2X_IS_ANDROID)
    return()
endif()
set(_pt_here "${CMAKE_CURRENT_LIST_DIR}")
set(_pt_src "${CMAKE_CURRENT_SOURCE_DIR}/src/psp_tool")

# zlib and zstd, all of them (the game's targets have the decoders only)
add_library(psp_tool_zlib STATIC
    "${ps2x_zlib_src_SOURCE_DIR}/adler32.c" "${ps2x_zlib_src_SOURCE_DIR}/compress.c" "${ps2x_zlib_src_SOURCE_DIR}/crc32.c"
    "${ps2x_zlib_src_SOURCE_DIR}/deflate.c" "${ps2x_zlib_src_SOURCE_DIR}/inffast.c" "${ps2x_zlib_src_SOURCE_DIR}/inflate.c"
    "${ps2x_zlib_src_SOURCE_DIR}/inftrees.c" "${ps2x_zlib_src_SOURCE_DIR}/trees.c" "${ps2x_zlib_src_SOURCE_DIR}/uncompr.c"
    "${ps2x_zlib_src_SOURCE_DIR}/zutil.c")
target_include_directories(psp_tool_zlib PUBLIC "${ps2x_zlib_src_SOURCE_DIR}")
set_target_properties(psp_tool_zlib PROPERTIES UNITY_BUILD OFF)
file(GLOB _pt_zstd_sources "${ps2x_zstd_src_SOURCE_DIR}/lib/common/*.c" "${ps2x_zstd_src_SOURCE_DIR}/lib/compress/*.c"
     "${ps2x_zstd_src_SOURCE_DIR}/lib/decompress/*.c")
add_library(psp_tool_zstd STATIC ${_pt_zstd_sources})
target_include_directories(psp_tool_zstd PUBLIC "${ps2x_zstd_src_SOURCE_DIR}/lib")
target_compile_definitions(psp_tool_zstd PRIVATE ZSTD_DISABLE_ASM=1 ZSTD_LEGACY_SUPPORT=0 ZSTD_MULTITHREAD=0)
set_target_properties(psp_tool_zstd PROPERTIES UNITY_BUILD OFF)

# FFmpeg for the cutscenes (only x86-64 Windows (llvm-mingw) and Linux have settings; elsewhere psp_tool says it
# can't make them, as the Python tool did without an ffmpeg)
set(_pt_ff OFF)
if(MINGW AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(AMD64|x86_64|amd64)$")
    set(_pt_ff_cfg "${_pt_here}/ffmpeg/mingw")
    set(_pt_ff ON)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    set(_pt_ff_cfg "${_pt_here}/ffmpeg/linux")
    set(_pt_ff ON)
endif()
if(_pt_ff)
    include(FetchContent)
    FetchContent_Declare(ps2x_ffmpeg_src
        GIT_REPOSITORY https://github.com/FFmpeg/FFmpeg.git
        GIT_TAG n7.1.1
        GIT_SHALLOW TRUE)
    FetchContent_GetProperties(ps2x_ffmpeg_src)
    if(NOT ps2x_ffmpeg_src_POPULATED)
        FetchContent_Populate(ps2x_ffmpeg_src)
    endif()
    set(_pt_ffs "${ps2x_ffmpeg_src_SOURCE_DIR}")
    include("${_pt_here}/ffmpeg/files.cmake")
    include(CheckIncludeFile)
    check_include_file(stdbit.h PT_HAVE_STDBIT_H)
    set(_pt_ff_libs "")
    foreach(_lib IN ITEMS avutil swscale avcodec avformat avfilter)
        string(TOUPPER "${_lib}" _LIB)
        set(_srcs "")
        foreach(_s IN LISTS PT_FFMPEG_${_LIB}_SOURCES)
            list(APPEND _srcs "${_pt_ffs}/${_s}")
        endforeach()
        add_library(psp_tool_ff_${_lib} STATIC ${_srcs})
        set_target_properties(psp_tool_ff_${_lib} PROPERTIES
            C_STANDARD 17 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF
            UNITY_BUILD OFF INTERPROCEDURAL_OPTIMIZATION OFF POSITION_INDEPENDENT_CODE ON)
        # as FFmpeg's own build: its settings first, then its source tree
        target_include_directories(psp_tool_ff_${_lib} PRIVATE "${_pt_ff_cfg}" "${_pt_here}/ffmpeg/common" "${_pt_ffs}")
        if(NOT PT_HAVE_STDBIT_H)
            target_include_directories(psp_tool_ff_${_lib} PRIVATE "${_pt_ffs}/compat/stdbit")
        endif()
        target_compile_definitions(psp_tool_ff_${_lib} PRIVATE
            HAVE_AV_CONFIG_H BUILDING_${_lib} _ISOC11_SOURCE _FILE_OFFSET_BITS=64 _LARGEFILE_SOURCE
            _POSIX_C_SOURCE=200112 _XOPEN_SOURCE=600 PIC)
        if(MINGW)
            target_compile_definitions(psp_tool_ff_${_lib} PRIVATE WIN32_LEAN_AND_MEAN __USE_MINGW_ANSI_STDIO=1)
            target_compile_options(psp_tool_ff_${_lib} PRIVATE -U__STRICT_ANSI__)
        endif()
        target_compile_options(psp_tool_ff_${_lib} PRIVATE -O3 -fomit-frame-pointer -fno-math-errno -fno-signed-zeros -w
            $<$<C_COMPILER_ID:Clang>:-mstack-alignment=16>)
        list(APPEND _pt_ff_libs psp_tool_ff_${_lib})
    endforeach()
endif()

# port 11600: + audit.cpp (psp_tool --audit); CONFIGURE_DEPENDS: a new .cpp is picked up without a fresh CMake folder
file(GLOB _pt_sources CONFIGURE_DEPENDS "${_pt_src}/*.cpp")
list(REMOVE_ITEM _pt_sources "${_pt_src}/main_test.cpp")
add_executable(psp_tool ${_pt_sources})
set_target_properties(psp_tool PROPERTIES CXX_STANDARD 17 CXX_STANDARD_REQUIRED ON UNITY_BUILD OFF
    INTERPROCEDURAL_OPTIMIZATION OFF)
# no fused multiply-adds and no fast math: the numbers come out as Python's (the files byte for byte the same)
if(MSVC)
    target_compile_options(psp_tool PRIVATE /O2 /fp:precise /utf-8)
else()
    target_compile_options(psp_tool PRIVATE -O2 -ffp-contract=off -fno-fast-math)
endif()
target_link_libraries(psp_tool PRIVATE psp_tool_zstd psp_tool_zlib)
if(_pt_ff)
    target_compile_definitions(psp_tool PRIVATE PT_FFMPEG=1)
    target_include_directories(psp_tool PRIVATE "${_pt_ffs}" "${_pt_here}/ffmpeg/common")
    # in link order
    target_link_libraries(psp_tool PRIVATE psp_tool_ff_avfilter psp_tool_ff_avformat psp_tool_ff_avcodec
        psp_tool_ff_swscale psp_tool_ff_avutil)
endif()
if(WIN32)
    target_link_libraries(psp_tool PRIVATE shell32 bcrypt)
    if(MINGW)
        # one self-contained console .exe, stripped (port 3052: an unstripped static exe was a Bitdefender false positive)
        target_link_options(psp_tool PRIVATE -static -s)
    endif()
else()
    find_package(Threads REQUIRED)
    target_link_libraries(psp_tool PRIVATE Threads::Threads m)
endif()
if(TARGET sho_game)
    add_dependencies(sho_game psp_tool)
endif()
# port 7920: into the game folder's tools\ (build\pc\tools, with tools\import_psp.bat and tools\psp_check.bat that
# build.bat copies from src/launcher/tools), so build\pc works on its own; no longer next to sho.exe
if(DEFINED PS2X_GAME_DIR_ABS AND IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
    add_custom_command(TARGET psp_tool POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/tools"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:psp_tool>" "${PS2X_GAME_DIR_ABS}/tools/"
        COMMENT "port 7920: psp_tool -> ${PS2X_GAME_DIR_ABS}/tools" VERBATIM)
endif()
if(_pt_ff)
    message(STATUS "port 3500: psp_tool built next to the game (with FFmpeg n7.1.1 for the PSP cutscenes)")
else()
    message(STATUS "port 3500: psp_tool built next to the game (no FFmpeg settings for this platform: no PSP cutscenes)")
endif()

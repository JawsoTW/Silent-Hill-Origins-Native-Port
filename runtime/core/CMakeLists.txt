cmake_minimum_required(VERSION 3.20)

project(PS2Runtime VERSION 0.1.0 LANGUAGES CXX)

# port 8800: the game's version is the first line of core/VERSION.txt ("Beta 0.86"; # lines skipped), the one place
# it is kept. It goes into build/sho_version_8800.h (SHO_GAME_VERSION, read by sho.exe and launcher.exe through
# src/lib/ps2x_version_8800.h) and Explorer's product version. Changing the file makes CMake run again.
# port 8801: the GitHub repository the launcher's updater looks at and the release file it installs (update.ini's
# repo= beside the launcher overrides the repository).
set(SHO_GAME_VERSION "unknown")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION.txt")
    file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION.txt" _sho_version_lines)
    foreach(_l IN LISTS _sho_version_lines)
        string(STRIP "${_l}" _l)
        if(_l AND NOT _l MATCHES "^#")
            set(SHO_GAME_VERSION "${_l}")
            break()
        endif()
    endforeach()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/VERSION.txt")
endif()
string(REPLACE "\\" "" SHO_GAME_VERSION "${SHO_GAME_VERSION}")
string(REPLACE "\"" "" SHO_GAME_VERSION "${SHO_GAME_VERSION}")
set(SHO_UPDATE_REPO "JawsoTW/Silent-Hill-Origins-Native-Port" CACHE STRING "GitHub owner/name the launcher's updater looks at (port 8801)")
set(SHO_UPDATE_ASSET "SHO_Native_Port_Windows.zip" CACHE STRING "the release file the launcher's updater installs (port 8801)")
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sho_version_8800/sho_version_8800.h" CONTENT
"// port 8800: made by CMake from core/VERSION.txt
#pragma once
#define SHO_GAME_VERSION \"${SHO_GAME_VERSION}\"
#define SHO_UPDATE_REPO \"${SHO_UPDATE_REPO}\"
#define SHO_UPDATE_ASSET \"${SHO_UPDATE_ASSET}\"
")
set(SHO_VERSION_INCLUDE_DIR "${CMAKE_CURRENT_BINARY_DIR}/sho_version_8800")
message(STATUS "port 8800: game version ${SHO_GAME_VERSION} (core/VERSION.txt); updates from ${SHO_UPDATE_REPO} (${SHO_UPDATE_ASSET})")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(PS2X_ENABLE_RUNNER_UNITY_BUILD "Build sho_game with CMake unity build" ON)
set(PS2X_RUNNER_UNITY_BUILD_BATCH_SIZE 32 CACHE STRING "Unity build batch size for sho_game")
option(PS2X_ENABLE_RUNNER_PCH "Precompile the heavy runtime headers for sho_game" ON)
option(PS2X_ENABLE_SCCACHE "Use sccache as compiler launcher when available" ON)

option(PS2X_ENABLE_RUNTIME_LOGS "Enable PS2 runtime logs" ON)
option(PS2X_ENABLE_AGRESSIVE_LOGS "Enable very verbose/agressive PS2 runtime logs" ON)
option(PS2X_ENABLE_IOP_RPC_TRACE "Log unhandled IOP/SIF RPC trace suggestions" ON)
option(PS2X_STRICT_RETURN_DIAGNOSTICS "Route generated JR $ra returns through runtime branch diagnostics" OFF)
option(PS2X_SHOW_WINDOWS_CONSOLE "Show a console window for sho_game on Windows release builds" ON)
option(PS2X_ENABLE_DEBUG_UI "Build the desktop runtime debug UI" ON)

if(PS2X_ENABLE_SCCACHE)
    find_program(PS2X_SCCACHE_PROGRAM sccache)

    if(PS2X_SCCACHE_PROGRAM)
        if(CMAKE_C_COMPILER)
            set(CMAKE_C_COMPILER_LAUNCHER "${PS2X_SCCACHE_PROGRAM}")
        endif()

        set(CMAKE_CXX_COMPILER_LAUNCHER "${PS2X_SCCACHE_PROGRAM}")
        message(STATUS "Using sccache: ${PS2X_SCCACHE_PROGRAM}")
    else()
        message(STATUS "sccache not found; continuing without compiler launcher")
    endif()
endif()

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/ReleaseMode.cmake")

set(PS2X_IS_VITA OFF)

if((CMAKE_C_COMPILER MATCHES "arm-vita-eabi") OR
    (CMAKE_CXX_COMPILER MATCHES "arm-vita-eabi"))
    set(PS2X_IS_VITA ON)
endif()

set(PS2X_IS_ANDROID OFF)

if(ANDROID)
    set(PS2X_IS_ANDROID ON)
endif()

option(PS2X_VITA_CREATE_PACKAGE "Create Vita eboot/vpk targets" ON)
set(PS2X_VITA_APP_NAME "PS2 Retro X" CACHE STRING "Display name for the Vita bubble")
set(PS2X_VITA_TITLEID "RANJ00001" CACHE STRING "9-character Vita title id")
set(PS2X_VITA_VERSION "01.00" CACHE STRING "Vita app version")
set(PS2X_DEFAULT_BOOT_ELF "" CACHE STRING "Guest ELF path passed directly to main() when argv is unavailable")

if(PS2X_IS_VITA)
    if(NOT DEFINED ENV{VITASDK})
        message(FATAL_ERROR "VITASDK is not defined. Configure inside the VitaSDK environment or pass the Vita toolchain file.")
    endif()

    set(PS2X_VITASDK "$ENV{VITASDK}")

    if(NOT EXISTS "${PS2X_VITASDK}/share/vita.cmake")
        message(FATAL_ERROR "Could not find vita.cmake under ${PS2X_VITASDK}/share.")
    endif()

    include("${PS2X_VITASDK}/share/vita.cmake" REQUIRED)
else()
    include(FetchContent)
    set(FETCHCONTENT_QUIET FALSE)
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

    if(PS2X_IS_ANDROID)
        set(PLATFORM "Android" CACHE STRING "" FORCE)
    endif()

    # sho port 6613: no raylib on PC. The window, keys, mouse, controllers, clock and sound device are our own SDL3
    # code (src/lib/platform/ps2x_app_sdl3.cpp), the drawing our own OpenGL code (src/lib/gfx/ps2x_gfx_ogl*.cpp), and
    # the launcher's / debug panel's ImGui runs on imgui's SDL3 + OpenGL 3 backends. Needs SDL3 (PS2X_SDL3, on by
    # default) and librw's OpenGL 3 copy (its OpenGL loader). raylib is still fetched for the Android build only.
    if(PS2X_IS_ANDROID)
        set(PS2X_WINDOW_SDL3_ON FALSE)
        FetchContent_Declare(
            raylib
            GIT_REPOSITORY "https://github.com/raysan5/raylib.git"
            GIT_TAG "5.5"
            GIT_PROGRESS TRUE
        )
        FetchContent_MakeAvailable(raylib)
    else()
        if(DEFINED PS2X_SDL3 AND NOT PS2X_SDL3)
            message(FATAL_ERROR "port 6613: the PC game's window is SDL3's (raylib is gone): PS2X_SDL3 must be ON")
        endif()
        set(PS2X_WINDOW_SDL3_ON TRUE)
    endif()

    if(PS2X_ENABLE_DEBUG_UI AND NOT PS2X_IS_ANDROID)
        FetchContent_Declare(
            imgui
            GIT_REPOSITORY https://github.com/ocornut/imgui.git
            GIT_TAG "v1.92.7-docking"
            GIT_SHALLOW TRUE
        )
        FetchContent_GetProperties(imgui)

        if(NOT imgui_POPULATED)
            FetchContent_Populate(imgui)
        endif()

        set(PS2X_IMGUI_SOURCE_DIR "${imgui_SOURCE_DIR}")

        add_library(imgui STATIC
            "${PS2X_IMGUI_SOURCE_DIR}/imgui.cpp"
            "${PS2X_IMGUI_SOURCE_DIR}/imgui_draw.cpp"
            "${PS2X_IMGUI_SOURCE_DIR}/imgui_tables.cpp"
            "${PS2X_IMGUI_SOURCE_DIR}/imgui_widgets.cpp"
            "${PS2X_IMGUI_SOURCE_DIR}/imgui_demo.cpp"
        )
        target_include_directories(imgui PUBLIC "${PS2X_IMGUI_SOURCE_DIR}")

        # port 6613: ImGui on the game's window through imgui's own SDL3 + OpenGL 3 backends (was rlImGui on raylib),
        # for the debug panel and the launcher; src/lib/platform/ps2x_imgui_sdl3.cpp is rlImGui's calls on them
        add_library(ps2x_imgui STATIC
            "${PS2X_IMGUI_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp"
            "${PS2X_IMGUI_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/src/lib/platform/ps2x_imgui_sdl3.cpp"
        )
        target_compile_features(ps2x_imgui PUBLIC cxx_std_20)
        target_link_libraries(ps2x_imgui PUBLIC imgui SDL3::SDL3-static)
    endif()
endif()

add_library(ps2_host_backend INTERFACE)

set(PS2X_DEFAULT_BOOT_ELF_DEFINE "")

if(PS2X_DEFAULT_BOOT_ELF)
    set(PS2X_DEFAULT_BOOT_ELF_DEFINE "${PS2X_DEFAULT_BOOT_ELF}")
    string(REPLACE "\\" "\\\\" PS2X_DEFAULT_BOOT_ELF_DEFINE "${PS2X_DEFAULT_BOOT_ELF_DEFINE}")
    string(REPLACE "\"" "\\\"" PS2X_DEFAULT_BOOT_ELF_DEFINE "${PS2X_DEFAULT_BOOT_ELF_DEFINE}")
endif()

if(PS2X_IS_VITA)
    set(PS2X_VITA_PREFIX "${PS2X_VITASDK}/arm-vita-eabi")
    set(PS2X_VITA_EXTRA_INCLUDE_DIRS "" CACHE STRING "Extra include directories for Vita host dependencies")
    set(PS2X_VITA_LIBRARY_DIR "${PS2X_VITA_PREFIX}/lib")
    set(PS2X_VITA_REQUIRED_LIBRARY_NAMES
        raylib
        SDL2
        OpenSLES
        taihen_stub
        SceAppMgr_stub
        SceCtrl_stub
        SceGxm_stub
        SceCommonDialog_stub
        SceLibKernel_stub
        SceAudio_stub
        SceTouch_stub
        SceHid_stub
        SceMotion_stub
        SceSysmodule_stub
        SceIofilemgr_stub
        SceNetCtl_stub
        SceNet_stub
        SceDisplay_stub
        SceAppUtil_stub
        SceAudioIn_stub
        ScePower_stub
        SceProcessmgr_stub
        SceIme_stub
        libIMGEGL_stub_weak
        libgpu_es4_ext_stub_weak
        libGLESv2_stub_weak
        libGL_stub_weak
        libGLESv1_CM_stub_weak
    )

    set(PS2X_VITA_INCLUDE_DIRS
        "${PS2X_VITA_PREFIX}/include"
    )

    foreach(PS2X_VITA_OPTIONAL_INCLUDE_DIR IN ITEMS
        "${PS2X_VITA_PREFIX}/include/raylib"
        "${PS2X_VITA_PREFIX}/include/SDL2")
        if(EXISTS "${PS2X_VITA_OPTIONAL_INCLUDE_DIR}")
            list(APPEND PS2X_VITA_INCLUDE_DIRS "${PS2X_VITA_OPTIONAL_INCLUDE_DIR}")
        endif()
    endforeach()

    if(PS2X_VITA_EXTRA_INCLUDE_DIRS)
        list(APPEND PS2X_VITA_INCLUDE_DIRS ${PS2X_VITA_EXTRA_INCLUDE_DIRS})
    endif()

    if(NOT EXISTS "${PS2X_VITA_PREFIX}/include/SDL2/SDL.h")
        message(FATAL_ERROR
            "Missing SDL2 headers under ${PS2X_VITA_PREFIX}/include/SDL2. "
            "Quenom/raylib-5.5-vita requires SDL2 with PVR support installed into VitaSDK.")
    endif()

    if(NOT EXISTS "${PS2X_VITA_LIBRARY_DIR}")
        message(FATAL_ERROR "Missing Vita library directory: ${PS2X_VITA_LIBRARY_DIR}")
    endif()

    function(ps2x_find_vita_library out_var library_name)
        string(MAKE_C_IDENTIFIER "${library_name}" library_id)
        set(cache_var "PS2X_VITA_LIB_${library_id}")

        find_library(${cache_var}
            NAMES "${library_name}" "${library_name}.a" "lib${library_name}.a"
            PATHS "${PS2X_VITA_LIBRARY_DIR}"
            NO_DEFAULT_PATH
        )

        if(NOT ${cache_var})
            message(FATAL_ERROR
                "Could not find Vita library '${library_name}' under ${PS2X_VITA_LIBRARY_DIR}. "
                "Install Quenom/raylib-5.5-vita and its SDL2/PVR dependencies into VitaSDK first.")
        endif()

        set(${out_var} "${${cache_var}}" PARENT_SCOPE)
    endfunction()

    set(PS2X_VITA_RESOLVED_LIBRARIES "")

    foreach(PS2X_VITA_LIBRARY_NAME IN LISTS PS2X_VITA_REQUIRED_LIBRARY_NAMES)
        ps2x_find_vita_library(PS2X_VITA_LIBRARY_PATH "${PS2X_VITA_LIBRARY_NAME}")
        list(APPEND PS2X_VITA_RESOLVED_LIBRARIES "${PS2X_VITA_LIBRARY_PATH}")
    endforeach()

    target_compile_definitions(ps2_host_backend INTERFACE PLATFORM_VITA)
    target_include_directories(ps2_host_backend INTERFACE ${PS2X_VITA_INCLUDE_DIRS})
    target_link_libraries(ps2_host_backend INTERFACE
        ${PS2X_VITA_RESOLVED_LIBRARIES}
        m
        c
        pthread
    )
elseif(PS2X_IS_ANDROID)
    target_link_libraries(ps2_host_backend INTERFACE raylib log android) # (port 6613: raylib for Android only)
endif()

if(PS2X_IS_ANDROID)
    set(PS2X_ENABLE_FFMPEG_DEFAULT OFF)
else()
    set(PS2X_ENABLE_FFMPEG_DEFAULT ON)
endif()

option(PS2X_ENABLE_FFMPEG "Enable FFmpeg-backed MPEG video decoding" ${PS2X_ENABLE_FFMPEG_DEFAULT})
# sho patch 0115: on Linux, FFmpeg's MPEG-2 decoder is built from source and linked in (no FFmpeg packages needed)
# sho-origins-native port 2200: on Windows with Clang (llvm-mingw) too: the prebuilt static FFmpeg is MSVC-only
if((CMAKE_SYSTEM_NAME STREQUAL "Linux" OR MINGW) AND NOT PS2X_IS_ANDROID)
    option(PS2X_FFMPEG_BUILTIN "Linux / llvm-mingw: build FFmpeg's MPEG-2 decoder from source and link it in (no FFmpeg packages needed)" ON)
else()
    set(PS2X_FFMPEG_BUILTIN OFF)
endif()
find_package(Threads)

if(NOT PS2X_ENABLE_FFMPEG)
    message(STATUS "FFmpeg disabled; MPEG video decode falls back to stub frames")
    add_library(ffmpeg INTERFACE)
elseif(WIN32 AND PS2X_STATIC_EXE AND NOT PS2X_FFMPEG_BUILTIN)
    # sho patch 0113: FFmpeg's static LGPL build (built with /MT, like the rest in this mode), linked into the .exe.
    # The game uses libavcodec (its MPEG-2 decoder), libswscale and libavutil; libavcodec also brings the codec
    # libraries it was built with (libvpx, libwebp, libjxl, brotli, zlib), all in the same download.
    include(ExternalProject)

    set(FFMPEG_PREBUILT_TAG "n7.1-241205")
    set(FFMPEG_PREBUILT_URL
        "https://github.com/System233/ffmpeg-msvc-prebuilt/releases/download/${FFMPEG_PREBUILT_TAG}/ffmpeg-${FFMPEG_PREBUILT_TAG}-lgpl-amd64-static.zip")
    set(FFMPEG_PREFIX_DIR "${CMAKE_BINARY_DIR}/ThirdParty/ffmpeg-static-prefix")
    set(FFMPEG_SOURCE_DIR "${FFMPEG_PREFIX_DIR}/src/ffmpeg_external")
    set(FFMPEG_INCLUDE_DIR "${FFMPEG_SOURCE_DIR}/include")
    set(FFMPEG_LIB_DIR "${FFMPEG_SOURCE_DIR}/lib")
    # in link order: FFmpeg's own, then what libavcodec.pc lists for it, except libvpx: that release's vpxmt.lib is
    # built for link-time code generation (/GL), which links only with the exact Visual C++ version that made it.
    # src/lib/ps2x_vpx_stubs.c stands in for it (the game only decodes MPEG-2).
    set(PS2X_FFMPEG_STATIC_LIBS
        libavcodec.a libswscale.a libswresample.a libavutil.a
        libwebpmux.lib libwebp.lib libsharpyuv.lib
        jxl.lib jxl_cms.lib jxl_threads.lib hwy.lib brotlienc.lib brotlidec.lib brotlicommon.lib zlib.lib)
    set(PS2X_FFMPEG_STATIC_PATHS "")
    foreach(lib IN LISTS PS2X_FFMPEG_STATIC_LIBS)
        list(APPEND PS2X_FFMPEG_STATIC_PATHS "${FFMPEG_LIB_DIR}/${lib}")
    endforeach()

    ExternalProject_Add(ffmpeg_external
        URL "${FFMPEG_PREBUILT_URL}"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        PREFIX "${FFMPEG_PREFIX_DIR}"
        CONFIGURE_COMMAND ""
        BUILD_COMMAND ""
        INSTALL_COMMAND ""
        BUILD_BYPRODUCTS ${PS2X_FFMPEG_STATIC_PATHS}
    )
    file(MAKE_DIRECTORY "${FFMPEG_INCLUDE_DIR}")

    add_library(ffmpeg INTERFACE)
    add_dependencies(ffmpeg ffmpeg_external)
    target_include_directories(ffmpeg INTERFACE "${FFMPEG_INCLUDE_DIR}")
    target_link_libraries(ffmpeg INTERFACE
        ${PS2X_FFMPEG_STATIC_PATHS}
        mfuuid strmiids ole32 user32 bcrypt secur32 ws2_32 advapi32 shell32
    )
    # no DLLs to copy (a cache entry left by an earlier DLL build would copy them again)
    unset(PS2X_FFMPEG_BIN_DIR CACHE)
    unset(PS2X_COPY_FFMPEG_DLLS_SCRIPT CACHE)
    set(PS2X_FFMPEG_VPX_STUBS ON)
    message(STATUS "FFmpeg: static (${FFMPEG_PREBUILT_TAG}), linked into the executable")
elseif(WIN32 AND NOT PS2X_FFMPEG_BUILTIN)
    include(ExternalProject)

    set(FFMPEG_PREBUILT_TAG "n7.1-241205")
    set(FFMPEG_PREBUILT_URL
        "https://github.com/System233/ffmpeg-msvc-prebuilt/releases/download/${FFMPEG_PREBUILT_TAG}/ffmpeg-${FFMPEG_PREBUILT_TAG}-lgpl-amd64-shared.zip")

    set(FFMPEG_PREFIX_DIR "${CMAKE_BINARY_DIR}/ThirdParty/ffmpeg-prefix")
    set(FFMPEG_SOURCE_DIR "${FFMPEG_PREFIX_DIR}/src/ffmpeg_external")
    set(FFMPEG_INCLUDE_DIR "${FFMPEG_SOURCE_DIR}/include")
    set(FFMPEG_LIB_DIR "${FFMPEG_SOURCE_DIR}/bin")
    set(FFMPEG_BIN_DIR "${FFMPEG_SOURCE_DIR}/bin")

    ExternalProject_Add(ffmpeg_external
        URL "${FFMPEG_PREBUILT_URL}"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        PREFIX "${FFMPEG_PREFIX_DIR}"
        CONFIGURE_COMMAND ""
        BUILD_COMMAND ""
        INSTALL_COMMAND ""
        BUILD_BYPRODUCTS
        "${FFMPEG_LIB_DIR}/avcodec.lib"
        "${FFMPEG_LIB_DIR}/avformat.lib"
        "${FFMPEG_LIB_DIR}/avutil.lib"
        "${FFMPEG_LIB_DIR}/swresample.lib"
        "${FFMPEG_LIB_DIR}/swscale.lib"
    )

    # Link against the import libraries shipped with the Windows DLLs.
    add_library(ffmpeg_avcodec STATIC IMPORTED GLOBAL)
    set_target_properties(ffmpeg_avcodec PROPERTIES
        IMPORTED_LOCATION "${FFMPEG_LIB_DIR}/avcodec.lib"
        INTERFACE_INCLUDE_DIRECTORIES "${FFMPEG_INCLUDE_DIR}"
    )
    add_dependencies(ffmpeg_avcodec ffmpeg_external)

    add_library(ffmpeg_avformat STATIC IMPORTED GLOBAL)
    set_target_properties(ffmpeg_avformat PROPERTIES
        IMPORTED_LOCATION "${FFMPEG_LIB_DIR}/avformat.lib"
        INTERFACE_INCLUDE_DIRECTORIES "${FFMPEG_INCLUDE_DIR}"
    )
    add_dependencies(ffmpeg_avformat ffmpeg_external)

    add_library(ffmpeg_avutil STATIC IMPORTED GLOBAL)
    set_target_properties(ffmpeg_avutil PROPERTIES
        IMPORTED_LOCATION "${FFMPEG_LIB_DIR}/avutil.lib"
        INTERFACE_INCLUDE_DIRECTORIES "${FFMPEG_INCLUDE_DIR}"
    )
    add_dependencies(ffmpeg_avutil ffmpeg_external)

    add_library(ffmpeg_swresample STATIC IMPORTED GLOBAL)
    set_target_properties(ffmpeg_swresample PROPERTIES
        IMPORTED_LOCATION "${FFMPEG_LIB_DIR}/swresample.lib"
        INTERFACE_INCLUDE_DIRECTORIES "${FFMPEG_INCLUDE_DIR}"
    )
    add_dependencies(ffmpeg_swresample ffmpeg_external)

    add_library(ffmpeg_swscale STATIC IMPORTED GLOBAL)
    set_target_properties(ffmpeg_swscale PROPERTIES
        IMPORTED_LOCATION "${FFMPEG_LIB_DIR}/swscale.lib"
        INTERFACE_INCLUDE_DIRECTORIES "${FFMPEG_INCLUDE_DIR}"
    )
    add_dependencies(ffmpeg_swscale ffmpeg_external)

    add_library(ffmpeg INTERFACE)
    target_link_libraries(ffmpeg INTERFACE
        ffmpeg_avcodec
        ffmpeg_avformat
        ffmpeg_avutil
        ffmpeg_swresample
        ffmpeg_swscale
        bcrypt
        secur32
        ws2_32
        user32
        advapi32
        ole32
        shell32
    )

    set(PS2X_FFMPEG_BIN_DIR "${FFMPEG_BIN_DIR}" CACHE INTERNAL "Directory containing FFmpeg runtime DLLs")
    set(PS2X_COPY_FFMPEG_DLLS_SCRIPT
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CopyFfmpegDlls.cmake"
        CACHE INTERNAL
        "Script used to stage FFmpeg runtime DLLs beside executables")
elseif(PS2X_FFMPEG_BUILTIN)
    # sho patch 0115 / sho-origins-native ports 2200, 2202: the bit of FFmpeg the game uses (the MPEG-2 decoder and
    # parser, libswscale), built from source and linked in: no FFmpeg packages or DLLs needed. Port 2203: built by
    # CMake itself (cmake/ffmpeg/FFmpegBuiltin.cmake) instead of FFmpeg's configure script and make, which can't
    # work in a folder with a space in its path. PS2X_FFMPEG_BUILTIN=OFF: the system's FFmpeg (pkg-config) on Linux.
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/ffmpeg/FFmpegBuiltin.cmake")
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET GLOBAL
        libavcodec
        libavformat
        libavutil
        libswresample
        libswscale
    )

    add_library(ffmpeg INTERFACE)
    target_link_libraries(ffmpeg INTERFACE PkgConfig::FFMPEG)
endif()

function(ps2x_stage_ffmpeg_runtime_dlls target_name)
    if(NOT WIN32)
        return()
    endif()

    if(NOT PS2X_FFMPEG_BIN_DIR OR NOT PS2X_COPY_FFMPEG_DLLS_SCRIPT)
        return()
    endif()

    if(TARGET ffmpeg_external)
        add_dependencies(${target_name} ffmpeg_external)
    endif()

    add_custom_command(
        TARGET ${target_name} POST_BUILD
        COMMAND "${CMAKE_COMMAND}"
        "-Dsource_dir=${PS2X_FFMPEG_BIN_DIR}"
        "-Ddest_dir=$<TARGET_FILE_DIR:${target_name}>"
        -P "${PS2X_COPY_FFMPEG_DLLS_SCRIPT}"
        VERBATIM
    )
endfunction()

add_library(ps2_runtime STATIC
    src/lib/game_overrides.cpp
    src/lib/gs/ps2_gif_arbiter.cpp
    src/lib/ps2_audio.cpp
    src/lib/ps2_audio_vag.cpp
    src/lib/gs/ps2_gs_memory.cpp
    src/lib/gs/gs_frontend.cpp
    src/lib/gs/gs_cpu_backend.cpp
    src/lib/gs/gs_gpu_backend.cpp
    src/lib/ps2_iop_host.cpp
    src/lib/ps2_memory.cpp
    src/lib/ps2_pad.cpp
    src/lib/ps2x_pad_host.cpp # port 6503
    src/lib/ps2_rom_device.cpp
    src/lib/ps2_vfs.cpp
    src/lib/ps2_iso.cpp
    src/lib/ps2_pak_v2.cpp
    src/lib/ps2_runtime.cpp
    src/lib/native/ps2x_lightpic_9990.c # port 9990: the torch light picture's depth first (plain C)
    src/lib/ps2x_crash.cpp
    src/lib/ps2x_names.cpp
    src/lib/ps2x_game_font.cpp
    src/lib/ps2x_hd_font.cpp
    src/lib/ps2x_hd_pics.cpp
    src/lib/ps2x_hd_bg.cpp
    src/lib/ps2x_sweep.cpp
    src/lib/ps2x_ui2d.cpp
    src/lib/ps2x_isopick.cpp
    src/lib/ps2x_save_files.cpp
    src/lib/ps2x_replay.cpp
    src/lib/ps2x_controls.cpp
    src/lib/ps2x_mouse_menu.cpp
    src/lib/platform/ps2x_gpu_list.cpp # port 6600: the graphics chips found, the GPU choice
    src/lib/platform/ps2x_gl_window.cpp # port 6601: the window's OpenGL bits (SDL3)
    src/lib/native/ps2x_gl46_13900.c # port 13900: OpenGL 4.6 asked first, older ones after (plain C)
    src/lib/ps2x_disc_files.cpp
    src/lib/ps2x_pc_paper.cpp
    src/lib/ps2x_save_list.cpp
    src/lib/ps2x_save_manage_9000.c # sho port 9000: name / copy / delete saves in the save list (plain C)
    src/lib/ps2x_save_hint_13000.c # sho port 13000: the save list's button sets at exact places (plain C)
    src/lib/ps2x_vram.cpp # sho port 5302: video memory for the FPS counter
    src/lib/ps2x_mem_5900.cpp # sho port 5900: RAM by kind for the FPS counter and the log
    src/lib/ps2x_mem_count_5910.cpp # sho port 5910: the program's own C++ and librw memory counted
    src/lib/ps2_vif1_interpreter.cpp
    src/lib/vu/ps2_vu1_core.cpp
    src/lib/vu/ps2_vu1_blocks_00.cpp
    src/lib/vu/ps2_vu1_blocks_01.cpp
    src/lib/vu/ps2_vu1_blocks_02.cpp
    src/lib/vu/ps2_vu1_blocks_03.cpp
    src/lib/vu/ps2_vu1_blocks_04.cpp
    src/lib/vu/ps2_vu1_blocks_05.cpp
    src/lib/vu/ps2_vu1_blocks_06.cpp
    src/lib/vu/ps2_vu1_blocks_07.cpp
    src/lib/vu/ps2_vu1_blocks_08.cpp
    src/lib/vu/ps2_vu1_blocks_09.cpp
    src/lib/vu/ps2_vu1_blocks_10.cpp
    src/lib/vu/ps2_vu1_blocks_11.cpp
    src/lib/vu/ps2_vu1_blocks_12.cpp
    src/lib/vu/ps2_vu1_blocks_13.cpp
    src/lib/vu/ps2_vu1_blocks_14.cpp
    src/lib/vu/ps2_vu1_blocks_15.cpp
    src/lib/vu/ps2_vu1_upper.cpp
    src/lib/vu/ps2_vu1_lower.cpp
    src/lib/native/ps2x_mem_9700.c # port 9700: the PS2 memories zeroed from the system (+ 9701 code page check)
    src/lib/native/ps2x_clock.cpp src/lib/native/ps2x_stall_8153.c # sho patch 4840: the game's own clock
    src/lib/native/ps2x_split_8900.c # sho patch 8900: window frame split (log only)
    src/lib/native/ps2x_snd_9500.c src/lib/ps2x_snd_glue_9500.cpp # port 9500: native sound (RWA / LIBSD / SDRDRV)
    src/lib/native/ps2x_disc_9850.c # port 9850: disc reading fully native (RTFSSIOP / CDVDSTM not on the IOP)
    src/lib/native/ps2x_drive_13200.c # port 13200: a PS2 disc in the PC's DVD drive (+ 13201 the disc read test)
    src/lib/native/ps2x_draw_9600.c # port 9600: the game's 3D to the PC renderer only (PS2 pipe not run)
    src/lib/native/ps2x_glstate_9602.c # port 9602: OpenGL state kept as it is set (not asked of the driver)
    src/lib/native/ps2x_malloc_9715.c # port 9715: the game's malloc in plain C
    src/lib/native/ps2x_calls_9900.c # port 9900: the game functions the PC watches (9901's fast lane)
    src/lib/native/ps2x_introfog_10300.c # port 10300: the intro road's fog sheets as the town's (plain C)
    src/lib/native/ps2x_fogamount_12309.c # port 12309: FOG AMOUNT (plain C)
    src/lib/native/ps2x_ao_11700.c # port 11700: AMBIENT OCCLUSION (plain C)
    src/lib/native/ps2x_scenefx_11710.c # port 11710: the scene effects base (plain C)
    src/lib/native/ps2x_ssr_11720.c # port 11720: REFLECTIONS (plain C)
    src/lib/native/ps2x_grade_11730.c # port 11730: COLOR GRADING (plain C)
    src/lib/native/ps2x_aniso_11740.c # port 11740: TEXTURE FILTERING (plain C)
    src/lib/native/ps2x_sharpen_11750.c # port 11750: SHARPENING (plain C)
    src/lib/native/ps2x_texq_11760.c # port 11760: TEXTURE QUALITY (plain C)
    src/lib/native/ps2x_detail_11770.c # port 11770: SURFACE DETAIL (plain C)
    src/lib/native/ps2x_round_11780.c # port 11780: MODEL ROUNDING (plain C)
    src/lib/native/ps2x_volfog_11790.c # port 11790: the fog volume: VOLUMETRIC FOG, FOG STYLE, DISTANCE FOG QUALITY (plain C)
    src/lib/native/ps2x_weather_11791.c # port 11791: FALLING ASH, BLOOD RAIN (plain C)
    src/lib/native/ps2x_hdr_11792.c # port 11792: HDR OUTPUT (plain C; the window plumbing in gfx/ps2x_vk.cpp)
    src/lib/native/ps2x_dof_11793.c # port 11793: CUTSCENE DEPTH OF FIELD (plain C)
    src/lib/native/ps2x_fov_11794.c # port 11794: FIELD OF VIEW (plain C)
    src/lib/native/ps2x_fog_12304.c # ports 12304 / 12305: GROUND FOG, LIGHTS IN FOG (plain C)
    src/lib/native/ps2x_savebak_12500.c # port 12500: SAVE BACKUPS (plain C setting)
    src/lib/native/ps2x_volume_12501.c # port 12501: MUSIC / EFFECTS / CUTSCENE VOLUME, MUTE IN BACKGROUND (plain C)
    src/lib/native/ps2x_options_14502.c # port 14502: the game's OPTIONS screen rearranged (plain C)
    src/lib/native/ps2x_options_14506.c # port 14506: the game's own volume sliders on OPTIONS (plain C)
    src/lib/native/ps2x_text_12502.c src/lib/ps2x_text_glue_12502.cpp # port 12502: SUBTITLE SIZE / BACKGROUND, COLOUR HELP
    src/lib/native/ps2x_preset_12503.c # port 12503: PRESET, PERFORMANCE OVERLAY (plain C)
    src/lib/native/ps2x_live_12700.c # port 12700: PSP settings switched while playing (plain C)
    src/lib/native/ps2x_nightmare_13101.c # port 13101: DIFFICULTY NORMAL / NIGHTMARE (plain C)
    src/lib/native/ps2x_music_13104.c # port 13104: MUSIC PLAYER (plain C)
    src/lib/native/ps2x_survival_13103.c # port 13103: GAME MODE SURVIVAL (plain C)
    src/lib/native/ps2x_modes_13102.c # port 13102: GAME MODE / BOSS RUSH (plain C)
    src/lib/native/ps2x_sysunlock_13105.c # port 13105: UNLOCKABLES system save (plain C)
    src/lib/native/ps2x_model_13116.c # port 13116: MODEL VIEWER's item list (plain C)
    src/lib/native/ps2x_ngplus_13100.c src/lib/ps2x_extras_glue_13100.cpp # port 13100: NEW GAME PLUS (plain C) + the Extras page's game hooks
    src/lib/native/ps2x_rando_13700.c src/lib/ps2x_rando_glue_13700.cpp # port 13700: RANDOMIZER (plain C) + its game hooks
    src/lib/native/sho_libc_9903.c # port 9903: the game's C library and string helpers in plain C
    src/lib/native/ps2x_jobs_9970.c # port 9970: worker threads with their own arenas (the job system)
    src/lib/native/ps2x_cpu_9980.c # port 9980: CPU time by thread and by part (log + Tracy)
    src/lib/native/ps2x_prof_12900.c # port 12900: sampling profiler, top functions per thread in the log
    src/lib/native/ps2x_memmap_12903.c # port 12903: RAM by owner on Linux (/proc/self/smaps) in the log
    src/lib/native/ps2x_drawsplit_12905.c # port 12905: per-draw CPU split, values left the same, instancing candidates (log only)
    src/lib/native/ps2x_lang_10000.c # port 10000: LANGUAGE to and from Japanese while the game runs (plain C)
    src/lib/native/ps2x_readback_10100.c # port 10100: pixel checks read back from the GPU without waiting (plain C)
    src/lib/native/ps2x_rcalls_10500.c # port 10500: the universal drawing calls (no renderer's own functions above the renderers)
    src/lib/native/ps2x_alphasplit_10102.c # port 10102: the alpha pass's CPU time in parts (log only, plain C)
    src/lib/native/ps2x_stream_10105.c # port 10105: unkept vertices into a ring of small GPU buffers (plain C)
    src/lib/native/ps2x_heaproom_11405.c # port 11405: the game heap has no PS2 limit (plain C)
    src/lib/native/ps2x_limits_12100.c # port 12100: no PS2 size limits left in the native pieces (plain C)
    src/lib/native/ps2x_rooms_11000.c # port 11000: every room in LEVEL SELECT (plain C)
    src/lib/native/ps2x_nullclump_11402.c # port 11402: items with no part model logged (plain C)
    src/lib/native/ps2x_hwuse_12400.c # port 12400: who still uses the scratchpad, VU0, VU1, sound voices (plain C, log only)
    src/lib/native/ps2x_allocs_12401.c # port 12401: what is asked for per frame, PC and game (plain C, log only)
    src/lib/native/ps2x_smooth_12406.c # port 12406: wall normals smoothed with big arrays (plain C)
    src/lib/native/ps2x_texnames_12416.c # port 12416: the model loader's texture name list (plain C)
    src/lib/native/ps2x_vu0rec_12421.c # port 12421: VU0 program run recorder (test tool, plain C)
    src/lib/native/ps2x_vu0_12423.c # port 12423: the VU0 programs the game runs, in plain C
    src/lib/native/ps2x_clonefail_11403.c # port 11403: an RpClumpClone that gives NULL logged (plain C)
    src/lib/native/ps2x_mapjoin_11900.c # port 11900: the map screen's tiles joined into whole map pictures (plain C)
    src/lib/native/ps2x_maplabels_11901.c # port 11901: the map screen's words drawn sharp (plain C)
    src/lib/native/ps2x_texcheck_11004.c # port 11004: the stale texture check (plain C, log only)
    src/lib/native/ps2x_rec_12600.c # port 12600: the frame recorder (a debug tool, off unless asked; plain C)
    src/lib/native/ps2x_spot_12603.c # port 12603: bug spots (a debug tool; plain C)
    src/lib/native/ps2x_dbg_12800.c # port 12800: the in-game debugger's switches (all off unless the debug tools ask; plain C)
    src/lib/vu0native/vu0_native.cpp # sho patch 4839: the game's VU0 programs as C++
    src/lib/vu0native/vu0_programs_A.cpp
    src/lib/vu0native/vu0_programs_AR.cpp
    src/lib/vu0native/vu0_programs_B.cpp
    src/lib/native/ps2x_joinkeep_10106.c # port 10106: joined see-through draws kept between pictures (plain C)
    src/lib/native/ps2x_mirror_10108.c # port 10108: a mirror's reflected half only where it shows through the glass (plain C)
    src/lib/native/ps2x_seam_10801.c # port 10801: breakable pieces fitted into the level's hole (plain C)
    src/lib/native/ps2x_weld_10808.c # port 10808: breakable floor welded as one piece (plain C)
    src/lib/native/ps2x_spawnreach_12000.c # port 12000: enemy spawn ring follows RENDER DISTANCE (plain C)
    src/lib/games_database.cpp
    src/lib/native/ps2x_rubble_14700.c # port 14700: rubble yard holes and black spots in the level data (plain C)
)
target_sources(ps2_runtime PRIVATE src/lib/native/ps2x_seam_12310.c) # port 12310: the gates' seams and the sign's texture measured (log only, plain C)
if(PS2X_FFMPEG_VPX_STUBS) # sho patch 0113
    target_sources(ps2_runtime PRIVATE src/lib/ps2x_vpx_stubs.c)
endif()
target_sources(ps2_runtime PRIVATE src/lib/native/ps2x_shader_bake_10111.c) # port 10111: start-up switches written into the lit shader as constants (plain C)
target_sources(ps2_runtime PRIVATE src/lib/native/ps2x_iopwait_10112.c) # port 10112: the IOP's thread sleeps between steps instead of spinning (plain C)
target_sources(ps2_runtime PRIVATE src/lib/native/ps2x_mods_13300.c) # port 13300: the mod loader (mods\<mod>\mod.ini, mods\mod_order.txt; plain C)
target_sources(ps2_runtime PRIVATE src/lib/native/ps2x_modarc_13302.c) # port 13302: single files inside SH.ARC from mods (plain C)

if(PS2X_ENABLE_RUNTIME_LOGS)
    target_compile_definitions(ps2_runtime PUBLIC
        PS2_RUNTIME_LOGS=1
    )
endif()

if(PS2X_ENABLE_AGRESSIVE_LOGS)
    target_compile_definitions(ps2_runtime PUBLIC
        AGRESSIVE_LOGS=1
        PS2_FUNCTION_LOG_TRACKER=1
    )
endif()

if(PS2X_ENABLE_IOP_RPC_TRACE)
    target_compile_definitions(ps2_runtime PUBLIC
        PS2X_ENABLE_IOP_RPC_TRACE=1
    )
else()
    target_compile_definitions(ps2_runtime PUBLIC
        PS2X_ENABLE_IOP_RPC_TRACE=0
    )
endif()

if(PS2X_STRICT_RETURN_DIAGNOSTICS)
    target_compile_definitions(ps2_runtime PUBLIC
        PS2X_STRICT_RETURN_DIAGNOSTICS=1
    )
endif()

target_compile_definitions(ps2_runtime PRIVATE
    PS2X_HAS_FFMPEG=$<BOOL:${PS2X_ENABLE_FFMPEG}>
)

file(GLOB_RECURSE KERNEL_SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lib/Kernel/*.cpp"
)

target_sources(ps2_runtime PRIVATE
    ${KERNEL_SRC_FILES}
)

# port 2134: the game's Im2D calls recorded (its own block, so the source list above stays as other ports expect it)
target_sources(ps2_runtime PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/lib/ps2x_ui2d_calls.cpp
)

file(GLOB RUNNER_SRC_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/runner/*.cpp"
)

set(RUNNER_MAIN_CPP "${CMAKE_CURRENT_SOURCE_DIR}/src/runner/main.cpp")
set(ROOT_MAIN_CPP "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

if(EXISTS "${RUNNER_MAIN_CPP}")
    list(APPEND RUNNER_SRC_FILES "${RUNNER_MAIN_CPP}")
elseif(EXISTS "${ROOT_MAIN_CPP}")
    list(APPEND RUNNER_SRC_FILES "${ROOT_MAIN_CPP}")
endif()

# sho-decomp-clean port 5548: THE GAME WITHOUT THE RECOMPILED CODE (build.bat NORECOMP=1). Every game function runs
# hand-written (decomp/src), so PS2Recomp's generated function files are left out: cmake/native_only_5548.py
# writes a function table with the 125 library stub wrappers (pc = ra; ps2_stubs::X) still compiled and a stand-in
# at every other function start that stops the game with a log line if reached (the hand-written function takes
# the slot at start). The census (5546b + 5547, Ally 12-03 10:52 AM CT) found no recompiled code reached in 5 runs.
# Off (default): as before.
option(PS2X_NO_RECOMPILED "Leave PS2Recomp's recompiled game code out (hand-written code only, port 5548)" OFF)
if(PS2X_NO_RECOMPILED)
    if(NOT PS2X_DECOMP_DIR)
        message(FATAL_ERROR "port 5548: PS2X_NO_RECOMPILED needs the hand-written game code (PS2X_DECOMP_DIR, build.bat DECOMP=1)")
    endif()
    # sho-decomp-clean port 5554: the function table is our own file (decomp/runtime/ps2x_native_table_5554.cpp, built
    # with PS2X_NATIVE_TABLE_5554): nothing from PS2Recomp's src/runner is read or compiled but main.cpp.
    # -DPS2X_NATIVE_TABLE=OFF: 5548's generator as before.
    option(PS2X_NATIVE_TABLE "NORECOMP: the function table from decomp/runtime (port 5554) instead of src/runner" ON)
endif()
if(PS2X_NO_RECOMPILED AND PS2X_NATIVE_TABLE)
    message(STATUS "port 5554: the function table comes from decomp/runtime/ps2x_native_table_5554.cpp (no src/runner)")
    set(RUNNER_SRC_FILES "")
    if(EXISTS "${RUNNER_MAIN_CPP}")
        list(APPEND RUNNER_SRC_FILES "${RUNNER_MAIN_CPP}")
    elseif(EXISTS "${ROOT_MAIN_CPP}")
        list(APPEND RUNNER_SRC_FILES "${ROOT_MAIN_CPP}")
    endif()
elseif(PS2X_NO_RECOMPILED)
    find_package(Python3 COMPONENTS Interpreter)
    if(NOT Python3_Interpreter_FOUND)
        message(FATAL_ERROR "port 5548: PS2X_NO_RECOMPILED needs Python (pass -DPython3_EXECUTABLE=<python.exe>)")
    endif()
    set(PS2X_5548_OUT "${CMAKE_CURRENT_BINARY_DIR}/native_only_5548")
    execute_process(
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/cmake/native_only_5548.py" src/runner "${PS2X_5548_OUT}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        RESULT_VARIABLE PS2X_5548_RESULT
        OUTPUT_VARIABLE PS2X_5548_OUTPUT
        OUTPUT_STRIP_TRAILING_WHITESPACE)
    if(NOT PS2X_5548_RESULT EQUAL 0)
        message(FATAL_ERROR "port 5548: cmake/native_only_5548.py failed (${PS2X_5548_RESULT})")
    endif()
    message(STATUS "${PS2X_5548_OUTPUT}")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/runner/register_functions.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/native_only_5548.py")
    file(STRINGS "${PS2X_5548_OUT}/runner_keep_5548.txt" PS2X_5548_KEEP)
    set(RUNNER_SRC_FILES "")
    foreach(PS2X_5548_FILE IN LISTS PS2X_5548_KEEP)
        list(APPEND RUNNER_SRC_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/runner/${PS2X_5548_FILE}")
    endforeach()
    list(APPEND RUNNER_SRC_FILES "${PS2X_5548_OUT}/register_native_5548.cpp")
    set_source_files_properties("${PS2X_5548_OUT}/register_native_5548.cpp" PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)
    if(EXISTS "${RUNNER_MAIN_CPP}")
        list(APPEND RUNNER_SRC_FILES "${RUNNER_MAIN_CPP}")
    elseif(EXISTS "${ROOT_MAIN_CPP}")
        list(APPEND RUNNER_SRC_FILES "${ROOT_MAIN_CPP}")
    endif()
endif()

# port 6661: the discrete-GPU exports (6600: NvOptimusEnablement / AmdPowerXpressRequestHighPerformance) in sho.exe
# whatever the runner list above kept: 5548 / 5554 (NORECOMP, the default since PS2Recomp went) rebuild that list
# with main.cpp alone, so the file was left out and the laptop's sho.exe ran on the Intel chip (12-05)
set(PS2X_FAST_GPU_6600 "${CMAKE_CURRENT_SOURCE_DIR}/src/runner/ps2x_fast_gpu_6600.cpp")
if(WIN32 AND EXISTS "${PS2X_FAST_GPU_6600}" AND NOT "${PS2X_FAST_GPU_6600}" IN_LIST RUNNER_SRC_FILES)
    list(APPEND RUNNER_SRC_FILES "${PS2X_FAST_GPU_6600}")
endif()

if(PS2X_IS_ANDROID)
    add_library(sho_game SHARED
        ${RUNNER_SRC_FILES}
    )

    target_link_options(sho_game PRIVATE "-Wl,--undefined=ANativeActivity_onCreate")
else()
    add_executable(sho_game
        ${RUNNER_SRC_FILES}
    )
endif()

# sho patch 0074: an icon for the executable (Explorer, the taskbar and the window: GLFW looks for "GLFW_ICON")
set(PS2X_APP_ICON "" CACHE FILEPATH "A .ico file to build into sho_game on Windows")
if(WIN32 AND PS2X_APP_ICON AND EXISTS "${PS2X_APP_ICON}")
    file(TO_CMAKE_PATH "${PS2X_APP_ICON}" PS2X_APP_ICON_PATH)
    file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/ps2x_app_icon.rc"
         CONTENT "GLFW_ICON ICON \"@PS2X_APP_ICON_PATH@\"\n" @ONLY)
    target_sources(sho_game PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/ps2x_app_icon.rc")
    set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/ps2x_app_icon.rc" PROPERTIES OBJECT_DEPENDS "${PS2X_APP_ICON}")
endif()

# sho patch 0102 (header firewall): the recompiled game code includes ps2_guest.h (the runtime as the game code sees
# it), not ps2_runtime.h, and is built with that as its precompiled header. The runner's own host code (main.cpp,
# the debug panel, the Vita / Android glue) uses the whole runtime: it is kept out of that PCH and of the unity
# batches.
set(PS2X_RUNNER_HOST_SOURCES
    "${RUNNER_MAIN_CPP}"
    "${ROOT_MAIN_CPP}"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lib/ps2_debug_panel.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lib/ps2_vita_runtime.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/lib/ps2_android_runtime.cpp"
)
set_source_files_properties(${PS2X_RUNNER_HOST_SOURCES} PROPERTIES
    SKIP_PRECOMPILE_HEADERS ON
    SKIP_UNITY_BUILD_INCLUSION ON
)

if(PS2X_ENABLE_RUNNER_UNITY_BUILD)
    # sho patch 0061: stable unity batches. CMake's batch mode fills the batches in source order, so a generated
    # file added, removed or renamed (a function split differently, a new binding) shifts every batch after it
    # and all of those compile again. Here each file is placed by a hash of its name: only the batch that
    # actually gained, lost or changed a file recompiles. Batches average PS2X_RUNNER_UNITY_BUILD_BATCH_SIZE
    # files (the largest about twice that).
    set_target_properties(sho_game PROPERTIES
        UNITY_BUILD ON
        UNITY_BUILD_MODE GROUP
    )
    list(LENGTH RUNNER_SRC_FILES PS2X_RUNNER_SRC_COUNT)
    math(EXPR PS2X_RUNNER_GROUPS
         "(${PS2X_RUNNER_SRC_COUNT} + ${PS2X_RUNNER_UNITY_BUILD_BATCH_SIZE} - 1) / ${PS2X_RUNNER_UNITY_BUILD_BATCH_SIZE}")
    if(PS2X_RUNNER_GROUPS LESS 1)
        set(PS2X_RUNNER_GROUPS 1)
    endif()
    set(PS2X_RUNNER_GROUPS_USED "")
    foreach(PS2X_RUNNER_SRC IN LISTS RUNNER_SRC_FILES)
        if(PS2X_RUNNER_SRC IN_LIST PS2X_RUNNER_HOST_SOURCES) # sho patch 0102
            continue()
        endif()
        get_filename_component(PS2X_RUNNER_SRC_NAME "${PS2X_RUNNER_SRC}" NAME)
        string(MD5 PS2X_RUNNER_SRC_HASH "${PS2X_RUNNER_SRC_NAME}")
        string(SUBSTRING "${PS2X_RUNNER_SRC_HASH}" 0 7 PS2X_RUNNER_SRC_HASH)
        math(EXPR PS2X_RUNNER_SRC_GROUP "0x${PS2X_RUNNER_SRC_HASH} % ${PS2X_RUNNER_GROUPS}")
        list(APPEND PS2X_RUNNER_GROUP_${PS2X_RUNNER_SRC_GROUP} "${PS2X_RUNNER_SRC}")
        list(APPEND PS2X_RUNNER_GROUPS_USED "${PS2X_RUNNER_SRC_GROUP}")
    endforeach()
    list(REMOVE_DUPLICATES PS2X_RUNNER_GROUPS_USED)
    foreach(PS2X_RUNNER_SRC_GROUP IN LISTS PS2X_RUNNER_GROUPS_USED)
        set_source_files_properties(${PS2X_RUNNER_GROUP_${PS2X_RUNNER_SRC_GROUP}}
                                    PROPERTIES UNITY_GROUP "g${PS2X_RUNNER_SRC_GROUP}")
    endforeach()
    message(STATUS "sho_game: ${PS2X_RUNNER_SRC_COUNT} files in ${PS2X_RUNNER_GROUPS} unity batches")
endif()

if(PS2X_ENABLE_RUNNER_PCH)
    # sho patch 0102: the game code's headers (ps2_guest.h first: it must come before ps2_runtime_macros.h)
    set(PS2X_RUNNER_PCH_HEADERS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/ps2_guest.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/ps2_runtime_macros.h"
    )

    foreach(PS2X_RUNNER_GENERATED_HEADER IN ITEMS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/ps2_game_functions.h"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/ps2_recompiled_stubs.h")
        if(EXISTS "${PS2X_RUNNER_GENERATED_HEADER}")
            list(APPEND PS2X_RUNNER_PCH_HEADERS "${PS2X_RUNNER_GENERATED_HEADER}")
        endif()
    endforeach()

    list(APPEND PS2X_RUNNER_PCH_HEADERS
        "${CMAKE_CURRENT_SOURCE_DIR}/include/ps2_guest_calls.h"
    )

    target_precompile_headers(sho_game PRIVATE ${PS2X_RUNNER_PCH_HEADERS})
endif()

if(PS2X_DEFAULT_BOOT_ELF_DEFINE)
    target_compile_definitions(sho_game PRIVATE
        PS2X_DEFAULT_BOOT_ELF="${PS2X_DEFAULT_BOOT_ELF_DEFINE}"
    )
endif()

if(MSVC)
    target_compile_options(sho_game PRIVATE /FS)
endif()

# sho patch 0063: compiles admitted by free memory (src/tools/ps2x_memgate.cpp), so the build can run one job
# per CPU thread without running the PC out of RAM. The gate goes in front of every compile of the runtime and
# the generated game code; whoever builds those targets must build ps2x_memgate first (recomp.bat does).
option(PS2X_RUNNER_MEMGATE "Windows: start each compile of the game code only when memory allows (one job per thread is then safe)" ON)
if(PS2X_RUNNER_MEMGATE AND WIN32 AND NOT PS2X_IS_ANDROID)
    add_executable(ps2x_memgate src/tools/ps2x_memgate.cpp)
    set_target_properties(ps2x_memgate PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/memgate"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/memgate"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/memgate"
        RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/memgate"
        RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_BINARY_DIR}/memgate"
        UNITY_BUILD OFF
        INTERPROCEDURAL_OPTIMIZATION OFF
    )
    target_link_libraries(ps2x_memgate PRIVATE psapi)
    set(PS2X_MEMGATE_LAUNCHER "${CMAKE_BINARY_DIR}/memgate/ps2x_memgate.exe")
    if(CMAKE_CXX_COMPILER_LAUNCHER)
        list(APPEND PS2X_MEMGATE_LAUNCHER ${CMAKE_CXX_COMPILER_LAUNCHER})
    endif()
    set_target_properties(sho_game ps2_runtime PROPERTIES CXX_COMPILER_LAUNCHER "${PS2X_MEMGATE_LAUNCHER}")
    message(STATUS "ps2x_memgate in front of the runtime and game-code compiles (build it first)")
endif()

target_include_directories(ps2_runtime PRIVATE "${SHO_VERSION_INCLUDE_DIR}") # port 8800: sho_version_8800.h
target_include_directories(ps2_runtime PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src/lib/Kernel
)

target_link_libraries(ps2_runtime PUBLIC ps2_host_backend ffmpeg ps2_iop)
target_link_libraries(ps2_runtime PUBLIC ${CMAKE_DL_LIBS}) # port 6600: ps2x_gpu_list.cpp opens libvulkan for the chips' names (Linux)
if(PS2X_WINDOW_SDL3_ON) # port 6601: ps2x_gl_window.cpp on SDL3 (port 6613: the whole window layer is SDL3's)
    target_compile_definitions(ps2_runtime PRIVATE PS2X_SDL3_WINDOW=1)
    target_link_libraries(ps2_runtime PUBLIC SDL3::SDL3-static)
    # port 6613: the drawing layer (gfx/ps2x_gfx.h) on our own OpenGL code, the window layer (platform/ps2x_app.h)
    # on our own SDL3 code: no raylib
    target_sources(ps2_runtime PRIVATE
        src/lib/gfx/ps2x_gfx_ogl_core.cpp
        src/lib/gfx/ps2x_gfx_ogl.cpp
        src/lib/platform/ps2x_app_sdl3.cpp)
    # port 6620-6622: RENDERER VULKAN (DIRECTX 12: 6627): the drawing layer's OpenGL calls answered on SDL_GPU
    # (src/lib/gfx/ps2x_glgpu.cpp), its GLSL shaders made into SPIR-V by glslang (ps2x_glgpu_shader.cpp). glslang is
    # fetched once (pinned release tag) and built static, the GLSL front end and SPIR-V writer only (no HLSL, no
    # optimiser, no tools). The launcher stays on OpenGL. PS2X_GLGPU=OFF: not built (RENDERER is OPENGL whatever is chosen).
    option(PS2X_GLGPU "RENDERER VULKAN through SDL_GPU (ports 6620-6622)" ON)
    if(PS2X_GLGPU)
        set(ENABLE_HLSL OFF CACHE BOOL "" FORCE)
        set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
        set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
        set(ENABLE_GLSLANG_JS OFF CACHE BOOL "" FORCE)
        set(ENABLE_SPVREMAPPER OFF CACHE BOOL "" FORCE)
        set(ENABLE_CTEST OFF CACHE BOOL "" FORCE)
        set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
        set(GLSLANG_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
        set(BUILD_EXTERNAL OFF CACHE BOOL "" FORCE)
        set(BUILD_WERROR OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(ps2x_glslang
            GIT_REPOSITORY https://github.com/KhronosGroup/glslang.git
            GIT_TAG 16.5.0
            GIT_SHALLOW TRUE)
        set(PS2X_SAVED_BUILD_SHARED_LIBS ${BUILD_SHARED_LIBS})
        set(BUILD_SHARED_LIBS OFF)
        FetchContent_MakeAvailable(ps2x_glslang)
        # port 6627: DIRECTX 12: SPIRV-Cross (pinned tag, static; core + GLSL + HLSL writers only) makes HLSL of the
        # SPIR-V; Windows' own d3dcompiler_47.dll makes that DXBC at run time (nothing more shipped)
        set(SPIRV_CROSS_CLI OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_ENABLE_C_API OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_ENABLE_MSL OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_ENABLE_CPP OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_ENABLE_REFLECT OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_ENABLE_UTIL OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_SHARED OFF CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_STATIC ON CACHE BOOL "" FORCE)
        set(SPIRV_CROSS_SKIP_INSTALL ON CACHE BOOL "" FORCE)
        FetchContent_Declare(ps2x_spirv_cross
            GIT_REPOSITORY https://github.com/KhronosGroup/SPIRV-Cross.git
            GIT_TAG vulkan-sdk-1.4.363.0
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(ps2x_spirv_cross)
        set(BUILD_SHARED_LIBS ${PS2X_SAVED_BUILD_SHARED_LIBS})
        target_sources(ps2_runtime PRIVATE
            src/lib/gfx/ps2x_glgpu.cpp
            src/lib/gfx/ps2x_glgpu_shader.cpp
            src/lib/gfx/ps2x_glgpu_hlsl.cpp
            src/lib/gfx/ps2x_glgpu_sm3.cpp # port 6650: DIRECTX 9's shaders (shader model 3)
            src/lib/gfx/ps2x_gpu9.cpp)     # port 6650: DIRECTX 9 (Direct3D 9Ex, opened at run time; Windows only)
        target_compile_definitions(ps2_runtime PRIVATE PS2X_GLGPU=1)
        target_link_libraries(ps2_runtime PUBLIC glslang::glslang glslang::SPIRV glslang::glslang-default-resource-limits
            spirv-cross-hlsl spirv-cross-glsl spirv-cross-core)
        # port 8501: RENDERER VULKAN drawn by our own Vulkan code (no OpenGL underneath; sho_pc.ini vulkan_native=1 for
        # now). Only Vulkan's headers are fetched (pinned tag, the same as SPIRV-Cross's); the Vulkan loader is the
        # driver's own (vulkan-1.dll / libvulkan.so.1), opened by SDL at run time: nothing more shipped or linked.
        FetchContent_Declare(ps2x_vulkan_headers
            GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
            GIT_TAG vulkan-sdk-1.4.363.0
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(ps2x_vulkan_headers)
        target_link_libraries(ps2_runtime PRIVATE Vulkan::Headers)
        target_sources(ps2_runtime PRIVATE
            src/lib/gfx/ps2x_vk.cpp       # port 8501: the Vulkan device, window, frames, memory, pipeline cache
            src/lib/gfx/ps2x_gfx_vk.cpp   # port 8501: the drawing layer (ps2x_gfx.h) on Vulkan
            src/lib/native/ps2x_render.c src/lib/native/ps2x_render_gl.c # port 8502: the shared renderer base (plain C)
            src/lib/native/ps2x_render_glapi.c # port 8503: librw's OpenGL answered on the base
            src/lib/gfx/ps2x_render_d3d9.cpp) # port 10513: DIRECTX 9 as the shared base's own backend
    else()
        target_sources(ps2_runtime PRIVATE src/lib/gfx/ps2x_gfx_vk_off.cpp # port 8501: no Vulkan backend (never on)
            src/lib/native/ps2x_render.c src/lib/native/ps2x_render_gl.c src/lib/native/ps2x_render_glapi.c # port 8502/8503
            src/lib/gfx/ps2x_render_d3d9.cpp) # port 10513 (no DIRECTX 9 in this build: stubs only)
    endif()
    # port 6629: the Tracy profiler (a debug tool): PS2X_TRACY=ON (build_log.bat: set TRACY=1) builds its client into
    # the game, fetched once at a pinned release tag; it sends nothing until the Tracy viewer of the same version (0.13.1)
    # connects (on demand). OFF (the default, and every release build): not fetched, not built, the zones are nothing.
    option(PS2X_TRACY "Tracy profiler zones (debug tool, off for release)" OFF)
    if(PS2X_TRACY)
        set(TRACY_ENABLE ON CACHE BOOL "" FORCE)
        set(TRACY_ON_DEMAND ON CACHE BOOL "" FORCE)
        set(TRACY_STATIC ON CACHE BOOL "" FORCE)
        # port 8400 (performance review): the Tracy build listens on this PC only (127.0.0.1), so Windows' firewall
        # never asks; the viewer on the same PC connects as before. Its sampling (sho_tracy.exe run as administrator)
        # names the game's functions: function and line tables in CodeView form and a sho.pdb beside the exe (lld),
        # which Windows' DbgHelp reads. Only in Tracy builds; a normal build is unchanged.
        set(TRACY_ONLY_LOCALHOST ON CACHE BOOL "" FORCE)
        if(WIN32 AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
            target_compile_options(ps2_runtime PUBLIC -gline-tables-only -gcodeview)
            target_link_options(ps2_runtime PUBLIC -Wl,--pdb=)
        endif()
        FetchContent_Declare(ps2x_tracy
            GIT_REPOSITORY https://github.com/wolfpld/tracy.git
            GIT_TAG v0.13.1
            GIT_SHALLOW TRUE)
        FetchContent_MakeAvailable(ps2x_tracy)
        target_compile_definitions(ps2_runtime PUBLIC PS2X_TRACY=1)
        target_link_libraries(ps2_runtime PUBLIC Tracy::TracyClient)
    endif()
else() # (Vita / Android: each call handed to raylib, as 6610)
    target_sources(ps2_runtime PRIVATE src/lib/gfx/ps2x_gfx_gl.cpp src/lib/platform/ps2x_app_raylib.cpp)
endif()

# sho-decomp-clean port 3302: the PSP data file (src/lib/ps2_pak_v2.cpp, sound\SH_psp_v2.pak) needs zstd's decoder
# (its stored pieces) and zlib (the disc's SH.ARC files are zlib-packed). Both built from their release sources,
# fetched once into the build folder (pinned, hash-checked), C only, linked into the runtime.
enable_language(C)
include(FetchContent)
FetchContent_Declare(ps2x_zstd_src
    URL "https://github.com/facebook/zstd/releases/download/v1.5.6/zstd-1.5.6.tar.gz"
    URL_HASH SHA256=8c29e06cf42aacc1eafc4077ae2ec6c6fcb96a626157e0593d5e82a34fd403c1
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_GetProperties(ps2x_zstd_src)
if(NOT ps2x_zstd_src_POPULATED)
    FetchContent_Populate(ps2x_zstd_src)
endif()
file(GLOB PS2X_ZSTD_SOURCES "${ps2x_zstd_src_SOURCE_DIR}/lib/common/*.c" "${ps2x_zstd_src_SOURCE_DIR}/lib/decompress/*.c")
add_library(ps2x_zstd STATIC ${PS2X_ZSTD_SOURCES})
target_include_directories(ps2x_zstd PUBLIC "${ps2x_zstd_src_SOURCE_DIR}/lib")
target_compile_definitions(ps2x_zstd PRIVATE ZSTD_DISABLE_ASM=1 ZSTD_LEGACY_SUPPORT=0)
FetchContent_Declare(ps2x_zlib_src
    URL "https://github.com/madler/zlib/releases/download/v1.3.1/zlib-1.3.1.tar.gz"
    URL_HASH SHA256=9a93b2b7dfdac77ceba5a558a580e74667dd6fede4585b91eefb60f03b72df23
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_GetProperties(ps2x_zlib_src)
if(NOT ps2x_zlib_src_POPULATED)
    FetchContent_Populate(ps2x_zlib_src)
endif()
add_library(ps2x_zlib STATIC
    "${ps2x_zlib_src_SOURCE_DIR}/adler32.c" "${ps2x_zlib_src_SOURCE_DIR}/crc32.c" "${ps2x_zlib_src_SOURCE_DIR}/inffast.c"
    "${ps2x_zlib_src_SOURCE_DIR}/inflate.c" "${ps2x_zlib_src_SOURCE_DIR}/inftrees.c" "${ps2x_zlib_src_SOURCE_DIR}/uncompr.c"
    "${ps2x_zlib_src_SOURCE_DIR}/zutil.c")
target_include_directories(ps2x_zlib PUBLIC "${ps2x_zlib_src_SOURCE_DIR}")
target_link_libraries(ps2_runtime PRIVATE ps2x_zstd ps2x_zlib)
# port 2200: the Windows libraries the runtime's sources ask for with #pragma comment(lib), which only MSVC reads
# (controller rumble: PadRumble.cpp; the ISO picker: ps2x_isopick.cpp)
if(MINGW)
    # xinput1_4 (in Windows since 8), as MSVC's xinput.lib: MinGW's plain "xinput" is the DirectX 9 redistributable's
    # xinput1_3.dll, missing on a fresh Windows
    target_link_libraries(ps2_runtime PUBLIC xinput1_4 setupapi hid comdlg32)
endif()

# sho patch 0094: librw (aap/librw, the RenderWare reimplementation the PC port uses) built into the runner for
# the hybrid renderer (tools/recomp/LIBRW_PLAN.md). Step 1 builds it without a graphics backend (RW_NULL): it reads
# and converts the game's models, worlds and textures as the game loads them. PS2X_LIBRW_DIR is the librw folder
# (recomp.bat passes .tools\librw); without it the bridge compiles to nothing.
set(PS2X_LIBRW_DIR "" CACHE PATH "librw source folder (aap/librw) for the hybrid renderer; empty = not built in")
if(PS2X_LIBRW_DIR)
    file(TO_CMAKE_PATH "${PS2X_LIBRW_DIR}" PS2X_LIBRW_DIR)
endif()
# sho-decomp-clean port 2100: PS2X_LIBRW_GL3=ON (default) builds librw with its OpenGL 3 backend, opened on the
# game's window at start (cmake/LibrwGl3.cmake); OFF = without a graphics backend, as before (RW_NULL).
option(PS2X_LIBRW_GL3 "librw with its OpenGL 3 backend, on the game's window (port 2100)" ON)
if(PS2X_LIBRW_DIR AND EXISTS "${PS2X_LIBRW_DIR}/rw.h" AND NOT PS2X_IS_VITA AND NOT PS2X_IS_ANDROID)
    if(PS2X_LIBRW_GL3)
        include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/LibrwGl3.cmake")
        set(PS2X_LIBRW_SRC ${PS2X_LIBRW_GL3_SRC})
        set(PS2X_LIBRW_INC "${PS2X_LIBRW_GL3_DIR}")
    else()
    file(GLOB PS2X_LIBRW_SRC CONFIGURE_DEPENDS
        "${PS2X_LIBRW_DIR}/src/*.cpp"
        "${PS2X_LIBRW_DIR}/src/d3d/*.cpp"
        "${PS2X_LIBRW_DIR}/src/gl/*.cpp"
        "${PS2X_LIBRW_DIR}/src/ps2/*.cpp"
        "${PS2X_LIBRW_DIR}/src/lodepng/lodepng.cpp"
    )
        set(PS2X_LIBRW_INC "${PS2X_LIBRW_DIR}")
    endif()
    list(REMOVE_ITEM PS2X_LIBRW_SRC "${PS2X_LIBRW_INC}/src/charset.cpp") # unused
    add_library(ps2x_librw STATIC ${PS2X_LIBRW_SRC})
    target_include_directories(ps2x_librw PUBLIC "${PS2X_LIBRW_INC}")
    if(PS2X_LIBRW_GL3)
        # port 6601: librw's SDL3 code adopts the game's SDL3 window (LIBRW_SDL3, cmake/LibrwGl3.cmake); librw's
        # renamed glad is in the copy (port 6613: our own OpenGL code loads OpenGL through it too)
        target_compile_definitions(ps2x_librw PUBLIC RW_GL3 LIBRW_SDL3)
        target_link_libraries(ps2x_librw PUBLIC SDL3::SDL3-static)
    endif()
    set_target_properties(ps2x_librw PROPERTIES CXX_STANDARD 11 CXX_STANDARD_REQUIRED OFF UNITY_BUILD OFF)
    if(MSVC)
        target_compile_definitions(ps2x_librw PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS)
        target_compile_options(ps2x_librw PRIVATE /W0 /EHsc)
    else()
        target_compile_options(ps2x_librw PRIVATE -w -fno-strict-aliasing)
    endif()
    target_sources(ps2_runtime PRIVATE src/lib/ps2x_librw_bridge.cpp src/lib/ps2x_librw_draw.cpp) # (draw: port 2101)
    target_compile_definitions(ps2_runtime PRIVATE PS2X_HAS_LIBRW=1)
    target_link_libraries(ps2_runtime PRIVATE ps2x_librw)
    if(PS2X_LIBRW_GL3)
        target_compile_definitions(ps2_runtime PRIVATE PS2X_LIBRW_GL3=1)
        message(STATUS "librw: built in from ${PS2X_LIBRW_DIR}, OpenGL 3 backend on the game's window (port 2100)")
    else()
    message(STATUS "librw: built in from ${PS2X_LIBRW_DIR} (hybrid renderer, step 1)")
    endif()
else()
    target_sources(ps2_runtime PRIVATE src/lib/ps2x_librw_bridge.cpp src/lib/ps2x_librw_draw.cpp) # (draw: port 2101)
    message(STATUS "librw: not built in (set PS2X_LIBRW_DIR to the librw folder)")
endif()
if(PS2X_WINDOW_SDL3_ON AND NOT (TARGET ps2x_librw AND PS2X_LIBRW_GL3))
    message(FATAL_ERROR "port 6613: the PC game's own OpenGL code loads OpenGL through librw's OpenGL 3 copy: "
                        "set PS2X_LIBRW_DIR to the librw folder and keep PS2X_LIBRW_GL3=ON")
endif()
target_link_libraries(sho_game
    PRIVATE
    ps2_runtime
)
# port 8701: the arenas' file (port 8700) goes in the exe, not the runtime library: nothing calls it by name yet,
# so from the library the linker left it out (no self-test, no "port 8700" in sho.exe)
target_sources(sho_game PRIVATE src/lib/ps2x_arena_8700.cpp)

# sho-decomp-clean base patch 0002: the project's hand-written (decompiled) game functions, one per file in
# PS2X_DECOMP_DIR/src (the clean project's decomp/ folder), plus decomp/runtime/ps2x_decomp.cpp (installs them,
# the checker, the profile). In the exe, not the runtime library, so the linker keeps them (nothing calls them by
# name); outside the precompiled header and unity batches, so adding one compiles just that file.
set(PS2X_DECOMP_DIR "" CACHE PATH "sho-decomp-clean decomp/ folder (hand-written game functions)")
if(PS2X_DECOMP_DIR)
    file(GLOB PS2X_DECOMP_SRC CONFIGURE_DEPENDS "${PS2X_DECOMP_DIR}/src/*.cpp" "${PS2X_DECOMP_DIR}/runtime/*.cpp")
    # sho-decomp-clean port 6201 (12-03, requested: quicker full builds): with PS2X_DECOMP_PCH (build.bat: on unless
    # DECOMP_PCH=0) the hand-written functions (decomp/src; decomp/runtime stays in the exe as before) build in
    # their own object library, below, with ps2x_decomp.h precompiled.
    option(PS2X_DECOMP_PCH "Precompiled header for the hand-written functions (port 6201)" ON)
    # port 6202: PS2X_DECOMP_UNITY (build.bat: on unless DECOMP_UNITY=0) builds them in unity batches too (below);
    # either switch puts them in the object library.
    option(PS2X_DECOMP_UNITY "Unity batches for the hand-written functions (port 6202)" ON)
    set(PS2X_DECOMP_UNITY_BATCH_SIZE 24 CACHE STRING "Files per unity batch for the hand-written functions (port 6202)")
    set(PS2X_DECOMP_FN_SRC "")
    if(PS2X_DECOMP_PCH OR PS2X_DECOMP_UNITY)
        file(GLOB PS2X_DECOMP_FN_SRC CONFIGURE_DEPENDS "${PS2X_DECOMP_DIR}/src/*.cpp")
        list(REMOVE_ITEM PS2X_DECOMP_SRC ${PS2X_DECOMP_FN_SRC})
    endif()
    target_sources(sho_game PRIVATE ${PS2X_DECOMP_SRC})
    if(PS2X_NO_RECOMPILED) # port 5548: the decomp's installer knows there is nothing to fall back to
        set_property(SOURCE ${PS2X_DECOMP_SRC} APPEND PROPERTY COMPILE_DEFINITIONS PS2X_NO_RECOMPILED_5548=1)
        if(PS2X_NATIVE_TABLE) # port 5554: decomp/runtime/ps2x_native_table_5554.cpp is the table
            set_property(SOURCE ${PS2X_DECOMP_SRC} APPEND PROPERTY COMPILE_DEFINITIONS PS2X_NATIVE_TABLE_5554=1)
        endif()
    endif()
    # sho-decomp-clean port 1085: decomp/include goes on the decomp's own files only, after the runtime's include/.
    # Its two header stand-ins (ps2_guest.h, runtime/ps2_memory_constants.h, for the cloud tests on stock
    # PS2Recomp) have the names of the real headers that port 1009 (old 0134, header firewall) adds: first on the
    # whole exe, they hid the real ones from the game code and from ps2_memory.h.
    set_source_files_properties(${PS2X_DECOMP_SRC} PROPERTIES
        INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/include;${PS2X_DECOMP_DIR}/include"
        SKIP_PRECOMPILE_HEADERS ON
        SKIP_UNITY_BUILD_INCLUSION ON
    )
    # port 6201: the object library. The same compile settings as the exe's own decomp files had: decomp/include
    # after the runtime's include/ (port 1085), the runtime's usage requirements, the exe's definitions, options
    # and include folders, and its compiler launcher (ps2x_memgate). Its objects go into the exe as before (nothing
    # calls them by name: each file's static entry adds itself).
    if(PS2X_DECOMP_FN_SRC)
        add_library(ps2x_decomp_fns OBJECT ${PS2X_DECOMP_FN_SRC})
        target_include_directories(ps2x_decomp_fns PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/include" "${PS2X_DECOMP_DIR}/include"
            "$<TARGET_PROPERTY:sho_game,INCLUDE_DIRECTORIES>")
        target_link_libraries(ps2x_decomp_fns PRIVATE ps2_runtime)
        if(PS2X_NO_RECOMPILED) # port 5548: the hand-written files in this object library (its PCH and unity batches too) get 5548's define
            target_compile_definitions(ps2x_decomp_fns PRIVATE PS2X_NO_RECOMPILED_5548=1)
        endif()
        target_compile_definitions(ps2x_decomp_fns PRIVATE "$<TARGET_PROPERTY:sho_game,COMPILE_DEFINITIONS>")
        target_compile_options(ps2x_decomp_fns PRIVATE "$<TARGET_PROPERTY:sho_game,COMPILE_OPTIONS>")
        set_target_properties(ps2x_decomp_fns PROPERTIES UNITY_BUILD OFF)
        get_target_property(_ps2x_decomp_launcher sho_game CXX_COMPILER_LAUNCHER)
        if(_ps2x_decomp_launcher)
            set_target_properties(ps2x_decomp_fns PROPERTIES CXX_COMPILER_LAUNCHER "${_ps2x_decomp_launcher}")
        endif()
        if(TARGET ps2x_memgate)
            add_dependencies(ps2x_decomp_fns ps2x_memgate)
        endif()
        if(PS2X_DECOMP_PCH)
            target_precompile_headers(ps2x_decomp_fns PRIVATE "${PS2X_DECOMP_DIR}/include/ps2x_decomp.h")
        endif()
        target_sources(sho_game PRIVATE $<TARGET_OBJECTS:ps2x_decomp_fns>)
        list(LENGTH PS2X_DECOMP_FN_SRC _ps2x_decomp_n)
        message(STATUS "port 6201: ${_ps2x_decomp_n} hand-written files in ps2x_decomp_fns, precompiled header ${PS2X_DECOMP_PCH}")
        # port 6202: unity batches, placed by a hash of the file name as the runner's (sho patch 0061), so adding a
        # file recompiles only its batch. Files named in decomp/UNITY_SKIP.txt (tools/decomp_unity_scan.py lists
        # every file with anything at file scope besides #include, PS2X_DECOMP bodies and prototypes: helpers,
        # constants, macros, using) compile on their own as before, so batch neighbours cannot clash or change
        # each other. The game code itself is not changed.
        if(PS2X_DECOMP_UNITY)
            set(_ps2x_skip_file "${PS2X_DECOMP_DIR}/UNITY_SKIP.txt")
            set(_ps2x_skip "")
            if(EXISTS "${_ps2x_skip_file}")
                file(STRINGS "${_ps2x_skip_file}" _ps2x_skip REGEX "^[^#].*\\.cpp$")
                set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_ps2x_skip_file}")
            endif()
            set_target_properties(ps2x_decomp_fns PROPERTIES UNITY_BUILD ON UNITY_BUILD_MODE GROUP)
            list(LENGTH PS2X_DECOMP_FN_SRC _ps2x_n)
            math(EXPR _ps2x_groups "(${_ps2x_n} + ${PS2X_DECOMP_UNITY_BATCH_SIZE} - 1) / ${PS2X_DECOMP_UNITY_BATCH_SIZE}")
            set(_ps2x_used "")
            set(_ps2x_alone 0)
            foreach(_ps2x_src IN LISTS PS2X_DECOMP_FN_SRC)
                get_filename_component(_ps2x_name "${_ps2x_src}" NAME)
                if(_ps2x_name IN_LIST _ps2x_skip)
                    set_source_files_properties("${_ps2x_src}" PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)
                    math(EXPR _ps2x_alone "${_ps2x_alone} + 1")
                    continue()
                endif()
                string(MD5 _ps2x_hash "${_ps2x_name}")
                string(SUBSTRING "${_ps2x_hash}" 0 7 _ps2x_hash)
                math(EXPR _ps2x_g "0x${_ps2x_hash} % ${_ps2x_groups}")
                list(APPEND _ps2x_decomp_group_${_ps2x_g} "${_ps2x_src}")
                list(APPEND _ps2x_used "${_ps2x_g}")
            endforeach()
            list(REMOVE_DUPLICATES _ps2x_used)
            foreach(_ps2x_g IN LISTS _ps2x_used)
                set_source_files_properties(${_ps2x_decomp_group_${_ps2x_g}} PROPERTIES UNITY_GROUP "d${_ps2x_g}")
            endforeach()
            list(LENGTH _ps2x_used _ps2x_batches)
            message(STATUS "port 6202: hand-written files in ${_ps2x_batches} unity batches, ${_ps2x_alone} on their own")
        endif()
    endif()
endif()

# sho-decomp-clean port 4800: the hand-written IOP functions (PS2X_DECOMP_DIR/iop/<module>/*.cpp, each module's
# folder on its own files for its <module>.h) and the bridge that hands them to iop (src/lib/ps2x_iop_decomp.cpp).
# Nothing here when the decomp folder has no iop/ (decomp.ini iop= picks what runs; off by default).
# port 4802: on its own, not inside if(PS2X_DECOMP_DIR): build.bat leaves PS2X_DECOMP_DIR empty while decomp.ini has
# use = none (the EE functions left out), which left the IOP ones out too. PS2X_IOP_DECOMP_DIR = the decomp\iop folder
# (build.bat passes it always); empty: PS2X_DECOMP_DIR/iop when that is set.
set(PS2X_IOP_DECOMP_DIR "" CACHE PATH "sho-decomp-clean decomp/iop folder (hand-written IOP functions, port 4800)")
if(NOT PS2X_IOP_DECOMP_DIR AND PS2X_DECOMP_DIR)
    set(PS2X_IOP_DECOMP_DIR "${PS2X_DECOMP_DIR}/iop")
endif()
# sho-decomp-clean port 5500: nothing passes PS2X_IOP_DECOMP_DIR (not build.bat, build_ally.bat or prepare.py), and
# with decomp.ini's use = none build.bat leaves PS2X_DECOMP_DIR empty, so the hand-written IOP modules were left out
# and every IOP module ran interpreted (the ROG Ally X, 11-28: 4890 then stopped their code, black screen until 4899).
# Now with neither set, the project's own decomp\iop folder (sho-origins-native\decomp\iop) is used when it is there (IOP
# hand-written by default whatever the EE decomp's use =, as 4802 meant). -DPS2X_5500_OFF=ON: as before.
option(PS2X_5500_OFF "Don't fall back to the project's decomp/iop folder (port 5500)" OFF)
# (build.bat configures from .tools\PS2Recomp, so the project's decomp\iop is three folders up from core)
if(NOT PS2X_5500_OFF AND NOT PS2X_IOP_DECOMP_DIR)
    foreach(up "../../.." "..")
        if(NOT PS2X_IOP_DECOMP_DIR AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${up}/decomp/iop/include/iop_decomp.h")
            get_filename_component(PS2X_IOP_DECOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${up}/decomp/iop" ABSOLUTE)
            message(STATUS "IOP decomp (port 5500): the project's own ${PS2X_IOP_DECOMP_DIR}")
        endif()
    endforeach()
endif()
if(PS2X_IOP_DECOMP_DIR AND EXISTS "${PS2X_IOP_DECOMP_DIR}/include/iop_decomp.h")
    file(GLOB PS2X_IOP_DECOMP_DIRS LIST_DIRECTORIES true "${PS2X_IOP_DECOMP_DIR}/*")
    set(PS2X_IOP_DECOMP_COUNT 0)
    foreach(dir ${PS2X_IOP_DECOMP_DIRS})
        get_filename_component(module "${dir}" NAME)
        if(IS_DIRECTORY "${dir}" AND NOT module STREQUAL "include" AND NOT module STREQUAL "notes")
            file(GLOB src CONFIGURE_DEPENDS "${dir}/*.cpp")
            target_sources(sho_game PRIVATE ${src})
            set_source_files_properties(${src} PROPERTIES
                INCLUDE_DIRECTORIES "${dir};${PS2X_IOP_DECOMP_DIR}/include"
                SKIP_PRECOMPILE_HEADERS ON
                SKIP_UNITY_BUILD_INCLUSION ON
            )
            list(LENGTH src n)
            math(EXPR PS2X_IOP_DECOMP_COUNT "${PS2X_IOP_DECOMP_COUNT} + ${n}")
        endif()
    endforeach()
    target_sources(sho_game PRIVATE src/lib/ps2x_iop_decomp.cpp)
    set_source_files_properties(src/lib/ps2x_iop_decomp.cpp PROPERTIES
        INCLUDE_DIRECTORIES "${PS2X_IOP_DECOMP_DIR}/include"
        SKIP_PRECOMPILE_HEADERS ON
        SKIP_UNITY_BUILD_INCLUSION ON
    )
    message(STATUS "IOP decomp (port 4800): ${PS2X_IOP_DECOMP_COUNT} hand-written IOP functions built in")
endif()

if(PS2X_ENABLE_DEBUG_UI AND NOT PS2X_IS_VITA AND NOT PS2X_IS_ANDROID)
    target_sources(sho_game PRIVATE
        src/lib/ps2_debug_panel.cpp
    )
    target_link_libraries(sho_game PRIVATE ps2x_imgui imgui) # (port 6613: was rlImGui)
    target_compile_definitions(sho_game PRIVATE PS2X_ENABLE_DEBUG_UI=1)
endif()

ps2x_stage_ffmpeg_runtime_dlls(sho_game)

# sho-decomp-clean port 2800: HD FONTS' atlas (the project's hd_fonts/font_eur_hd.png + .txt) copied to gamedata/hd_fonts
# next to the exe, and next to the game's build\pc\sho.exe (build.bat copies only the exe there). A target of its
# own that every build of the exe runs, so a new atlas is picked up without the exe being linked again.
# Port 2806: into gamedata/hd_fonts (as gamedata/psp, port 3305), no longer data/hd_fonts; the game still reads an
# older data/hd_fonts when gamedata/hd_fonts doesn't have a file (ps2xHdFile). Only the files the game reads go:
# the atlases, main_menu/*.png, buttons/256/<set>/*.png, backdrops/*.jpg (no scripts, reports or orig/ folders).
# Port 2807 took main_menu/*.png and backdrops/*.jpg out; port 2809 (11-25: the HD main menu words are part of
# HD FONTS) brings main_menu/*.png back. backdrops/*.jpg stay out (no HD MENU BACKGROUNDS).
# Port 2810: the game's own word pictures (main_menu/orig/*_orig.png, port 2807's copy) aren't copied: the game reads
# them from the disc's SH.ARC while it runs (ps2x_hd_pics.cpp).
set(PS2X_HD_FONTS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../hd_fonts" CACHE PATH "HD FONTS atlas folder (port 2800)")
set(PS2X_GAME_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../build/pc" CACHE PATH "the folder build.bat puts sho.exe in (port 2800)")
get_filename_component(PS2X_HD_FONTS_DIR_ABS "${PS2X_HD_FONTS_DIR}" ABSOLUTE)
get_filename_component(PS2X_GAME_DIR_ABS "${PS2X_GAME_DIR}" ABSOLUTE)
if(EXISTS "${PS2X_HD_FONTS_DIR_ABS}/font_eur_hd.png" AND EXISTS "${PS2X_HD_FONTS_DIR_ABS}/font_eur_hd.txt")
    set(_ps2x_hd_copy
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${PS2X_HD_FONTS_DIR_ABS}/font_eur_hd.png" "${PS2X_HD_FONTS_DIR_ABS}/font_eur_hd.txt"
                "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/")
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        list(APPEND _ps2x_hd_copy
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${PS2X_HD_FONTS_DIR_ABS}/font_eur_hd.png" "${PS2X_HD_FONTS_DIR_ABS}/font_eur_hd.txt"
                    "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/")
    endif()
    add_custom_target(ps2x_hd_fonts ${_ps2x_hd_copy} COMMENT "port 2800: HD FONTS atlas -> gamedata/hd_fonts" VERBATIM)
    add_dependencies(sho_game ps2x_hd_fonts)
    message(STATUS "port 2800: HD FONTS atlas from ${PS2X_HD_FONTS_DIR_ABS} -> gamedata/hd_fonts (exe folder, ${PS2X_GAME_DIR_ABS})")
else()
    message(STATUS "port 2800: no HD FONTS atlas at ${PS2X_HD_FONTS_DIR_ABS} (font_eur_hd.png / .txt): HD FONTS draws the original letters")
endif()
# port 11901: the map screen's words (map_labels\<key>.png + .txt, made by tools\build_map_labels.py, and the two
# SIL Open Font License texts of the fonts they're drawn with) copied to gamedata/map_labels, next to the exe and next
# to the game's build\pc\sho.exe, as 2800's hd_fonts. No folder: the maps keep their own words
set(PS2X_MAP_LABELS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../map_labels" CACHE PATH "the map screen's words (port 11901)")
get_filename_component(PS2X_MAP_LABELS_DIR_ABS "${PS2X_MAP_LABELS_DIR}" ABSOLUTE)
if(IS_DIRECTORY "${PS2X_MAP_LABELS_DIR_ABS}")
    set(_ps2x_ml_copy
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:sho_game>/gamedata/map_labels"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${PS2X_MAP_LABELS_DIR_ABS}" "$<TARGET_FILE_DIR:sho_game>/gamedata/map_labels")
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        list(APPEND _ps2x_ml_copy
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/gamedata/map_labels"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${PS2X_MAP_LABELS_DIR_ABS}" "${PS2X_GAME_DIR_ABS}/gamedata/map_labels")
    endif()
    add_custom_target(ps2x_map_labels_11901 ${_ps2x_ml_copy} COMMENT "port 11901: map words -> gamedata/map_labels" VERBATIM)
    add_dependencies(sho_game ps2x_map_labels_11901)
    message(STATUS "port 11901: map words from ${PS2X_MAP_LABELS_DIR_ABS} -> gamedata/map_labels")
else()
    message(STATUS "port 11901: no map_labels folder at ${PS2X_MAP_LABELS_DIR_ABS}: the maps keep their own words")
endif()
# port 2801: the Japanese letters' atlas (font_jap_hd.png + .txt) the same way, a target of its own
if(EXISTS "${PS2X_HD_FONTS_DIR_ABS}/font_jap_hd.png" AND EXISTS "${PS2X_HD_FONTS_DIR_ABS}/font_jap_hd.txt")
    set(_ps2x_hd_jap_copy
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${PS2X_HD_FONTS_DIR_ABS}/font_jap_hd.png" "${PS2X_HD_FONTS_DIR_ABS}/font_jap_hd.txt"
                "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/")
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        list(APPEND _ps2x_hd_jap_copy
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${PS2X_HD_FONTS_DIR_ABS}/font_jap_hd.png" "${PS2X_HD_FONTS_DIR_ABS}/font_jap_hd.txt"
                    "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/")
    endif()
    add_custom_target(ps2x_hd_fonts_jap ${_ps2x_hd_jap_copy} COMMENT "port 2801: Japanese HD letters -> gamedata/hd_fonts" VERBATIM)
    add_dependencies(sho_game ps2x_hd_fonts_jap)
    message(STATUS "port 2801: Japanese HD letters from ${PS2X_HD_FONTS_DIR_ABS} -> gamedata/hd_fonts")
else()
    message(STATUS "port 2801: no font_jap_hd.png / .txt at ${PS2X_HD_FONTS_DIR_ABS}: Japanese letters stay original")
endif()
# port 7950: NEW LETTERS (our own open-licence look-alike letters, font_eur_new / font_jap_new + their OFL licences)
# -> gamedata/hd_fonts, a target of its own as 2800 / 2801's atlases
set(_ps2x_new_letters "")
foreach(_f font_eur_new.png font_eur_new.txt font_eur_new_small.png font_eur_new_small.txt font_jap_new.png font_jap_new.txt) # (port 7954: + small)
    if(EXISTS "${PS2X_HD_FONTS_DIR_ABS}/${_f}")
        list(APPEND _ps2x_new_letters "${PS2X_HD_FONTS_DIR_ABS}/${_f}")
    endif()
endforeach()
if(_ps2x_new_letters)
    set(_ps2x_new_letters_copy
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_ps2x_new_letters} "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/")
    if(IS_DIRECTORY "${PS2X_HD_FONTS_DIR_ABS}/new_letters")
        list(APPEND _ps2x_new_letters_copy
            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different "${PS2X_HD_FONTS_DIR_ABS}/new_letters" "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/new_letters")
    endif()
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        list(APPEND _ps2x_new_letters_copy
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_ps2x_new_letters} "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/")
        if(IS_DIRECTORY "${PS2X_HD_FONTS_DIR_ABS}/new_letters")
            list(APPEND _ps2x_new_letters_copy
                COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different "${PS2X_HD_FONTS_DIR_ABS}/new_letters" "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/new_letters")
        endif()
    endif()
    add_custom_target(ps2x_new_letters ${_ps2x_new_letters_copy} COMMENT "port 7950: NEW LETTERS -> gamedata/hd_fonts" VERBATIM)
    add_dependencies(sho_game ps2x_new_letters)
    message(STATUS "port 7950: NEW LETTERS from ${PS2X_HD_FONTS_DIR_ABS} -> gamedata/hd_fonts")
else()
    message(STATUS "port 7950: no font_eur_new / font_jap_new at ${PS2X_HD_FONTS_DIR_ABS}: the old HD letters stay")
endif()
# port 2802: the main menu's HD word pictures (hd_fonts/main_menu/*.png, not orig/) -> gamedata/hd_fonts/main_menu
file(GLOB _ps2x_hd_menu_pngs CONFIGURE_DEPENDS "${PS2X_HD_FONTS_DIR_ABS}/main_menu/*.png")
if(_ps2x_hd_menu_pngs)
    set(_ps2x_hd_menu_copy
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/main_menu"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_ps2x_hd_menu_pngs} "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/main_menu/")
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        list(APPEND _ps2x_hd_menu_copy
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/main_menu"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_ps2x_hd_menu_pngs} "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/main_menu/")
    endif()
    add_custom_target(ps2x_hd_menu ${_ps2x_hd_menu_copy} COMMENT "port 2802: HD main menu words -> gamedata/hd_fonts/main_menu" VERBATIM)
    add_dependencies(sho_game ps2x_hd_menu)
    list(LENGTH _ps2x_hd_menu_pngs _ps2x_hd_menu_n)
    message(STATUS "port 2802: ${_ps2x_hd_menu_n} HD main menu pictures -> gamedata/hd_fonts/main_menu")
else()
    message(STATUS "port 2802: no HD main menu pictures at ${PS2X_HD_FONTS_DIR_ABS}/main_menu: the main menu's words stay original")
endif()
# port 2803: the HD button art (hd_fonts/buttons/256/<playstation|xbox>/*.png) -> gamedata/hd_fonts/buttons/<set>
# port 7911: and the keyboard key / mouse button pictures (hd_fonts/buttons/256/keyboard/*.png); port 7913: those as
# one folder copy (576 files in one copy command passed Windows' 8191-character command line limit), below
set(_ps2x_hd_btn_copy)
foreach(_set playstation xbox)
    file(GLOB _ps2x_hd_btn_pngs CONFIGURE_DEPENDS "${PS2X_HD_FONTS_DIR_ABS}/buttons/256/${_set}/*.png")
    if(_ps2x_hd_btn_pngs)
        list(APPEND _ps2x_hd_btn_copy
            COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/buttons/${_set}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_ps2x_hd_btn_pngs} "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/buttons/${_set}/")
        if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
            list(APPEND _ps2x_hd_btn_copy
                COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/buttons/${_set}"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different ${_ps2x_hd_btn_pngs} "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/buttons/${_set}/")
        endif()
    endif()
endforeach()
if(IS_DIRECTORY "${PS2X_HD_FONTS_DIR_ABS}/buttons/256/keyboard")
    list(APPEND _ps2x_hd_btn_copy
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different "${PS2X_HD_FONTS_DIR_ABS}/buttons/256/keyboard"
                "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/buttons/keyboard")
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        list(APPEND _ps2x_hd_btn_copy
            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different "${PS2X_HD_FONTS_DIR_ABS}/buttons/256/keyboard"
                    "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/buttons/keyboard")
    endif()
endif()
if(_ps2x_hd_btn_copy)
    add_custom_target(ps2x_hd_buttons ${_ps2x_hd_btn_copy} COMMENT "port 2803: HD button art -> gamedata/hd_fonts/buttons" VERBATIM)
    add_dependencies(sho_game ps2x_hd_buttons)
    message(STATUS "port 2803: HD button art from ${PS2X_HD_FONTS_DIR_ABS}/buttons/256 -> gamedata/hd_fonts/buttons")
else()
    message(STATUS "port 2803: no HD button art at ${PS2X_HD_FONTS_DIR_ABS}/buttons/256: HD BUTTONS draws the original pictures")
endif()
# port 2804's HD menu backdrops (hd_fonts/backdrops/*.jpg) are no longer copied (port 2807)
# port 7945: the CONTROLS page's own HD picture (hd_fonts/controls/: our own drawing); port 7946: the controller only,
# controls_pad_7946.png (made by hd_fonts/controls_tools/draw_pad_7946.py, which is not copied)
if(IS_DIRECTORY "${PS2X_HD_FONTS_DIR_ABS}/controls")
    set(_ps2x_ctl_copy
        COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different "${PS2X_HD_FONTS_DIR_ABS}/controls"
                "$<TARGET_FILE_DIR:sho_game>/gamedata/hd_fonts/controls")
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        list(APPEND _ps2x_ctl_copy
            COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different "${PS2X_HD_FONTS_DIR_ABS}/controls"
                    "${PS2X_GAME_DIR_ABS}/gamedata/hd_fonts/controls")
    endif()
    add_custom_target(ps2x_controls_page ${_ps2x_ctl_copy} COMMENT "port 7945: the CONTROLS page's picture -> gamedata/hd_fonts/controls" VERBATIM)
    add_dependencies(sho_game ps2x_controls_page)
    message(STATUS "port 7945: the CONTROLS page's picture from ${PS2X_HD_FONTS_DIR_ABS}/controls -> gamedata/hd_fonts/controls")
else()
    message(STATUS "port 7945: no ${PS2X_HD_FONTS_DIR_ABS}/controls: the CONTROLS page uses the game's own picture")
endif()

if(PS2X_IS_VITA)
    set(VITA_MKSFOEX_FLAGS "${VITA_MKSFOEX_FLAGS} -d PARENTAL_LEVEL=1") 
    set(VITA_MKSFOEX_FLAGS "${VITA_MKSFOEX_FLAGS} -d ATTRIBUTE2=12")

    if(PS2X_VITA_CREATE_PACKAGE)
        set(PS2X_VITA_VPK_FILES "")

        foreach(PS2X_VITA_MODULE IN ITEMS
            libgpu_es4_ext.suprx
            libIMGEGL.suprx
            libGLESv2.suprx
            libpvrPSP2_WSEGL.suprx
            libGL.suprx)
            set(PS2X_VITA_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/vita/module/${PS2X_VITA_MODULE}")

            if(EXISTS "${PS2X_VITA_MODULE_PATH}")
                list(APPEND PS2X_VITA_VPK_FILES FILE "${PS2X_VITA_MODULE_PATH}" "module/${PS2X_VITA_MODULE}")
            else()
                message(WARNING
                    "Missing ${PS2X_VITA_MODULE_PATH}; the vpk will rely on ur0:data/external/ for it")
            endif()
        endforeach()

        vita_create_self(eboot.bin sho_game UNSAFE)
        vita_create_vpk(sho_game.vpk ${PS2X_VITA_TITLEID} eboot.bin
            VERSION ${PS2X_VITA_VERSION}
            NAME ${PS2X_VITA_APP_NAME}
            ${PS2X_VITA_VPK_FILES}
        )
    endif()
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    EnableFastReleaseMode(ps2_runtime)
    EnableFastReleaseMode(sho_game)

    if(WIN32 AND NOT PS2X_SHOW_WINDOWS_CONSOLE)
        if(MSVC)
            target_link_options(sho_game PRIVATE
                $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:/SUBSYSTEM:WINDOWS>
                $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:/ENTRY:mainCRTStartup>
            )
        elseif(MINGW)
            target_link_options(sho_game PRIVATE
                $<$<OR:$<CONFIG:Release>,$<CONFIG:RelWithDebInfo>>:-mwindows>
            )
        endif()
    endif()
endif()

# Work around WinAPI vs raylib symbol clash for CloseWindow on x64 (port 6613: raylib is gone on PC; kept, as other
# duplicate symbols may lean on it)
if(MSVC)
    target_link_options(sho_game PRIVATE "/FORCE:MULTIPLE")
elseif(MINGW)
    target_link_options(sho_game PRIVATE "-Wl,--allow-multiple-definition") # port 2200: the same for lld
endif()

# Vita: Work around for GCC 10's LTO plugin
if(PS2X_IS_VITA)
    target_link_options(sho_game PRIVATE "-Wl,--allow-multiple-definition")
    target_sources(sho_game PRIVATE src/lib/ps2_vita_runtime.cpp)
    set_source_files_properties(src/lib/ps2_vita_runtime.cpp PROPERTIES
        SKIP_UNITY_BUILD_INCLUSION TRUE
        COMPILE_OPTIONS "-fno-lto"
    )
endif()

if(PS2X_IS_ANDROID)
    target_sources(sho_game PRIVATE src/lib/ps2_android_runtime.cpp)
endif()

# sho patch 0133: link-time and profile-guided optimization, opt-in (recomp.bat --lto / --ltoall / --pgo-instrument /
# --pgo-use, each in a build folder of its own). Default OFF: the build is as before.
#   PS2X_LTO=runtime  the runtime and IOP code (not the generated game code) compiled for link-time code generation
#                     (MSVC /GL + /LTCG, GCC/Clang -flto): optimized across files at the final link
#   PS2X_LTO=all      the ~9,600 generated game files too: a very long link that needs a lot of memory
#   PS2X_PGO=instrument  (implies PS2X_LTO=runtime at least) an exe that counts what runs; playing it writes the
#                     counts to PS2X_PGO_DIR (MSVC: sho!N.pgc next to sho.pgd; GCC: .gcda files)
#   PS2X_PGO=use      the same code optimized with those counts (MSVC: link only; GCC: everything recompiles)
set(PS2X_LTO "OFF" CACHE STRING "Link-time optimization: OFF, runtime, all")
set_property(CACHE PS2X_LTO PROPERTY STRINGS OFF runtime all)
set(PS2X_PGO "OFF" CACHE STRING "Profile-guided optimization: OFF, instrument, use")
set_property(CACHE PS2X_PGO PROPERTY STRINGS OFF instrument use)
set(PS2X_PGO_DIR "${CMAKE_BINARY_DIR}/pgo" CACHE PATH "Where the profile goes (PS2X_PGO)")
set(_ps2x_lto "${PS2X_LTO}")
if(NOT PS2X_PGO STREQUAL "OFF" AND _ps2x_lto STREQUAL "OFF")
    set(_ps2x_lto "runtime") # MSVC profiles only /GL code
endif()
if(NOT _ps2x_lto STREQUAL "OFF" AND NOT PS2X_IS_ANDROID AND NOT PS2X_IS_VITA)
    set(_ps2x_lto_targets ps2_runtime)
    if(TARGET ps2_iop)
        list(APPEND _ps2x_lto_targets ps2_iop)
    endif()
    if(_ps2x_lto STREQUAL "all")
        list(APPEND _ps2x_lto_targets sho_game)
    endif()
    file(MAKE_DIRECTORY "${PS2X_PGO_DIR}")
    if(MSVC)
        foreach(_t IN LISTS _ps2x_lto_targets)
            target_compile_options(${_t} PRIVATE /GL)
            get_target_property(_type ${_t} TYPE)
            if(_type STREQUAL "STATIC_LIBRARY")
                set_property(TARGET ${_t} APPEND PROPERTY STATIC_LIBRARY_OPTIONS /LTCG)
            endif()
        endforeach()
        set(_pgd "${PS2X_PGO_DIR}/sho.pgd")
        file(TO_NATIVE_PATH "${_pgd}" _pgd)
        if(PS2X_PGO STREQUAL "instrument")
            target_link_options(sho_game PRIVATE /LTCG /GENPROFILE:PGD=${_pgd} /INCREMENTAL:NO)
            target_compile_definitions(sho_game PRIVATE PS2X_PGO_INSTRUMENT=1)
        elseif(PS2X_PGO STREQUAL "use")
            target_link_options(sho_game PRIVATE /LTCG /USEPROFILE:PGD=${_pgd} /INCREMENTAL:NO)
            # a new profile alone (merged into sho.pgd by recomp.bat) relinks
            set_property(TARGET sho_game APPEND PROPERTY LINK_DEPENDS "${PS2X_PGO_DIR}/sho.pgd")
        else()
            target_link_options(sho_game PRIVATE /LTCG /INCREMENTAL:NO)
        endif()
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
            # fat objects: the static libraries stay usable with the plain archiver; the link uses the LTO part
            set(_flto -flto=auto -ffat-lto-objects)
            set(_flto_link -flto=auto)
        else()
            set(_flto -flto=thin) # (Clang: the static libraries need llvm-ar, -DCMAKE_AR=...; not tried)
            set(_flto_link -flto=thin)
        endif()
        set(_pgo_compile "")
        set(_pgo_link "")
        if(PS2X_PGO STREQUAL "instrument")
            set(_pgo_compile -fprofile-generate=${PS2X_PGO_DIR} -fprofile-update=prefer-atomic)
            set(_pgo_link -fprofile-generate=${PS2X_PGO_DIR})
            target_compile_definitions(sho_game PRIVATE PS2X_PGO_INSTRUMENT=1)
        elseif(PS2X_PGO STREQUAL "use")
            set(_pgo_compile -fprofile-use=${PS2X_PGO_DIR} -fprofile-partial-training -Wno-missing-profile)
        endif()
        if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND NOT PS2X_PGO STREQUAL "OFF")
            message(WARNING "PS2X_PGO: only GCC and MSVC are set up; Clang builds without the profile")
            set(_pgo_compile "")
            set(_pgo_link "")
        endif()
        foreach(_t IN LISTS _ps2x_lto_targets)
            target_compile_options(${_t} PRIVATE ${_flto} ${_pgo_compile})
        endforeach()
        target_link_options(sho_game PRIVATE ${_flto_link} ${_pgo_link})
    endif()
    message(STATUS "sho 0133: link-time optimization for ${_ps2x_lto_targets}, profile-guided: ${PS2X_PGO} (${PS2X_PGO_DIR})")
endif()

install(TARGETS ps2_runtime sho_game
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)

if(WIN32 AND PS2X_ENABLE_FFMPEG AND NOT PS2X_STATIC_EXE)
    install(DIRECTORY "${FFMPEG_BIN_DIR}/"
        DESTINATION bin
        FILES_MATCHING
        PATTERN "*.dll"
    )
endif()

install(DIRECTORY include/
    DESTINATION include
)

# port 3500: psp_tool(.exe), the PSP tools without Python, built and copied next to the game like launcher.exe
# (cmake/psp_tool/PspTool.cmake; it builds on the zstd / zlib sources of port 3302 above)
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/psp_tool/PspTool.cmake")

# port 3000: launcher.exe -- the PC settings in tabs (as PC SETTINGS' pages) plus a Disc tab, then Play starts sho.exe.
# Built with the game (sho_game depends on it, so build.bat's "ninja sho_game" builds it too) and copied
# next to build\pc\sho.exe. Port 6613: the game's own window layer (SDL3) and drawing layer (our OpenGL code, which
# loads OpenGL through librw's renamed glad) + Dear ImGui on imgui's SDL3 / OpenGL 3 backends, as the debug panel
# (raylib + rlImGui before); the disc check and Open dialog are ps2x_isopick.cpp's (port 1009). PS2X_BUILD_LAUNCHER=OFF:
# not built.
option(PS2X_BUILD_LAUNCHER "Build launcher.exe (port 3000) next to the game" ON)
if(PS2X_BUILD_LAUNCHER AND TARGET ps2x_imgui AND TARGET ps2x_librw AND PS2X_LIBRW_GL3 AND NOT PS2X_IS_VITA AND NOT PS2X_IS_ANDROID)
    add_executable(sho_launcher
        src/launcher/sho_launcher.cpp
        src/launcher/sho_launcher_os.cpp
        src/lib/ps2x_isopick.cpp
        src/lib/native/ps2x_drive_13200.c # port 13200: ps2x_isopick.cpp checks a disc in the DVD drive too
        src/lib/gfx/ps2x_gfx_ogl_core.cpp # port 6613: ps2x_isopick.cpp draws and reads keys through the two layers
        src/lib/gfx/ps2x_gfx_ogl.cpp
        src/lib/platform/ps2x_app_sdl3.cpp
        src/lib/native/ps2x_split_8900.c # port 8900: ps2x_app_sdl3.cpp's frame split (log only)
        src/lib/native/ps2x_glstate_9602.c # port 9602: ps2x_gfx_ogl_core.cpp wraps the state functions
        src/lib/native/ps2x_preset_12503.c # port 12503: PRESET's table (the same as the game's)
        "${PS2X_LIBRW_GL3_DIR}/src/gl/glad/glad.c" # (librw's renamed OpenGL loader, alone)
        src/lib/platform/ps2x_gpu_list.cpp # port 6600: RENDERER and GPU lines
        src/lib/gfx/ps2x_gfx_vk_off.cpp # port 8501: the drawing layer's files ask gfxvk::on(); never on in the launcher
        src/launcher/sho_launcher_update.cpp # port 8801: the updater (GitHub's newest release, download, unzip, swap)
        src/launcher/sho_update_check_10400.c # port 10400: the update check in a windowless copy of launcher.exe (plain C)
        src/lib/native/ps2x_mods_13300.c # port 13304: the Mods tab uses the game's own mod reader (plain C)
    )
    set_target_properties(sho_launcher PROPERTIES OUTPUT_NAME launcher)
    target_compile_definitions(sho_launcher PRIVATE PS2X_LAUNCHER_9624=1) # port 9624: 9602's OpenGL wrappers stay off in the launcher
    # port 6629b: + core/include (ps2x_app_sdl3.cpp includes ps2x_profile.h since 6629; the game target already had it)
    target_include_directories(sho_launcher PRIVATE "${PS2X_LIBRW_GL3_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/include")
    target_link_libraries(sho_launcher PRIVATE ps2x_imgui imgui SDL3::SDL3-static ${CMAKE_DL_LIBS}) # port 6600: + dl (ps2x_gpu_list.cpp)
    target_include_directories(sho_launcher PRIVATE "${SHO_VERSION_INCLUDE_DIR}") # port 8800: sho_version_8800.h
    target_link_libraries(sho_launcher PRIVATE ps2x_zlib) # port 8801: the update zip unpacked (zlib of port 3302)
    if(WIN32)
        target_link_libraries(sho_launcher PRIVATE winhttp) # port 8801: GitHub over HTTPS (part of Windows)
        target_link_libraries(sho_launcher PRIVATE comdlg32 shell32 ole32 uuid) # port 3012: shell32 (ShellExecuteEx); port 7404: ole32 uuid (shortcuts)
        if(MSVC)
            target_link_options(sho_launcher PRIVATE /SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup "/FORCE:MULTIPLE")
        elseif(MINGW)
            # port 3052: -s strips symbols. Bitdefender quarantined the unstripped static launcher.exe as
            # "Gen:Variant.Lazy" right after linking; the stripped one passed (laptop test 11-23).
            target_link_options(sho_launcher PRIVATE -mwindows -s "-Wl,--allow-multiple-definition")
        endif()
    endif()
    add_dependencies(sho_game sho_launcher)
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        add_custom_command(TARGET sho_launcher POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:sho_launcher>" "${PS2X_GAME_DIR_ABS}/"
            COMMENT "port 3000: launcher -> ${PS2X_GAME_DIR_ABS}" VERBATIM)
    endif()
    message(STATUS "port 3000: launcher (sho_launcher) built next to the game, copied to ${PS2X_GAME_DIR_ABS}")
endif()

# sho-origins-native port 6400: the debug and test tools in their own DLL (12-03: "Can we make the debuggers
# work through separate dlls so we can easily remove them for release?"). PS2X_DEBUG_TOOLS=ON (default): sho.exe
# loads <game folder>/debug/sho_debug.dll when it is there (ps2x_debug_host.cpp; Linux debug/libsho_debug.so) and runs
# the same without it; the DLL (src/debug_dll, the C interface include/ps2x_debug_api.h) is built with the game and
# copied to build/pc/debug. OFF (build.bat DEBUG_TOOLS=0, a release build): PS2X_DEBUG_TOOLS=0, so ps2xDebugTools()
# is constexpr false and every debug block is compiled out; no loader, no DLL. The definition goes only on the
# runtime library and the exe's own host files (never on the game code), so switching it rebuilds no game file.
option(PS2X_DEBUG_TOOLS "Debug and test tools in debug/sho_debug.dll, loaded when present (port 6400)" ON)
if(PS2X_DEBUG_TOOLS)
    set(PS2X_DEBUG_TOOLS_VALUE 1)
else()
    set(PS2X_DEBUG_TOOLS_VALUE 0)
endif()
target_sources(ps2_runtime PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src/lib/platform/ps2x_dynlib.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/lib/debug/ps2x_debug_host.cpp)
target_compile_definitions(ps2_runtime PRIVATE PS2X_DEBUG_TOOLS=${PS2X_DEBUG_TOOLS_VALUE})
if(TARGET ps2_iop) # port 6404: the IOP's debug switches (iop/include/ps2x_iop_debug.h)
    target_compile_definitions(ps2_iop PRIVATE PS2X_DEBUG_TOOLS=${PS2X_DEBUG_TOOLS_VALUE})
endif()
target_link_libraries(ps2_runtime PRIVATE ${CMAKE_DL_LIBS})
set(PS2X_DEBUG_HOST_FILES ${PS2X_RUNNER_HOST_SOURCES})
if(PS2X_DECOMP_SRC)
    list(APPEND PS2X_DEBUG_HOST_FILES ${PS2X_DECOMP_SRC})
endif()
foreach(_ps2x_dbg_src IN LISTS PS2X_DEBUG_HOST_FILES)
    if(_ps2x_dbg_src AND EXISTS "${_ps2x_dbg_src}")
        set_property(SOURCE "${_ps2x_dbg_src}" APPEND PROPERTY COMPILE_DEFINITIONS PS2X_DEBUG_TOOLS=${PS2X_DEBUG_TOOLS_VALUE})
    endif()
endforeach()
if(PS2X_DEBUG_TOOLS AND NOT PS2X_IS_VITA AND NOT PS2X_IS_ANDROID)
    add_library(sho_debug SHARED
        src/debug_dll/sho_debug.cpp
        src/debug_dll/sho_debug_tools.cpp
        src/debug_dll/sho_debug_capture.cpp # port 6401
        src/debug_dll/sho_debug_replay.cpp # port 6402 (was src/lib/ps2x_replay.cpp in sho.exe)
        src/debug_dll/sho_debug_god.cpp # port 6403 (was port 5542 in ps2_runtime.cpp)
        # port 12800: the in-game debugger (F1), plain C, drawn with Nuklear
        src/debug_dll/sho_dbg_nk_12800.c
        src/debug_dll/sho_dbg_12800.c
        src/debug_dll/sho_dbg_panels_12800.c
        src/debug_dll/sho_dbg_objects_12801.c # port 12801: the debugger's Objects and Travis tabs
        src/debug_dll/sho_dbg_world_12802.c # port 12802: the debugger's World tab and markers
        src/debug_dll/sho_dbg_watch_12803.c # port 12803: the debugger's Watch and Story switches tabs
        src/debug_dll/sho_dbg_anim_12804.c # port 12804: the debugger's Animations tab
        src/debug_dll/sho_dbg_sound_12805.c # port 12805: the debugger's Sound tab
        src/debug_dll/sho_dbg_render_12806.c # port 12806: the debugger's Renderer tab
        src/debug_dll/sho_dbg_bug_12807.c # port 12807: the debugger's Bug tab (bug reports)
        src/debug_dll/sho_dbg_break_12808.c # port 12808: the debugger's Breakpoints tab
    )
    target_include_directories(sho_debug PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include" "${CMAKE_CURRENT_SOURCE_DIR}/src/debug_dll")
    # port 12800: Nuklear v4.13.4 (one header, public domain / MIT) fetched once into the build folder, hash-checked;
    # only the debug tools DLL uses it
    set(PS2X_NUKLEAR_DIR_12800 "${CMAKE_CURRENT_BINARY_DIR}/nuklear_12800")
    if(NOT EXISTS "${PS2X_NUKLEAR_DIR_12800}/nuklear.h")
        file(DOWNLOAD "https://raw.githubusercontent.com/Immediate-Mode-UI/Nuklear/v4.13.4/nuklear.h"
             "${PS2X_NUKLEAR_DIR_12800}/nuklear.h"
             EXPECTED_HASH SHA256=96f1383bebb3c0a7eb167a79d3b614c1550dc280f6ba810d3a99f6f9f87409c1
             STATUS PS2X_NUKLEAR_STATUS_12800 TLS_VERIFY ON)
        list(GET PS2X_NUKLEAR_STATUS_12800 0 PS2X_NUKLEAR_CODE_12800)
        if(NOT PS2X_NUKLEAR_CODE_12800 EQUAL 0)
            file(REMOVE "${PS2X_NUKLEAR_DIR_12800}/nuklear.h")
            message(FATAL_ERROR "port 12800: Nuklear could not be fetched: ${PS2X_NUKLEAR_STATUS_12800}")
        endif()
    endif()
    target_include_directories(sho_debug PRIVATE "${PS2X_NUKLEAR_DIR_12800}")
    set_source_files_properties(src/debug_dll/sho_dbg_nk_12800.c PROPERTIES COMPILE_OPTIONS "-w")
    if(UNIX)
        target_link_libraries(sho_debug PRIVATE m)
    endif()
    target_compile_features(sho_debug PRIVATE cxx_std_20)
    if(WIN32)
        set_target_properties(sho_debug PROPERTIES PREFIX "" OUTPUT_NAME sho_debug) # sho_debug.dll
    endif()
    if(MINGW)
        # linked fully static like the exes (port 2200: -static from the top CMakeLists): no libc++ / libunwind /
        # winpthread DLLs beside it; stripped like launcher.exe (port 3052)
        target_link_options(sho_debug PRIVATE -s)
    endif()
    add_dependencies(sho_game sho_debug)
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        add_custom_command(TARGET sho_debug POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/debug"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:sho_debug>" "${PS2X_GAME_DIR_ABS}/debug/"
            COMMENT "port 6400: debug tools (sho_debug) -> ${PS2X_GAME_DIR_ABS}/debug" VERBATIM)
    endif()
    # port 11002 (automatic test runs, 12-19): debug\sho_autotest.exe (picture compare + log scan, plain C) and
    # the run's bat, spot lists and pad scripts into build\pc\autotest (src/tools/autotest/files). Debug builds only.
    add_executable(sho_autotest src/tools/autotest/sho_autotest.c)
    target_include_directories(sho_autotest PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/lib/gfx/third_party")
    if(UNIX)
        target_link_libraries(sho_autotest PRIVATE m)
    endif()
    if(MINGW)
        target_link_options(sho_autotest PRIVATE -s)
    endif()
    add_dependencies(sho_game sho_autotest)
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        add_custom_command(TARGET sho_autotest POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/debug" "${PS2X_GAME_DIR_ABS}/autotest"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:sho_autotest>" "${PS2X_GAME_DIR_ABS}/debug/"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/src/tools/autotest/files" "${PS2X_GAME_DIR_ABS}/autotest"
            COMMENT "port 11002: automatic test runs -> ${PS2X_GAME_DIR_ABS}/autotest" VERBATIM)
        # port 11008: the bat, spot lists and pad scripts copied again whenever one of them changes (11002's copy ran only
        # when sho_autotest.exe was linked again, so 11006's autotest.bat never reached build\pc\autotest)
        file(GLOB PS2X_AUTOTEST_FILES_11008 CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/tools/autotest/files/*")
        set(PS2X_AUTOTEST_STAMP_11008 "${CMAKE_CURRENT_BINARY_DIR}/autotest_files_11008.stamp")
        add_custom_command(OUTPUT "${PS2X_AUTOTEST_STAMP_11008}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/autotest"
            COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/src/tools/autotest/files" "${PS2X_GAME_DIR_ABS}/autotest"
            COMMAND ${CMAKE_COMMAND} -E touch "${PS2X_AUTOTEST_STAMP_11008}"
            DEPENDS ${PS2X_AUTOTEST_FILES_11008}
            COMMENT "port 11008: automatic test run files -> ${PS2X_GAME_DIR_ABS}/autotest" VERBATIM)
        add_custom_target(sho_autotest_files_11008 ALL DEPENDS "${PS2X_AUTOTEST_STAMP_11008}")
        add_dependencies(sho_game sho_autotest_files_11008)
    endif()
    message(STATUS "port 6400: debug tools on: sho_debug built and copied to ${PS2X_GAME_DIR_ABS}/debug")
else()
    message(STATUS "port 6400: debug tools off (PS2X_DEBUG_TOOLS=OFF): compiled out of the game, no DLL")
endif()

# port 13200 / 13201: disc\use_disc_drive.bat / .sh (play from the PS2 disc in the DVD drive) and disc\disc_read_test.bat
# / .sh (sho --disc-read-test) copied next to the game (build\pc\disc), again whenever one of them changes
if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/.." AND NOT PS2X_IS_VITA AND NOT PS2X_IS_ANDROID)
    file(GLOB PS2X_DISC_FILES_13200 CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/tools/disc_13200/files/*")
    set(PS2X_DISC_STAMP_13200 "${CMAKE_CURRENT_BINARY_DIR}/disc_files_13200.stamp")
    add_custom_command(OUTPUT "${PS2X_DISC_STAMP_13200}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}/disc"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/src/tools/disc_13200/files" "${PS2X_GAME_DIR_ABS}/disc"
        COMMAND ${CMAKE_COMMAND} -E touch "${PS2X_DISC_STAMP_13200}"
        DEPENDS ${PS2X_DISC_FILES_13200}
        COMMENT "port 13200: disc drive bats -> ${PS2X_GAME_DIR_ABS}/disc" VERBATIM)
    add_custom_target(sho_disc_files_13200 ALL DEPENDS "${PS2X_DISC_STAMP_13200}")
    if(TARGET sho_game)
        add_dependencies(sho_game sho_disc_files_13200)
    endif()
endif()

# sho patch 4841: SDL3 (window, input, rumble, sound) behind the small platform layer (src/lib/platform/
# ps2x_platform.h), ready for the raylib-to-SDL3 swap. SDL3 is fetched once (pinned release, hash-checked) and built
# static, so no SDL3.dll. Today only tools/sdl3_check (sdl3_check.exe next to sho.exe) uses it: it opens a window,
# lists screens and pads, rumbles, plays a tone, and writes sdl3_check.log. The game does not link it yet.
# PS2X_SDL3=OFF: not fetched or built.
option(PS2X_SDL3 "Build the SDL3 platform layer and sdl3_check (patch 4841)" ON)
if(PS2X_SDL3 AND NOT PS2X_IS_VITA AND NOT PS2X_IS_ANDROID)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
    set(SDL_DISABLE_INSTALL ON CACHE BOOL "" FORCE)
    # port 11200 (12-20: "support for the newest steam controller without using steam"): SDL3 3.4.22 (was
    # 3.2.26). SDL 3.4 reads the new Steam Controller itself (its HIDAPI "Steam Triton" driver: USB cable, Valve's
    # wireless dongle, Bluetooth), so it works with Steam closed or not installed; 3.2.26 only saw it through Steam
    # Input. -DPS2X_SDL3_OLD=ON: the old 3.2.26 again (the build-time off switch; PS2X_11200_OFF=1 is the run-time one).
    option(PS2X_SDL3_OLD "port 11200 off: build with SDL3 3.2.26 instead of 3.4.22" OFF)
    if(PS2X_SDL3_OLD)
        set(PS2X_SDL3_VER 3.2.26)
        set(PS2X_SDL3_SHA256 dad488474a51a0b01d547cd2834893d6299328d2e30f479a3564088b5476bae2)
    else()
        set(PS2X_SDL3_VER 3.4.22)
        set(PS2X_SDL3_SHA256 60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427)
    endif()
    # port 11200: on Linux SDL 3.4 stops ("Couldn't find dependency package for XSCRNSAVER / XTEST") where 3.2 left a
    # missing optional X11 extension out quietly; build.sh's Zig build has neither header (both were off with
    # 3.2.26 too). Off only when its header or library isn't there, so a system build that has them keeps them
    if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND NOT PS2X_SDL3_OLD)
        find_file(PS2X_11200_XSS_H NAMES "X11/extensions/scrnsaver.h")
        find_library(PS2X_11200_XSS_LIB NAMES Xss)
        if(NOT PS2X_11200_XSS_H OR NOT PS2X_11200_XSS_LIB)
            set(SDL_X11_XSCRNSAVER OFF CACHE BOOL "" FORCE)
        endif()
        find_file(PS2X_11200_XTEST_H NAMES "X11/extensions/XTest.h")
        find_library(PS2X_11200_XTST_LIB NAMES Xtst)
        if(NOT PS2X_11200_XTEST_H OR NOT PS2X_11200_XTST_LIB)
            set(SDL_X11_XTEST OFF CACHE BOOL "" FORCE)
        endif()
    endif()
    FetchContent_Declare(ps2x_sdl3
        URL "https://github.com/libsdl-org/SDL/releases/download/release-${PS2X_SDL3_VER}/SDL3-${PS2X_SDL3_VER}.tar.gz"
        URL_HASH SHA256=${PS2X_SDL3_SHA256}
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(ps2x_sdl3)
    add_library(ps2x_platform STATIC
        src/lib/platform/ps2x_platform_sdl3.cpp
        src/lib/native/ps2x_clock.cpp src/lib/native/ps2x_stall_8153.c
        src/lib/native/ps2x_split_8900.c)
    target_include_directories(ps2x_platform PUBLIC src/lib/platform src/lib)
    target_compile_features(ps2x_platform PUBLIC cxx_std_20)
    target_link_libraries(ps2x_platform PUBLIC SDL3::SDL3-static)
    add_executable(sdl3_check tools/sdl3_check/sdl3_check.cpp)
    target_link_libraries(sdl3_check PRIVATE ps2x_platform)
    if(MINGW)
        target_link_options(sdl3_check PRIVATE -s "-Wl,--allow-multiple-definition") # stripped, as port 3052
    endif()
    if(TARGET sho_game)
        add_dependencies(sho_game sdl3_check)
    endif()
    if(IS_DIRECTORY "${PS2X_GAME_DIR_ABS}/..")
        add_custom_command(TARGET sdl3_check POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory "${PS2X_GAME_DIR_ABS}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:sdl3_check>" "${PS2X_GAME_DIR_ABS}/"
            COMMENT "patch 4841: sdl3_check -> ${PS2X_GAME_DIR_ABS}" VERBATIM)
    endif()
    message(STATUS "patch 4841: SDL3 ${PS2X_SDL3_VER} platform layer + sdl3_check built (port 11200)")
    # sho patch 5200: the game's sound goes out through SDL3's audio (port 6613: the window, keys and mouse are our own
    # SDL3 code too). PS2X_5200_OFF=1 at run time: the window layer's audio stream (SDL3 too since 6613).
    add_library(ps2x_audio_out STATIC src/lib/platform/ps2x_audio_out_sdl3.cpp)
    target_include_directories(ps2x_audio_out PUBLIC src/lib/platform)
    target_compile_features(ps2x_audio_out PUBLIC cxx_std_20)
    target_link_libraries(ps2x_audio_out PUBLIC SDL3::SDL3-static)
    if(TARGET ps2_runtime)
        target_link_libraries(ps2_runtime PRIVATE ps2x_audio_out)
        target_compile_definitions(ps2_runtime PRIVATE PS2X_HAS_SDL3_AUDIO=1)
        message(STATUS "patch 5200: the game's sound through SDL3 audio")
    endif()
endif()

# port 3040: icons for sho.exe and launcher.exe, made from the game disc when CMake configures (nothing from the game
# is in the patch): tools/sho_icons.py writes <build>/sho_icons/sho.ico (port 3041: the Jocasta artifact, the
# inventory item's own model and texture seen from above) and launcher.ico (3041: the Flauros, the game's memory-card
# pyramid MC_Icon.ico, as the old project's make_icon.py drew it), each with a .rc naming it GLFW_ICON (Explorer,
# the taskbar, and the window: SDL3 takes the exe's first icon, port 6613). 3041 makes them again when sho_icons.py changes (stamp in the folder).
# The disc: iso= in build\pc\sho_pc.ini, else build\pc\gamedata\*.iso. Made once; delete <build>/sho_icons to make
# them again. No disc or no Python: a STATUS line, and the exes are built without icons. PS2X_APP_ICON (patch 0074)
# set to a .ico still wins for sho.exe.
# port 7401 (12-05, requested: the release exes must not carry the game's pictures): OFF by default. The exes are built
# with no game icon; the launcher's Import Icons (psp_tool --import-icons) draws them from the player's own disc and
# puts them into the exes on that PC (kept in build\pc\icons, put back after each build by build.bat).
# -DPS2X_DISC_ICONS=ON: the old way, drawn at configure time and built in.
option(PS2X_DISC_ICONS "Draw the exe icons from the disc at configure time and build them in (port 3040; off: port 7401)" OFF)
if(WIN32 AND PS2X_DISC_ICONS)
    set(PS2X_ICONS_DIR "${CMAKE_BINARY_DIR}/sho_icons")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tools/sho_icons.py")
    file(SHA1 "${CMAKE_CURRENT_SOURCE_DIR}/tools/sho_icons.py" _ps2x_icons_sha)
    set(_ps2x_icons_old "")
    if(EXISTS "${PS2X_ICONS_DIR}/maker.sha1")
        file(READ "${PS2X_ICONS_DIR}/maker.sha1" _ps2x_icons_old)
    endif()
    if(NOT EXISTS "${PS2X_ICONS_DIR}/sho.ico" OR NOT EXISTS "${PS2X_ICONS_DIR}/launcher.ico"
       OR NOT _ps2x_icons_old STREQUAL _ps2x_icons_sha)
        set(_ps2x_icons_py "$ENV{PY}")   # build.bat's Python (llvm-mingw's, or the venv / py -3 it found)
        if(NOT _ps2x_icons_py OR NOT EXISTS "${_ps2x_icons_py}")
            get_filename_component(_ps2x_cc_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
            find_program(PS2X_ICONS_PYTHON NAMES python3 python HINTS "${_ps2x_cc_dir}/../python/bin")
            set(_ps2x_icons_py "${PS2X_ICONS_PYTHON}")
        endif()
        if(_ps2x_icons_py)
            execute_process(
                COMMAND "${_ps2x_icons_py}" -I "${CMAKE_CURRENT_SOURCE_DIR}/tools/sho_icons.py" "${PS2X_GAME_DIR_ABS}" "${PS2X_ICONS_DIR}"
                RESULT_VARIABLE _ps2x_icons_rc OUTPUT_VARIABLE _ps2x_icons_out ERROR_VARIABLE _ps2x_icons_out
                OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_STRIP_TRAILING_WHITESPACE)
            # port 3042: 0 = made; 2 = no disc found (a warning, the exes are built without icons); anything else
            # (a crash, a missing module, a disc it can't read) stops the build with the maker's own output
            if(_ps2x_icons_rc EQUAL 0)
                message(STATUS "port 3040: ${_ps2x_icons_out}")
                file(WRITE "${PS2X_ICONS_DIR}/maker.sha1" "${_ps2x_icons_sha}")
            elseif(_ps2x_icons_rc EQUAL 2)
                message(WARNING "port 3040: ${_ps2x_icons_out}")
            else()
                message(FATAL_ERROR "port 3040/3042: making the exe icons failed (exit ${_ps2x_icons_rc}, "
                    "${_ps2x_icons_py} tools/sho_icons.py):\n${_ps2x_icons_out}\n"
                    "Delete ${PS2X_ICONS_DIR} and build again once fixed.")
            endif()
        else()
            message(WARNING "port 3040: no Python found (PY not set, none next to the compiler), sho.exe / launcher.exe get no icon")
        endif()
    endif()
    if(EXISTS "${PS2X_ICONS_DIR}/sho.rc" OR EXISTS "${PS2X_ICONS_DIR}/launcher.rc")
        enable_language(RC)
    endif()
    if(NOT PS2X_APP_ICON AND EXISTS "${PS2X_ICONS_DIR}/sho.rc" AND EXISTS "${PS2X_ICONS_DIR}/sho.ico")
        target_sources(sho_game PRIVATE "${PS2X_ICONS_DIR}/sho.rc")
        set_source_files_properties("${PS2X_ICONS_DIR}/sho.rc" PROPERTIES OBJECT_DEPENDS "${PS2X_ICONS_DIR}/sho.ico")
        message(STATUS "port 3040: sho.exe icon ${PS2X_ICONS_DIR}/sho.ico")
    endif()
    if(TARGET sho_launcher AND EXISTS "${PS2X_ICONS_DIR}/launcher.rc" AND EXISTS "${PS2X_ICONS_DIR}/launcher.ico")
        target_sources(sho_launcher PRIVATE "${PS2X_ICONS_DIR}/launcher.rc")
        set_source_files_properties("${PS2X_ICONS_DIR}/launcher.rc" PROPERTIES OBJECT_DEPENDS "${PS2X_ICONS_DIR}/launcher.ico")
        message(STATUS "port 3040: launcher.exe icon ${PS2X_ICONS_DIR}/launcher.ico")
    endif()
endif()

# port 7402 (12-05, requested: placeholder icons that Import Icons replaces): with PS2X_DISC_ICONS off (port 7401) the exes
# get our own placeholder icons (res/sho_placeholder.ico: a red serif 0 with a white outline on black (DejaVu Serif Bold 0); res/launcher_placeholder.ico: the same 0 on an outlined cog; nothing
# from the game). The group is SHO_ICON, language neutral, 7 sizes, so psp_tool --import-icons (port 7401) overwrites
# exactly these resources with the ones drawn from the disc.
if(WIN32 AND NOT PS2X_DISC_ICONS)
    enable_language(RC)
    foreach(_ph sho launcher)
        set(_ph_ico "${CMAKE_CURRENT_SOURCE_DIR}/res/${_ph}_placeholder.ico")
        if(EXISTS "${_ph_ico}")
            file(TO_CMAKE_PATH "${_ph_ico}" _ph_ico_path)
            file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${_ph}_placeholder_icon.rc"
                 CONTENT "LANGUAGE 0, 0\nSHO_ICON ICON \"@_ph_ico_path@\"\n" @ONLY)
            set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/${_ph}_placeholder_icon.rc" PROPERTIES OBJECT_DEPENDS "${_ph_ico}")
        endif()
    endforeach()
    if(EXISTS "${CMAKE_CURRENT_BINARY_DIR}/sho_placeholder_icon.rc" AND NOT PS2X_APP_ICON)
        target_sources(sho_game PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/sho_placeholder_icon.rc")
    endif()
    if(TARGET sho_launcher AND EXISTS "${CMAKE_CURRENT_BINARY_DIR}/launcher_placeholder_icon.rc")
        target_sources(sho_launcher PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/launcher_placeholder_icon.rc")
    endif()
endif()

# port 14900 (12-27, the tester on Linux: "the linux build doesn't have the right icons, it's just a square"): elsewhere
# than Windows an exe can't carry an icon resource, so the same two placeholder icons (our own, nothing from the game)
# are built into ps2x_app_sdl3.cpp as byte tables; the window uses them when the launcher's Import Icons hasn't saved
# icons/<exe name>.ico from the player's disc (those still win). PS2X_OWN_ICON_FALLBACK=OFF: not built in.
option(PS2X_OWN_ICON_FALLBACK "Build the placeholder window icons into sho / launcher where exes have no icon resource (port 14900)" ON)
if(NOT WIN32 AND PS2X_OWN_ICON_FALLBACK
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/res/sho_placeholder.ico" AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/res/launcher_placeholder.ico")
    set(_ic14900_dir "${CMAKE_CURRENT_BINARY_DIR}/icon_fallback_14900")
    set(_ic14900_text "// made by CMake (port 14900) from res/sho_placeholder.ico and res/launcher_placeholder.ico\n")
    foreach(_ic14900 sho launcher)
        set(_ic14900_ico "${CMAKE_CURRENT_SOURCE_DIR}/res/${_ic14900}_placeholder.ico")
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_ic14900_ico}")
        file(READ "${_ic14900_ico}" _ic14900_hex HEX)
        string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," _ic14900_hex "${_ic14900_hex}")
        string(REGEX REPLACE "((0x..,){32})" "\\1\n" _ic14900_hex "${_ic14900_hex}")
        if(_ic14900 STREQUAL "sho")
            string(APPEND _ic14900_text "static const unsigned char kShoIcon14900[] = {\n${_ic14900_hex}\n};\n")
        else()
            string(APPEND _ic14900_text "static const unsigned char kLauncherIcon14900[] = {\n${_ic14900_hex}\n};\n")
        endif()
    endforeach()
    # written only when it changes, so a new configure doesn't rebuild ps2x_app_sdl3.cpp
    file(WRITE "${_ic14900_dir}/ps2x_icon_fallback_14900.inc.new" "${_ic14900_text}")
    configure_file("${_ic14900_dir}/ps2x_icon_fallback_14900.inc.new" "${_ic14900_dir}/ps2x_icon_fallback_14900.inc" COPYONLY)
    set_property(SOURCE src/lib/platform/ps2x_app_sdl3.cpp APPEND PROPERTY COMPILE_DEFINITIONS PS2X_ICON_FALLBACK_14900=1)
    set_property(SOURCE src/lib/platform/ps2x_app_sdl3.cpp APPEND PROPERTY INCLUDE_DIRECTORIES "${_ic14900_dir}")
    set_property(SOURCE src/lib/platform/ps2x_app_sdl3.cpp APPEND PROPERTY OBJECT_DEPENDS "${_ic14900_dir}/ps2x_icon_fallback_14900.inc")
    message(STATUS "port 14900: own window icons built in (res/sho_placeholder.ico, res/launcher_placeholder.ico)")
endif()

# port 3051: version information and a Windows manifest in sho.exe and launcher.exe (11-23: Bitdefender
# quarantined launcher.exe as Gen:Variant.Lazy, a generic guess for small unsigned programs that carry nothing about
# themselves). Each exe gets a VERSIONINFO (product, file description, version, original file name) and a manifest
# (asInvoker: never asks for administrator rights; supportedOS Windows 7 to 11; per-monitor DPI aware v2, which
# raylib's GLFW sets at start anyway; long paths; common controls 6). The version is 1.0.<year>.<month*100+day> of the
# day CMake configured. MSVC's own generated manifest is turned off so there is one. PS2X_EXE_RESOURCES=OFF: none.
option(PS2X_EXE_RESOURCES "Version information and a manifest in sho.exe / launcher.exe (port 3051)" ON)
if(WIN32 AND PS2X_EXE_RESOURCES)
    enable_language(RC)
    string(TIMESTAMP _sho_year "%Y")
    string(TIMESTAMP _sho_month "%m")
    string(TIMESTAMP _sho_day "%d")
    math(EXPR _sho_mmdd "${_sho_month} * 100 + ${_sho_day}")
    set(SHO_VERSION_DOTS "1.0.${_sho_year}.${_sho_mmdd}")
    set(SHO_VERSION_COMMAS "1,0,${_sho_year},${_sho_mmdd}")
    function(ps2x_exe_resources target exe_name exe_id description)
        set(SHO_EXE_NAME "${exe_name}")
        set(SHO_EXE_ID "${exe_id}")
        set(SHO_FILE_DESCRIPTION "${description}")
        set(_dir "${CMAKE_CURRENT_BINARY_DIR}/exe_resources/${exe_id}")
        set(SHO_MANIFEST_PATH "${_dir}/${exe_id}.manifest")
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/res/sho_exe.manifest.in" "${SHO_MANIFEST_PATH}" @ONLY)
        configure_file("${CMAKE_CURRENT_SOURCE_DIR}/res/sho_version.rc.in" "${_dir}/${exe_id}_version.rc" @ONLY)
        target_sources(${target} PRIVATE "${_dir}/${exe_id}_version.rc")
        set_source_files_properties("${_dir}/${exe_id}_version.rc" PROPERTIES OBJECT_DEPENDS "${SHO_MANIFEST_PATH}")
        if(MSVC)
            target_link_options(${target} PRIVATE /MANIFEST:NO)
        endif()
    endfunction()
    ps2x_exe_resources(sho_game "sho.exe" "sho" "Silent Hill Origins PC port (fan-made)")
    if(TARGET sho_launcher)
        ps2x_exe_resources(sho_launcher "launcher.exe" "launcher" "Silent Hill Origins PC port settings and launcher (fan-made)")
    endif()
    message(STATUS "port 3051: version ${SHO_VERSION_DOTS} and a manifest in sho.exe / launcher.exe")
endif()

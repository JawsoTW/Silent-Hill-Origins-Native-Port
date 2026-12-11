cmake_minimum_required(VERSION 3.21)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VITASDK})
    set(PS2X_VITA_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake")
    if(EXISTS "${PS2X_VITA_TOOLCHAIN_FILE}")
        set(CMAKE_TOOLCHAIN_FILE "${PS2X_VITA_TOOLCHAIN_FILE}" CACHE PATH
            "Toolchain file used for cross-compiling" FORCE)
        message(STATUS "Using VitaSDK toolchain from VITASDK: ${CMAKE_TOOLCHAIN_FILE}")
    endif()
endif()

project(sho)

# sho patch 0113: Windows builds one self-contained executable: the C/C++ runtime is linked in (/MT: no Visual
# C++ redistributable needed) and so is FFmpeg (its static build, core/CMakeLists.txt), so nothing has to sit
# beside the .exe. OFF: the DLL build as before (/MD, FFmpeg DLLs copied beside the .exe).
if(MSVC)
    option(PS2X_STATIC_EXE "Windows: one self-contained .exe (static C/C++ runtime and FFmpeg, no DLLs)" ON)
    if(PS2X_STATIC_EXE)
        set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
        # (also for the downloaded libraries whose cmake_minimum_required predates CMake 3.15)
        set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
        # downloaded libraries that pick the DLL runtime themselves unless told: libdwarf (in the recompiler: the
        # first build stopped linking ps2_recomp, its /MD objects against everything else's /MT) and GLFW. FORCE:
        # their own default is already in the cache of an earlier DLL build.
        set(LIBDWARF_CRT "MT" CACHE STRING "Either MT or MD, specifies whether to use the static or dynamic MSVCRT." FORCE)
        set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF CACHE BOOL "Use MSVC runtime library DLL" FORCE)
    endif()
endif()
# sho-origins-native port 2200: the same with Clang from llvm-mingw (build.bat's default since 2200): -static links
# libc++, libunwind and winpthread into each .exe, so nothing has to sit beside it either (FFmpeg: built from
# source and linked in, core/CMakeLists.txt)
if(MINGW)
    option(PS2X_STATIC_EXE "Windows: one self-contained .exe (static C/C++ runtime and FFmpeg, no DLLs)" ON)
    if(PS2X_STATIC_EXE)
        add_link_options(-static)
    endif()
endif()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(PS2X_BUILD_RUNTIME "Build core" ON)

if(ANDROID)
    message(STATUS "Android target detected, building runtime only")
endif()

set(PS2X_IS_ARM_TARGET OFF)
set(PS2X_IS_AARCH64_TARGET OFF)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64|ARM64")
    set(PS2X_IS_ARM_TARGET ON)
    set(PS2X_IS_AARCH64_TARGET ON)
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "^arm|^ARM")
    set(PS2X_IS_ARM_TARGET ON)
endif()

if((CMAKE_C_COMPILER MATCHES "arm-vita-eabi") OR
   (CMAKE_CXX_COMPILER MATCHES "arm-vita-eabi"))
    set(PS2X_IS_ARM_TARGET ON)
endif()

if(PS2X_IS_ARM_TARGET)
    message(STATUS "ARM target detected, fetching sse2neon")

    include(FetchContent)
    FetchContent_Declare(
        sse2neon
        GIT_REPOSITORY https://github.com/DLTcollab/sse2neon.git
        GIT_TAG v1.9.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(sse2neon)

    include_directories(${sse2neon_SOURCE_DIR})
    add_compile_definitions(USE_SSE2NEON)

    if(PS2X_IS_AARCH64_TARGET AND APPLE)
        # macOS ARM64 already uses optimal defaults
        message(STATUS "macOS ARM64 - using default compiler flags")
    elseif(PS2X_IS_AARCH64_TARGET AND MSVC)
        # Windows ARM64 - MSVC already uses optimal defaults
        message(STATUS "Windows ARM64 (MSVC) - using default compiler flags")
    elseif(PS2X_IS_AARCH64_TARGET)
        # Linux ARM64 - add NEON flags
        message(STATUS "Non-Apple ARM64 - adding NEON compiler flags")
        add_compile_options(-march=armv8-a+fp+simd)

        # Try to enable crypto and CRC extensions if supported
        include(CheckCXXCompilerFlag)
        check_cxx_compiler_flag("-march=armv8-a+fp+simd+crypto+crc" COMPILER_SUPPORTS_CRYPTO_CRC)
        if(COMPILER_SUPPORTS_CRYPTO_CRC)
            set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -march=armv8-a+fp+simd+crypto+crc")
            message(STATUS "Crypto and CRC extensions enabled")
        else()
            add_compile_options(-march=armv8-a+fp+simd)
        endif()
    endif()
endif()

# sho patch 0112: GCC/Clang on x86-64 (Linux) need SSE4.1 enabled for the runtime's SSE4.1 intrinsics (MSVC allows
# them without a flag)
if(NOT MSVC AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    add_compile_options(-msse4.1)
endif()

if(PS2X_BUILD_RUNTIME)
    add_subdirectory("iop")
    add_subdirectory("core")
endif()

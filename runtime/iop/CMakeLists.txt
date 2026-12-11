cmake_minimum_required(VERSION 3.21)

project(iop LANGUAGES CXX)

option(PS2X_IOP_BUILD_TESTS "Build iop emulator smoke tests" OFF)

add_library(ps2_iop STATIC
    src/ps2_path.cpp
    src/iop_module_manager.cpp
    src/iop_subsystem.cpp
    src/emulator/iop_emulator.cpp
    src/emulator/core/iop_fiber.cpp # sho-decomp-clean port 4800
    src/emulator/core/iop_kernel.cpp
    src/emulator/core/iop_memory.cpp
    src/emulator/core/iop_spu2.cpp
    src/emulator/core/iop_sio2.cpp
    src/emulator/services/iop_module_loader.cpp
    src/emulator/services/iop_rpc.cpp
    src/emulator/imports/iop_cdvd.cpp
    src/emulator/imports/iop_heaplib.cpp
    src/emulator/imports/iop_imports.cpp
    src/emulator/imports/iop_intrman.cpp
    src/emulator/imports/iop_ioman.cpp
    src/emulator/imports/iop_loadcore.cpp
    src/emulator/imports/iop_stdio.cpp
    src/emulator/imports/iop_sysclib.cpp
    src/emulator/imports/iop_sysmem.cpp
    src/emulator/imports/iop_timrman.cpp
    src/emulator/imports/iop_vblank.cpp
    src/modules/dbcman.cpp
    src/modules/libsd.cpp
    src/modules/mcserv.cpp
)

target_compile_features(ps2_iop PUBLIC cxx_std_20)

# sho-decomp-clean port 5501: the R3000 interpreter (src/emulator/core/iop_cpu.cpp) is built only when the game has no
# hand-written IOP modules to run instead. With them (the same folders core/CMakeLists.txt looks in: the
# PS2X_IOP_DECOMP_DIR or PS2X_DECOMP_DIR/iop given, else port 5500's sho-origins-native/decomp/iop), every IOP function
# the game runs is hand-written C++ (Ally 11-28 03:38 run: 1123 built in, nothing interpreted), so no IOP CPU emulator
# is built at all. -DPS2X_5501_OFF=ON: always built, as before.
option(PS2X_5501_OFF "Always build the IOP's R3000 interpreter (port 5501)" OFF)
set(PS2X_5501_IOP_DIR "")
if(PS2X_IOP_DECOMP_DIR AND EXISTS "${PS2X_IOP_DECOMP_DIR}/include/iop_decomp.h")
    set(PS2X_5501_IOP_DIR "${PS2X_IOP_DECOMP_DIR}")
elseif(PS2X_DECOMP_DIR AND EXISTS "${PS2X_DECOMP_DIR}/iop/include/iop_decomp.h")
    set(PS2X_5501_IOP_DIR "${PS2X_DECOMP_DIR}/iop")
elseif(NOT PS2X_5500_OFF AND NOT PS2X_IOP_DECOMP_DIR AND NOT PS2X_DECOMP_DIR)
    foreach(up "../../.." "..")
        if(NOT PS2X_5501_IOP_DIR AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${up}/decomp/iop/include/iop_decomp.h")
            set(PS2X_5501_IOP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${up}/decomp/iop")
        endif()
    endforeach()
endif()
if(PS2X_5501_IOP_DIR AND NOT PS2X_5501_OFF)
    target_compile_definitions(ps2_iop PUBLIC PS2X_IOP_NO_INTERPRETER=1)
    message(STATUS "IOP (port 5501): no R3000 interpreter built (hand-written IOP modules from ${PS2X_5501_IOP_DIR})")
else()
    target_sources(ps2_iop PRIVATE src/emulator/core/iop_cpu.cpp)
    message(STATUS "IOP (port 5501): the R3000 interpreter is built (no hand-written IOP modules found)")
endif()

target_include_directories(ps2_iop
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

add_library(ps2x::iop ALIAS ps2_iop)

if(PS2X_IOP_BUILD_TESTS)
    enable_testing()
    add_executable(ps2_iop_emulator_tests tests/iop_emulator_tests.cpp)
    target_link_libraries(ps2_iop_emulator_tests PRIVATE ps2_iop)
    add_test(NAME ps2_iop_emulator_tests COMMAND ps2_iop_emulator_tests)

    add_executable(ps2_iop_import_tests tests/iop_import_tests.cpp)
    target_link_libraries(ps2_iop_import_tests PRIVATE ps2_iop)
    target_include_directories(ps2_iop_import_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    add_test(NAME ps2_iop_import_tests COMMAND ps2_iop_import_tests)

    add_executable(ps2_iop_compatibility_tests tests/iop_compatibility_tests.cpp)
    target_link_libraries(ps2_iop_compatibility_tests PRIVATE ps2_iop)
    add_test(NAME ps2_iop_compatibility_tests COMMAND ps2_iop_compatibility_tests)

    add_executable(ps2_iop_import_version_tests tests/iop_import_version_tests.cpp)
    target_link_libraries(ps2_iop_import_version_tests PRIVATE ps2_iop)
    target_include_directories(ps2_iop_import_version_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
    add_test(NAME ps2_iop_import_version_tests COMMAND ps2_iop_import_version_tests)

endif()

install(TARGETS ps2_iop
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/
    DESTINATION include
)

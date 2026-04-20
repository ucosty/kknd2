cmake_minimum_required(VERSION 3.10)
project(KKND2_Logic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)

set(SOURCES
        src/level.cpp
        src/types.h
        src/init.cpp
        src/unsorted.cpp
        src/heap.cpp
        src/heap.h
        src/windows.cpp
        src/dllmain.cpp
        src/logger.cpp
        src/exports.def
        src/unsorted.h
        src/version.rc
)

# Create the DLL
if (CMAKE_COMPILER_IS_GNUCXX)
    add_compile_options(-m32)
    add_link_options(-m32)
endif ()

add_library(kknd SHARED ${SOURCES})

target_link_libraries(kknd PRIVATE "-static-libgcc" "-static-libstdc++" "-static")
set_target_properties(kknd PROPERTIES OUTPUT_NAME "dsound")
target_compile_definitions(kknd PRIVATE _WIN32_WINNT=0x0500)
target_link_options(kknd PRIVATE "-Wl,--kill-at")
set_target_properties(kknd PROPERTIES
        PREFIX ""
        SUFFIX ".dll"
        OUTPUT_NAME "DSOUND"
)

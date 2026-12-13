cmake_minimum_required(VERSION 3.16)
project(TinyParserStarter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# ---------------------------------------------------------------------------
# Parser core static library.
# Every member contributes one or more of these translation units. Keeping
# them in a library means the GUI (and future console tests) reuse exactly the
# same parser code.
# ---------------------------------------------------------------------------
add_library(tiny_parser_core STATIC
    Parser/src/ParserCore.cpp       # Member 1
    Parser/src/Statements.cpp       # Member 2
    Parser/src/BasicStatements.cpp  # Member 3
    Parser/src/Expressions.cpp      # Member 4
    Parser/src/Terms.cpp            # Member 5
    Parser/src/Factors.cpp          # Member 6
    Parser/src/TokenLoader.cpp      # Member 5
)
target_include_directories(tiny_parser_core PUBLIC Parser/include)
target_compile_features(tiny_parser_core PUBLIC cxx_std_17)

# ---------------------------------------------------------------------------
# Existing scanner executable. Its source is unchanged apart from including the
# shared Token.h; command-line behaviour and output format are identical.
# ---------------------------------------------------------------------------
add_executable(tiny_scanner main.cpp)
target_include_directories(tiny_scanner PRIVATE Parser/include)

# ---------------------------------------------------------------------------
# GUI desktop executable (mandatory deliverable).
# SDL2 is used only by the GUI layer; the parser core has no GUI dependency.
# Primarily discovered through SDL2's CMake package, falling back to pkg-config.
#
# WIN32 is ignored on Linux. On Windows it selects the GUI subsystem and makes
# SDL2main's WinMain the entry point; Parser/main.cpp includes SDL.h so its
# main() is renamed to SDL_main as SDL2main expects.
#
# Windows deployment: the shared SDL2 build needs SDL2.dll next to the .exe
# (MinGW builds also need their runtime DLLs). A static SDL2 build avoids the
# DLL but needs the static triplet/library. See Parser_Function_Assignment.md.
# ---------------------------------------------------------------------------
find_package(SDL2 CONFIG QUIET)
if(TARGET SDL2::SDL2)
    set(TINY_SDL2_INCLUDE_DIRS "")
    set(TINY_SDL2_LIBRARY_DIRS "")
    set(TINY_SDL2_LIBRARIES SDL2::SDL2)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED sdl2)
    set(TINY_SDL2_INCLUDE_DIRS ${SDL2_INCLUDE_DIRS})
    set(TINY_SDL2_LIBRARY_DIRS ${SDL2_LIBRARY_DIRS})
    set(TINY_SDL2_LIBRARIES ${SDL2_LIBRARIES})
endif()

add_executable(tiny_parser WIN32
    Parser/main.cpp
    Parser/gui/GuiApp.cpp           # Member 6
    Parser/gui/TreeRenderer.cpp     # Member 6
    Parser/gui/UiFont.cpp           # Member 6
)
target_include_directories(tiny_parser PRIVATE
    Parser/gui
    Parser/include
    ${TINY_SDL2_INCLUDE_DIRS}
)
if(TINY_SDL2_LIBRARY_DIRS)
    target_link_directories(tiny_parser PRIVATE ${TINY_SDL2_LIBRARY_DIRS})
endif()
target_link_libraries(tiny_parser PRIVATE tiny_parser_core)
# SDL2main must come before SDL2 so its WinMain entry point is linked.
if(TARGET SDL2::SDL2main)
    target_link_libraries(tiny_parser PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(tiny_parser PRIVATE ${TINY_SDL2_LIBRARIES})

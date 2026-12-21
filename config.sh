#!/bin/bash

# Central configuration - edit values here, all scripts pick them up

APP_NAME="pale_frontier"

SOURCES=(
    "src/main.cpp"
    "src/space/spaceloop.cpp"
    "src/surface/surfaceloop.cpp"
    "src/space/planets.cpp"
    "src/space/items.cpp"
    "src/items/effects.cpp"
    "src/space/stars.cpp"
    "src/space/player.cpp"
    "src/surface/player.cpp"
    "src/surface/clouds.cpp"
    "src/surface/items.cpp"
    "src/fastrand.cpp"
    "src/glibc_compat.c"
)

LIBS=(
    "libs/raylib/libraylib.a"
)

LIBS_WINDOWS=(
    "libs/raylib/libraylib-mingw.a"
)

HEADERS=(
    "src/config.hpp"
    "src/fileio.hpp"
    "src/global.hpp"
    "src/items/effects.hpp"
    "src/main.hpp"
    "src/space/spaceloop.hpp"
    "src/surface/surfaceloop.hpp"
    "src/space/planets.hpp"
    "src/space/items.hpp"
    "src/space/stars.hpp"
    "src/space/player.hpp"
    "src/surface/player.hpp"
    "src/surface/clouds.hpp"
    "src/surface/items.hpp"
    "src/fastrand.hpp"
    "src/random.h"
    "libs/raylib/raylib.h"
    "libs/nlohmann/json.hpp"
    "libs/raylib/raymath.h"
    "libs/raylib/rlgl.h"
)

#ifndef SURFACELOOP_H
#define SURFACELOOP_H

#include "../global.hpp"

namespace surface_loop
{
    GameScreen runGameLoop(bool resume = false);
    GameScreen drawSurface();
    void generateSurface();
    void loadPortTexture();
    void unloadPortTexture();
    void loadCloudTexture(int planet_index);
    void unloadCloudTexture();
    void drawClouds();
}

#endif

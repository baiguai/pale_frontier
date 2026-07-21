#ifndef SURFACE_ITEMS_H
#define SURFACE_ITEMS_H

#include "../global.hpp"
#include <cmath>

namespace surface_loop
{
    void loadItemTextures();
    void unloadItemTextures();
    GameScreen drawItems();
    void configureItem(int sector_x, int sector_y, int texIndex);
}

#endif

#ifndef SPACE_ITEMS_H
#define SPACE_ITEMS_H

#include "../global.hpp"
#include "../items/effects.hpp"
#include <cmath>

namespace space_loop
{
    void loadItemTextures();
    void unloadItemTextures();
    GameScreen drawItems();
    void configureItem(int sector_x, int sector_y, int texIndex);
}

#endif

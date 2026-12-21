#ifndef ITEM_EFFECTS_H
#define ITEM_EFFECTS_H

#include "../fileio.hpp"
#include "../../libs/raylib/raylib.h"
#include <cstdint>
#include <vector>

namespace item_effects
{
    enum class Type { None, Glow };

    struct Effect
    {
        Type type{ Type::None };
        Color color{ 255, 255, 255, 255 };
    };

    struct Config
    {
        std::vector<Effect> effects;
    };

    Config parse(const json& itemData);
    void drawBehindSprite(const Config& config, Texture2D texture, Vector2 position, uint64_t sectorSeed);
}

#endif

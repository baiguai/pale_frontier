#include "effects.hpp"
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

namespace item_effects
{
    static Color parseEffectColor(const std::string& text)
    {
        Color color{ 255, 255, 255, 255 };
        if (std::sscanf(text.c_str(), "%hhu, %hhu, %hhu, %hhu",
                        &color.r, &color.g, &color.b, &color.a) != 4)
        {
            std::cout << "ERROR:: Invalid effect-color '" << text << "'; using white.\n";
        }
        return color;
    }

    static Type parseType(const std::string& text)
    {
        if (text == "glow") return Type::Glow;
        return Type::None;
    }

    static void drawGlow(const Effect& effect, Texture2D texture, Vector2 position, uint64_t sectorSeed)
    {
        float period = 1.4f;
        float phase = std::fmod(static_cast<float>(GetTime()) +
                                static_cast<float>(sectorSeed % 1000) / 1000.0f, period) / period;

        Vector2 center{ position.x + texture.width / 2.0f, position.y + texture.height / 2.0f };
        float radius = texture.width / 2.0f + 2.0f + phase * 14.0f;

        DrawCircleLinesEx(center, radius, 1.0f, Fade(effect.color, 0.8f * (1.0f - phase)));
    }

    Config parse(const json& itemData)
    {
        Config config;
        if (!itemData.is_object() || !itemData.contains("effect")) return config;

        std::vector<std::string> names;
        const auto& effectData = itemData.at("effect");
        if (effectData.is_string())
        {
            names.push_back(effectData.get<std::string>());
        }
        else if (effectData.is_array())
        {
            for (const auto& value : effectData)
            {
                if (value.is_string()) names.push_back(value.get<std::string>());
            }
        }

        if (names.empty()) return config;

        Color color = parseEffectColor(itemData.value("effect-color", std::string{ "255, 255, 255, 255" }));
        for (const auto& name : names)
        {
            Type type = parseType(name);
            if (type != Type::None) config.effects.push_back({ type, color });
        }

        return config;
    }

    void drawBehindSprite(const Config& config, Texture2D texture, Vector2 position, uint64_t sectorSeed)
    {
        for (const auto& effect : config.effects)
        {
            switch (effect.type)
            {
                case Type::Glow:
                    drawGlow(effect, texture, position, sectorSeed);
                    break;
                case Type::None:
                    break;
            }
        }
    }
}

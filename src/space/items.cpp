#include <vector>
#include <filesystem>
#include <algorithm>
#include <iomanip>
#include <cstdio>
#include "items.hpp"
namespace fs = std::filesystem;

namespace space_loop
{
    std::vector<Texture2D> itemTextures;
    std::vector<std::string> itemEffects;
    // Per-item RGBA color for effects, parsed from the item's "effect-color" field.
    std::vector<Color> itemEffectColors;

    // Convert a comma-separated "r, g, b, a" string into a raylib Color.
    Color parseEffectColor(const std::string& text)
    {
        // Default to white if the field is missing or malformed.
        Color color{ 255, 255, 255, 255 };
        if (std::sscanf(text.c_str(), "%hhu, %hhu, %hhu, %hhu",
                        &color.r, &color.g, &color.b, &color.a) != 4)
        {
            std::cout << "ERROR:: Invalid effect-color '" << text << "'; using white.\n";
        }
        return color;
    }

    void loadItemTextures()
    {
        itemTextures.clear();
        itemEffects.clear();
        // Reset all per-item data before reloading the item JSON files.
        itemEffectColors.clear();

        std::string itemDir = "data/space/items/";
        if (!fs::exists(itemDir))
        {
            std::cout << "ERROR:: Items JSON DIR does not exist.\n";
            return;
        }

        // Collect item JSON files in index order (item_0.json, item_1.json, ...)
        std::vector<std::string> jsonFiles;
        for (const auto& entry : fs::directory_iterator(itemDir))
        {
            if (entry.is_regular_file())
            {
                auto name = entry.path().filename().string();
                if (name.rfind("item_", 0) == 0 && name.ends_with(".json"))
                {
                    jsonFiles.push_back(name);
                }
            }
        }
        std::sort(jsonFiles.begin(), jsonFiles.end());

        for (const auto& file : jsonFiles)
        {
            // Extract the texIndex from the filename, e.g. "item_0.json" -> 0
            int texIndex = std::stoi(file.substr(5, file.size() - 10));

            std::ifstream in(itemDir + file);
            json j;
            in >> j;

            // The top-level action ("refuel", "mineral", ...) has a matching asset folder
            std::string type = j.begin().key();
            std::string typeDir = "data/space/assets/items/" + type + "/";

            std::string texPath;
            if (fs::exists(typeDir))
            {
                for (const auto& entry : fs::directory_iterator(typeDir))
                {
                    if (entry.is_regular_file() && entry.path().extension() == ".png")
                    {
                        texPath = entry.path().string();
                        break;
                    }
                }
            }

            if (texPath.empty())
            {
                std::cout << "ERROR:: No texture found for item type '" << type << "' in " << typeDir << "\n";
                continue;
            }

            if ((size_t)texIndex >= itemTextures.size())
            {
                itemTextures.resize(texIndex + 1);
            }
            // Keep effect metadata indexed the same way as the textures.
            itemEffects.resize(itemTextures.size());
            itemEffectColors.resize(itemTextures.size());
            itemTextures[texIndex] = LoadTexture(texPath.c_str());
            itemEffects[texIndex] = j[type].value("effect", std::string{});
            // Read "effect-color" so the glow uses the configured RGBA value.
            itemEffectColors[texIndex] =
                parseEffectColor(j[type].value("effect-color", std::string{ "255, 255, 255, 255" }));
        }
        itemEffects.resize(itemTextures.size());
        itemEffectColors.resize(itemTextures.size());
    }

    void unloadItemTextures()
    {
        for (auto& tex : itemTextures)
        {
            UnloadTexture(tex);
        }
        itemTextures.clear();
    }

    GameScreen drawItems()
    {
        if (itemTextures.empty())
        {
            std::cout << "ERROR:: Items textures are empty.\n";
            return GameScreen::SPACE;
        }

        int sec_num_x = GetScreenWidth() / item_sector_size;
        int sec_num_y = GetScreenHeight() / item_sector_size;

        int cam_x_int = static_cast<int>(floor(space_camera.x));
        int cam_y_int = static_cast<int>(floor(space_camera.y));
        float cam_x_frac = space_camera.x - floor(space_camera.x);
        float cam_y_frac = space_camera.y - floor(space_camera.y);

        for (int x = 0; x < sec_num_x; x++)
        {
            for (int y = 0; y < sec_num_y; y++)
            {
                Point global_sector { cam_x_int + x, cam_y_int + y };

                bool alreadyTaken = false;
                for (const auto& t : taken_items)
                    if (t.first == global_sector.x && t.second == global_sector.y) { alreadyTaken = true; break; }
                if (alreadyTaken) continue;

                // Keep the per-sector hash so each item can have its own animation phase.
                uint64_t sectorSeed = Frand::PerfectHash(global_sector.x, global_sector.y, game_init_seed);
                frand.seed = sectorSeed;

                if (frand.randInteger(0, item_distance) == 1)
                {
                    int texIndex = frand.randInteger(0, (int)itemTextures.size() - 1);

                    float draw_x = (x - cam_x_frac) * item_sector_size;
                    float draw_y = (y - cam_y_frac) * item_sector_size;

                    // Sprite dimensions are needed both for the glow and the pickup check.
                    Texture2D tex = itemTextures[texIndex];
                    float texW = tex.width;
                    float texH = tex.height;

                    // Effects are stored by item index, so only items with "effect": "glow" draw a ring.
                    if (texIndex < (int)itemEffects.size() &&
                        texIndex < (int)itemEffectColors.size() &&
                        itemEffects[texIndex] == "glow")
                    {
                        // phase runs from 0 to 1 over one cycle; the hash offsets each item so
                        // neighbouring items do not pulse in lockstep.
                        float period = 1.4f;
                        float phase = std::fmod(static_cast<float>(GetTime()) + (sectorSeed % 1000) / 1000.0f, period) / period;

                        // The ring starts just outside the sprite, expands 14 pixels, and fades out.
                        Vector2 center{ draw_x + texW / 2.0f, draw_y + texH / 2.0f };
                        float radius = texW / 2.0f + 2.0f + phase * 14.0f;

                        // Draw the thin outline first so the sprite stays on top of it.
                        // Use the per-item configured color instead of a hard-coded value.
                        Color glowColor = itemEffectColors[texIndex];
                        DrawCircleLinesEx(center, radius, 1.0f, Fade(glowColor, 0.8f * (1.0f - phase)));
                    }

                    DrawTexture(tex, draw_x, draw_y, WHITE);

                    float centerX = GetScreenWidth() / 2.0f;
                    float centerY = GetScreenHeight() / 2.0f;
                    // Check if the center of the screen is within the item's texture bounds
                    if (draw_x <= centerX && centerX <= draw_x + texW &&
                        draw_y <= centerY && centerY <= draw_y + texH)
                    {
                        std::cout << "\n\n";
                        std::cout << "Taken Item\n\n";

                        configureItem(global_sector.x, global_sector.y, texIndex);

                        // space_camera.x = space_camera.x - item_sector_size;
                    }
                }
            }
        }

        return GameScreen::SPACE;
    }

    // ---- Configuration ------------------------------------------------------

    void configureItem(int sector_x, int sector_y, int texIndex)
    {
        taken_items.push_back({sector_x, sector_y});
        saveTakenItems();

        std::string itemPath = "data/space/items/item_" + std::to_string(texIndex) + ".json";
        if (fileExists(itemPath))
        {
            json j;
            std::ifstream in(itemPath);
            in >> j;

            for (auto& [action, data] : j.items())
            {
                if (action == "refuel")
                {
                    int value = data.value("value", 0);
                    player_space_fuel += value;
                    if (player_space_fuel > 100)
                        player_space_fuel = 100;
                    saveSpaceFuel();
                }

                if (action == "mineral")
                {
                    int value = data.value("value", 0);
                    player_minerals += value;
                    savePlayerMinerals();
                }
            }
        }
    }

    //--------------------------------------------------------------------------
}

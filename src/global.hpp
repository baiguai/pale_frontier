#ifndef GLOBAL_H
#define GLOBAL_H

#include <vector>
#include "../libs/raylib/raylib.h"
#include "fastrand.hpp"

inline int game_init_seed;

const int window_height { 1080 };
const int window_width { 1920 };
const char* const title { "Pale Frontier" };

const int item_sector_size { 13 };
inline int item_distance { 0 };
const int sfc_item_sector_size { 5 };
inline int sfc_item_distance { 0 };

inline Vector2 space_camera{ 0, 0 };
inline float space_speed {0.5f };
const int planet_sector_size { 8 };
inline int planet_distance { 0 };

const int star_sector_size_01 { 4 };
const int star_sector_size_02 { 5 };
const int star_sector_size_03 { 6 };
inline int star_distance_01 { 0 };
inline int star_distance_02 { 0 };
inline int star_distance_03 { 0 };

inline float star_speed_01 { 1.0f };
inline float star_speed_02 { 2.0f };
inline float star_speed_03 { 3.0f };

inline float cloud_speed { 15.0f };

inline Vector2 current_planet{ 0, 0 };
inline float surface_zoom { 0.5f }; // The smaller the more zoomed in
inline Vector2 surface_camera{ 0, 0 };
inline float surface_speed {0.5f };
const int surface_sector_size { 8 };


inline int player_space_fuel { 100 };
inline int player_surface_fuel { 100 };

inline int player_minerals { 0 };


inline Frand::FastRand frand{};

inline std::vector<std::pair<int,int>> taken_items;
inline std::vector<std::pair<int,int>> taken_surface_items;

#include "main.hpp"

#endif

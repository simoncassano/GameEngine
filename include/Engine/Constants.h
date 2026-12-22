#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string> // std::string

namespace constants
{
    // Constants
    constexpr int gScreenWidth  { 640 };
    constexpr int gScreenHeight { 480 };
    // The map must be at least as big as the screen
    constexpr int gMapWidth  { 1280 };
    constexpr int gMapHeight { 960 };
    // PATH TO YOUR RESOURCE FOLDER 'resources', 'gResPath'
    const std::string gResPath { "./resources/" };
    // PATH'S TO ALL YOUR EXTERNAL RESOURCES using 'gResPath'
    const std::string player_str { gResPath + "images/tile_0006.png" };
    const std::string enemy_str  { gResPath + "images/tile_0057.png" };
    const std::string bullet_str { gResPath + "images/bullet.png" };
    const std::string background_str { gResPath + "images/images.png" };
    const std::string sample_str { gResPath + "sounds/sample.wav" };
}

#endif

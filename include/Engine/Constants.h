#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string> // std::string

namespace constants
{
    // Constants
    constexpr int gScreenWidth  { 640 };
    constexpr int gScreenHeight { 480 };
    // PATH TO YOUR RESOURCE FOLDER 'resources', 'gResPath'
    const std::string gResPath { "./resources/" };
    // PATH'S TO ALL YOUR EXTERNAL RESOURCES using 'gResPath'
    const std::string player_str { gResPath + "images/tile_0006.png" };
    const std::string enemy_str  { gResPath + "images/tile_0057.png" };
    const std::string bullet_str { gResPath + "images/bullet.png" };
    const std::string sample_str { gResPath + "sounds/sample.wav" };
}

#endif

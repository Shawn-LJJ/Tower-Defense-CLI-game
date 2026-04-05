#pragma once

// namespace for storing settings constraints
namespace SettingsConstraint {
    constexpr int minNumberOfLanes {5};     // minimum number of lanes the game can have
    constexpr int maxNumberOfLanes {9};    // maximum number of lanes
    inline bool verifyNumberOfLanes(int n) {return (n >= minNumberOfLanes && n <= maxNumberOfLanes);}
}

// struct for holding all the game settings
struct GameSetting {
    int numberOfLanes {5};  // default 5 lanes
};
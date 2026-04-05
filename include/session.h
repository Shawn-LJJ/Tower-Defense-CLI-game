#pragma once
#include <vector>
#include <cmath>
#include "setting.h"
#include "entity.h"
#include "coordinate.h"

namespace SessionConstant {
    constexpr int numberOfCols {20};                // number of columns in the game
    constexpr int startingGold {100};               // number of gold provided in the beginning of the game (should be 100)
    constexpr double startingSpawnRate {0.2};       // determines the spawn rate of enemies at the start of the game
    constexpr double capSpawnRate {0.7};            // determines the highest spawn the rate of enemies the game can go
    constexpr double incrementSpawnRate {0.05};     // determines the incremental rate of the spawn rate every time the difficulty increases
    constexpr int maxDifficulty {10};                // sets the max difficulty of the game
    constexpr auto formula = [](int x) {return static_cast<int>(std::round(std::sqrt((x - 10) / 5.)));};  // formula for checking whether to progress the game
}

using Map = std::vector<std::vector<Entity>>;

// to be instantiated as an object to store all information related to the game session
class Session {
    private:
        // const int numberOfLanes {};
        Map m_map {};
        int m_gold {SessionConstant::startingGold};
        int m_turn {1};
        int m_zombiesKilled {0};
        int m_difficulty {1};   // to be fed into the poisson distribution to determine which type of enemies to spawn
        double m_spawnRate {SessionConstant::startingSpawnRate};
        
    public:
        Session(GameSetting setting) {
            // when creating the session object, ensure all the vectors are set to the correct size
            m_map.resize(setting.numberOfLanes);
            for (auto& row: m_map) {
                row.resize(SessionConstant::numberOfCols);
            }
        }

        Map& getMap() {return m_map;}   // returns the map data
        int getGold() const {return m_gold;}
        void updateGold(int change) {m_gold += change;} // change the number of gold the player has, either by earning it or losing it by buying/upgrade units
        int getTurn() const {return m_turn;}
        void incrementTurn() {++m_turn;}
        int getDifficulty() {return m_difficulty;}
        double getSpawnRate() {return m_spawnRate;}
        void incrementZombieKilled() {++m_zombiesKilled;}
        void incrementDifficulty() {++m_difficulty;}
        void incrementSpawnRate() {m_spawnRate += SessionConstant::incrementSpawnRate;}

        void addEntity(const Entity& entity, const MapCoordinate& coordinate);
        void removeEntity(const MapCoordinate& coordinate);
        void updateProgression();
};
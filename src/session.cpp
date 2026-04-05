#include <iostream>
#include "session.h"
#include "entity.h"
#include "coordinate.h"
#include "error.h"

void Session::addEntity(const Entity& entity, const MapCoordinate& coordinate) {
    // if the range is out of bounds, the .at() method will give the std::out_of_range error back to gameloop.cpp to handle
    // and check if the entity already exists because cannot overlap, and if so, throw a custom error
    if (m_map.at(coordinate.row).at(coordinate.col).getType() != Entity::empty) {
        throw PlacementException("There is an entity exists on that coordinate!\n");
    }

    m_map.at(coordinate.row).at(coordinate.col) = entity;
}

void Session::removeEntity(const MapCoordinate& coordinate) {
    // similar to add entity
    if (m_map.at(coordinate.row).at(coordinate.col).getType() == Entity::empty) {
        throw PlacementException("There is nothing at that specified coordinate!\n");
    }

    if (m_map.at(coordinate.row).at(coordinate.col).getType() == Entity::enemy) {
        throw PlacementException("You cannot remove enemies!\n");
    }

    m_map.at(coordinate.row).at(coordinate.col) = {};
}

void Session::updateProgression() {
    const int level {SessionConstant::formula(m_zombiesKilled)};
    if (level > m_difficulty) {     // if it is time to level up, then its time
        std::cout << "Difficulty level has increased!\n";
        incrementDifficulty();
        if (m_spawnRate < SessionConstant::capSpawnRate) incrementSpawnRate();  // ensure the spawn rate don't go overboard or else it can get overwhelming
    }
}
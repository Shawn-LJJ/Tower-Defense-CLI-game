#include <map>
#include <limits>
#include "entityList.h"
#include "entity.h"

// Entity(type, display name, full name, damage, health, range, movement = 0, cost = 0, revenue = 0, ability = none)
namespace {
    constexpr int infiniteRange {std::numeric_limits<int>::max()};  // for entities that has infinite shooting range

    const std::map<BuildingEntityName, Entity> buildingsList {
        {BuildingEntityName::cannon, {Entity::defense, "CANNON", "Cannon", 15, 60, 10, 0, 100}},
        {BuildingEntityName::wall, {Entity::defense, "WALL", "Wall", 0, 250, 0, 0, 50}},
        {BuildingEntityName::bunker, {Entity::defense, "BUNKER", "Bunker", 10, 300, 7, 0, 250}},
        {BuildingEntityName::miner, {Entity::miner, "MINER", "Gold Miner", 0, 50, 0, 0, 50, 10}},
        {BuildingEntityName::mortar, {Entity::defense, "MORTAR", "Mortar", 25, 80, 15, 0, 300, 0, Entity::splashDamage}},
        {BuildingEntityName::scattershot, {Entity::defense, "SCATTER", "Scattershot", 30, 90, 12, 0, 450, 0, Entity::tailDamage}},
        {BuildingEntityName::mine, {Entity::defense, "MINE", "Mine", 500, 1, 1, 0, 25, 0, Entity::splashDamage}},
    };

    const std::map<EnemyEntityName, Entity> enemyList {
        {EnemyEntityName::zombie, {Entity::enemy, "ZOMBIE", "Zombie", 15, 50, 1, 1}},
        {EnemyEntityName::werewolf, {Entity::enemy, "WEREWLF", "Werewolf", 12, 35, 1, 2}},
        {EnemyEntityName::archer, {Entity::enemy, "ARCHER", "Archer zombie", 14, 40, 3, 1}},
        {EnemyEntityName::runner, {Entity::enemy, "RUNNER", "Runner zombie", 16, 45, 1, 3}},
        {EnemyEntityName::witch, {Entity::enemy, "WITCH", "Witch zombie", 18, 55, 2, 1, 0, 0, Entity::summoner}},
        {EnemyEntityName::armoured, {Entity::enemy, "ARMOUR", "Armoured zombie", 20, 140, 1, 1}},
        {EnemyEntityName::crossbow, {Entity::enemy, "CROSSBW", "Crossbow zombie", 25, 60, 3, 2}},
        {EnemyEntityName::warhammer, {Entity::enemy, "WARHAMR", "Warhammer zombie", 45, 90, 1, 2}},
        {EnemyEntityName::firecracker, {Entity::enemy, "FIRECRK", "Firecracker launcher zombie", 40, 60, 5, 1, 0, 0, Entity::splashDamage}},
        {EnemyEntityName::cyborg, {Entity::enemy, "CYBORG", "Cyborg zombie", 35, 400, 1, 1}},
    };
}

Entity getEntity(BuildingEntityName entityName) {
    return buildingsList.at(entityName);
}

// build another map for entity name and its cost
std::map<BuildingEntityName, int> getBuildingsCostList() {
    std::map<BuildingEntityName, int> costList;

    for (const auto& [entityName, entity]: buildingsList) {
        costList.emplace(entityName, entity.getCost());
    }

    return costList;
}

Entity getEntity(EnemyEntityName entityName) {
    return enemyList.at(entityName);
}
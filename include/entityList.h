#pragma once
#include <map>
#include "entity.h"

enum class BuildingEntityName {
    none = 0,
    cannon,
    wall,
    bunker,
    miner,
    mortar,
    scattershot,
    mine,
    max
};

// NOTE: the enemy is intentionally arranged to be from least difficulty to the most so that we can use poisson distribution to randomly select an enemy
enum class EnemyEntityName {
    none = 0,
    zombie,
    werewolf,
    archer,
    runner,
    witch,
    armoured,
    crossbow,
    warhammer,
    firecracker,
    cyborg,
    max
};

// overload getEntity() because they function (pun intended) the same way, which means can use templating easily when overloading
Entity getEntity(BuildingEntityName entityName);
Entity getEntity(EnemyEntityName entityName);
std::map<BuildingEntityName, int> getBuildingsCostList();

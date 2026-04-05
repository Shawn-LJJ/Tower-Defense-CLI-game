#include <iostream>
#include <cmath>
#include "logic.h"
#include "session.h"
#include "entity.h"
#include "entityList.h"
#include "random.h"

// TODO: randomise the damage with some statistics

namespace {
    constexpr int baseGoldRevenue {5};   // the base amount of gold the player earns each round

    // NOTE: ability attack can perform indirect friendly fire since the extra damage does not check for entity type because it will be fun that way lol
    template <typename T>   // template it so it should work for both defenses and enemies
    void performAbilityAttack(T row_end, Entity& entity, T target) {
        // NOTE: The idea of splash damage was originally supposed to deal damage to one tile above, below, diagonal, and behind
        // but due to the design of the program, it might not be easy to do that, and I may have to redesign everything to make it to work
        // but for now splash damage will simply deal extra damage behind the enemy
        switch (entity.getAbility()) {
            case Entity::splashDamage: {
                // splash damage will deal 50% of damage to any enemies 1 tile away and 25% of damage diagonally
                if (++target != row_end && target->getType() != Entity::empty) {
                    target->takeDamage(std::round(entity.getDamage() * 0.5));
                }
                break;
            }
            case Entity::tailDamage: {
                // tail damage will deal 75% of damage behind 1 tile, 50% of damage 2 tiles behind and 25% of damage 3 tiles behind
                double damageMul {0.75};
                for (int i {0}; i < 3; ++i) {
                    if (++target == row_end) break;   // if the next tile reaches the end of the row, don't continue because its already the end of the map
                    if (target->getType() != Entity::empty) target->takeDamage(std::round(entity.getDamage() * damageMul));
                    damageMul -= 0.25;
                }
                break;
            }
            case Entity::summoner: {
                // summoner summons 2 new werewolfs in front of the entity itself if the tiles are empty every turn
                for (int i {0}; i < 2; ++i) {
                    if (++target != row_end && target->getType() == Entity::empty) {
                        *target = getEntity(EnemyEntityName::werewolf);
                    }
                }
                break;
            }
            default: break;
        }
    }

    void performAttack(std::vector<Entity>& row, Entity::Type attacker) {
        int col {1};
        for (auto& entity: row) {
            // loop through each defense (and must be actual defense/enemy that can perform attack), and then check if there are any enemies in range
            if (entity.getType() == attacker && attacker == Entity::defense && entity.getDamage()) {
                // loop through each tile within range or until the end of the map, then locate an enemy
                for (auto target {row.begin() + col}; target != row.end() && target != row.begin() + col + entity.getRange(); ++target) {
                    if (target->getType() == Entity::enemy && target->getHealth() > 0) {    // if the target enemy is found within range and has some health left, then attack it
                        target->takeDamage(entity.getDamage());   // TODO: randomise the damage mechanics a bit
                        if (entity.getAbility() != Entity::none) performAbilityAttack<std::vector<Entity>::iterator>(row.end(), entity, target);    // if the defense has ability, trigger the ability
                        break;
                    }
                }
            }

            if (entity.getType() == attacker && attacker == Entity::enemy && entity.getDamage()) {
                int offset {static_cast<int>(row.size()) - col + 1};    // because enemies first attack from right to left, everything is reverse
                // loop through each tile within range or until the end of the map, then locate an enemy
                for (auto target {row.rbegin() + offset}; target != row.rend() && target != row.rbegin() + offset + entity.getRange(); ++target) {
                    if ((target->getType() == Entity::defense || target->getType() == Entity::miner) && target->getHealth() > 0) {
                        target->takeDamage(entity.getDamage());   // TODO: randomise the damage mechanics a bit
                        if (entity.getAbility() == Entity::splashDamage || entity.getAbility() == Entity::tailDamage) 
                            performAbilityAttack<std::vector<Entity>::reverse_iterator>(row.rend(), entity, target);
                        break;
                    }
                }
                if (entity.getAbility() == Entity::summoner) performAbilityAttack<std::vector<Entity>::reverse_iterator>(row.rend(), entity, row.rbegin() + offset - 1);
            }
            ++col;
        }
    }

    // function for spawning a new enemy at the end of the row
    void spawnEnemy(std::vector<Entity>& row, EnemyEntityName enemyName) {
        auto end {row.end() - 1};
        if (end->getType() != Entity::empty) return;    // but if the final column is not empty, perhaps got another enemy, then dont spawn
        *end = getEntity(enemyName);
    }
}

// actual game logic after ending the turn
GameState gameLogic(Session& session) {
    /*
    Steps:
    1. perform the attacks for the defenses and then the enemies
    2. check through the health, if any entities reach 0 or negative, they are consider dead or destroyed
    3. check for any surviving enemies at the front line, if they are there and are alive, the game is over
    4. gather all the surviving gold miners to increase the gold profit
    5. move the enemies
    6. spawn new enemies
    */

    auto& map {session.getMap()};

    for (auto& row: map) {
        // perform the attacks for both the defenses and the enemies
        performAttack(row, Entity::defense);
        performAttack(row, Entity::enemy);
    }

    int goldEarned {baseGoldRevenue};

    // then check for 0 or negative health then remove the entity, any surviving miners can earn extra golds, move the enemies, and finally spawning new enemies
    for (auto& row: map) {

        // now check if any surviving enemies made it to the end. If so, it's game over
        if (row.begin()->getType() == Entity::enemy && row.begin()->getHealth() > 0) {
            return GameState::lost;
        }

        int offset {20};   // for locating the enemy for movement and range detection
        for (auto& entity: row) {
            // if the entity has no more health or reaches negative, remove it by calling one of the overloaded constructor that sets the type to empty
            if (entity.getType() != Entity::empty && entity.getHealth() < 1) {
                // if the entity dead is an enemy, increment zombies killed counter
                if (entity.getType() == Entity::enemy) session.incrementZombieKilled();
                entity = {};
            };
            
            if (entity.getType() == Entity::miner) goldEarned += entity.getRevenue();

            // for movement of enemies
            if (entity.getType() == Entity::enemy) {
                // first check if there are any buildings that are in range of the said enemy, this to prevent ranged enemies to keep advancing if they can hit the buildings from far
                bool toMove {true};
                for (auto target {row.rbegin() + offset}; target != row.rend() && target != row.rbegin() + offset + entity.getRange(); ++target) {
                    if (target->getType() == Entity::defense || target->getType() == Entity::miner) {
                        toMove = false;
                        break;
                    }
                }

                if (toMove) {
                    auto moveLocation {row.rbegin()};  // the pointer of which is should be moved. If is still at end (which is rbegin in this case), then dont move
                    // now loop through the tiles that the enemy can move in a turn and check through some stuff
                    for (auto target {row.rbegin() + offset}; target != row.rend() && target != row.rbegin() + offset + entity.getMovement(); ++target) {
                        // if the next movable tile is a building, then cannot move there or move beyond it
                        if (target->getType() == Entity::defense || target->getType() == Entity::miner) break;
                        // if the next movable tile is another enemy, then cannot occupy the same spot, but can bypass it if the current enemy has longer movement range
                        if (target->getType() == Entity::enemy) continue;
                        // if is empty tile, assign it as a possible tile to move
                        if (target->getType() == Entity::empty) moveLocation = target;
                    }
                    if (moveLocation != row.rbegin()) {
                        std::swap(*moveLocation, entity);   // use std::swap to just move since the moved location should be previously empty anyways
                    }
                }
            }
            --offset;
        }

        // spawn mechanism: first determine whether to spawn a new enemy
        bool toSpawn {Random::random_bool(session.getSpawnRate())};

        // if yes then proceed to spawn a random enemy, otherwise skip
        if (toSpawn) {
            // pick a random enemy based on the poisson distribution, but it is in integer
            int selectedEnemyInt {Random::poisson_dist(session.getDifficulty()) - 1};

            if (selectedEnemyInt <= static_cast<int>(EnemyEntityName::none)) {
                spawnEnemy(row, static_cast<EnemyEntityName>(1));   // if the int is 0 or negative somehow, spawn the most basic enemy
            } else if (selectedEnemyInt >= static_cast<int>(EnemyEntityName::max)) {
                spawnEnemy(row, static_cast<EnemyEntityName>(static_cast<int>(EnemyEntityName::max) - 1));  // if the int is at max or beyond, spawn the most difficult enemy
            } else {
                spawnEnemy(row, static_cast<EnemyEntityName>(selectedEnemyInt));
            }
        }
    }

    // finally, update game progression
    if (session.getDifficulty() < SessionConstant::maxDifficulty) {
        session.updateProgression();    // update game progression to check if the game session is ready to get more difficult
    }

    session.updateGold(goldEarned);
    return GameState::ongoing;
}
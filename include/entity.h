#pragma once
#include <string>
#include <string_view>

// entity class is basically to represent the player's building or an enemy
class Entity {

    public:
        enum Type {     // represent the type of the entity, whether is it the player's building or an enemy
            empty = 0,
            defense,
            miner,
            enemy
        };

        enum Ability {      // special abilities for enemies and defenses
            none,
            splashDamage,   // perform splash damage surrounding the intended target
            tailDamage,     // perform extra damage behind the target
            summoner        // summons new enemies along the way (applicable only for enemies)
        };

        Entity() : m_type {empty} {}

        Entity(Type type, std::string_view display_name, std::string_view full_name, int damage, int health, int range, int movement = 0, int cost = 0, int revenue = 0, Ability ability = none)
            : m_type {type}, m_display_name {display_name}, m_full_name {full_name}, m_damage {damage}, m_range {range},
            m_health {health}, m_max_health {health}, m_movement {movement}, m_revenue {revenue}, m_cost {cost}, m_ability {ability} {
                // in case it is a building type but somehow has movement
                if (m_type != enemy && m_movement) m_movement = 0;
                // and in case it is not a miner but somehow has revenue
                if (m_type != miner && m_revenue) m_revenue = 0;
                // and if is enemy but somehow has cost, set it to 0
                if (m_type == enemy && m_cost) m_cost = 0;
            }
        
        std::string_view getDisplayName() const {return m_display_name;}
        std::string_view getFullName() const {return m_full_name;}
        Type getType() const {return m_type;}
        int getLevel() const {return m_level;}
        int getDamage() const {return m_damage;}
        int getHealth() const {return m_health;}
        int getRange() const {return m_range;}
        int getMovement() const {return m_movement;}
        int getMaxHealth() const {return m_max_health;}
        int getCost() const {return m_cost;}
        int getRevenue() const {return m_revenue;}
        Ability getAbility() const {return m_ability;}
        void takeDamage(int damage) {m_health -= damage;}

    private:
        Type m_type {};
        std::string m_display_name {};
        std::string m_full_name {};
        int m_damage {};
        int m_health {};
        int m_max_health {};
        int m_range {};
        int m_movement {};
        int m_revenue {};
        int m_level {1};
        int m_cost {};
        Ability m_ability {};
};
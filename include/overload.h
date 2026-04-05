#pragma once
#include <iostream>
#include <type_traits>
#include "entity.h"
#include "entityList.h"

// overloading operators for inputting and outputting enums, which is only for the entity names

// the compiler will create an instance for entity enemy, and another for entity buildings
template <typename EntityName>
std::ostream& operator<<(std::ostream& out, EntityName entityName)
requires std::is_enum_v<EntityName> {   // forces the compiler to only allow enums to use this overloaded function because the entity enemy and building names are enums
    out << getEntity(entityName).getFullName();
    return out;
}

// user enters the number, then it will recast the int to the corresponding enum value based on the enum value index
std::istream& operator>>(std::istream& in, BuildingEntityName& entity) {
    int option {};
    in >> option;

    // if user option is within range, then ok
    if (option > static_cast<int>(BuildingEntityName::none) && option <= static_cast<int>(BuildingEntityName::max)) {
        entity = static_cast<BuildingEntityName>(option);
        return in;
    }

    // if is some nonsense then... yea
    in.setstate(std::ios_base::failbit);
    entity = {};
    return in;
}
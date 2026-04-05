#include <iostream>
#include <iomanip>
#include <vector>
#include <array>
#include <string_view>
#include "entity.h"

namespace {
    void printBorders(const int numberOfCols) {
        for (int i {0}; i < numberOfCols; ++i) {
            if (!i) std::cout << "   ";
            std::cout << "+-------";
        }
        std::cout << "+\n";
    }

    enum class TileInfo {
        name,
        level,
        health
    };

    constexpr std::array<TileInfo, 3> TileInfoArr {
        TileInfo::name, TileInfo::level, TileInfo::health
    };
}

// sample map for how it should be drawn for each tile
/*
    +-------+
    | ZOMBIE|
    |LEVEL 1|
    | 15/20 |
    +-------+
*/

void drawMap(const std::vector<std::vector<Entity>>& map) {
    const int numberOfCols {static_cast<int>(map[0].size())};

    // print the numbers of column of the map first
    std::cout << "    " << std::setfill(' ');
    for (int i {0}; i < numberOfCols; ++i) {
        std::cout << std::setw(4) << i + 1 << "    ";
    }
    std::cout << "\n";

    printBorders(numberOfCols);

    // for every row, print the name first, then the level, and then the health
    int rowNumber {1};
    for (const auto& row: map) {
        for (TileInfo tileInfo: TileInfoArr) {
            if (tileInfo == TileInfo::level) std::cout << rowNumber++ << "  ";
            else std::cout << "   ";
            for (const auto& entity: row) {     // unfortunately will need to iterate the column 3 times for each row

                if (entity.getType() == Entity::empty) {    // if is empty, print spaces and move on
                    std::cout << "|       ";
                    continue;
                }

                // set text colour as well
                std::string_view textColour {};
                if (entity.getType() == Entity::defense || entity.getType() == Entity::miner) textColour = "\033[94m";  // change player's building to bright blue
                if (entity.getType() == Entity::enemy) textColour = "\033[91m";  // change enemies to bright red

                switch (tileInfo) {
                    case TileInfo::name:
                        std::cout << '|' << textColour << std::setfill(' ') << std::setw(7) << entity.getDisplayName();
                        break;
                    case TileInfo::level:
                        std::cout << '|' << textColour << "LEVEL " << entity.getLevel();
                        break;
                    case TileInfo::health:
                        std::cout << '|' << textColour << std::setfill(' ') << std::setw(3) << entity.getHealth()
                            << '/' << std::left << std::setw(3) << entity.getMaxHealth() << std::right;
                        break;
                    default:
                        break;
                }
                std::cout << "\033[0m";    // resets the colour back to normal
            }
            std::cout << "|\n";
        }
        printBorders(numberOfCols);
    }
}
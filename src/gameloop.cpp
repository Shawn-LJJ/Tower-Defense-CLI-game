#include <iostream>
#include <map>
#include <exception>
#include "setting.h"
#include "session.h"
#include "drawMap.h"
#include "coordinate.h"
#include "entityList.h"
#include "input.h"
#include "overload.h"
#include "error.h"
#include "logic.h"

namespace {
    // function for making users buy a new unit
    void buyUnit(Session& session) {

        std::cout << "What you want to buy?\n";

        // get the map for building names and its cost and then print them
        std::map<BuildingEntityName, int> buildingCostList {getBuildingsCostList()};
        int i {1};  // iterator number, and to print the index
        for (const auto& [name, cost]: buildingCostList) {
            std::cout << i << ". " << name << " (" << cost << " golds)";
            std::cout << (i++ % 3 ? '\t' : '\n');     // every 3 items showed on the row, make new line
        }
        std::cout << i << ". Go back\n>> ";    // and finally an option to go back and not buy anything

        BuildingEntityName entityNameChosen {};
        std::cin >> entityNameChosen;

        if (InputHandler::checkCin(true) || entityNameChosen == BuildingEntityName::max) return;   // if user enters gibberish or chose the last option which is exit, instantly kick them out

        // get the entity object based on the name provided
        const Entity entityChosen {getEntity(entityNameChosen)};
        if (entityChosen.getCost() > session.getGold()) {   // if player has insufficient gold to buy the unit, display it and then kick back
            std::cout << "You do not have enough gold to buy this unit!\n";
            return;
        }

        // now prompt for location 
        int row {};
        int col {};

        std::cout << "Enter the row number to add: ";
        std::cin >> row;
        std::cout << "Enter the column to add: ";
        std::cin >> col;

        if (InputHandler::checkCin(true)) return;   // again if gibberish, kick back

        // prevent players from buying units on the enemy spawn column
        if (col == SessionConstant::numberOfCols) {
            std::cout << "You are not allowed to build anything on the last column of the map!\n";
            return;
        }

        try {
            session.addEntity(entityChosen, {row - 1, col - 1});
        } catch (std::out_of_range) {   // out of range implies the user enter a coordinate that is outside of the map
            std::cout << "Error: Invalid map coordinate!\n";
            return;
        } catch (const PlacementException& exception) {  // catch the error if the entity already exists on the coordinate that the user inputted
            std::cout << "Error: " << exception.what();
            return;
        }
        
        std::cout << entityNameChosen << " successfully built!\n";
        session.updateGold(-entityChosen.getCost());    // finally, deduct the user gold based on the cost of the unit
    }

    // function for removing units
    void removeUnit(Session& session) {
        // prompt for coordinate
        int row {};
        int col {};

        std::cout << "Enter the row number to remove: ";
        std::cin >> row;
        std::cout << "Enter the column to remove: ";
        std::cin >> col;

        if (InputHandler::checkCin(true)) return;   // if gibberish, kick back

        try {
            session.removeEntity({row - 1, col - 1});
        } catch (std::out_of_range) {   // out of range implies the user enter a coordinate that is outside of the map
            std::cout << "Error: Invalid map coordinate!\n";
            return;
        } catch (const PlacementException& exception) {  // catch the error if the entity is already empty or is an enemy
            std::cout << "Error: " << exception.what();
            return;
        }

        std::cout << "Removed successfully!\n";
    }
}


void gameloop(const GameSetting& setting) {
    
    // initiate a game session
    Session session {setting};
    
    int userSessionChoice {};   // a variable to hold what the user wants to do in the game loop

    // this is where I would enter pre-spawn enemies for testing
    // session.addEntity(getEntity(EnemyEntityName::zombie), {3, 8});   

    GameState gameState {GameState::ongoing};

    // the actual game loop
    while (true) {
        std::cout << '\n';

        drawMap(session.getMap());
        // TODO: print some other stats
        std::cout << "Turn: " << session.getTurn() << "\t\t";
        std::cout << "Difficulty level: " << session.getDifficulty() << "\t\t";
        std::cout << "Gold: " << session.getGold() << '\n';
        std::cout << "Select what to do:\n";
        std::cout << "1. Buy unit\t2. Upgrade unit\t3. Remove unit\n4. End turn\t5. Quit game\n>> ";

        std::cin >> userSessionChoice;
        if (InputHandler::checkCin(true)) continue; // if user enters something very invalid, then skip

        switch (userSessionChoice) {
            case 1: {   // option 1 will direct the player to buy a unit sub-menu
                buyUnit(session);
                break;
            }

            case 2: {
                std::cout << "upgrading unit section is still wip...\n";
                break;
            }

            case 3: {
                removeUnit(session);
                break;
            }

            case 4: {
                session.incrementTurn();
                gameState = gameLogic(session); // pass the game session data into this function to process the game logic after ending the turn
                break;
            }

            case 5: {
                char userInput {};
                std::cout << "Are you sure you want to quit? The game will not be saved. Enter 'y' to confirm.\n>> ";
                std::cin >> userInput;

                if (InputHandler::checkCin(true) || userInput != 'y') break;
                return;
            }

            default:
                std::cout << "That option does not exists!\n";
        }

        if (gameState == GameState::lost) {
            std::cout << "Game over!\n";
            break;
        }
    }
}
#pragma once
#include "session.h"

// determines the state of the game based on how the logic flowed
enum class GameState {
    ongoing,
    lost  
};

GameState gameLogic(Session& session);
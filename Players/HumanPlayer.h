#pragma once

#include "Players/Player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(bool isWhite);

    Move play(const Board& board) override; // Human players are a kind of player with the ability to choose a move by “playing” the game  
};

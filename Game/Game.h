#pragma once

#include "Objects/Board.h"
#include "Players/Player.h"

class Game { 
private: // A game needs a board and 2 players
    Board board;
    Player* p1;
    Player* p2;
    bool whiteTurn; // The turn indicator keeps track of whose turn it is

public:
    Game(Player* p1, Player* p2);

    void run();
};


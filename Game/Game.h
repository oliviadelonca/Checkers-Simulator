#pragma once

#include "Board.h"
#include "Player.h"

class Game {
private:
    Board board;
    Player* p1;
    Player* p2;
    bool whiteTurn;

public:
    Game(Player* p1, Player* p2);

    void run();
};

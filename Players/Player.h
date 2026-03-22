#pragma once

#include "Objects/Board.h"

// A player is defined by whether it plays black or white, and they know how to chose a move as they see a board

class Player {
protected:
    bool isWhite;

public:
    Player(bool isWhite);
    virtual ~Player() {}
    virtual Move play(const Board& board) = 0;
};

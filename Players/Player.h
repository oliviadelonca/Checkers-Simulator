#pragma once

#include "Board.h"

class Player {
protected:
    bool isWhite;

public:
    Player(bool isWhite);
    virtual Move play(const Board& board) = 0;
};

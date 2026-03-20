#pragma once

#include "Player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(bool isWhite);

    Move play(const Board& board) override;
};

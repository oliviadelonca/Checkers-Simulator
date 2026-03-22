#pragma once

#include "Players/Player.h"

class MachinePlayer : public Player {
public:
    MachinePlayer(bool isWhite);

    Move play(const Board& board) override;

private:
    int minimax(Board board, int depth, bool maximizing);
};

#pragma once

#include "Players/Player.h"

class MachinePlayer : public Player {
public:
    MachinePlayer(bool isWhite);

    Move play(const Board& board) override;

private:
    int minimax(const Board& board, int depth, bool whiteToMove);
    int scoreForAI(const Board& board) const;
};

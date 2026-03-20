#include "MachinePlayer.h"

MachinePlayer::MachinePlayer(bool isWhite)
    : Player(isWhite) {}

Move MachinePlayer::play(const Board& board) {
    auto moves = board.getAllMoves(isWhite);

    Move bestMove = moves[0];
    int bestScore = -10000;

    for (auto& move : moves) {
        Board temp = board;
        temp.applyMove(move);

        int score = minimax(temp, 3, false);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

int MachinePlayer::minimax(Board board, int depth, bool maximizing) {
    if (depth == 0)
        return board.evaluate();

    auto moves = board.getAllMoves(maximizing);

    if (moves.empty())
        return board.evaluate();

    if (maximizing) {
        int maxEval = -10000;
        for (auto& m : moves) {
            Board temp = board;
            temp.applyMove(m);
            maxEval = std::max(maxEval, minimax(temp, depth - 1, false));
        }
        return maxEval;
    } else {
        int minEval = 10000;
        for (auto& m : moves) {
            Board temp = board;
            temp.applyMove(m);
            minEval = std::min(minEval, minimax(temp, depth - 1, true));
        }
        return minEval;
    }
}

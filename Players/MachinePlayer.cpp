#include "Players/MachinePlayer.h"
#include <iostream>
#include <algorithm>

MachinePlayer::MachinePlayer(bool isWhite)
    : Player(isWhite) {}

// The Machine Player plays by considering all the possible moves right now. 
// For each possible move, it creates a copy of the board (temp) and plays the move on it. 
// The AI agent intervenes to test what will happen 3 moves ahead using the function minimax(). 
// The move with the best score 3 moves ahead is performed.

Move MachinePlayer::play(const Board& board) {
    auto moves = board.getAllMoves(isWhite);

    // Enfore capture if possible
    bool hasCapture = false;
    for (auto& m : moves) {
        if (abs(m.er - m.sr) == 2) {
            hasCapture = true;
            break;
        }
    }

    if (hasCapture) {
        std::vector<Move> captureMoves;

        for (auto& m : moves) {
            if (abs(m.er - m.sr) == 2)
                captureMoves.push_back(m);
        }

        moves = captureMoves;

        std::cout << "AI must capture.\n";
    }

    // Safety check
    if (moves.empty()) {
        std::cerr << "No moves available for AI!\n";
        return Move(0, 0, 0, 0); 
    }

    Move bestMove = moves[0];
    int bestScore = -10000;

    for (auto& move : moves) {
        Board temp = board;
        temp.applyMove(move, false);

        int score = minimax(temp, 3, !isWhite);

        if (score > bestScore) {
            bestScore = score;
            bestMove = move;
        }
    }

    std::cout << "AI plays: (" 
              << bestMove.sr << "," << bestMove.sc << ") -> ("
              << bestMove.er << "," << bestMove.ec << ")\n";

    return bestMove;
}

// Evaluate from the AI's point of view
int MachinePlayer::scoreForAI(const Board& board) const {
    return isWhite ? board.evaluate() : -board.evaluate();
}

// Minimax: whiteToMove says whose turn it is in the simulated position.
// The AI maximizes its own score, the opponent minimizes it.
int MachinePlayer::minimax(const Board& board, int depth, bool whiteToMove) {
    if (depth == 0)
        return scoreForAI(board);

    auto moves = board.getAllMoves(whiteToMove);

    // Mandatory capture
    std::vector<Move> captures;
    for (auto& m : moves)
        if (abs(m.er - m.sr) == 2)
            captures.push_back(m);
    if (!captures.empty())
        moves = captures;

    bool aiToMove = (whiteToMove == isWhite);

    // No moves: the side to move loses (prefer faster wins / slower losses)
    if (moves.empty())
        return aiToMove ? -1000 - depth : 1000 + depth;

    int best = aiToMove ? -10000 : 10000;

    for (auto& m : moves) {
        Board temp = board;
        temp.applyMove(m, false);

        int eval = minimax(temp, depth - 1, !whiteToMove);
        best = aiToMove ? std::max(best, eval) : std::min(best, eval);
    }

    return best;
}

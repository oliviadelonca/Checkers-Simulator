#include "Players/MachinePlayer.h"
#include <iostream>

MachinePlayer::MachinePlayer(bool isWhite)
    : Player(isWhite) {}

// The Machine Player plays by considering all the possible moves right now. 
// For each possible move, it creates a copy of the board (temp) and plays the move on it. 
// The AI agent intervenes to test what will happen 3 moves ahead using the function minimax(). 
// The move with the best score 3 moves ahead is performed.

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

    std::cout << "AI plays: (" 
    << bestMove.sr << "," << bestMove.sc << ") -> ("
    << bestMove.er << "," << bestMove.ec << ")\n";
    
    return bestMove;
}

// The Minimax function looks at what will happen after 1, 2, 3 turns, 
// considering that when it’s the AI’s turn he will want the best score, 
// whilst when it is the human’s turn he will want the worst score for the AI. 

int MachinePlayer::minimax(Board board, int depth, bool maximizing) {
    if (depth == 0)
        return board.evaluate();

    auto moves = board.getAllMoves(maximizing);

    if (moves.empty())
        return board.evaluate();

    if (maximizing) { // Then AI is playing
        int maxEval = -10000;
        for (auto& m : moves) {
            Board temp = board;
            temp.applyMove(m);
            maxEval = std::max(maxEval, minimax(temp, depth - 1, false));
        }
        return maxEval; // The AI choses the move that maximizes the score
    } else { // Then the human is playing
        int minEval = 10000;
        for (auto& m : moves) {
            Board temp = board;
            temp.applyMove(m);
            minEval = std::min(minEval, minimax(temp, depth - 1, true));
        }
        return minEval; // The human choses the move that minimizes the score
    }
}

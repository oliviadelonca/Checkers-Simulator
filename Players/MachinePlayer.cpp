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

    // Get all possible moves for current player
    auto moves = board.getAllMoves(maximizing);

    // Enforme mandatory capture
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
    }

    // If no moves, game over situation
    if (moves.empty())
        return board.evaluate();

    // AI turn (maximize score)
    if (maximizing) {
        int maxEval = -10000;

        for (auto& m : moves) {
            Board temp = board;
            temp.applyMove(m, false); // simulation only

            int eval = minimax(temp, depth - 1, false);
            maxEval = std::max(maxEval, eval);
        }

        return maxEval;
    }
    // Human turn (minimize score)
    else {
        int minEval = 10000;

        for (auto& m : moves) {
            Board temp = board;
            temp.applyMove(m, false); // simulation only

            int eval = minimax(temp, depth - 1, true);
            minEval = std::min(minEval, eval);
        }

        return minEval;
    }
}

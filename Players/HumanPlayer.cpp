#include "Players/HumanPlayer.h"
#include <iostream>

HumanPlayer::HumanPlayer(bool isWhite)
    : Player(isWhite) {} // The class inherits from Player

Move HumanPlayer::play(const Board& board) {
    auto moves = board.getAllMoves(isWhite);

    // Display possible moves
    std::cout << "Possible moves:\n";
    for (auto& m : moves) {
        std::cout << "(" << m.sr << "," << m.sc << ") -> ("
                  << m.er << "," << m.ec << ")\n";
    }

    int sr, sc, er, ec;

    std::cout << "Enter move (sr sc er ec): ";
    std::cin >> sr >> sc >> er >> ec;

    return Move(sr, sc, er, ec);
}

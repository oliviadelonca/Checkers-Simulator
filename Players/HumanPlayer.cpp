#include "HumanPlayer.h"
#include <iostream>

HumanPlayer::HumanPlayer(bool isWhite)
    : Player(isWhite) {}

Move HumanPlayer::play(const Board& board) {
    int sr, sc, er, ec;
    std::cout << "Enter move (sr sc er ec): ";
    std::cin >> sr >> sc >> er >> ec;
    return Move(sr, sc, er, ec);
}

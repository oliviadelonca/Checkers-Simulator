#include "HumanPlayer.h"
#include <iostream>

HumanPlayer::HumanPlayer(bool isWhite)
    : Player(isWhite) {} // The class inherits from Player

Move HumanPlayer::play(const Board& board) {
    int sr, sc, er, ec;
    std::cout << "Enter move (sr sc er ec): "; // This function allows the human player to chose a move, in the format start row, start column, end row, end column
    std::cin >> sr >> sc >> er >> ec;
    return Move(sr, sc, er, ec); // It then creates a Move object with these values and returns it
}

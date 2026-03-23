#include "Players/HumanPlayer.h"
#include <iostream>

HumanPlayer::HumanPlayer(bool isWhite)
    : Player(isWhite) {} // The class inherits from Player

#include <limits>  // add this at the top

Move HumanPlayer::play(const Board& board) {
    auto moves = board.getAllMoves(isWhite);

    std::cout << "Possible moves:\n";
    for (auto& m : moves) {
        std::cout << "(" << m.sr << "," << m.sc << ") -> ("
                  << m.er << "," << m.ec << ")\n";
    }

    // check for the possibility to capture
    bool hasCapture = false;
    for (auto& m : moves) {
        if (abs(m.er - m.sr) == 2) {
            hasCapture = true;
            break;
        }
    }

    if (hasCapture) {
        std::cout << "You must choose a capturing move!\n";
    }

    while (true) {
        int sr, sc, er, ec;

        std::cout << "Enter move (sr sc er ec): ";
        std::cin >> sr >> sc >> er >> ec;

        Move chosen(sr, sc, er, ec);

        for (auto& m : moves) {
            if (m.sr == chosen.sr && m.sc == chosen.sc &&
                m.er == chosen.er && m.ec == chosen.ec) {

                // force capture if possible
                if (hasCapture && abs(m.er - m.sr) != 2) {
                    std::cout << "Capture is mandatory!\n";
                    goto retry;
                }

                return chosen;
            }
        }

    retry:
        std::cout << "Invalid move, try again.\n";
    }
}

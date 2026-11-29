#include "Players/HumanPlayer.h"
#include <iostream>
#include <cstdlib>
#include <limits> 

HumanPlayer::HumanPlayer(bool isWhite)
    : Player(isWhite) {} // The class inherits from Player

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
        if (!(std::cin >> sr >> sc >> er >> ec)) {
            if (std::cin.eof()) {   
                std::cout << "\nInput closed, quitting.\n";
                std::exit(0);
            }
            std::cin.clear();  
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            std::cout << "Invalid input, enter 4 numbers like: 5 0 4 1\n";
            continue;
        }

        bool found = false;
        for (auto& m : moves) {
            if (m.sr == sr && m.sc == sc && m.er == er && m.ec == ec) {
                found = true;
                break;
            }
        }

        if (!found) {
            std::cout << "Invalid move, try again.\n";
            continue;
        }

        if (hasCapture && abs(er - sr) != 2) {
            std::cout << "Capture is mandatory!\n";
            continue;
        }

        return Move(sr, sc, er, ec);
    }
}


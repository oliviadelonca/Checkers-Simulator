#include "Players/HumanPlayer.h"
#include <iostream>

HumanPlayer::HumanPlayer(bool isWhite)
    : Player(isWhite) {} // The class inherits from Player

Move HumanPlayer::play(const Board& board) {
    auto moves = board.getAllMoves(isWhite);
    
    std::cout << "Possible moves:\n";
    for (auto& m : moves) {
        std::cout << "(" << m.sr << "," << m.sc << ") -> ("
                  << m.er << "," << m.ec << ")\n";
    }
    
    while (true) {
        int sr, sc, er, ec;
    
        std::cout << "Enter move (sr sc er ec): ";
        
        if (!(std::cin >> sr >> sc >> er >> ec)) {
            std::cout << "Invalid input format!\n";
            
            std::cin.clear(); // reset error state
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // discard bad input
            
            continue;
        }
    
        Move chosen(sr, sc, er, ec);
    
        for (auto& m : moves) {
            if (m.sr == chosen.sr && m.sc == chosen.sc &&
                m.er == chosen.er && m.ec == chosen.ec) {
                return chosen;
            }
        }
    
        std::cout << "Invalid move, try again.\n";
    }
}

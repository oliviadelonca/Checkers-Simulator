#include "Game/Game.h"
#include <iostream>

Game::Game(Player* p1, Player* p2)
    : p1(p1), p2(p2), whiteTurn(true) {}

// The Game classe runs the loop : display the board, ask the player to play; apply the move, switch turn, repeat

void Game::run() {
    while (true) {
        board.display();

        Player* current = whiteTurn ? p1 : p2;

        std::cout << (whiteTurn ? "White" : "Black") << " to play\n";

        auto moves = board.getAllMoves(whiteTurn);

        if (moves.empty()) {
            std::cout << (whiteTurn ? "Black" : "White") << " wins!\n";
            break;
        }

        Move move = current->play(board);

        board.applyMove(move);

        // Check if it was a capture
        bool wasCapture = (abs(move.er - move.sr) == 2);

        // Check if same piece can capture again
        bool mustContinue = wasCapture && board.hasCapture(move.er, move.ec);

        if (mustContinue) {
            std::cout << "You must continue capturing !\n";
            continue; // Same player plays again
        }

        // otherwise switch turn
        whiteTurn = !whiteTurn;
    }
}

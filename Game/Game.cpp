#include "Game.h"
#include <iostream>

Game::Game(Player* p1, Player* p2)
    : p1(p1), p2(p2), whiteTurn(true) {}

void Game::run() {
    while (true) {
        board.display();

        Player* current = whiteTurn ? p1 : p2;

        Move move = current->play(board);

        board.applyMove(move);

        whiteTurn = !whiteTurn;
    }
}

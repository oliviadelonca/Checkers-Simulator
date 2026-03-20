#include "Board.h"
#include <iostream>

Board::Board() {
    grid = std::vector<std::vector<Piece*>>(8, std::vector<Piece*>(8, nullptr)); // Creation of a 8x8 board

    for (int i = 0; i < 3; i++) // Black pieces are placed on black squares on the first 3 rows
        for (int j = 0; j < 8; j++)
            if ((i + j) % 2 == 1)
                grid[i][j] = new Piece(Color::BLACK);

    for (int i = 5; i < 8; i++) // White pieces are placed on white squares on the last 3 rows
        for (int j = 0; j < 8; j++)
            if ((i + j) % 2 == 1)
                grid[i][j] = new Piece(Color::WHITE);
}

Board::~Board() {
    for (auto& row : grid)
        for (auto& p : row)
            delete p;
}

void Board::display() const { // Reads what is in each cell and converts it in a human-readible display
    for (auto& row : grid) {
        for (auto& cell : row) {
            if (!cell) std::cout << ". ";
            else if (cell->getColor() == Color::WHITE)
                std::cout << (cell->isKing() ? "W " : "w "); // Normal pieces are represented by small cap and kings by large cap
            else
                std::cout << (cell->isKing() ? "B " : "b ");
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void Board::applyMove(const Move& move) {
    Piece* piece = grid[move.sr][move.sc];
    grid[move.sr][move.sc] = nullptr;
    grid[move.er][move.ec] = piece;

    if (piece->getColor() == Color::WHITE && move.er == 0)
        piece->promote();

    if (piece->getColor() == Color::BLACK && move.er == 7)
        piece->promote();
}

std::vector<Move> Board::getAllMoves(bool white) const {
    std::vector<Move> moves;

    int dir = white ? -1 : 1;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* p = grid[i][j];
            if (!p) continue;

            if ((white && p->getColor() == Color::WHITE) ||
                (!white && p->getColor() == Color::BLACK)) {

                int ni = i + dir;

                if (ni >= 0 && ni < 8) {
                    if (j - 1 >= 0 && !grid[ni][j - 1])
                        moves.emplace_back(i, j, ni, j - 1);

                    if (j + 1 < 8 && !grid[ni][j + 1])
                        moves.emplace_back(i, j, ni, j + 1);
                }
            }
        }
    }

    return moves;
}

int Board::evaluate() const {
    int score = 0;

    for (auto& row : grid) {
        for (auto& p : row) {
            if (!p) continue;

            int val = p->isKing() ? 2 : 1;

            if (p->getColor() == Color::WHITE)
                score += val;
            else
                score -= val;
        }
    }

    return score;
}

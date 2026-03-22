#include "Objects/Board.h"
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

void Board::applyMove(const Move& move) { // Changes the game state
    Piece* piece = grid[move.sr][move.sc]; // Get the piece
    grid[move.sr][move.sc] = nullptr; // Remove it from its original position
    grid[move.er][move.ec] = piece; // Put it in its new position

    // Turn pieces into kings if they reach the opposite side
    if (piece->getColor() == Color::WHITE && move.er == 0)
        piece->promote();

    if (piece->getColor() == Color::BLACK && move.er == 7)
        piece->promote();
}

std::vector<Move> Board::getAllMoves(bool white) const { // Lists all the possible moves for a player
    std::vector<Move> moves;

    int dir = white ? -1 : 1;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Piece* p = grid[i][j];
            if (!p) continue;

            if ((white && p->getColor() == Color::WHITE) ||
                (!white && p->getColor() == Color::BLACK)) { // Find the pieces that belong to the player

                int ni = i + dir;

                if (ni >= 0 && ni < 8) { // Check if the row ahead of the piece exists
                    if (j - 1 >= 0 && !grid[ni][j - 1]) // If so check if it can move diagonal left
                        moves.emplace_back(i, j, ni, j - 1); // If so it is a possible move

                    if (j + 1 < 8 && !grid[ni][j + 1]) // If so check if it can move diagonal right
                        moves.emplace_back(i, j, ni, j + 1); // If so it is a possible move
                }

                int ci = i + dir;
                int cj_left = j - 1;
                int cj_right = j + 1;

                int jump_i = i + 2 * dir;
                int jump_j_left = j - 2;
                int jump_j_right = j + 2;

                // left catch
                if (jump_i >= 0 && jump_i < 8 && jump_j_left >= 0) {
                    if (grid[ci][cj_left] && grid[ci][cj_left]->getColor() != p->getColor()
                        && !grid[jump_i][jump_j_left]) {

                        moves.emplace_back(i, j, jump_i, jump_j_left);
                    }
                }

                // right catch
                if (jump_i >= 0 && jump_i < 8 && jump_j_right < 8) {
                    if (grid[ci][cj_right] && grid[ci][cj_right]->getColor() != p->getColor()
                        && !grid[jump_i][jump_j_right]) {

                        moves.emplace_back(i, j, jump_i, jump_j_right);
                    }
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

            int val = p->isKing() ? 2 : 1; // Each normal piece has a value of (1 if white, -1 if black) and each king a value of (2 if white, -2 if black)

            if (p->getColor() == Color::WHITE)
                score += val;
            else
                score -= val; // Compute the total score, such that AI will chose the move with the best score
        }
    }

    return score;
}

Board::Board(const Board& other) {
    grid = std::vector<std::vector<Piece*>>(8, std::vector<Piece*>(8, nullptr));

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (other.grid[i][j]) {
                grid[i][j] = new Piece(*other.grid[i][j]); // copy piece
            } else {
                grid[i][j] = nullptr;
            }
        }
    }
}

Board& Board::operator=(const Board& other) {
    if (this == &other) return *this;

    // delete existing
    for (auto& row : grid)
        for (auto& p : row)
            delete p;

    grid = std::vector<std::vector<Piece*>>(8, std::vector<Piece*>(8, nullptr));

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (other.grid[i][j]) {
                grid[i][j] = new Piece(*other.grid[i][j]);
            } else {
                grid[i][j] = nullptr;
            }
        }
    }

    return *this;
}

#include "Objects/Board.h"
#include <iostream>

Board::Board() {
    grid = std::vector<std::vector<Piece*>>(8, std::vector<Piece*>(8, nullptr)); // Creation of 8x8 board

    // Black pieces
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 8; j++)
            if ((i + j) % 2 == 1)
                grid[i][j] = new Piece(Color::BLACK);

    // White pieces
    for (int i = 5; i < 8; i++)
        for (int j = 0; j < 8; j++)
            if ((i + j) % 2 == 1)
                grid[i][j] = new Piece(Color::WHITE);
}

Board::~Board() {
    for (auto& row : grid)
        for (auto& p : row)
            delete p;
}

void Board::display() const {  // Reads what is in each cell and converts it in a human-readible display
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

void Board::applyMove(const Move& move, bool realMove) { // Changes the game state
    Piece* piece = grid[move.sr][move.sc]; // Get the piece
    grid[move.sr][move.sc] = nullptr; // Remove it from its original position

    int dr = move.er - move.sr;
    int dc = move.ec - move.sc;

    // Detect if capture possible
    if (abs(dr) == 2 && abs(dc) == 2) {
        int mid_r = (move.sr + move.er) / 2;
        int mid_c = (move.sc + move.ec) / 2;

        if (grid[mid_r][mid_c]) {
            
            // only print if it's a real move
            if (realMove) {
                std::cout << "Piece captured at ("
                          << mid_r << "," << mid_c << ")\n";
            }

            delete grid[mid_r][mid_c];
            grid[mid_r][mid_c] = nullptr;
        }
    }

    grid[move.er][move.ec] = piece; // Put it in its new position

    // Turn pieces into kings if they reach the opposite side
    if (piece->getColor() == Color::WHITE && move.er == 0)
        piece->promote();

    if (piece->getColor() == Color::BLACK && move.er == 7)
        piece->promote();
}

std::vector<Move> Board::getAllMoves(bool white) const { // Lists all the possible moves for a player
    std::vector<Move> moves;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {

            Piece* p = grid[i][j];
            if (!p) continue;

            // Only current player pieces
            if ((white && p->getColor() != Color::WHITE) ||
                (!white && p->getColor() != Color::BLACK))
                continue;

            // Directions
            std::vector<int> dirs;
            if (p->isKing()) {
                dirs = {-1, 1}; // Kings move both ways
            } else {
                dirs = {white ? -1 : 1}; // Normal piece
            }

            for (int d : dirs) {

                int ni = i + d;

                if (ni >= 0 && ni < 8) { // Check if the row ahead of the piece exists

                    if (j - 1 >= 0 && !grid[ni][j - 1]) // If so check if it can move diagonal left
                        moves.emplace_back(i, j, ni, j - 1); // If so it is a possible move

                    if (j + 1 < 8 && !grid[ni][j + 1]) // If so check if it can move diagonal right
                        moves.emplace_back(i, j, ni, j + 1); // If so it is a possible move
                }

                int ci = i + d;
                int jump_i = i + 2 * d;

                // left capture
                if (jump_i >= 0 && jump_i < 8 && j - 2 >= 0) {
                    if (grid[ci][j - 1] &&
                        grid[ci][j - 1]->getColor() != p->getColor() &&
                        !grid[jump_i][j - 2]) {

                        moves.emplace_back(i, j, jump_i, j - 2);
                    }
                }

                // right capture
                if (jump_i >= 0 && jump_i < 8 && j + 2 < 8) {
                    if (grid[ci][j + 1] &&
                        grid[ci][j + 1]->getColor() != p->getColor() &&
                        !grid[jump_i][j + 2]) {

                        moves.emplace_back(i, j, jump_i, j + 2);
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
            if (other.grid[i][j])
                grid[i][j] = new Piece(*other.grid[i][j]);
        }
    }
}

Board& Board::operator=(const Board& other) {
    if (this == &other) return *this;

    for (auto& row : grid)
        for (auto& p : row)
            delete p;

    grid = std::vector<std::vector<Piece*>>(8, std::vector<Piece*>(8, nullptr));

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (other.grid[i][j])
                grid[i][j] = new Piece(*other.grid[i][j]);
        }
    }

    return *this;
}

bool Board::hasCapture(int r, int c) const {
    Piece* p = grid[r][c];
    if (!p) return false;

    std::vector<int> dirs = p->isKing() ? std::vector<int>{-1, 1}
                                        : std::vector<int>{p->getColor() == Color::WHITE ? -1 : 1};

    for (int dr : dirs) {
        for (int dc : {-1, 1}) {

            int mid_r = r + dr;
            int mid_c = c + dc;

            int jump_r = r + 2 * dr;
            int jump_c = c + 2 * dc;

            if (jump_r < 0 || jump_r >= 8 || jump_c < 0 || jump_c >= 8)
                continue;

            if (grid[mid_r][mid_c] &&
                grid[mid_r][mid_c]->getColor() != p->getColor() &&
                !grid[jump_r][jump_c]) {

                return true;
            }
        }
    }

    return false;
}

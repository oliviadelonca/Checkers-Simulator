#pragma once

#include <vector>
#include "Objects/Piece.h"
#include "Objects/Move.h"

//A board is a class represented by an array, it is responsible for storing pieces and their positions (grid), updating the game (applyMove()), displaying the board (display()) and the possible moves for a player (getAllMoves())

class Board {
public:
    std::vector<std::vector<Piece*>> grid;
    Board();
    ~Board();
    Board(const Board& other);
    Board& operator=(const Board& other);
    void applyMove(const Move& move, bool realMove = true);
    void display() const;
    std::vector<Move> getAllMoves(bool white) const;
    int evaluate() const; //Used by the AI to decide what move is best
    bool hasCapture(int r, int c) const;
};


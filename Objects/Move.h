#pragma once

// A move on the board is represented by it’s start position (start row, start column) denoted by (sr, sc) and its ending position (end row, end column) denoted by (er, ec).

class Move {
public:
    int sr, sc;
    int er, ec;

    Move(int sr, int sc, int er, int ec);
};

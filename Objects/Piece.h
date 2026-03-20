#pragma once

// Possible colors of a piece
enum class Color {
    WHITE,
    BLACK
};

// A piece is defined by its colour (black or white) and by its nature (normal piece or king), as it determines to whom the piece belongs and its abilities.
class Piece {
private:
    Color color;
    bool king;

public:
    Piece(Color color);

    Color getColor() const;
    bool isKing() const;

    void promote(); //Possibility to turn a piece into a king
};


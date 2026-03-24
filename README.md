## Overview

This project implements a fully playable Checkers game in C++. 
The game runs in the terminal and includes an AI powered by the Minimax algorithm.
This project is designed to explore game development and algorithmic thinking.

---

## Objectives

- Build a complete checkers engine from scratch  
- Apply object-oriented programming principles  
- Implement all core game rules correctly  
- Develop a basic but functional AI opponent
- Practice memory management in C++ (pointers, deep copies, destructors)

---

## Components Description

### **Game**
A game needs a board and 2 players. The turn indicator keeps track of whose turn it is. 
The Game class runs the loop : display the board, ask the player to play; apply the move, switch turn, repeat.

### **Objects**

#### Board
A board is a class represented by a 8x8 array, it is responsible for storing pieces and their positions (grid), updating the game with moves and captures (applyMove()), displaying the board (display()) and the possible moves for a player (getAllMoves()). 

#### Piece
A piece is defined by its colour (black or white) and by its nature (normal piece or king), as it determines to whom the piece belongs and its abilities.

#### Move
A move on the board is represented by it’s start position (start row, start column) denoted by (sr, sc) and its ending position (end row, end column) denoted by (er, ec).

### **Players**

#### Player
Base class for all players. A player is defined by whether it plays black or white, and they know how to chose a move as they see a board.

#### HumanPlayer
A human player plays by entering the chosen move.

#### MachinePlayer
The MachinePlayer plays by considering all the possible moves right now. For each possible move, it creates a copy of the board (temp) and plays the move on it. The AI agent intervenes to test what will happen 3 moves ahead using the function minimax(). The move with the best score is performed. The Minimax function looks at what will happen after 1, 2, 3 turns, considering that when it’s the AI’s turn he will want the best score, whilst when it is the human’s turn he will want the worst score for the AI. 

---

## Rules of the Game

### Movement
- Pieces move diagonally on dark squares  
- Normal pieces move forward only  
- Kings move forward AND backward

### Capturing
- A capture is done by jumping over an opponent piece  
- The landing square must be empty  
- The captured piece is removed from the board
- If a capture is available, it must be played
- If another capture is possible with the same piece, it must be continued

### Promotion to King
- A piece becomes a King when it reaches the opposite side  
- Kings move in all diagonal directions and capture in all diagonal directions

---

## How to Play

Display:
- `w / b` → normal pieces  
- `W / B` → kings

Original display:<br>
. b . b . b . b<br>
b . b . b . b .<br>
. b . b . b . b<br>
.&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;.  <br>
.&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;&nbsp;.&nbsp;.  <br>
w . w . w . w .<br>
. w . w . w . w<br>
w . w . w . w .<br>

Lines are numbered from 0 (top line) to 7 (botton line).
Rows are numbered from 0 (left row) to 7 (right row).
When your turn comes, all your possible moves are listed to guide you.

Input format:
sr se er ec

Example of first move for white : 5 0 4 1

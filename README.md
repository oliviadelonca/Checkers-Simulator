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
- Handles the main game loop  
- Alternates turns between players  
- Detects win/loss conditions  
- Enforces multi-capture rules  

### **Objects**

#### Board
- Represents the 8×8 grid  
- Stores all pieces  
- Generates legal moves  
- Applies moves and captures  

#### Piece
- Stores color and king status  

#### Move
- Represents a move

### **Players**

#### Player
- Base class for all players  

#### HumanPlayer
- Reads input from terminal  

#### MachinePlayer
- Uses Minimax algorithm  
- Simulates future moves  
- Chooses optimal move  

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

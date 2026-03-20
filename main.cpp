#include "Game.h"
#include "HumanPlayer.h"
#include "MachinePlayer.h"

int main() {
    Player* p1 = new HumanPlayer(true); // Creation of human player playing white
    Player* p2 = new MachinePlayer(false); // Creation of AI player playing black
    Game game(p1, p2); // Creation of the Checkers game
    game.run(); // Run the game

    delete p1; // Free memory
    delete p2; // Free memory

    return 0; // End program
}

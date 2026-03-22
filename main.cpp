#include <iostream>
#include "Game/Game.h"
#include "Players/HumanPlayer.h"
#include "Players/MachinePlayer.h"

int main() {
    std::cout << "=============================\n";
    std::cout << "     CHECKERS GAME START     \n";
    std::cout << "=============================\n\n";

    Player* p1 = new HumanPlayer(true); // Creation of human player playing white
    Player* p2 = new MachinePlayer(false); // Creation of AI player playing black
    
    std::cout << "White = Human | Black = AI\n";
    std::cout << "Game is starting...\n\n";
    
    Game game(p1, p2); // Creation of the Checkers game
    game.run(); // Run the game

    std::cout << "White = Human | Black = AI\n";
    std::cout << "Game is starting...\n\n";

    delete p1; // Free memory
    delete p2; // Free memory

    return 0; // End program
}

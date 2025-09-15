// include libraries here (STL not allowed)
#include <iostream>
#include <string>
#include "game.h"
#include <cmath>

int main(){
    
    // your code goes here...  

    LinkedList wolfGame;

    std::string commandString{};
    std::string gameAction{};
    double argumentOne{};
    double argumentTwo{};
    
    while (true){

        std::cin >> gameAction; // gets the command string that indicates what action is taken

        if (gameAction == "SPAWN"){
            std::cin >> argumentOne;            // takes the two parameters for the spawn command
            std:: cin >> argumentTwo;


            wolfGame.spawnCharacter(argumentOne, argumentTwo);
        } else if (gameAction == "TIME"){

            std::cin >> argumentOne;            // takes parameter for the TIME function
            wolfGame.updateCoordinates(argumentOne);
        } else if (gameAction == "LUNCH"){
            wolfGame.lunchTime();           // LUNCH doesn't have any parameters
        } else if (gameAction == "NUM"){
            wolfGame.childrenPlayingCount();
        } else if (gameAction == "PRT"){

            std::cin >> argumentOne;                  // parameter of the PRT function is taken  
            wolfGame.allPlayerLocations(argumentOne);
        } else if (gameAction == "OVER"){
            wolfGame.gameOver();            // OVER doesn't have any parameters, simply ends the code run
            break;
        }
    }
}
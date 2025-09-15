#include "game.h"
#include <cmath>
#include <iostream>
#include <cassert>

// implement classes' member functions here...
/*
            Helper Functions
*/

double LinkedList::Node::get_x_coord() {
    return x_coordinate;
}

double LinkedList::Node::get_y_coord() {
    return y_coordinate;
}

LinkedList::Node *LinkedList::Node::get_next() {
    return next;
}

LinkedList::Node *LinkedList::Node::set_next(Node *updatedNext){
    next = updatedNext;
    return next;
}

double LinkedList::Node::set_x_coord(double x) {
    x_coordinate = x;
    return x_coordinate;
}

double LinkedList::Node::set_y_coord(double y) {
    y_coordinate = y;
    return y_coordinate;
}

int LinkedList::getNumChildrenPlaying(){
    return numChildrenPlaying;
}


/*
            Constructor/Destructors
*/

LinkedList::Node::Node(double x_coord, double y_coord, Node *next): x_coordinate{x_coord}, y_coordinate{y_coord}, next{next} {}

LinkedList::LinkedList(): head{nullptr}, numChildrenPlaying{0} {}

LinkedList::~LinkedList(){              // ensures that pointers are delete to avoid memory leaks
    Node *current = head;
    while (current != nullptr){
        Node *temp_pointer = current;
        current = current -> get_next();
        delete temp_pointer;
    }
    head = nullptr;
}


/*
            MAIN FUNCTIONS
*/
void LinkedList::spawnCharacter(double x_value, double y_value){
    
    if ((x_value <= 0) || (y_value <= 0)){          // check that point is in the 1st quadrant and positive
        std::cout << "failure" << std::endl;
    } else {
        Node *newChild = new Node(x_value, y_value, head);      // make new node if the point is valid
        head = newChild;
        numChildrenPlaying++;
        std::cout << "success" << std::endl;
    }

    /*  -> Debugging

    Node *testPointer = newChild;
    while (testPointer != nullptr){
        std::cout << testPointer->get_x_coord() << ", " << testPointer -> get_y_coord() << std::endl;
        testPointer = testPointer->get_next();
    }*/ 
    
}

void LinkedList::updateCoordinates(double t){           // TIME Command

    Node *current{head};
    Node *previous {nullptr};

    while (current != nullptr){
        double currentX = current ->get_x_coord();
        double currentY = current ->get_y_coord();          // Sets the old X and Y coordinate values of current

        current -> set_x_coord(currentX - t * std::cos(std::atan2(currentY, currentX)));
        current -> set_y_coord(currentY - t * std::sin(std::atan2(currentY, currentX)));        // updates X and Y coordinates according to algorithm
        
        // Debugging
        // std::cout << current -> get_x_coord() << ", " << current -> get_y_coord() << std::endl;
        //

        if (((current->get_x_coord()) <= 0) || ((current->get_y_coord()) <= 0)){        // chekc taht x and y coords are still in first quadrant and positive
            if (current == nullptr){        // list is empty
                return;
            } else if (current == head){            // current is only node
                assert(previous == nullptr);
                Node *temp = current;
                current = current -> get_next();
                head = current;
                delete temp;
                temp = nullptr;
                numChildrenPlaying--;
            } else if (current -> get_next() != nullptr){           // current is somewhere in the list (not head or tail)
                Node *temp = current;       

                assert(previous != nullptr);
                previous -> set_next(current -> get_next());
                current = temp -> get_next();

                delete temp;
                numChildrenPlaying--;
            } else {                                        // current is tail node
                assert(current -> get_next() == nullptr);
                previous -> set_next(nullptr);
                delete current;
                current = nullptr;
                numChildrenPlaying--;
            }
        } else {                            // update the list to go to the next node 
            previous = current;
            current = current -> get_next();
        }
    }

    // Debugging
    // while (current != nullptr){
    //     std::cout << "After deleting negative coords" << current->get_x_coord() << ", " << current->get_y_coord() << std::endl;
    //     current = current->get_next();
    // }
    // End Debugging

    std::cout << "num of players: " << numChildrenPlaying << std::endl;         // print number of children playing
}   


void LinkedList::lunchTime(){                       // LUNCH Command

    Node *current{head};
    Node *previous {nullptr};

    while (current != nullptr){             // checks that list isn't empty

        double distanceToWolfHead{std::sqrt(pow((current -> get_x_coord()), 2) + pow((current->get_y_coord()), 2))};
        // gets the distnace from point to wolf

        // Debugging
        // std:: cout << distanceToWolfHead << std::endl;
        // End Debugging

        if (distanceToWolfHead < 1){                 // checks if distnace is within the parameter that we want
            if (current == nullptr){
                return;
            } else if (current == head){        // if current is the only node run this
                assert(previous == nullptr);
                Node *temp = current;
                current = current -> get_next();
                head = current;
                delete temp;
                temp = nullptr;
                numChildrenPlaying--;
            } else if (current -> get_next() != nullptr){           // if current is somewhere in the list but not head or tail run this
                Node *temp = current;

                assert(previous != nullptr);
                previous -> set_next(current -> get_next());
                current = temp -> get_next();

                delete temp;
                numChildrenPlaying--;
            } else {                                    // if current is tail run this
                assert(current -> get_next() == nullptr);
                previous -> set_next(nullptr);
                delete current;
                current = nullptr;
                numChildrenPlaying--;
            }
        } else {                        // update the list to iterate to the next node
            previous = current;
            current = current -> get_next();
        }
    }
    std::cout << "num of players: " << numChildrenPlaying << std::endl;
}

void LinkedList::childrenPlayingCount(){ 
    std::cout << "num of players: " << getNumChildrenPlaying() << std::endl;
}

void LinkedList::allPlayerLocations(double d){

    Node *current = head;
    int existingValuesCount{0};

    while (current != nullptr){         // check list is not empty
        double distanceFromWolf{std::sqrt(pow((current -> get_x_coord()), 2) + pow((current->get_y_coord()), 2))};
        if (distanceFromWolf < d){          // if distnace is within the distnace specified run this
            std::cout << current -> get_x_coord() << " " << current -> get_y_coord() << " ";
            existingValuesCount++;
        }
        current = current -> get_next();
    }

    if (existingValuesCount == 0){      // if there are no values within the specified parameter print no players found
        std::cout << "no players found";
    }
    std::cout << std::endl;
}

void LinkedList::gameOver(){                // end the game
    if (numChildrenPlaying == 0){
        std::cout << "wolf wins" << std::endl;
    } else {
        std::cout << "players win" << std::endl;
    }
}   
#ifndef HUMAN_H
#define HUMAN_H

#include "Organism.h"

// Human class - inherits from Organism
class Human : public Organism {
private:
    int recruitCounter;  // Counts time steps survived for recruiting

public:
    // Constructor
    Human(City* cityPtr, int xPos, int yPos);

    // Override the pure virtual turn function
    void turn() override;

    // Helper function to handle recruiting
    void recruit();
};

#endif
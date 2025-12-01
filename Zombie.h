#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "Organism.h"

// Zombie class - inherits from Organism
class Zombie : public Organism {
private:
    int breedCounter;   // Counts time steps survived for breeding
    int starveCounter;  // Counts time steps since last meal

public:
    // Constructor
    Zombie(City* cityPtr, int xPos, int yPos);

    // Override the pure virtual turn function
    void turn() override;

    // Helper functions
    void breed();
    void starve();
};

#endif
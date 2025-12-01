#ifndef CITY_H
#define CITY_H

#include "Organism.h"
#include <iostream>

const int GRID_SIZE = 20;  // 20x20 grid

// City class manages the grid and all organisms
class City {
private:
    Organism* grid[GRID_SIZE][GRID_SIZE];  // 2D array of organism pointers
    int timeStep;                           // Current time step
    int humanCount;                         // Number of humans alive
    int zombieCount;                        // Number of zombies alive

public:
    // Constructor and Destructor
    City();
    ~City();

    // Main simulation functions
    bool simulate();          // Run one time step, returns true if simulation should continue
    void reset();             // Reset movement flags
    bool count();             // Count organisms and check for extinction, returns true if simulation should continue

    // Grid manipulation functions
    Organism* getOrganism(int x, int y);
    void setOrganism(int x, int y, Organism* org);
    bool isValidPosition(int x, int y);

    // Overloaded << operator for printing the grid
    friend std::ostream& operator<<(std::ostream& os, const City& city);
};

#endif
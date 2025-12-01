#include "City.h"
#include "Human.h"
#include "Zombie.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define BLUE    "\033[34m"

// Constructor - initializes the grid and places initial organisms
City::City() {
    timeStep = 0;
    humanCount = 0;
    zombieCount = 0;
    int startingHumans = 5;
    int startingZombies = 5;

    // Initialize random seed
    srand(time(0));

    // Initialize grid to nullptr (all empty)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = nullptr;
        }
    }

    // Place initial humans
    for (int i = 0; i < startingHumans; i++) {
        int x, y;
        // Find an empty spot
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != nullptr);

        grid[x][y] = new Human(this, x, y);
    }

    // Place initial zombies
    for (int i = 0; i < startingZombies; i++) {
        int x, y;
        // Find an empty spot
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while (grid[x][y] != nullptr);

        grid[x][y] = new Zombie(this, x, y);
    }
}

// Destructor - cleans up all organisms
City::~City() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] != nullptr) {
                delete grid[i][j];
                grid[i][j] = nullptr;
            }
        }
    }
}

// Main simulation function - runs one complete time step
// Returns true if simulation should continue, false if extinction occurred
bool City::simulate() {
    timeStep++;

    // Pass 1: Turn - let all organisms take their turn
    // Process zombies first (they eat/move), then humans
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] != nullptr && grid[i][j]->getType() == 'Z') {
                grid[i][j]->turn();
            }
        }
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] != nullptr && grid[i][j]->getType() == 'H') {
                grid[i][j]->turn();
            }
        }
    }

    // Pass 2: Reset movement flags
    reset();

    // Pass 3: Count organisms and check for extinction
    bool shouldContinue = count();

    // Pass 4: Display the grid
    cout << *this;

    // Return whether simulation should continue
    return shouldContinue;
}

// Reset function - resets all movement flags
void City::reset() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] != nullptr) {
                grid[i][j]->setMoved(false);
            }
        }
    }
}

// Count function - counts organisms and checks for extinction
// Returns true if simulation should continue, false if extinction occurred
bool City::count() {
    humanCount = 0;
    zombieCount = 0;

    // Count all organisms
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j] != nullptr) {
                if (grid[i][j]->getType() == 'H') {
                    humanCount++;
                } else if (grid[i][j]->getType() == 'Z') {
                    zombieCount++;
                }
            }
        }
    }

    // Display counts and time step
    cout << "\n" << BLUE << "========================================" << RESET << endl;
    cout << "Time Step: " << timeStep << endl;
    cout << GREEN << "Humans: " << humanCount << RESET << "  ";
    cout << RED << "Zombies: " << zombieCount << RESET << endl;
    cout << BLUE << "========================================" << RESET << "\n" << endl;

    // Check for extinction level events
    if (humanCount == 0) {
        cout << RED << "\n*** EXTINCTION EVENT: All humans are dead! ***" << RESET << endl;
        return false;  // Stop simulation
    }
    if (zombieCount == 0) {
        cout << GREEN << "\n*** VICTORY: All zombies have been eliminated! ***" << RESET << endl;
        return false;  // Stop simulation
    }
    return true;  // Continue simulation
}

// Get organism at position
Organism* City::getOrganism(int x, int y) {
    if (!isValidPosition(x, y)) return nullptr;
    return grid[x][y];
}

// Set organism at position
void City::setOrganism(int x, int y, Organism* org) {
    if (!isValidPosition(x, y)) return;
    grid[x][y] = org;
}

// Check if position is valid (within grid bounds)
bool City::isValidPosition(int x, int y) {
    return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
}

// Overloaded << operator for printing the city grid
ostream& operator<<(ostream& os, const City& city) {
    // Print top border
    os << BLUE << "  ";
    for (int i = 0; i < GRID_SIZE; i++) {
        os << "==";
    }
    os << RESET << endl;

    // Print grid
    for (int j = 0; j < GRID_SIZE; j++) {
        os << BLUE << "| " << RESET;  // Left border

        for (int i = 0; i < GRID_SIZE; i++) {
            if (city.grid[i][j] != nullptr) {
                if (city.grid[i][j]->getType() == 'H') {
                    os << GREEN << 'H' << RESET;
                } else if (city.grid[i][j]->getType() == 'Z') {
                    os << RED << 'Z' << RESET;
                }
            } else {
                os << '-';  // Empty cell
            }
            os << " ";
        }

        os << BLUE << "|" << RESET << endl;  // Right border
    }

    // Print bottom border
    os << BLUE << "  ";
    for (int i = 0; i < GRID_SIZE; i++) {
        os << "==";
    }
    os << RESET << endl;

    return os;
}
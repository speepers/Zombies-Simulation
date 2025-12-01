#include "Human.h"
#include "City.h"
#include <cstdlib>
#include <vector>

using namespace std;

// Constructor
Human::Human(City* cityPtr, int xPos, int yPos) : Organism(cityPtr, xPos, yPos) {
    type = 'H';
    recruitCounter = 0;
}

// Turn function - handles all human actions
void Human::turn() {
    // Only act if haven't moved yet this turn
    if (moved) return;

    // MOVE: Try to move randomly in one of 4 directions
    // Directions: 0=up, 1=down, 2=left, 3=right
    vector<int> validDirections;

    // Check all 4 directions and store valid ones
    if (city->isValidPosition(x, y - 1) && city->getOrganism(x, y - 1) == nullptr) {
        validDirections.push_back(0); // Up
    }
    if (city->isValidPosition(x, y + 1) && city->getOrganism(x, y + 1) == nullptr) {
        validDirections.push_back(1); // Down
    }
    if (city->isValidPosition(x - 1, y) && city->getOrganism(x - 1, y) == nullptr) {
        validDirections.push_back(2); // Left
    }
    if (city->isValidPosition(x + 1, y) && city->getOrganism(x + 1, y) == nullptr) {
        validDirections.push_back(3); // Right
    }

    // If there are valid directions, pick one randomly and move
    if (!validDirections.empty()) {
        int randomChoice = validDirections[rand() % validDirections.size()];
        int newX = x;
        int newY = y;

        // Determine new position based on direction
        if (randomChoice == 0) newY--;      // Up
        else if (randomChoice == 1) newY++; // Down
        else if (randomChoice == 2) newX--; // Left
        else if (randomChoice == 3) newX++; // Right

        // Move to new position
        city->setOrganism(x, y, nullptr);  // Clear old position
        x = newX;
        y = newY;
        city->setOrganism(x, y, this);     // Set new position
    }

    moved = true;  // Mark as moved this turn

    // Increment recruit counter
    recruitCounter++;

    // RECRUIT: After 3 time steps, try to recruit
    if (recruitCounter >= 3) {
        recruit();
    }
}

// Recruit function - creates a new human in adjacent cell
void Human::recruit() {
    vector<pair<int, int>> validSpots;

    // Check all 4 adjacent cells (not diagonal)
    if (city->isValidPosition(x, y - 1) && city->getOrganism(x, y - 1) == nullptr) {
        validSpots.push_back(make_pair(x, y - 1)); // Up
    }
    if (city->isValidPosition(x, y + 1) && city->getOrganism(x, y + 1) == nullptr) {
        validSpots.push_back(make_pair(x, y + 1)); // Down
    }
    if (city->isValidPosition(x - 1, y) && city->getOrganism(x - 1, y) == nullptr) {
        validSpots.push_back(make_pair(x - 1, y)); // Left
    }
    if (city->isValidPosition(x + 1, y) && city->getOrganism(x + 1, y) == nullptr) {
        validSpots.push_back(make_pair(x + 1, y)); // Right
    }

    // If valid spots exist, recruit a new human
    if (!validSpots.empty()) {
        // Pick a random spot
        int randomIndex = rand() % validSpots.size();
        int newX = validSpots[randomIndex].first;
        int newY = validSpots[randomIndex].second;

        // Create new human at that spot
        Human* newHuman = new Human(city, newX, newY);
        city->setOrganism(newX, newY, newHuman);

        // Reset counter after successful recruit
        recruitCounter = 0;
    } else {
        // If unable to recruit, reset counter to 0 as per requirements
        recruitCounter = 0;
    }
}
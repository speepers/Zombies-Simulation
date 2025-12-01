#include "Zombie.h"
#include "City.h"
#include "Human.h"
#include <cstdlib>
#include <vector>

using namespace std;
// Constructor
Zombie::Zombie(City* cityPtr, int xPos, int yPos) : Organism(cityPtr, xPos, yPos) {
    type = 'Z';
    breedCounter = 0;
    starveCounter = 0;
}

// Turn function - handles all zombie actions
void Zombie::turn() {
    // Only act if haven't moved yet this turn
    if (moved) return;

    // MOVE/EAT: Look for adjacent humans (including diagonal)
    vector<pair<int, int>> humanSpots;
    vector<pair<int, int>> emptySpots;

    // Check all 8 adjacent cells
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;  // Skip current position

            int newX = x + dx;
            int newY = y + dy;

            if (city->isValidPosition(newX, newY)) {
                Organism* org = city->getOrganism(newX, newY);
                if (org != nullptr && org->getType() == 'H') {
                    humanSpots.push_back(make_pair(newX, newY));
                } else if (org == nullptr) {
                    emptySpots.push_back(make_pair(newX, newY));
                }
            }
        }
    }

    // If there are humans adjacent, eat one
    if (!humanSpots.empty()) {
        // Pick a random human to eat
        int randomIndex = rand() % humanSpots.size();
        int targetX = humanSpots[randomIndex].first;
        int targetY = humanSpots[randomIndex].second;

        // Delete the human
        delete city->getOrganism(targetX, targetY);

        // Move zombie to that position
        city->setOrganism(x, y, nullptr);  // Clear old position
        x = targetX;
        y = targetY;
        city->setOrganism(x, y, this);     // Set new position

        // Reset starve counter since we ate
        starveCounter = 0;
    }
        // Otherwise, move to an empty spot if available
    else if (!emptySpots.empty()) {
        // Pick a random empty spot
        int randomIndex = rand() % emptySpots.size();
        int newX = emptySpots[randomIndex].first;
        int newY = emptySpots[randomIndex].second;

        // Move to new position
        city->setOrganism(x, y, nullptr);  // Clear old position
        x = newX;
        y = newY;
        city->setOrganism(x, y, this);     // Set new position

        // Increment starve counter since we didn't eat
        starveCounter++;
    }
        // If can't move anywhere, just increment starve counter
    else {
        starveCounter++;
    }

    moved = true;  // Mark as moved this turn

    // Increment breed counter
    breedCounter++;

    // BREED: After 8 time steps, try to convert a human
    if (breedCounter >= 8) {
        breed();
    }

    // STARVE: After 3 time steps without eating, become a human
    if (starveCounter >= 3) {
        starve();
    }
}

// Breed function - converts an adjacent human to a zombie
void Zombie::breed() {
    vector<pair<int, int>> humanSpots;

    // Check all 8 adjacent cells for humans
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;  // Skip current position

            int newX = x + dx;
            int newY = y + dy;

            if (city->isValidPosition(newX, newY)) {
                Organism* org = city->getOrganism(newX, newY);
                if (org != nullptr && org->getType() == 'H') {
                    humanSpots.push_back(make_pair(newX, newY));
                }
            }
        }
    }

    // If there are adjacent humans, convert one
    if (!humanSpots.empty()) {
        // Pick a random human to convert
        int randomIndex = rand() % humanSpots.size();
        int targetX = humanSpots[randomIndex].first;
        int targetY = humanSpots[randomIndex].second;

        // Delete the human
        delete city->getOrganism(targetX, targetY);

        // Create a new zombie at that position
        Zombie* newZombie = new Zombie(city, targetX, targetY);
        city->setOrganism(targetX, targetY, newZombie);

        // Reset breed counter after successful conversion
        breedCounter = 0;
    }
    // If unable to convert, keep the counter (retain state)
    // So we don't reset breedCounter here
}

// Starve function - converts zombie back to human
void Zombie::starve() {
    // Replace this zombie with a new human at the same position
    Human* newHuman = new Human(city, x, y);
    city->setOrganism(x, y, newHuman);

}
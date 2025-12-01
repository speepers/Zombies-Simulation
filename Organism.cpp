#include "Organism.h"

// Constructor for Organism base class
Organism::Organism(City* cityPtr, int xPos, int yPos) {
    city = cityPtr;
    x = xPos;
    y = yPos;
    moved = false;
    type = ' ';  // Default, will be overridden by derived classes
}
#ifndef ORGANISM_H
#define ORGANISM_H

// Forward declaration of City class so Organism can use it
class City;

// Base class for all organisms (Humans and Zombies)
class Organism {
protected:
    int x;              // X position in the grid
    int y;              // Y position in the grid
    bool moved;         // Flag to track if organism moved this turn
    City* city;         // Pointer to the city grid
    char type;          // 'H' for Human, 'Z' for Zombie

public:
    // Constructor
    Organism(City* cityPtr, int xPos, int yPos);

    // Virtual destructor
    virtual ~Organism() {}

    // Pure virtual function
    virtual void turn() = 0;

    // Getters
    char getType() const { return type; }
    bool hasMoved() const { return moved; }

    // Setters
    void setMoved(bool val) { moved = val; }
};

#endif
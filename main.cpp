#include "City.h"
#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

int main() {
    bool shouldContinue;
    // Create the city
    City city;

    cout << "\n===========================================\n";
    cout << "    ZOMBIE APOCALYPSE SIMULATION START\n";
    cout << "===========================================\n";
    cout << "\nLegend:\n";
    cout << "  H = Human (Green)\n";
    cout << "  Z = Zombie (Red)\n";
    cout << "  - = Empty space\n\n";

    // Display initial state
    cout << "INITIAL STATE:\n";
    shouldContinue = city.simulate();

    // Main simulation loop
    int maxTimeSteps = 100;

    for (int i = 1; i < maxTimeSteps && shouldContinue; i++) {
        this_thread::sleep_for(chrono::milliseconds(300));

        // Run one time step
        shouldContinue = city.simulate();

    }

    if (shouldContinue) {
        cout << "\nThe humans and zombies live together!" << endl;
    }

    cout << "\n===========================================\n";
    cout << "         SIMULATION COMPLETE\n";
    cout << "===========================================\n";

    return 0;
}
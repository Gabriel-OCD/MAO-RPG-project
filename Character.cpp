// Character.cpp
// Team MAO
#include "Character.h"
#include <cstdlib>
#include <limits>
#include <random>

int randRange(int lo, int hi) {
    static std::mt19937 gen{std::random_device{}()};
    return std::uniform_int_distribution<int>(lo, hi)(gen);
}

int readChoice(int lo, int hi) {
    int choice;
    while (true) {
        std::cout << "> ";
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                std::cout << "\nInput closed. Exiting.\n";
                std::exit(0);
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        } else if (choice >= lo && choice <= hi) {
            return choice;
        }
        std::cout << "Please enter a number from " << lo << " to " << hi << ".\n";
    }
}

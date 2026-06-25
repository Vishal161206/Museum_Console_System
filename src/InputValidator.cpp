#include "../include/InputValidator.h"
#include <iostream>
#include <limits>

void InputValidator::clearBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int InputValidator::getIntegerInput(const std::string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= minVal && value <= maxVal) {
                // Consume the rest of the line (like newline)
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            } else {
                std::cout << "Input out of range (" << minVal << " to " << maxVal << "). Please try again.\n";
            }
        } else {
            std::cout << "Invalid input. Please enter a valid number.\n";
            clearBuffer();
        }
    }
}

std::string InputValidator::getStringInput(const std::string& prompt, bool allowEmpty) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (!allowEmpty && value.empty()) {
            std::cout << "Input cannot be empty. Please try again.\n";
            continue;
        }
        return value;
    }
}

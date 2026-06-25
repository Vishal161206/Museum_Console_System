#ifndef INPUTVALIDATOR_H
#define INPUTVALIDATOR_H

#include <string>

class InputValidator {
public:
    static void clearBuffer();
    static int getIntegerInput(const std::string& prompt, int minVal, int maxVal);
    static std::string getStringInput(const std::string& prompt, bool allowEmpty = false);
};

#endif // INPUTVALIDATOR_H

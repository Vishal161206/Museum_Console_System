#include "../include/UserSystem.h"
#include "../include/InputValidator.h"
#include <iostream>
#include <fstream>
#include <algorithm>

UserSystem::UserSystem(const std::string& filepath) : userFile(filepath) {
    loadUsers();
    if (users.empty()) {
        // Setup initial default users with hashed passwords
        users.push_back({"staff", hashPassword("password"), STAFF});
        users.push_back({"customer", hashPassword("password"), CUSTOMER});
        saveUsers();
    }
}

std::string UserSystem::hashPassword(const std::string& password) const {
    // DJB2 hash algorithm
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    return "#hash#" + std::to_string(hash);
}

void UserSystem::saveUsers() {
    std::ofstream fout(userFile);
    if (!fout) {
        std::cerr << "Error: Could not open users file for writing.\n";
        return;
    }
    for (const auto &u : users) {
        fout << u.username << "," << u.password << "," << u.type << "\n";
    }
    fout.close();
}

void UserSystem::loadUsers() {
    std::ifstream fin(userFile);
    if (!fin) return;
    users.clear();
    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find(',');
        size_t p2 = line.rfind(',');
        if (p1 == std::string::npos || p2 == std::string::npos || p1 == p2) {
            continue;
        }
        std::string uname = line.substr(0, p1);
        std::string pass = line.substr(p1 + 1, p2 - p1 - 1);
        int t = 0;
        try {
            t = std::stoi(line.substr(p2 + 1));
        } catch (...) {
            continue;
        }
        users.push_back({uname, pass, static_cast<UserType>(t)});
    }
    fin.close();
}

void UserSystem::signIn() {
    std::cout << "\n=== Sign In ===\n";
    std::string username = InputValidator::getStringInput("Enter username: ");
    
    // Check if username already exists (case-insensitive or simple match)
    for (const auto &u : users) {
        if (u.username == username) {
            std::cout << "Username already exists!\n";
            return;
        }
    }
    
    std::string password = InputValidator::getStringInput("Enter password: ");
    int typeChoice = InputValidator::getIntegerInput("Select user type (1. Staff / 2. Customer): ", 1, 2);
    
    UserType type = (typeChoice == 1) ? STAFF : CUSTOMER;
    users.push_back({username, hashPassword(password), type});
    saveUsers();
    std::cout << "Account created successfully!\n";
}

UserType UserSystem::login() {
    std::cout << "\n=== Login ===\n";
    std::string username = InputValidator::getStringInput("Username: ");
    std::string password = InputValidator::getStringInput("Password: ");
    
    if (password == "exit") {
        return EXIT;
    }
    
    for (auto &u : users) {
        if (u.username == username) {
            bool passwordMatch = false;
            if (u.password.rfind("#hash#", 0) == 0) {
                // Stored password is hashed
                passwordMatch = (hashPassword(password) == u.password);
            } else {
                // Legacy plain text password
                passwordMatch = (password == u.password);
                if (passwordMatch) {
                    // Migrate legacy password to hash
                    u.password = hashPassword(password);
                    saveUsers();
                }
            }
            
            if (passwordMatch) {
                std::cout << "\n====================================================\n";
                std::cout << "      Welcome to National Museum, " << u.username << "!\n";
                std::cout << "======================================================\n";
                return u.type;
            } else {
                std::cout << "Password is invalid.\n";
                return NONE;
            }
        }
    }
    std::cout << "Username [" << username << "] not found.\n";
    return NONE;
}

void UserSystem::displayProfile(const std::string& username) const {
    for (const auto &u : users) {
        if (u.username == username) {
            std::cout << "\n--- User Profile ---\n";
            std::cout << "Username: " << u.username << "\n";
            std::cout << "Role: " << (u.type == STAFF ? "Staff Member" : "Customer") << "\n";
            return;
        }
    }
}

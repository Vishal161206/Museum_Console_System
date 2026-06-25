#include "../include/MuseumSystem.h"
#include "../include/InputValidator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

// Simple case-insensitive string search helper
static bool containsIgnoreCase(const std::string& str, const std::string& term) {
    auto it = std::search(
        str.begin(), str.end(),
        term.begin(), term.end(),
        [](char ch1, char ch2) { return std::tolower(ch1) == std::tolower(ch2); }
    );
    return it != str.end();
}

MuseumSystem::MuseumSystem(const std::string& exhibitsFile, const std::string& timingsFile) 
    : efile(exhibitsFile), tfile(timingsFile) {
    loadExhibits();
    loadTimings();

    if (exhibits.empty()) {
        exhibits = {
            {"Ancient Egypt", "Collection of mummies, sarcophagi, and hieroglyphic tablets.", "3000 BC - 30 BC", "Gallery 1 (Egyptian Wing)"},
            {"Renaissance Art", "Paintings, sculptures, and drawings from European masters.", "14th - 17th Century", "Hall A (Fine Arts)"},
            {"Modern History", "Artifacts, relics, and interactive displays detailing the recent past.", "20th Century", "Hall B (Modern Era)"}
        };
        saveExhibits();
    }

    if (timings.empty()) {
        timings = "9:00 AM - 5:00 PM";
        saveTimings();
    }
}

void MuseumSystem::saveExhibits() {
    std::ofstream fout(efile);
    if (!fout) {
        std::cerr << "Error: Could not open exhibits file for writing.\n";
        return;
    }
    for (const auto &e : exhibits) {
        fout << e.name << "|" << e.description << "|" << e.era << "|" << e.hall << "\n";
    }
    fout.close();
}

void MuseumSystem::loadExhibits() {
    std::ifstream fin(efile);
    if (!fin) return;
    exhibits.clear();
    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        std::vector<std::string> tokens;
        std::string token;
        std::istringstream tokenStream(line);
        while (std::getline(tokenStream, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 4) {
            exhibits.push_back({tokens[0], tokens[1], tokens[2], tokens[3]});
        } else if (!tokens.empty()) {
            // Handle legacy single-string exhibit format
            exhibits.push_back({tokens[0], "Fascinating historical artifact on display.", "Unknown Era", "Main Hall"});
        }
    }
    fin.close();
}

void MuseumSystem::saveTimings() {
    std::ofstream fout(tfile);
    if (!fout) return;
    fout << timings;
    fout.close();
}

void MuseumSystem::loadTimings() {
    std::ifstream fin(tfile);
    if (!fin) return;
    std::getline(fin, timings);
    fin.close();
}

void MuseumSystem::displayExhibits() const {
    if (exhibits.empty()) {
        std::cout << "\nNo exhibits available.\n";
        return;
    }
    std::cout << "\n--- Exhibits List ---\n";
    int index = 1;
    for (const auto &e : exhibits) {
        std::cout << index << ". " << e.name << "\n";
        std::cout << "   - Description: " << e.description << "\n";
        std::cout << "   - Historical Era: " << e.era << "\n";
        std::cout << "   - Hall/Section: " << e.hall << "\n";
        std::cout << "   -----------------------------------------\n";
        index++;
    }
}

void MuseumSystem::searchExhibits() const {
    std::string term = InputValidator::getStringInput("\nEnter search term (name/description keyword): ");
    std::cout << "\n--- Search Results for \"" << term << "\" ---\n";
    int count = 0;
    for (size_t i = 0; i < exhibits.size(); i++) {
        const auto &e = exhibits[i];
        if (containsIgnoreCase(e.name, term) || containsIgnoreCase(e.description, term)) {
            std::cout << i + 1 << ". " << e.name << " (" << e.era << ")\n";
            std::cout << "   - Description: " << e.description << "\n";
            std::cout << "   - Hall/Section: " << e.hall << "\n";
            std::cout << "   -----------------------------------------\n";
            count++;
        }
    }
    if (count == 0) {
        std::cout << "No matching exhibits found.\n";
    } else {
        std::cout << "Found " << count << " match(es).\n";
    }
}

void MuseumSystem::filterExhibitsByHall() const {
    std::string hallName = InputValidator::getStringInput("\nEnter Hall/Section to filter (e.g. Gallery 1): ");
    std::cout << "\n--- Exhibits in \"" << hallName << "\" ---\n";
    int count = 0;
    for (size_t i = 0; i < exhibits.size(); i++) {
        const auto &e = exhibits[i];
        if (containsIgnoreCase(e.hall, hallName)) {
            std::cout << i + 1 << ". " << e.name << " (" << e.era << ")\n";
            std::cout << "   - Description: " << e.description << "\n";
            std::cout << "   -----------------------------------------\n";
            count++;
        }
    }
    if (count == 0) {
        std::cout << "No exhibits found in that hall/section.\n";
    } else {
        std::cout << "Found " << count << " exhibit(s).\n";
    }
}

void MuseumSystem::editExhibits() {
    while (true) {
        std::cout << "\n=== Edit Exhibits ===\n";
        std::cout << "1. View Exhibits\n";
        std::cout << "2. Add Exhibit\n";
        std::cout << "3. Remove Exhibit\n";
        std::cout << "4. Back\n";
        int choice = InputValidator::getIntegerInput("Enter choice: ", 1, 4);

        if (choice == 1) {
            displayExhibits();
        } else if (choice == 2) {
            std::string name = InputValidator::getStringInput("Enter new exhibit name: ");
            std::string description = InputValidator::getStringInput("Enter description: ");
            std::string era = InputValidator::getStringInput("Enter historical era/period: ");
            std::string hall = InputValidator::getStringInput("Enter hall/section location: ");
            
            exhibits.push_back({name, description, era, hall});
            saveExhibits();
            std::cout << "Exhibit added successfully!\n";
        } else if (choice == 3) {
            if (exhibits.empty()) {
                std::cout << "No exhibits to remove.\n";
                continue;
            }
            displayExhibits();
            int index = InputValidator::getIntegerInput("Enter exhibit number to remove: ", 1, static_cast<int>(exhibits.size()));
            
            exhibits.erase(exhibits.begin() + index - 1);
            saveExhibits();
            std::cout << "Exhibit removed successfully.\n";
        } else {
            break;
        }
    }
}

void MuseumSystem::displayTimings() const {
    std::cout << "\nMuseum Timings: " << timings << "\n";
}

void MuseumSystem::editTimings() {
    std::string newTimings = InputValidator::getStringInput("Enter new timings (e.g. 9:00 AM - 6:00 PM): ");
    timings = newTimings;
    saveTimings();
    std::cout << "Timings updated successfully!\n";
}

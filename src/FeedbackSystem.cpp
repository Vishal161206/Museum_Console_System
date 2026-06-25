#include "../include/FeedbackSystem.h"
#include "../include/InputValidator.h"
#include <iostream>
#include <fstream>
#include <iomanip>

FeedbackSystem::FeedbackSystem(const std::string& filepath) : fbfile(filepath) {
    loadFeedback();
}

void FeedbackSystem::loadFeedback() {
    std::ifstream fin(fbfile);
    if (!fin) return;
    feedbacks.clear();
    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        
        size_t p1 = line.find(',');
        if (p1 == std::string::npos) continue;
        
        std::string name = line.substr(0, p1);
        size_t p2 = line.find(',', p1 + 1);
        
        if (p2 != std::string::npos) {
            // New format: name,rating,text
            int rating = 5;
            try {
                rating = std::stoi(line.substr(p1 + 1, p2 - p1 - 1));
            } catch (...) {}
            std::string text = line.substr(p2 + 1);
            feedbacks.push_back({name, rating, text});
        } else {
            // Legacy format: name,text (default to 5 stars)
            std::string text = line.substr(p1 + 1);
            feedbacks.push_back({name, 5, text});
        }
    }
    fin.close();
}

void FeedbackSystem::saveFeedback() {
    std::ofstream fout(fbfile);
    if (!fout) {
        std::cerr << "Error: Could not open feedback file for writing.\n";
        return;
    }
    for (const auto &f : feedbacks) {
        fout << f.name << "," << f.rating << "," << f.text << "\n";
    }
    fout.close();
}

void FeedbackSystem::leaveFeedback() {
    std::cout << "\n=== Leave Feedback ===\n";
    std::string name = InputValidator::getStringInput("Enter your name: ");
    int rating = InputValidator::getIntegerInput("Enter rating (1 to 5 stars): ", 1, 5);
    std::string text = InputValidator::getStringInput("Enter your comments: ");
    
    feedbacks.push_back({name, rating, text});
    saveFeedback();
    std::cout << "Thank you for your feedback!\n";
}

double FeedbackSystem::getAverageRating() const {
    if (feedbacks.empty()) return 0.0;
    double sum = 0;
    for (const auto &f : feedbacks) {
        sum += f.rating;
    }
    return sum / feedbacks.size();
}

void FeedbackSystem::displayFeedbacks() const {
    if (feedbacks.empty()) {
        std::cout << "\nNo feedback available yet.\n";
        return;
    }
    
    std::cout << "\n=== Visitor Feedback & Ratings ===\n";
    std::cout << "Average Visitor Rating: " << std::fixed << std::setprecision(1) << getAverageRating() << " / 5.0 ";
    
    int fullStars = static_cast<int>(getAverageRating() + 0.5);
    for (int i = 0; i < 5; ++i) {
        if (i < fullStars) std::cout << "*";
        else std::cout << "-";
    }
    std::cout << " (" << feedbacks.size() << " review(s))\n";
    std::cout << std::string(45, '-') << "\n";
    
    for (const auto &f : feedbacks) {
        std::cout << "Name: " << f.name << "\nRating: ";
        for (int i = 0; i < 5; ++i) {
            if (i < f.rating) std::cout << "*";
            else std::cout << "-";
        }
        std::cout << "\nComments: " << f.text << "\n";
        std::cout << "---------------------------------------------\n";
    }
}

void FeedbackSystem::clearAllFeedbacks() {
    feedbacks.clear();
    saveFeedback();
    std::cout << "All feedbacks cleared successfully.\n";
}

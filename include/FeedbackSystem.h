#ifndef FEEDBACKSYSTEM_H
#define FEEDBACKSYSTEM_H

#include <string>
#include <vector>

struct Feedback {
    std::string name;
    int rating; // 1 to 5 stars
    std::string text;
};

class FeedbackSystem {
private:
    std::vector<Feedback> feedbacks;
    std::string fbfile;

    void loadFeedback();
    void saveFeedback();

public:
    FeedbackSystem(const std::string& filepath = "feedback.txt");

    void leaveFeedback();
    void displayFeedbacks() const;
    void clearAllFeedbacks();
    
    double getAverageRating() const;
    size_t getFeedbackCount() const { return feedbacks.size(); }
};

#endif // FEEDBACKSYSTEM_H

#include "../include/UserSystem.h"
#include "../include/MuseumSystem.h"
#include "../include/TicketSystem.h"
#include "../include/FeedbackSystem.h"
#include "../include/InputValidator.h"
#include <iostream>

int main()
{
    UserSystem userSys;
    MuseumSystem museum;
    TicketSystem ticketSys;
    FeedbackSystem feedbackSys;

    while (true)
    {
        std::cout << "\n===============================\n";
        std::cout << "  Museum Management System     \n";
        std::cout << "===============================\n";
        std::cout << "1. Login\n";
        std::cout << "2. Sign In (Register)\n";
        std::cout << "3. Exit\n";

        int opt = InputValidator::getIntegerInput("Enter your choice: ", 1, 3);

        if (opt == 3)
        {
            std::cout << "\nExiting system... Goodbye!\n";
            break;
        }

        if (opt == 2)
        {
            userSys.signIn();
            continue;
        }

        UserType type = userSys.login();
        if (type == EXIT)
        {
            std::cout << "\nSystem closed by user.\n";
            break;
        }
        else if (type == STAFF)
        {
            while (true)
            {
                std::cout << "\n=== Staff Management Dashboard ===\n";
                std::cout << "1. View Booked Tickets Log\n";
                std::cout << "2. View Sales & Revenue Report\n";
                std::cout << "3. Edit Daily Museum Capacity\n";
                std::cout << "4. View Visitor Feedback & Ratings\n";
                std::cout << "5. Clear All Feedback Log\n";
                std::cout << "6. Add/Remove/View Exhibits\n";
                std::cout << "7. Edit Museum Timings\n";
                std::cout << "8. Logout\n";

                int choice = InputValidator::getIntegerInput("Enter choice (1-8): ", 1, 8);

                if (choice == 1)
                {
                    ticketSys.displayTickets();
                }
                else if (choice == 2)
                {
                    ticketSys.displayRevenueReport();
                }
                else if (choice == 3)
                {
                    ticketSys.editCapacity();
                }
                else if (choice == 4)
                {
                    feedbackSys.displayFeedbacks();
                }
                else if (choice == 5)
                {
                    int confirm = InputValidator::getIntegerInput("Are you sure? This will delete all feedback. (1. Yes / 2. No): ", 1, 2);
                    if (confirm == 1)
                    {
                        feedbackSys.clearAllFeedbacks();
                    }
                    else
                    {
                        std::cout << "Operation cancelled.\n";
                    }
                }
                else if (choice == 6)
                {
                    museum.editExhibits();
                }
                else if (choice == 7)
                {
                    museum.editTimings();
                }
                else
                {
                    std::cout << "Logging out...\n";
                    break;
                }
            }
        }
        else if (type == CUSTOMER)
        {
            while (true)
            {
                std::cout << "\n=== Customer Portal ===\n";
                std::cout << "1. Book Admission Ticket\n";
                std::cout << "2. View All Exhibits\n";
                std::cout << "3. Search Exhibits by Keyword\n";
                std::cout << "4. Filter Exhibits by Room/Hall\n";
                std::cout << "5. Write Visitor Feedback / Rating\n";
                std::cout << "6. Check Museum Operating Timings\n";
                std::cout << "7. Logout\n";

                int choice = InputValidator::getIntegerInput("Enter choice (1-7): ", 1, 7);

                if (choice == 1)
                {
                    ticketSys.bookTicket();
                }
                else if (choice == 2)
                {
                    museum.displayExhibits();
                }
                else if (choice == 3)
                {
                    museum.searchExhibits();
                }
                else if (choice == 4)
                {
                    museum.filterExhibitsByHall();
                }
                else if (choice == 5)
                {
                    feedbackSys.leaveFeedback();
                }
                else if (choice == 6)
                {
                    museum.displayTimings();
                }
                else
                {
                    std::cout << "Logging out...\n";
                    break;
                }
            }
        }
    }
    return 0;
}

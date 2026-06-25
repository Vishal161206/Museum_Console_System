#ifndef TICKETSYSTEM_H
#define TICKETSYSTEM_H

#include <string>
#include <vector>

struct Ticket {
    std::string transactionId;
    std::string name;
    std::string category;
    int quantity;
    int totalPrice;
    std::string timestamp;
};

class TicketSystem {
private:
    std::vector<Ticket> tickets;
    std::string ticketFile;
    std::string capacityFile;
    int dailyCapacity;

    void loadTickets();
    void saveTickets();
    void loadCapacity();
    void saveCapacity();

    std::string getTodaysDatePrefix() const;
    int getTicketsBookedToday() const;

public:
    TicketSystem(const std::string& tFile = "tickets.txt", const std::string& cFile = "capacity.txt");
    
    void bookTicket();
    void displayTickets() const;
    
    // Staff analytics and configurations
    void displayRevenueReport() const;
    void editCapacity();
};

#endif // TICKETSYSTEM_H

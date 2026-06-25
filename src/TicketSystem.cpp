#include "../include/TicketSystem.h"
#include "../include/InputValidator.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iomanip>

TicketSystem::TicketSystem(const std::string& tFile, const std::string& cFile) 
    : ticketFile(tFile), capacityFile(cFile), dailyCapacity(100) {
    loadCapacity();
    loadTickets();
}

void TicketSystem::loadCapacity() {
    std::ifstream fin(capacityFile);
    if (!fin) {
        // Create capacity file with default value if it doesn't exist
        saveCapacity();
        return;
    }
    fin >> dailyCapacity;
    fin.close();
}

void TicketSystem::saveCapacity() {
    std::ofstream fout(capacityFile);
    if (fout) {
        fout << dailyCapacity;
    }
    fout.close();
}

void TicketSystem::loadTickets() {
    std::ifstream fin(ticketFile);
    if (!fin) return;
    tickets.clear();
    std::string line;
    int legacyCounter = 1;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        std::vector<std::string> tokens;
        std::string token;
        std::istringstream tokenStream(line);
        while (std::getline(tokenStream, token, ',')) {
            tokens.push_back(token);
        }

        if (tokens.size() >= 6) {
            int qty = 1;
            int price = 0;
            try {
                qty = std::stoi(tokens[3]);
                price = std::stoi(tokens[4]);
            } catch (...) {}
            tickets.push_back({tokens[0], tokens[1], tokens[2], qty, price, tokens[5]});
        } else if (tokens.size() >= 3) {
            // Handle legacy format: Name, Type, Time
            std::string category = tokens[1];
            int qty = 1;
            int price = (category == "adult") ? 75 : 50;
            // Clean up time trailing newlines
            std::string tstamp = tokens[2];
            if (!tstamp.empty() && tstamp.back() == '\n') tstamp.pop_back();
            if (!tstamp.empty() && tstamp.back() == '\r') tstamp.pop_back();
            
            std::string txnId = "TXN-LEGACY-" + std::to_string(1000 + legacyCounter++);
            tickets.push_back({txnId, tokens[0], category, qty, price, tstamp});
        }
    }
    fin.close();
}

void TicketSystem::saveTickets() {
    std::ofstream fout(ticketFile);
    if (!fout) {
        std::cerr << "Error: Could not open tickets file for writing.\n";
        return;
    }
    for (const auto &t : tickets) {
        fout << t.transactionId << "," << t.name << "," << t.category << "," 
             << t.quantity << "," << t.totalPrice << "," << t.timestamp << "\n";
    }
    fout.close();
}

std::string TicketSystem::getTodaysDatePrefix() const {
    time_t now = time(0);
    char* dt = ctime(&now);
    if (dt) {
        std::string t(dt);
        if (t.length() >= 10) {
            return t.substr(0, 10); // Returns something like "Sun Jun 14"
        }
    }
    return "";
}

int TicketSystem::getTicketsBookedToday() const {
    std::string today = getTodaysDatePrefix();
    if (today.empty()) return 0;
    int count = 0;
    for (const auto &t : tickets) {
        if (t.timestamp.rfind(today, 0) == 0) {
            count += t.quantity;
        }
    }
    return count;
}

void TicketSystem::bookTicket() {
    std::cout << "\n=== Book Tickets ===\n";
    std::string name = InputValidator::getStringInput("Enter visitor name: ");
    
    std::cout << "\nSelect Ticket Category:\n";
    std::cout << "1. Adult ($75)\n";
    std::cout << "2. Child ($50)\n";
    std::cout << "3. Student ($60)\n";
    std::cout << "4. Senior Citizen ($45)\n";
    std::cout << "5. Foreigner ($150)\n";
    int catChoice = InputValidator::getIntegerInput("Enter choice: ", 1, 5);
    
    int qty = InputValidator::getIntegerInput("Enter quantity (1 to 10): ", 1, 10);
    
    // Check capacity limit
    int bookedToday = getTicketsBookedToday();
    if (bookedToday + qty > dailyCapacity) {
        std::cout << "\n[!] Sorry! Capacity exceeded. Only " 
                  << (dailyCapacity - bookedToday < 0 ? 0 : dailyCapacity - bookedToday) 
                  << " ticket(s) are available for today.\n";
        return;
    }
    
    std::string catName;
    int pricePerTicket = 0;
    switch (catChoice) {
        case 1: catName = "Adult"; pricePerTicket = 75; break;
        case 2: catName = "Child"; pricePerTicket = 50; break;
        case 3: catName = "Student"; pricePerTicket = 60; break;
        case 4: catName = "Senior"; pricePerTicket = 45; break;
        case 5: catName = "Foreigner"; pricePerTicket = 150; break;
    }
    
    int totalPrice = pricePerTicket * qty;
    
    // Payment Simulation
    std::cout << "\nTotal Amount to Pay: $" << totalPrice << "\n";
    std::cout << "Select Payment Method:\n";
    std::cout << "1. UPI / QR Scan\n";
    std::cout << "2. Credit/Debit Card\n";
    std::cout << "3. Cash at Counter\n";
    int payChoice = InputValidator::getIntegerInput("Enter choice: ", 1, 3);
    
    if (payChoice == 1) {
        InputValidator::getStringInput("Enter UPI ID: ");
        std::cout << "Processing UPI transaction... Payment Approved!\n";
    } else if (payChoice == 2) {
        InputValidator::getStringInput("Enter Card Number: ");
        std::cout << "Connecting to gateway... Transaction Successful!\n";
    } else {
        std::cout << "Please complete the payment of $" << totalPrice << " at the Counter.\n";
    }
    
    // Generate Timestamp
    time_t now = time(0);
    std::string tstamp = ctime(&now);
    if (!tstamp.empty() && tstamp.back() == '\n') tstamp.pop_back();
    if (!tstamp.empty() && tstamp.back() == '\r') tstamp.pop_back();
    
    // Generate Transaction ID: TXN-YYYYMMDD-Serial
    struct tm *lt = localtime(&now);
    char buf[16];
    strftime(buf, sizeof(buf), "%Y%m%d", lt);
    std::string dateStr(buf);
    std::string txnId = "TXN-" + dateStr + "-" + std::to_string(1000 + tickets.size() + 1);
    
    // Record ticket
    tickets.push_back({txnId, name, catName, qty, totalPrice, tstamp});
    saveTickets();
    
    // Print Premium Receipt
    std::cout << "\n===============================================\n";
    std::cout << "               NATIONAL MUSEUM RECEIPT         \n";
    std::cout << "===============================================\n";
    std::cout << "  TXN ID    : " << txnId << "\n";
    std::cout << "  VISITOR   : " << name << "\n";
    std::cout << "  CATEGORY  : " << catName << " ($" << pricePerTicket << " each)\n";
    std::cout << "  QUANTITY  : " << qty << "\n";
    std::cout << "  TOTAL PAID: $" << totalPrice << "\n";
    std::cout << "  TIME      : " << tstamp << "\n";
    std::cout << "  VALIDITY  : Valid for single entry today\n";
    std::cout << "-----------------------------------------------\n";
    std::cout << "         *** THANK YOU FOR YOUR VISIT ***      \n";
    std::cout << "                 HAVE A NICE DAY               \n";
    std::cout << "===============================================\n";
}

void TicketSystem::displayTickets() const {
    if (tickets.empty()) {
        std::cout << "\nNo tickets booked yet.\n";
        return;
    }
    std::cout << "\n--- Booked Tickets Log ---\n";
    std::cout << std::left << std::setw(18) << "Transaction ID" 
              << std::setw(15) << "Visitor Name" 
              << std::setw(12) << "Category" 
              << std::setw(6) << "Qty" 
              << std::setw(8) << "Total" 
              << "Timestamp\n";
    std::cout << std::string(80, '-') << "\n";
    for (const auto &t : tickets) {
        std::cout << std::left << std::setw(18) << t.transactionId 
                  << std::setw(15) << t.name 
                  << std::setw(12) << t.category 
                  << std::setw(6) << t.quantity 
                  << "$" << std::setw(7) << t.totalPrice 
                  << t.timestamp << "\n";
    }
}

void TicketSystem::displayRevenueReport() const {
    int totalTickets = 0;
    int totalRevenue = 0;
    int adultCount = 0, childCount = 0, studentCount = 0, seniorCount = 0, foreignCount = 0;
    
    for (const auto &t : tickets) {
        totalTickets += t.quantity;
        totalRevenue += t.totalPrice;
        if (t.category == "Adult" || t.category == "adult") adultCount += t.quantity;
        else if (t.category == "Child") childCount += t.quantity;
        else if (t.category == "Student") studentCount += t.quantity;
        else if (t.category == "Senior") seniorCount += t.quantity;
        else if (t.category == "Foreigner") foreignCount += t.quantity;
    }
    
    std::cout << "\n=== Museum Sales & Revenue Analytics ===\n";
    std::cout << "Total Tickets Sold     : " << totalTickets << "\n";
    std::cout << "Total Revenue Collected: $" << totalRevenue << "\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Sales breakdown by category:\n";
    std::cout << "  - Adult Tickets    : " << adultCount << "\n";
    std::cout << "  - Child Tickets    : " << childCount << "\n";
    std::cout << "  - Student Tickets  : " << studentCount << "\n";
    std::cout << "  - Senior Tickets   : " << seniorCount << "\n";
    std::cout << "  - Foreigner Tickets: " << foreignCount << "\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Capacity utilization for today:\n";
    std::cout << "  - Max Daily Limit  : " << dailyCapacity << "\n";
    std::cout << "  - Booked Today     : " << getTicketsBookedToday() << " / " << dailyCapacity << "\n";
}

void TicketSystem::editCapacity() {
    std::cout << "\nCurrent Daily Museum Capacity: " << dailyCapacity << "\n";
    int newCap = InputValidator::getIntegerInput("Enter new daily capacity limit (10 to 1000): ", 10, 1000);
    dailyCapacity = newCap;
    saveCapacity();
    std::cout << "Museum daily capacity updated to " << dailyCapacity << " successfully!\n";
}

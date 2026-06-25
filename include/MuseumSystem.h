#ifndef MUSEUMSYSTEM_H
#define MUSEUMSYSTEM_H

#include <string>
#include <vector>

struct Exhibit {
    std::string name;
    std::string description;
    std::string era;
    std::string hall;
};

class MuseumSystem {
private:
    std::vector<Exhibit> exhibits;
    std::string timings;
    std::string efile;
    std::string tfile;

    void loadExhibits();
    void saveExhibits();
    void loadTimings();
    void saveTimings();

public:
    MuseumSystem(const std::string& exhibitsFile = "exhibits.txt", 
                 const std::string& timingsFile = "timings.txt");

    void displayExhibits() const;
    void searchExhibits() const;
    void filterExhibitsByHall() const;
    void editExhibits();
    
    void displayTimings() const;
    void editTimings();
    
    // Helper to get raw exhibits size
    size_t getExhibitsCount() const { return exhibits.size(); }
};

#endif // MUSEUMSYSTEM_H

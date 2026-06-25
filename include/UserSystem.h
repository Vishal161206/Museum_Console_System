#ifndef USERSYSTEM_H
#define USERSYSTEM_H

#include <string>
#include <vector>

enum UserType { STAFF, CUSTOMER, NONE, EXIT };

struct User {
    std::string username;
    std::string password; // Store hashed password (with prefix if hashed)
    UserType type;
};

class UserSystem {
private:
    std::vector<User> users;
    std::string userFile;

    std::string hashPassword(const std::string& password) const;
    void loadUsers();
    void saveUsers();

public:
    UserSystem(const std::string& filepath = "users.txt");
    void signIn();
    UserType login();
    
    // Additional features
    void displayProfile(const std::string& username) const;
};

#endif // USERSYSTEM_H

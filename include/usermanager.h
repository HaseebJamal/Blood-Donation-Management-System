#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <vector>
#include <string>
#include "user.h"
using namespace std;

class UserManager {
private:
    string filename;
    vector<User> users;
    int nextId;

    void loadUsers();
    void saveUsers();
    void computeNextId();

public:
    UserManager(string file = "data/users.txt");

    void initializeDefaultAdmin();
    bool addUser(const string &username, const string &password,
                 const string &role, const string &fullName);
    bool usernameExists(const string &username);
    User* findByUsername(const string &username);
    User* findById(const string &id);
    bool authenticate(const string &username, const string &password, User &outUser);
    bool updateUser(const User &u);
    bool deleteUser(const string &id);
    bool changePassword(const string &id, const string &newPassword);
    vector<User> getAllUsers() const;
    void displayAllUsers() const;
    int countUsers() const;
};

#endif

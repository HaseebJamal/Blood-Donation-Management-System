#include "../include/usermanager.h"
#include "../include/utils.h"
#include <fstream>
#include <iostream>
#include <algorithm>

using namespace std;

UserManager::UserManager(string file) : filename(file), nextId(1) {
    loadUsers();
    computeNextId();
}

void UserManager::loadUsers() {
    users.clear();
    ifstream in(filename);
    if (!in.is_open()) return;
    string line;
    while (getline(in, line)) {
        if (Utils::trim(line).empty()) continue;
        users.push_back(User::deserialize(line));
    }
    in.close();
}

void UserManager::saveUsers() {
    ofstream out(filename, ios::trunc);
    for (const auto &u : users) {
        out << u.serialize() << "\n";
    }
    out.close();
}

void UserManager::computeNextId() {
    int maxNum = 0;
    for (const auto &u : users) {
        if (u.userId.size() > 1) {
            int num = atoi(u.userId.substr(1).c_str());
            maxNum = max(maxNum, num);
        }
    }
    nextId = maxNum + 1;
}

void UserManager::initializeDefaultAdmin() {
    if (users.empty()) {
        User admin(Utils::generateId("U", nextId++), "admin",
                    Utils::simpleHash("admin123"), "Admin",
                    "System Administrator", Utils::getCurrentDate(), true);
        users.push_back(admin);
        saveUsers();
        cout << "\n[First-time setup] Default admin account created.\n";
        cout << "  Username: admin\n  Password: admin123\n";
        cout << "  Please log in and change this password.\n";
    }
}

bool UserManager::usernameExists(const string &username) {
    string lower = Utils::toLower(username);
    for (const auto &u : users) {
        if (Utils::toLower(u.username) == lower) return true;
    }
    return false;
}

bool UserManager::addUser(const string &username, const string &password,
                          const string &role, const string &fullName) {
    if (usernameExists(username)) return false;
    User u(Utils::generateId("U", nextId++), username, Utils::simpleHash(password),
           role, fullName, Utils::getCurrentDate(), true);
    users.push_back(u);
    saveUsers();
    return true;
}

User* UserManager::findByUsername(const string &username) {
    string lower = Utils::toLower(username);
    for (auto &u : users) {
        if (Utils::toLower(u.username) == lower) return &u;
    }
    return nullptr;
}

User* UserManager::findById(const string &id) {
    for (auto &u : users) {
        if (u.userId == id) return &u;
    }
    return nullptr;
}

bool UserManager::authenticate(const string &username, const string &password, User &outUser) {
    User *u = findByUsername(username);
    if (!u) return false;
    if (!u->isActive) return false;
    if (u->passwordHash != Utils::simpleHash(password)) return false;
    outUser = *u;
    return true;
}

bool UserManager::updateUser(const User &updated) {
    for (auto &u : users) {
        if (u.userId == updated.userId) {
            u = updated;
            saveUsers();
            return true;
        }
    }
    return false;
}

bool UserManager::deleteUser(const string &id) {
    auto it = remove_if(users.begin(), users.end(),
                         [&](const User &u) { return u.userId == id; });
    if (it == users.end()) return false;
    users.erase(it, users.end());
    saveUsers();
    return true;
}

bool UserManager::changePassword(const string &id, const string &newPassword) {
    User *u = findById(id);
    if (!u) return false;
    u->passwordHash = Utils::simpleHash(newPassword);
    saveUsers();
    return true;
}

vector<User> UserManager::getAllUsers() const {
    return users;
}

void UserManager::displayAllUsers() const {
    if (users.empty()) {
        cout << "No users found.\n";
        return;
    }
    for (const auto &u : users) u.display();
}

int UserManager::countUsers() const {
    return (int)users.size();
}

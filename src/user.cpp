#include "../include/user.h"
#include "../include/utils.h"
#include <iostream>
#include <sstream>

using namespace std;

User::User() : isActive(true) {}

User::User(string id, string uname, string phash, string role,
           string fname, string cdate, bool active)
    : userId(id), username(uname), passwordHash(phash), role(role),
      fullName(fname), createdDate(cdate), isActive(active) {}

string User::serialize() const {
    ostringstream oss;
    oss << userId << "|" << username << "|" << passwordHash << "|"
        << role << "|" << fullName << "|" << createdDate << "|"
        << (isActive ? "1" : "0");
    return oss.str();
}

User User::deserialize(const string &line) {
    vector<string> f = Utils::split(line, '|');
    User u;
    if (f.size() >= 7) {
        u.userId = f[0];
        u.username = f[1];
        u.passwordHash = f[2];
        u.role = f[3];
        u.fullName = f[4];
        u.createdDate = f[5];
        u.isActive = (f[6] == "1");
    }
    return u;
}

void User::display() const {
    cout << left;
    cout << "ID: " << userId << "  |  Username: " << username
         << "  |  Role: " << role << "  |  Name: " << fullName
         << "  |  Status: " << (isActive ? "Active" : "Disabled")
         << "  |  Created: " << createdDate << "\n";
}

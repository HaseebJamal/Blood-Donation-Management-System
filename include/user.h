#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

class User {
public:
    string userId;
    string username;
    string passwordHash;
    string role;        // "Admin" or "Staff"
    string fullName;
    string createdDate;
    bool isActive;

    User();
    User(string id, string uname, string phash, string role,
         string fname, string cdate, bool active = true);

    string serialize() const;
    static User deserialize(const string &line);
    void display() const;
};

#endif

#ifndef DONOR_H
#define DONOR_H

#include <string>
using namespace std;

class Donor {
public:
    string donorId;
    string name;
    int age;
    string gender;
    string bloodGroup;
    string phone;
    string email;
    string address;
    string lastDonationDate;   // "N/A" if never donated
    int totalDonations;
    bool isActive;

    Donor();
    Donor(string id, string name, int age, string gender, string bg,
          string phone, string email, string address,
          string lastDonation, int totalDonations, bool active = true);

    string serialize() const;
    static Donor deserialize(const string &line);
    void display() const;
    bool isEligibleToDonate() const; // 56-day minimum gap rule
};

#endif

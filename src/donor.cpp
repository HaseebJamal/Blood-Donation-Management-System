#include "../include/donor.h"
#include "../include/utils.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

Donor::Donor() : age(0), totalDonations(0), isActive(true) {}

Donor::Donor(string id, string name, int age, string gender, string bg,
             string phone, string email, string address,
             string lastDonation, int totalDonations, bool active)
    : donorId(id), name(name), age(age), gender(gender), bloodGroup(bg),
      phone(phone), email(email), address(address),
      lastDonationDate(lastDonation), totalDonations(totalDonations),
      isActive(active) {}

string Donor::serialize() const {
    ostringstream oss;
    oss << donorId << "|" << name << "|" << age << "|" << gender << "|"
        << bloodGroup << "|" << phone << "|" << email << "|" << address << "|"
        << lastDonationDate << "|" << totalDonations << "|"
        << (isActive ? "1" : "0");
    return oss.str();
}

Donor Donor::deserialize(const string &line) {
    vector<string> f = Utils::split(line, '|');
    Donor d;
    if (f.size() >= 11) {
        d.donorId = f[0];
        d.name = f[1];
        d.age = atoi(f[2].c_str());
        d.gender = f[3];
        d.bloodGroup = f[4];
        d.phone = f[5];
        d.email = f[6];
        d.address = f[7];
        d.lastDonationDate = f[8];
        d.totalDonations = atoi(f[9].c_str());
        d.isActive = (f[10] == "1");
    }
    return d;
}

bool Donor::isEligibleToDonate() const {
    if (lastDonationDate == "N/A" || lastDonationDate.empty()) return true;
    int days = Utils::daysBetween(lastDonationDate, Utils::getCurrentDate());
    return days >= 56; // standard minimum interval between whole-blood donations
}

void Donor::display() const {
    cout << left
         << setw(8) << donorId
         << setw(20) << name
         << setw(5) << age
         << setw(8) << gender
         << setw(6) << bloodGroup
         << setw(14) << phone
         << setw(14) << lastDonationDate
         << setw(6) << totalDonations
         << (isActive ? "Active" : "Inactive")
         << "\n";
}

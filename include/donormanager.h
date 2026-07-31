#ifndef DONORMANAGER_H
#define DONORMANAGER_H

#include <vector>
#include <string>
#include "donor.h"
using namespace std;

class InventoryManager; // forward declaration

class DonorManager {
private:
    string filename;
    vector<Donor> donors;
    int nextId;

    void loadDonors();
    void saveDonors();
    void computeNextId();

public:
    DonorManager(string file = "data/donors.txt");

    string addDonor(const string &name, int age, const string &gender,
                     const string &bg, const string &phone, const string &email,
                     const string &address);
    vector<Donor> getAllDonors() const;
    Donor* findById(const string &id);
    vector<Donor> searchByName(const string &name) const;
    vector<Donor> filterByBloodGroup(const string &bg) const;
    bool updateDonor(const Donor &d);
    bool deleteDonor(const string &id);
    bool recordDonation(const string &id, InventoryManager &inv, int units = 1);
    void displayAll() const;
    void displayList(const vector<Donor> &list) const;
    int countDonors() const;
    int countByBloodGroup(const string &bg) const;
};

#endif

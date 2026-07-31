#include "../include/donormanager.h"
#include "../include/inventorymanager.h"
#include "../include/utils.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

DonorManager::DonorManager(string file) : filename(file), nextId(1) {
    loadDonors();
    computeNextId();
}

void DonorManager::loadDonors() {
    donors.clear();
    ifstream in(filename);
    if (!in.is_open()) return;
    string line;
    while (getline(in, line)) {
        if (Utils::trim(line).empty()) continue;
        donors.push_back(Donor::deserialize(line));
    }
    in.close();
}

void DonorManager::saveDonors() {
    ofstream out(filename, ios::trunc);
    for (const auto &d : donors) out << d.serialize() << "\n";
    out.close();
}

void DonorManager::computeNextId() {
    int maxNum = 0;
    for (const auto &d : donors) {
        if (d.donorId.size() > 1) {
            int num = atoi(d.donorId.substr(1).c_str());
            maxNum = max(maxNum, num);
        }
    }
    nextId = maxNum + 1;
}

string DonorManager::addDonor(const string &name, int age, const string &gender,
                              const string &bg, const string &phone, const string &email,
                              const string &address) {
    string id = Utils::generateId("D", nextId++);
    Donor d(id, name, age, gender, Utils::toUpper(bg), phone, email, address,
            "N/A", 0, true);
    donors.push_back(d);
    saveDonors();
    return id;
}

vector<Donor> DonorManager::getAllDonors() const {
    return donors;
}

Donor* DonorManager::findById(const string &id) {
    for (auto &d : donors) {
        if (d.donorId == id) return &d;
    }
    return nullptr;
}

vector<Donor> DonorManager::searchByName(const string &name) const {
    vector<Donor> result;
    string lower = Utils::toLower(name);
    for (const auto &d : donors) {
        if (Utils::toLower(d.name).find(lower) != string::npos) {
            result.push_back(d);
        }
    }
    return result;
}

vector<Donor> DonorManager::filterByBloodGroup(const string &bg) const {
    vector<Donor> result;
    string up = Utils::toUpper(bg);
    for (const auto &d : donors) {
        if (d.bloodGroup == up) result.push_back(d);
    }
    return result;
}

bool DonorManager::updateDonor(const Donor &updated) {
    for (auto &d : donors) {
        if (d.donorId == updated.donorId) {
            d = updated;
            saveDonors();
            return true;
        }
    }
    return false;
}

bool DonorManager::deleteDonor(const string &id) {
    auto it = remove_if(donors.begin(), donors.end(),
                         [&](const Donor &d) { return d.donorId == id; });
    if (it == donors.end()) return false;
    donors.erase(it, donors.end());
    saveDonors();
    return true;
}

bool DonorManager::recordDonation(const string &id, InventoryManager &inv, int units) {
    Donor *d = findById(id);
    if (!d) return false;
    if (!d->isEligibleToDonate()) return false;
    d->lastDonationDate = Utils::getCurrentDate();
    d->totalDonations += 1;
    saveDonors();
    inv.addUnits(d->bloodGroup, units);
    return true;
}

void DonorManager::displayAll() const {
    displayList(donors);
}

void DonorManager::displayList(const vector<Donor> &list) const {
    if (list.empty()) {
        cout << "No donor records found.\n";
        return;
    }
    cout << left
         << setw(8) << "ID" << setw(20) << "Name" << setw(5) << "Age"
         << setw(8) << "Gender" << setw(6) << "Group" << setw(14) << "Phone"
         << setw(14) << "Last Donation" << setw(6) << "Total" << "Status\n";
    Utils::printLine();
    for (const auto &d : list) d.display();
}

int DonorManager::countDonors() const {
    return (int)donors.size();
}

int DonorManager::countByBloodGroup(const string &bg) const {
    int count = 0;
    for (const auto &d : donors) if (d.bloodGroup == bg) count++;
    return count;
}

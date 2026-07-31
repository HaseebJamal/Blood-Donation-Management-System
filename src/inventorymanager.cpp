#include "../include/inventorymanager.h"
#include "../include/utils.h"
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

static const vector<string> ALL_GROUPS = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};

InventoryManager::InventoryManager(string file) : filename(file) {
    for (const auto &g : ALL_GROUPS) inventory[g] = 0;
    load();
}

void InventoryManager::load() {
    ifstream in(filename);
    if (!in.is_open()) return;
    string line;
    while (getline(in, line)) {
        if (Utils::trim(line).empty()) continue;
        vector<string> f = Utils::split(line, '|');
        if (f.size() >= 2) {
            inventory[f[0]] = atoi(f[1].c_str());
        }
    }
    in.close();
}

void InventoryManager::save() {
    ofstream out(filename, ios::trunc);
    for (const auto &g : ALL_GROUPS) {
        out << g << "|" << inventory[g] << "\n";
    }
    out.close();
}

void InventoryManager::addUnits(const string &bloodGroup, int units) {
    inventory[bloodGroup] += units;
    save();
}

bool InventoryManager::removeUnits(const string &bloodGroup, int units) {
    if (inventory[bloodGroup] < units) return false;
    inventory[bloodGroup] -= units;
    save();
    return true;
}

int InventoryManager::getUnits(const string &bloodGroup) const {
    auto it = inventory.find(bloodGroup);
    return it == inventory.end() ? 0 : it->second;
}

map<string, int> InventoryManager::getAll() const {
    return inventory;
}

void InventoryManager::displayInventory() const {
    cout << left << setw(10) << "Group" << setw(10) << "Units" << "Status\n";
    Utils::printLine();
    for (const auto &g : ALL_GROUPS) {
        int units = inventory.at(g);
        string status = units < 5 ? "LOW STOCK" : (units < 15 ? "Moderate" : "Sufficient");
        cout << left << setw(10) << g << setw(10) << units << status << "\n";
    }
}

vector<string> InventoryManager::lowStockGroups(int threshold) const {
    vector<string> result;
    for (const auto &g : ALL_GROUPS) {
        if (inventory.at(g) < threshold) result.push_back(g);
    }
    return result;
}

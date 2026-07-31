#ifndef INVENTORYMANAGER_H
#define INVENTORYMANAGER_H

#include <map>
#include <string>
#include <vector>
using namespace std;

class InventoryManager {
private:
    string filename;
    map<string, int> inventory; // bloodGroup -> units available

    void load();
    void save();

public:
    InventoryManager(string file = "data/inventory.txt");

    void addUnits(const string &bloodGroup, int units);
    bool removeUnits(const string &bloodGroup, int units);
    int getUnits(const string &bloodGroup) const;
    map<string, int> getAll() const;
    void displayInventory() const;
    vector<string> lowStockGroups(int threshold) const;
};

#endif

#ifndef REQUESTMANAGER_H
#define REQUESTMANAGER_H

#include <vector>
#include <string>
#include "bloodrequest.h"
#include "inventorymanager.h"
using namespace std;

class RequestManager {
private:
    string filename;
    vector<BloodRequest> requests;
    int nextId;

    void loadRequests();
    void saveRequests();
    void computeNextId();

public:
    RequestManager(string file = "data/requests.txt");

    string addRequest(const string &patient, const string &bg, int units,
                       const string &hospital, const string &contact,
                       const string &priority);
    vector<BloodRequest> getAllRequests() const;
    BloodRequest* findById(const string &id);
    vector<BloodRequest> filterByStatus(const string &status) const;
    vector<BloodRequest> filterByBloodGroup(const string &bg) const;
    bool updateRequest(const BloodRequest &r);
    bool deleteRequest(const string &id);
    bool fulfillRequest(const string &id, InventoryManager &inv);
    void displayAll() const;
    void displayList(const vector<BloodRequest> &list) const;
    int countByStatus(const string &status) const;
};

#endif

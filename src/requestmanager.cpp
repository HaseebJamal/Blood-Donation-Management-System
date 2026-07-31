#include "../include/requestmanager.h"
#include "../include/utils.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

RequestManager::RequestManager(string file) : filename(file), nextId(1) {
    loadRequests();
    computeNextId();
}

void RequestManager::loadRequests() {
    requests.clear();
    ifstream in(filename);
    if (!in.is_open()) return;
    string line;
    while (getline(in, line)) {
        if (Utils::trim(line).empty()) continue;
        requests.push_back(BloodRequest::deserialize(line));
    }
    in.close();
}

void RequestManager::saveRequests() {
    ofstream out(filename, ios::trunc);
    for (const auto &r : requests) out << r.serialize() << "\n";
    out.close();
}

void RequestManager::computeNextId() {
    int maxNum = 0;
    for (const auto &r : requests) {
        if (r.requestId.size() > 1) {
            int num = atoi(r.requestId.substr(1).c_str());
            maxNum = max(maxNum, num);
        }
    }
    nextId = maxNum + 1;
}

string RequestManager::addRequest(const string &patient, const string &bg, int units,
                                  const string &hospital, const string &contact,
                                  const string &priority) {
    string id = Utils::generateId("R", nextId++);
    BloodRequest r(id, patient, Utils::toUpper(bg), units, hospital, contact,
                   Utils::getCurrentDate(), priority, "Pending");
    requests.push_back(r);
    saveRequests();
    return id;
}

vector<BloodRequest> RequestManager::getAllRequests() const {
    return requests;
}

BloodRequest* RequestManager::findById(const string &id) {
    for (auto &r : requests) {
        if (r.requestId == id) return &r;
    }
    return nullptr;
}

vector<BloodRequest> RequestManager::filterByStatus(const string &status) const {
    vector<BloodRequest> result;
    for (const auto &r : requests) {
        if (Utils::toLower(r.status) == Utils::toLower(status)) result.push_back(r);
    }
    return result;
}

vector<BloodRequest> RequestManager::filterByBloodGroup(const string &bg) const {
    vector<BloodRequest> result;
    string up = Utils::toUpper(bg);
    for (const auto &r : requests) {
        if (r.bloodGroup == up) result.push_back(r);
    }
    return result;
}

bool RequestManager::updateRequest(const BloodRequest &updated) {
    for (auto &r : requests) {
        if (r.requestId == updated.requestId) {
            r = updated;
            saveRequests();
            return true;
        }
    }
    return false;
}

bool RequestManager::deleteRequest(const string &id) {
    auto it = remove_if(requests.begin(), requests.end(),
                         [&](const BloodRequest &r) { return r.requestId == id; });
    if (it == requests.end()) return false;
    requests.erase(it, requests.end());
    saveRequests();
    return true;
}

bool RequestManager::fulfillRequest(const string &id, InventoryManager &inv) {
    BloodRequest *r = findById(id);
    if (!r) return false;
    if (r->status == "Fulfilled" || r->status == "Rejected") return false;
    if (!inv.removeUnits(r->bloodGroup, r->unitsRequired)) return false;
    r->status = "Fulfilled";
    saveRequests();
    return true;
}

void RequestManager::displayAll() const {
    displayList(requests);
}

void RequestManager::displayList(const vector<BloodRequest> &list) const {
    if (list.empty()) {
        cout << "No blood requests found.\n";
        return;
    }
    cout << left
         << setw(8) << "ID" << setw(18) << "Patient" << setw(6) << "Group"
         << setw(7) << "Units" << setw(18) << "Hospital" << setw(10) << "Priority"
         << setw(12) << "Date" << "Status\n";
    Utils::printLine();
    for (const auto &r : list) r.display();
}

int RequestManager::countByStatus(const string &status) const {
    int count = 0;
    for (const auto &r : requests) {
        if (Utils::toLower(r.status) == Utils::toLower(status)) count++;
    }
    return count;
}

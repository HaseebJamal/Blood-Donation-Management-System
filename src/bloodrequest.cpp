#include "../include/bloodrequest.h"
#include "../include/utils.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

BloodRequest::BloodRequest() : unitsRequired(0) {}

BloodRequest::BloodRequest(string id, string patient, string bg, int units,
                           string hospital, string contact, string date,
                           string priority, string status)
    : requestId(id), patientName(patient), bloodGroup(bg), unitsRequired(units),
      hospitalName(hospital), contactNumber(contact), requestDate(date),
      priority(priority), status(status) {}

string BloodRequest::serialize() const {
    ostringstream oss;
    oss << requestId << "|" << patientName << "|" << bloodGroup << "|"
        << unitsRequired << "|" << hospitalName << "|" << contactNumber << "|"
        << requestDate << "|" << priority << "|" << status;
    return oss.str();
}

BloodRequest BloodRequest::deserialize(const string &line) {
    vector<string> f = Utils::split(line, '|');
    BloodRequest r;
    if (f.size() >= 9) {
        r.requestId = f[0];
        r.patientName = f[1];
        r.bloodGroup = f[2];
        r.unitsRequired = atoi(f[3].c_str());
        r.hospitalName = f[4];
        r.contactNumber = f[5];
        r.requestDate = f[6];
        r.priority = f[7];
        r.status = f[8];
    }
    return r;
}

void BloodRequest::display() const {
    cout << left
         << setw(8) << requestId
         << setw(18) << patientName
         << setw(6) << bloodGroup
         << setw(7) << unitsRequired
         << setw(18) << hospitalName
         << setw(10) << priority
         << setw(12) << requestDate
         << status
         << "\n";
}

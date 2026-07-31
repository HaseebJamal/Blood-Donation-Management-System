#ifndef BLOODREQUEST_H
#define BLOODREQUEST_H

#include <string>
using namespace std;

class BloodRequest {
public:
    string requestId;
    string patientName;
    string bloodGroup;
    int unitsRequired;
    string hospitalName;
    string contactNumber;
    string requestDate;
    string priority;   // Normal, Urgent, Critical
    string status;     // Pending, Approved, Rejected, Fulfilled

    BloodRequest();
    BloodRequest(string id, string patient, string bg, int units,
                 string hospital, string contact, string date,
                 string priority, string status);

    string serialize() const;
    static BloodRequest deserialize(const string &line);
    void display() const;
};

#endif

/*
 * ============================================================
 *  Blood Donation Management System
 *  A console-based, file-persisted, multi-user C++ application
 * ============================================================
 *  Modules:
 *    - Authentication (multi-user, role based: Admin / Staff)
 *    - Donor management (full CRUD + donation recording)
 *    - Blood request management (full CRUD + fulfillment)
 *    - Blood inventory tracking (8 standard blood groups)
 *    - User management (Admin only)
 *    - Reports & statistics
 *
 *  Data is persisted as delimited text files under ./data/
 * ============================================================
 */

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <sys/stat.h>

#include "../include/utils.h"
#include "../include/user.h"
#include "../include/donor.h"
#include "../include/bloodrequest.h"
#include "../include/usermanager.h"
#include "../include/donormanager.h"
#include "../include/requestmanager.h"
#include "../include/inventorymanager.h"
#include <direct.h>
using namespace std;

// ---------------------------------------------------------------------
// Small input helpers (kept in main.cpp since they are UI concerns only)
// ---------------------------------------------------------------------
static void checkStreamOrExit() {
    if (!cin) {
        cout << "\nInput stream closed. Exiting Blood Donation Management System.\n";
        exit(0);
    }
}

static string promptString(const string &label, bool allowEmpty = false) {
    string val;
    while (true) {
        cout << label;
        getline(cin, val);
        checkStreamOrExit();
        val = Utils::trim(val);
        if (!val.empty() || allowEmpty) return val;
        cout << "  This field cannot be empty. Please try again.\n";
    }
}

static int promptInt(const string &label, int minVal, int maxVal) {
    string raw;
    while (true) {
        cout << label;
        getline(cin, raw);
        checkStreamOrExit();
        raw = Utils::trim(raw);
        if (Utils::isNumeric(raw)) {
            int val = atoi(raw.c_str());
            if (val >= minVal && val <= maxVal) return val;
        }
        cout << "  Please enter a number between " << minVal << " and " << maxVal << ".\n";
    }
}

static string promptBloodGroup(const string &label) {
    string bg;
    while (true) {
        cout << label << " (A+, A-, B+, B-, AB+, AB-, O+, O-): ";
        getline(cin, bg);
        bg = Utils::toUpper(Utils::trim(bg));
        if (Utils::isValidBloodGroup(bg)) return bg;
        cout << "  Invalid blood group. Please try again.\n";
    }
}

static bool confirm(const string &label) {
    cout << label << " (y/n): ";
    string ans;
    getline(cin, ans);
    checkStreamOrExit();
    ans = Utils::toLower(Utils::trim(ans));
    return ans == "y" || ans == "yes";
}

static void ensureDataDir() {
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif
}

// ---------------------------------------------------------------------
// Donor screens
// ---------------------------------------------------------------------
static void screenAddDonor(DonorManager &dm) {
    Utils::printHeader("ADD NEW DONOR");
    string name = promptString("Full Name: ");
    int age = promptInt("Age (18-65): ", 18, 65);
    cout << "Gender (M/F/O): ";
    string gender; getline(cin, gender); gender = Utils::toUpper(Utils::trim(gender));
    string bg = promptBloodGroup("Blood Group");
    string phone = promptString("Phone Number: ");
    string email = promptString("Email (optional): ", true);
    string address = promptString("Address: ");

    string id = dm.addDonor(name, age, gender, bg, phone, email, address);
    cout << "\nDonor registered successfully. Donor ID: " << id << "\n";
    Utils::pause();
}

static void screenViewAllDonors(DonorManager &dm) {
    Utils::printHeader("ALL DONORS");
    dm.displayAll();
    cout << "\nTotal donors: " << dm.countDonors() << "\n";
    Utils::pause();
}

static void screenSearchDonor(DonorManager &dm) {
    Utils::printHeader("SEARCH DONORS");
    cout << "Search by: 1) Donor ID  2) Name  3) Blood Group\n";
    int choice = promptInt("Choice: ", 1, 3);
    if (choice == 1) {
        string id = promptString("Enter Donor ID: ");
        Donor *d = dm.findById(id);
        if (d) {
            vector<Donor> one{*d};
            dm.displayList(one);
        } else {
            cout << "No donor found with ID " << id << "\n";
        }
    } else if (choice == 2) {
        string name = promptString("Enter name (partial ok): ");
        dm.displayList(dm.searchByName(name));
    } else {
        string bg = promptBloodGroup("Blood Group");
        dm.displayList(dm.filterByBloodGroup(bg));
    }
    Utils::pause();
}

static void screenUpdateDonor(DonorManager &dm) {
    Utils::printHeader("UPDATE DONOR");
    string id = promptString("Enter Donor ID to update: ");
    Donor *d = dm.findById(id);
    if (!d) {
        cout << "No donor found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    cout << "Leave a field blank to keep its current value.\n\n";

    cout << "Current Name: " << d->name << "\nNew Name: ";
    string val; getline(cin, val); val = Utils::trim(val);
    if (!val.empty()) d->name = val;

    cout << "Current Phone: " << d->phone << "\nNew Phone: ";
    getline(cin, val); val = Utils::trim(val);
    if (!val.empty()) d->phone = val;

    cout << "Current Email: " << d->email << "\nNew Email: ";
    getline(cin, val); val = Utils::trim(val);
    if (!val.empty()) d->email = val;

    cout << "Current Address: " << d->address << "\nNew Address: ";
    getline(cin, val); val = Utils::trim(val);
    if (!val.empty()) d->address = val;

    cout << "Update Active Status? Currently: " << (d->isActive ? "Active" : "Inactive") << "\n";
    if (confirm("Toggle status")) d->isActive = !d->isActive;

    dm.updateDonor(*d);
    cout << "\nDonor updated successfully.\n";
    Utils::pause();
}

static void screenDeleteDonor(DonorManager &dm) {
    Utils::printHeader("DELETE DONOR");
    string id = promptString("Enter Donor ID to delete: ");
    Donor *d = dm.findById(id);
    if (!d) {
        cout << "No donor found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    vector<Donor> one{*d};
    dm.displayList(one);
    if (confirm("Are you sure you want to delete this donor")) {
        dm.deleteDonor(id);
        cout << "Donor deleted.\n";
    } else {
        cout << "Cancelled.\n";
    }
    Utils::pause();
}

static void screenRecordDonation(DonorManager &dm, InventoryManager &inv) {
    Utils::printHeader("RECORD A DONATION");
    string id = promptString("Enter Donor ID: ");
    Donor *d = dm.findById(id);
    if (!d) {
        cout << "No donor found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    if (!d->isActive) {
        cout << "This donor is marked inactive. Reactivate before recording a donation.\n";
        Utils::pause();
        return;
    }
    if (!d->isEligibleToDonate()) {
        int days = Utils::daysBetween(d->lastDonationDate, Utils::getCurrentDate());
        cout << "Donor is not yet eligible (must wait 56 days between donations).\n";
        cout << "Days since last donation: " << days << "\n";
        Utils::pause();
        return;
    }
    int units = promptInt("Units donated (usually 1): ", 1, 2);
    if (dm.recordDonation(id, inv, units)) {
        cout << "\nDonation recorded. Inventory updated: +" << units
             << " unit(s) of " << d->bloodGroup << "\n";
    } else {
        cout << "Failed to record donation.\n";
    }
    Utils::pause();
}

static void menuDonors(DonorManager &dm, InventoryManager &inv) {
    while (true) {
        Utils::clearScreen();
        Utils::printHeader("DONOR MANAGEMENT");
        cout << "1. Add Donor\n"
             << "2. View All Donors\n"
             << "3. Search / Filter Donors\n"
             << "4. Update Donor\n"
             << "5. Delete Donor\n"
             << "6. Record a Donation\n"
             << "0. Back\n";
        int c = promptInt("Choice: ", 0, 6);
        Utils::clearScreen();
        switch (c) {
            case 1: screenAddDonor(dm); break;
            case 2: screenViewAllDonors(dm); break;
            case 3: screenSearchDonor(dm); break;
            case 4: screenUpdateDonor(dm); break;
            case 5: screenDeleteDonor(dm); break;
            case 6: screenRecordDonation(dm, inv); break;
            case 0: return;
        }
    }
}

// ---------------------------------------------------------------------
// Blood Request screens
// ---------------------------------------------------------------------
static void screenAddRequest(RequestManager &rm) {
    Utils::printHeader("NEW BLOOD REQUEST");
    string patient = promptString("Patient Name: ");
    string bg = promptBloodGroup("Blood Group Needed");
    int units = promptInt("Units Required: ", 1, 20);
    string hospital = promptString("Hospital Name: ");
    string contact = promptString("Contact Number: ");
    cout << "Priority: 1) Normal  2) Urgent  3) Critical\n";
    int p = promptInt("Choice: ", 1, 3);
    string priority = (p == 1 ? "Normal" : (p == 2 ? "Urgent" : "Critical"));

    string id = rm.addRequest(patient, bg, units, hospital, contact, priority);
    cout << "\nRequest submitted. Request ID: " << id << " (Status: Pending)\n";
    Utils::pause();
}

static void screenViewAllRequests(RequestManager &rm) {
    Utils::printHeader("ALL BLOOD REQUESTS");
    rm.displayAll();
    Utils::pause();
}

static void screenFilterRequests(RequestManager &rm) {
    Utils::printHeader("SEARCH / FILTER REQUESTS");
    cout << "Filter by: 1) Status  2) Blood Group\n";
    int c = promptInt("Choice: ", 1, 2);
    if (c == 1) {
        cout << "1) Pending  2) Approved  3) Rejected  4) Fulfilled\n";
        int s = promptInt("Choice: ", 1, 4);
        string status = (s == 1 ? "Pending" : s == 2 ? "Approved" : s == 3 ? "Rejected" : "Fulfilled");
        rm.displayList(rm.filterByStatus(status));
    } else {
        string bg = promptBloodGroup("Blood Group");
        rm.displayList(rm.filterByBloodGroup(bg));
    }
    Utils::pause();
}

static void screenUpdateRequestStatus(RequestManager &rm) {
    Utils::printHeader("UPDATE REQUEST STATUS");
    string id = promptString("Enter Request ID: ");
    BloodRequest *r = rm.findById(id);
    if (!r) {
        cout << "No request found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    vector<BloodRequest> one{*r};
    rm.displayList(one);
    cout << "\nSet status to: 1) Pending  2) Approved  3) Rejected\n"
         << "(Use 'Fulfill Request' from the menu to mark Fulfilled and deduct stock)\n";
    int s = promptInt("Choice: ", 1, 3);
    r->status = (s == 1 ? "Pending" : s == 2 ? "Approved" : "Rejected");
    rm.updateRequest(*r);
    cout << "\nRequest status updated to " << r->status << "\n";
    Utils::pause();
}

static void screenDeleteRequest(RequestManager &rm) {
    Utils::printHeader("DELETE REQUEST");
    string id = promptString("Enter Request ID to delete: ");
    if (!rm.findById(id)) {
        cout << "No request found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    if (confirm("Are you sure you want to delete this request")) {
        rm.deleteRequest(id);
        cout << "Request deleted.\n";
    } else {
        cout << "Cancelled.\n";
    }
    Utils::pause();
}

static void screenFulfillRequest(RequestManager &rm, InventoryManager &inv) {
    Utils::printHeader("FULFILL REQUEST");
    string id = promptString("Enter Request ID: ");
    BloodRequest *r = rm.findById(id);
    if (!r) {
        cout << "No request found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    cout << "Patient: " << r->patientName << "  Group: " << r->bloodGroup
         << "  Units needed: " << r->unitsRequired << "\n";
    cout << "Available in stock: " << inv.getUnits(r->bloodGroup) << "\n";
    if (r->status == "Fulfilled") {
        cout << "This request is already fulfilled.\n";
    } else if (r->status == "Rejected") {
        cout << "This request was rejected and cannot be fulfilled.\n";
    } else if (confirm("Deduct stock and mark as Fulfilled")) {
        if (rm.fulfillRequest(id, inv)) {
            cout << "Request fulfilled. Inventory updated.\n";
        } else {
            cout << "Insufficient stock to fulfill this request.\n";
        }
    }
    Utils::pause();
}

static void menuRequests(RequestManager &rm, InventoryManager &inv) {
    while (true) {
        Utils::clearScreen();
        Utils::printHeader("BLOOD REQUEST MANAGEMENT");
        cout << "1. New Blood Request\n"
             << "2. View All Requests\n"
             << "3. Search / Filter Requests\n"
             << "4. Update Request Status\n"
             << "5. Delete Request\n"
             << "6. Fulfill Request (deduct stock)\n"
             << "0. Back\n";
        int c = promptInt("Choice: ", 0, 6);
        Utils::clearScreen();
        switch (c) {
            case 1: screenAddRequest(rm); break;
            case 2: screenViewAllRequests(rm); break;
            case 3: screenFilterRequests(rm); break;
            case 4: screenUpdateRequestStatus(rm); break;
            case 5: screenDeleteRequest(rm); break;
            case 6: screenFulfillRequest(rm, inv); break;
            case 0: return;
        }
    }
}

// ---------------------------------------------------------------------
// Inventory screens
// ---------------------------------------------------------------------
static void menuInventory(InventoryManager &inv, bool canEdit) {
    while (true) {
        Utils::clearScreen();
        Utils::printHeader("BLOOD INVENTORY");
        inv.displayInventory();
        cout << "\n1. Refresh\n";
        if (canEdit) cout << "2. Manually Add Units (e.g. external stock transfer)\n";
        cout << "0. Back\n";
        int c = promptInt("Choice: ", 0, canEdit ? 2 : 1);
        if (c == 0) return;
        if (c == 2 && canEdit) {
            string bg = promptBloodGroup("Blood Group");
            int units = promptInt("Units to add: ", 1, 500);
            inv.addUnits(bg, units);
            cout << "Inventory updated.\n";
            Utils::pause();
        }
    }
}

// ---------------------------------------------------------------------
// User management screens (Admin only)
// ---------------------------------------------------------------------
static void screenAddUser(UserManager &um) {
    Utils::printHeader("ADD NEW USER");
    string username = promptString("Username: ");
    if (um.usernameExists(username)) {
        cout << "That username is already taken.\n";
        Utils::pause();
        return;
    }
    string fullName = promptString("Full Name: ");
    cout << "Role: 1) Admin  2) Staff\n";
    int r = promptInt("Choice: ", 1, 2);
    string role = (r == 1 ? "Admin" : "Staff");
    cout << "Password: ";
    string password = Utils::readMaskedPassword();
    if (password.empty()) {
        cout << "Password cannot be empty. Aborted.\n";
        Utils::pause();
        return;
    }
    if (um.addUser(username, password, role, fullName)) {
        cout << "\nUser created successfully.\n";
    } else {
        cout << "Failed to create user.\n";
    }
    Utils::pause();
}

static void screenUpdateUser(UserManager &um) {
    Utils::printHeader("UPDATE USER");
    string id = promptString("Enter User ID: ");
    User *u = um.findById(id);
    if (!u) {
        cout << "No user found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    u->display();
    cout << "\nCurrent Full Name: " << u->fullName << "\nNew Full Name (blank to keep): ";
    string val; getline(cin, val); val = Utils::trim(val);
    if (!val.empty()) u->fullName = val;

    cout << "Change role? Currently: " << u->role << "\n";
    if (confirm("Change role")) {
        cout << "Role: 1) Admin  2) Staff\n";
        int r = promptInt("Choice: ", 1, 2);
        u->role = (r == 1 ? "Admin" : "Staff");
    }

    cout << "Currently: " << (u->isActive ? "Active" : "Disabled") << "\n";
    if (confirm("Toggle enabled/disabled status")) u->isActive = !u->isActive;

    if (confirm("Reset password")) {
        cout << "New Password: ";
        string password = Utils::readMaskedPassword();
        if (!password.empty()) um.changePassword(u->userId, password);
    }

    um.updateUser(*u);
    cout << "\nUser updated successfully.\n";
    Utils::pause();
}

static void screenDeleteUser(UserManager &um, const string &currentUserId) {
    Utils::printHeader("DELETE USER");
    string id = promptString("Enter User ID to delete: ");
    if (id == currentUserId) {
        cout << "You cannot delete the account you are currently logged in with.\n";
        Utils::pause();
        return;
    }
    User *u = um.findById(id);
    if (!u) {
        cout << "No user found with ID " << id << "\n";
        Utils::pause();
        return;
    }
    u->display();
    if (confirm("Are you sure you want to delete this user")) {
        um.deleteUser(id);
        cout << "User deleted.\n";
    } else {
        cout << "Cancelled.\n";
    }
    Utils::pause();
}

static void menuUsers(UserManager &um, const string &currentUserId) {
    while (true) {
        Utils::clearScreen();
        Utils::printHeader("USER MANAGEMENT (ADMIN)");
        cout << "1. Add User\n"
             << "2. View All Users\n"
             << "3. Update User\n"
             << "4. Delete User\n"
             << "0. Back\n";
        int c = promptInt("Choice: ", 0, 4);
        Utils::clearScreen();
        switch (c) {
            case 1: screenAddUser(um); break;
            case 2:
                Utils::printHeader("ALL USERS");
                um.displayAllUsers();
                Utils::pause();
                break;
            case 3: screenUpdateUser(um); break;
            case 4: screenDeleteUser(um, currentUserId); break;
            case 0: return;
        }
    }
}

// ---------------------------------------------------------------------
// Reports
// ---------------------------------------------------------------------
static void screenReports(DonorManager &dm, RequestManager &rm, InventoryManager &inv) {
    Utils::printHeader("REPORTS & STATISTICS");
    cout << "Total Registered Donors : " << dm.countDonors() << "\n";
    cout << "Pending Requests        : " << rm.countByStatus("Pending") << "\n";
    cout << "Approved Requests       : " << rm.countByStatus("Approved") << "\n";
    cout << "Fulfilled Requests      : " << rm.countByStatus("Fulfilled") << "\n";
    cout << "Rejected Requests       : " << rm.countByStatus("Rejected") << "\n";

    cout << "\nDonors by Blood Group:\n";
    Utils::printLine();
    static const vector<string> groups = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
    for (const auto &g : groups) {
        cout << left << setw(6) << g << ": " << dm.countByBloodGroup(g) << " donor(s)\n";
    }

    cout << "\nCurrent Inventory:\n";
    Utils::printLine();
    inv.displayInventory();

    auto low = inv.lowStockGroups(5);
    if (!low.empty()) {
        cout << "\n*** LOW STOCK ALERT for: ";
        for (size_t i = 0; i < low.size(); ++i) {
            cout << low[i] << (i + 1 < low.size() ? ", " : "");
        }
        cout << " ***\n";
    }
    Utils::pause();
}

// ---------------------------------------------------------------------
// Authentication screens
// ---------------------------------------------------------------------
static bool screenLogin(UserManager &um, User &loggedInUser) {
    Utils::printHeader("BLOOD DONATION MANAGEMENT SYSTEM - LOGIN");
    for (int attempt = 1; attempt <= 3; ++attempt) {
        string username = promptString("Username: ");
        cout << "Password: ";
        string password = Utils::readMaskedPassword();
        if (um.authenticate(username, password, loggedInUser)) {
            cout << "\nLogin successful. Welcome, " << loggedInUser.fullName
                 << " (" << loggedInUser.role << ")\n";
            Utils::pause();
            return true;
        }
        cout << "Invalid credentials or disabled account. Attempts remaining: "
             << (3 - attempt) << "\n\n";
    }
    cout << "Too many failed attempts.\n";
    Utils::pause();
    return false;
}

static void screenChangeOwnPassword(UserManager &um, User &current) {
    Utils::printHeader("CHANGE PASSWORD");
    cout << "Current Password: ";
    string cur = Utils::readMaskedPassword();
    if (Utils::simpleHash(cur) != current.passwordHash) {
        cout << "Incorrect current password.\n";
        Utils::pause();
        return;
    }
    cout << "New Password: ";
    string np1 = Utils::readMaskedPassword();
    cout << "Confirm New Password: ";
    string np2 = Utils::readMaskedPassword();
    if (np1.empty() || np1 != np2) {
        cout << "Passwords did not match or were empty. Aborted.\n";
        Utils::pause();
        return;
    }
    um.changePassword(current.userId, np1);
    current.passwordHash = Utils::simpleHash(np1);
    cout << "Password changed successfully.\n";
    Utils::pause();
}

// ---------------------------------------------------------------------
// Dashboards
// ---------------------------------------------------------------------
static void adminDashboard(User &current, UserManager &um, DonorManager &dm,
                           RequestManager &rm, InventoryManager &inv) {
    while (true) {
        Utils::clearScreen();
        Utils::printHeader("ADMIN DASHBOARD - " + current.fullName);
        cout << "1. Donor Management\n"
             << "2. Blood Request Management\n"
             << "3. Blood Inventory\n"
             << "4. User Management\n"
             << "5. Reports & Statistics\n"
             << "6. Change My Password\n"
             << "0. Logout\n";
        int c = promptInt("Choice: ", 0, 6);
        Utils::clearScreen();
        switch (c) {
            case 1: menuDonors(dm, inv); break;
            case 2: menuRequests(rm, inv); break;
            case 3: menuInventory(inv, true); break;
            case 4: menuUsers(um, current.userId); break;
            case 5: screenReports(dm, rm, inv); break;
            case 6: screenChangeOwnPassword(um, current); break;
            case 0: return;
        }
    }
}

static void staffDashboard(User &current, UserManager &um, DonorManager &dm,
                           RequestManager &rm, InventoryManager &inv) {
    while (true) {
        Utils::clearScreen();
        Utils::printHeader("STAFF DASHBOARD - " + current.fullName);
        cout << "1. Donor Management\n"
             << "2. Blood Request Management\n"
             << "3. View Blood Inventory\n"
             << "4. Reports & Statistics\n"
             << "5. Change My Password\n"
             << "0. Logout\n";
        int c = promptInt("Choice: ", 0, 5);
        Utils::clearScreen();
        switch (c) {
            case 1: menuDonors(dm, inv); break;
            case 2: menuRequests(rm, inv); break;
            case 3: menuInventory(inv, false); break;
            case 4: screenReports(dm, rm, inv); break;
            case 5: screenChangeOwnPassword(um, current); break;
            case 0: return;
        }
    }
}

// ---------------------------------------------------------------------
// main
// ---------------------------------------------------------------------
int main() {
    ensureDataDir();

    UserManager um("data/users.txt");
    DonorManager dm("data/donors.txt");
    RequestManager rm("data/requests.txt");
    InventoryManager inv("data/inventory.txt");

    um.initializeDefaultAdmin();

    while (true) {
        Utils::clearScreen();
        Utils::printHeader("BLOOD DONATION MANAGEMENT SYSTEM");
        cout << "1. Login\n"
             << "0. Exit\n";
        int c = promptInt("Choice: ", 0, 1);
        if (c == 0) {
            cout << "\nThank you for using the Blood Donation Management System.\n";
            break;
        }
        Utils::clearScreen();
        User current;
        if (!screenLogin(um, current)) continue;

        if (current.role == "Admin") {
            adminDashboard(current, um, dm, rm, inv);
        } else {
            staffDashboard(current, um, dm, rm, inv);
        }
    }

    return 0;
}

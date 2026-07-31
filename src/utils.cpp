#include "../include/utils.h"

#include <iostream>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <limits>
#include <cctype>
#include <cstdio>

#ifdef _WIN32
    #include <conio.h>
    #include <io.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

using namespace std;

namespace Utils {

string getCurrentDate() {
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);

    ostringstream oss;
    oss << (1900 + ltm->tm_year) << "-"
        << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "-"
        << setw(2) << setfill('0') << ltm->tm_mday;

    return oss.str();
}

string getCurrentDateTime() {
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);

    ostringstream oss;
    oss << (1900 + ltm->tm_year) << "-"
        << setw(2) << setfill('0') << (1 + ltm->tm_mon) << "-"
        << setw(2) << setfill('0') << ltm->tm_mday << " "
        << setw(2) << setfill('0') << ltm->tm_hour << ":"
        << setw(2) << setfill('0') << ltm->tm_min;

    return oss.str();
}

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\n\r");

    if (start == string::npos) {
        return "";
    }

    size_t end = s.find_last_not_of(" \t\n\r");

    return s.substr(start, end - start + 1);
}

vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    stringstream ss(s);
    string item;

    while (getline(ss, item, delimiter)) {
        tokens.push_back(item);
    }

    // Preserve trailing empty fields.
    // Example: "a|b|" becomes ["a", "b", ""]
    if (!s.empty() && s.back() == delimiter) {
        tokens.push_back("");
    }

    return tokens;
}

string toUpper(const string& s) {
    string result = s;

    transform(
        result.begin(),
        result.end(),
        result.begin(),
        [](unsigned char c) {
            return static_cast<char>(toupper(c));
        }
    );

    return result;
}

string toLower(const string& s) {
    string result = s;

    transform(
        result.begin(),
        result.end(),
        result.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        }
    );

    return result;
}

// This is a simple non-cryptographic hash.
// It is suitable only for this demo project.
// Do not use it for production password security.
string simpleHash(const string& input) {
    unsigned long hash = 5381;

    for (char c : input) {
        hash = ((hash << 5) + hash)
             + static_cast<unsigned char>(c);
    }

    ostringstream oss;
    oss << hex << hash;

    return oss.str();
}

bool isNumeric(const string& s) {
    if (s.empty()) {
        return false;
    }

    for (char c : s) {
        if (!isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    return true;
}

bool isValidBloodGroup(const string& bg) {
    static const vector<string> validBloodGroups = {
        "A+",
        "A-",
        "B+",
        "B-",
        "AB+",
        "AB-",
        "O+",
        "O-"
    };

    string upperBloodGroup = toUpper(trim(bg));

    return find(
        validBloodGroups.begin(),
        validBloodGroups.end(),
        upperBloodGroup
    ) != validBloodGroups.end();
}

int daysBetween(const string& date1, const string& date2) {
    tm firstDate = {};
    tm secondDate = {};

    int firstYear;
    int firstMonth;
    int firstDay;

    int secondYear;
    int secondMonth;
    int secondDay;

    if (
        sscanf(
            date1.c_str(),
            "%d-%d-%d",
            &firstYear,
            &firstMonth,
            &firstDay
        ) != 3
    ) {
        return 0;
    }

    if (
        sscanf(
            date2.c_str(),
            "%d-%d-%d",
            &secondYear,
            &secondMonth,
            &secondDay
        ) != 3
    ) {
        return 0;
    }

    firstDate.tm_year = firstYear - 1900;
    firstDate.tm_mon = firstMonth - 1;
    firstDate.tm_mday = firstDay;
    firstDate.tm_hour = 12;

    secondDate.tm_year = secondYear - 1900;
    secondDate.tm_mon = secondMonth - 1;
    secondDate.tm_mday = secondDay;
    secondDate.tm_hour = 12;

    time_t firstTime = mktime(&firstDate);
    time_t secondTime = mktime(&secondDate);

    if (firstTime == static_cast<time_t>(-1) ||
        secondTime == static_cast<time_t>(-1)) {
        return 0;
    }

    double seconds = difftime(secondTime, firstTime);

    return static_cast<int>(
        seconds / (60 * 60 * 24)
    );
}

void pause() {
    cout << "\nPress Enter to continue...";

    string dummy;
    getline(cin, dummy);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine(char c, int len) {
    cout << string(len, c) << "\n";
}

void printHeader(const string& title) {
    printLine('=');

    int pad = (66 - static_cast<int>(title.size())) / 2;

    if (pad < 0) {
        pad = 0;
    }

    cout << string(pad, ' ') << title << "\n";

    printLine('=');
}

string readMaskedPassword() {
    string password;

#ifdef _WIN32

    // MinGW GCC 6.3 supports fileno(stdin) instead of _fileno(stdin).
    if (!_isatty(fileno(stdin))) {
        getline(cin, password);
        return trim(password);
    }

    char ch;

    while (true) {
        ch = static_cast<char>(_getch());

        // Enter key
        if (ch == '\r' || ch == '\n') {
            break;
        }

        // Backspace key
        if (ch == '\b') {
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }

            continue;
        }

        // Ignore special keys such as arrow keys.
        if (ch == 0 || ch == static_cast<char>(224)) {
            _getch();
            continue;
        }

        password.push_back(ch);
        cout << '*';
    }

    cout << endl;

#else

    if (!isatty(STDIN_FILENO)) {
        getline(cin, password);
        return trim(password);
    }

    termios oldSettings;
    termios newSettings;

    tcgetattr(STDIN_FILENO, &oldSettings);

    newSettings = oldSettings;
    newSettings.c_lflag &= ~ECHO;

    tcsetattr(
        STDIN_FILENO,
        TCSANOW,
        &newSettings
    );

    getline(cin, password);

    tcsetattr(
        STDIN_FILENO,
        TCSANOW,
        &oldSettings
    );

    cout << endl;

#endif

    return trim(password);
}

string generateId(
    const string& prefix,
    int number,
    int width
) {
    ostringstream oss;

    oss << prefix
        << setw(width)
        << setfill('0')
        << number;

    return oss.str();
}

} // namespace Utils
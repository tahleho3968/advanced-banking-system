#include "../include/banking.h"

const string DATA_FILE = "data/accounts.dat";
const string ADMIN_CRED_FILE = "data/admin.dat";
const double SAVINGS_RATE = 0.035;
const double PREMIUM_RATE = 0.045;
const double MIN_BALANCE = 50.0;
const double OVERDRAFT_LIMIT = 500.0;
const int MAX_TX_HISTORY = 20;

string currentTimestamp() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

string formatCurrency(double amount) {
    stringstream ss;
    ss << "$" << fixed << setprecision(2) << amount;
    return ss.str();
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool readInt(int& val) {
    if (!(cin >> val)) { clearInput(); return false; }
    return true;
}

bool readDouble(double& val) {
    if (!(cin >> val)) { clearInput(); return false; }
    return true;
}

void clearScreen() {
    cout << "\033[2J\033[1;1H";
}

bool validateEmail(const string& email) {
    regex pattern(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    return regex_match(email, pattern);
}

bool validatePhone(const string& phone) {
    regex pattern(R"(^\+?[0-9]{10,15}$)");
    return regex_match(phone, pattern);
}

string accountTypeName(AccountType t) {
    switch (t) {
        case CHECKING: return "Checking";
        case SAVINGS: return "Savings";
        case FIXED_DEPOSIT: return "Fixed Deposit";
        case BUSINESS: return "Business";
        case PREMIUM: return "Premium";
        case STUDENT: return "Student";
        default: return "Unknown";
    }
}

void toLower(string& s) {
    for (char& c : s) c = tolower(c);
}

#include "../include/banking.h"
#include <fstream>

string ADMIN_USERNAME = "admin";
string ADMIN_PASSWORD = "1234";

void loadAdminCredentials() {
    ifstream f(ADMIN_CRED_FILE);
    if (f.is_open()) {
        getline(f, ADMIN_USERNAME);
        getline(f, ADMIN_PASSWORD);
        f.close();
    } else {
        ofstream of(ADMIN_CRED_FILE);
        of << ADMIN_USERNAME << "\n" << ADMIN_PASSWORD;
        of.close();
    }
}

void saveAdminCredentials() {
    ofstream f(ADMIN_CRED_FILE);
    f << ADMIN_USERNAME << "\n" << ADMIN_PASSWORD;
    f.close();
}

bool authenticateAdmin() {
    loadAdminCredentials();
    string user, pass;
    cout << "Admin Username: ";
    cin >> user;
    clearInput();
    cout << "Admin Password: ";
    cin >> pass;
    clearInput();
    if (user == ADMIN_USERNAME && pass == ADMIN_PASSWORD) return true;
    cout << "Incorrect Admin credentials!\n";
    return false;
}

void changeAdminPassword() {
    if (!authenticateAdmin()) return;
    string oldPass, newPass, newPass2;
    cout << "Current Password: ";
    cin >> oldPass; clearInput();
    if (oldPass != ADMIN_PASSWORD) {
        cout << "Current password is incorrect.\n";
        return;
    }
    cout << "New Password: ";
    cin >> newPass; clearInput();
    if (newPass.length() < 4) {
        cout << "Password must be at least 4 characters.\n";
        return;
    }
    cout << "Confirm New Password: ";
    cin >> newPass2; clearInput();
    if (newPass != newPass2) {
        cout << "Passwords do not match.\n";
        return;
    }
    ADMIN_PASSWORD = newPass;
    saveAdminCredentials();
    cout << "Admin password changed successfully.\n";
}

void viewAllAccountsAdmin() {
    if (!authenticateAdmin()) return;
    cout << "\n=== ALL ACCOUNTS ===\n";
    cout << "ID\tName\t\tType\t\tBalance\n";
    cout << "----------------------------------------\n";
    for (const auto& p : accounts) {
        cout << p.second.id << "\t" << p.second.name << "\t\t"
             << accountTypeName(p.second.type) << "\t"
             << formatCurrency(p.second.balance) << "\n";
    }
}

void displayStatistics() {
    if (!authenticateAdmin()) return;
    
    int total = accounts.size();
    double totalBalance = 0;
    int typeCount[6] = {0};
    int loanCount = 0;
    double totalLoans = 0;
    
    for (const auto& p : accounts) {
        totalBalance += p.second.balance;
        typeCount[p.second.type - 1]++;
        if (p.second.loan.active) {
            loanCount++;
            totalLoans += p.second.loan.outstanding;
        }
    }
    
    cout << "\n=== SYSTEM STATISTICS ===\n";
    cout << "Total Accounts:   " << total << "\n";
    cout << "Total Balance:    " << formatCurrency(totalBalance) << "\n";
    cout << "Average Balance:  " << formatCurrency(total > 0 ? totalBalance / total : 0) << "\n\n";
    
    cout << "Account Type Breakdown:\n";
    cout << "  Checking:      " << typeCount[0] << "\n";
    cout << "  Savings:       " << typeCount[1] << "\n";
    cout << "  Fixed Deposit: " << typeCount[2] << "\n";
    cout << "  Business:      " << typeCount[3] << "\n";
    cout << "  Premium:       " << typeCount[4] << "\n";
    cout << "  Student:       " << typeCount[5] << "\n\n";
    
    cout << "Loan Statistics:\n";
    cout << "  Active Loans:  " << loanCount << "\n";
    cout << "  Total O/S:     " << formatCurrency(totalLoans) << "\n";
}

void generateAccountStatement() {
    cout << "\nAccount Number: ";
    int id;
    readInt(id);
    
    Account* acc = avlSearch(avlRoot, id);
    if (!acc) { cout << "Account not found!\n"; return; }
    if (!authenticateAccount(acc)) return;
    
    cout << "\n=== ACCOUNT STATEMENT ===\n";
    cout << "Account: " << acc->id << " | " << acc->name << "\n";
    cout << "Type: " << accountTypeName(acc->type) << "\n";
    cout << "Balance: " << formatCurrency(acc->balance) << "\n";
    
    if (acc->transactions.empty()) {
        cout << "No transactions.\n";
    } else {
        for (const auto& tx : acc->transactions) {
            cout << tx.timestamp << " | " << tx.description 
                 << " | " << (tx.amount >= 0 ? "+" : "") << formatCurrency(tx.amount) << "\n";
        }
    }
}

void generateTaxReport() {
    if (!authenticateAdmin()) return;
    
    cout << "\nEnter tax year: ";
    int year;
    readInt(year);
    
    double totalInterest = 0;
    int accountsWithInterest = 0;
    
    for (const auto& p : accounts) {
        for (const auto& tx : p.second.transactions) {
            if (tx.description.find("Interest") != string::npos) {
                string txYear = tx.timestamp.substr(0, 4);
                if (stoi(txYear) == year) {
                    totalInterest += tx.amount;
                    accountsWithInterest++;
                }
            }
        }
    }
    
    double taxPayable = max(0.0, totalInterest - 10000) * 0.10;
    
    cout << "\n=== TAX REPORT FOR " << year << " ===\n\n";
    cout << "Total Interest Earned:   " << formatCurrency(totalInterest) << "\n";
    cout << "Interest Exemption:      " << formatCurrency(10000) << "\n";
    cout << "Taxable Interest:        " << formatCurrency(max(0.0, totalInterest - 10000)) << "\n";
    cout << "Tax Payable (10%):       " << formatCurrency(taxPayable) << "\n";
    cout << "Accounts with Interest:  " << accountsWithInterest << "\n";
}

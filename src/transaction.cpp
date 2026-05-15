#include "../include/banking.h"

bool authenticateAccount(Account* acc) {
    string pin;
    cout << "Enter PIN for account " << acc->id << ": ";
    cin >> pin;
    clearInput();
    if (pin == acc->pin) return true;
    cout << "✗ Incorrect PIN!\n";
    return false;
}

bool deposit() {
    cout << "\nAccount Number: ";
    int id;
    if (!readInt(id)) return false;
    
    Account* acc = avlSearch(avlRoot, id);
    if (!acc) { cout << "✗ Account not found!\n"; return false; }
    if (!authenticateAccount(acc)) return false;
    
    double amount;
    cout << "Amount: $";
    readDouble(amount);
    if (amount <= 0) { cout << "✗ Invalid amount!\n"; return false; }
    
    acc->balance += amount;
    addTransaction(acc, DEPOSIT, "Deposit", amount);
    saveAccounts();
    
    cout << "✓ Deposited " << formatCurrency(amount) << "\n";
    cout << "  New balance: " << formatCurrency(acc->balance) << "\n";
    return true;
}

bool withdraw() {
    cout << "\nAccount Number: ";
    int id;
    if (!readInt(id)) return false;
    
    Account* acc = avlSearch(avlRoot, id);
    if (!acc) { cout << "✗ Account not found!\n"; return false; }
    if (!authenticateAccount(acc)) return false;
    
    double amount;
    cout << "Amount: $";
    readDouble(amount);
    if (amount <= 0) { cout << "✗ Invalid amount!\n"; return false; }
    
    if (acc->balance - amount < MIN_BALANCE) {
        cout << "✗ Insufficient funds! Minimum balance $" << MIN_BALANCE << "\n";
        return false;
    }
    
    acc->balance -= amount;
    addTransaction(acc, WITHDRAWAL, "Withdrawal", -amount);
    saveAccounts();
    
    cout << "✓ Withdrawn " << formatCurrency(amount) << "\n";
    cout << "  New balance: " << formatCurrency(acc->balance) << "\n";
    return true;
}

bool transfer() {
    cout << "\nYour Account Number: ";
    int fromId;
    if (!readInt(fromId)) return false;
    
    Account* from = avlSearch(avlRoot, fromId);
    if (!from) { cout << "✗ Account not found!\n"; return false; }
    if (!authenticateAccount(from)) return false;
    
    cout << "Destination Account: ";
    int toId;
    readInt(toId);
    Account* to = avlSearch(avlRoot, toId);
    if (!to) { cout << "✗ Destination account not found!\n"; return false; }
    
    double amount;
    cout << "Amount: $";
    readDouble(amount);
    if (amount <= 0) { cout << "✗ Invalid amount!\n"; return false; }
    
    if (from->balance - amount < MIN_BALANCE) {
        cout << "✗ Insufficient funds!\n";
        return false;
    }
    
    from->balance -= amount;
    to->balance += amount;
    addTransaction(from, TRANSFER_OUT, "Transfer to " + to_string(toId), -amount);
    addTransaction(to, TRANSFER_IN, "Transfer from " + to_string(fromId), amount);
    saveAccounts();
    
    cout << "✓ Transferred " << formatCurrency(amount) << " to account " << toId << "\n";
    return true;
}

void searchAccount() {
    cout << "\nSearch by:\n  1. Account Number\n  2. Name\nChoice: ";
    int choice;
    readInt(choice);
    
    if (choice == 1) {
        int id;
        cout << "Account Number: ";
        readInt(id);
        Account* acc = avlSearch(avlRoot, id);
        if (!acc) { cout << "✗ Account not found!\n"; return; }
        
        cout << "\n─────────────────────────────────────────\n";
        cout << "Account Number: " << acc->id << "\n";
        cout << "Name: " << acc->name << "\n";
        cout << "Email: " << acc->email << "\n";
        cout << "Phone: " << acc->phone << "\n";
        cout << "Type: " << accountTypeName(acc->type) << "\n";
        cout << "Balance: " << formatCurrency(acc->balance) << "\n";
        cout << "Created: " << acc->createdAt << "\n";
        cout << "─────────────────────────────────────────\n";
    } else if (choice == 2) {
        string name;
        cout << "Name: ";
        cin.ignore();
        getline(cin, name);
        auto results = trieSearch(name);
        if (results.empty()) { cout << "No accounts found.\n"; return; }
        
        cout << "\nID   | Name                | Type        | Balance\n";
        cout << "-----|---------------------|-------------|-------------\n";
        for (auto acc : results) {
            cout << acc->id << " | " << acc->name << " | " 
                 << accountTypeName(acc->type) << " | " << formatCurrency(acc->balance) << "\n";
        }
    }
}

void viewAllAccounts() {
    if (!authenticateAdmin()) return;
    
    cout << "\n╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║                     ALL ACCOUNTS                               ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════╝\n";
    
    vector<Account*> accList;
    for (auto& p : accounts) accList.push_back(&p.second);
    sort(accList.begin(), accList.end(), [](Account* a, Account* b) { return a->id < b->id; });
    
    cout << left << setw(10) << "ID" << setw(20) << "Name" << setw(15) << "Type" << "Balance\n";
    cout << string(55, '-') << "\n";
    for (auto acc : accList) {
        cout << setw(10) << acc->id << setw(20) << acc->name.substr(0, 18)
             << setw(15) << accountTypeName(acc->type) << formatCurrency(acc->balance) << "\n";
    }
}

void viewTransactionHistory() {
    cout << "\nAccount Number: ";
    int id;
    readInt(id);
    
    Account* acc = avlSearch(avlRoot, id);
    if (!acc) { cout << "✗ Account not found!\n"; return; }
    if (!authenticateAccount(acc)) return;
    
    cout << "\nTransaction History for Account " << id << "\n";
    cout << string(70, '=') << "\n";
    
    if (acc->transactions.empty()) {
        cout << "No transactions found.\n";
        return;
    }
    
    for (const auto& tx : acc->transactions) {
        cout << tx.timestamp << " | " << tx.description 
             << " | " << (tx.amount >= 0 ? "+" : "") << formatCurrency(tx.amount)
             << " | Balance: " << formatCurrency(tx.balanceAfter) << "\n";
    }
}

#include "../include/banking.h"

unordered_map<int, Account> accounts;
queue<pair<int, int>> pendingTransfers;
stack<pair<string, Account>> undoStack;
int nextAccountId = 1001;

void addTransaction(Account* acc, TxType type, const string& desc, double amount) {
    Transaction tx;
    tx.timestamp = currentTimestamp();
    tx.description = desc;
    tx.amount = amount;
    tx.balanceAfter = acc->balance;
    acc->transactions.push_front(tx);
    while (acc->transactions.size() > MAX_TX_HISTORY) acc->transactions.pop_back();
}

void saveAccounts() {
    ofstream file(DATA_FILE);
    if (!file) return;
    
    file << accounts.size() << "\n";
    for (const auto& pair : accounts) {
        const Account& acc = pair.second;
        file << acc.id << "|" << acc.name << "|" << acc.email << "|"
             << acc.phone << "|" << acc.pin << "|" << acc.balance << "|"
             << acc.type << "|" << acc.createdAt << "\n";
        file << acc.transactions.size() << "\n";
        for (const auto& tx : acc.transactions) {
            file << tx.timestamp << "|" << tx.description << "|"
                 << tx.amount << "|" << tx.balanceAfter << "\n";
        }
    }
    file.close();
}

void loadAccounts() {
    ifstream file(DATA_FILE);
    if (!file) return;
    
    int accountCount;
    file >> accountCount;
    file.ignore();
    
    for (int i = 0; i < accountCount; i++) {
        Account acc;
        string line;
        getline(file, line);
        stringstream ss(line);
        string token;
        
        getline(ss, token, '|'); acc.id = stoi(token);
        getline(ss, acc.name, '|');
        getline(ss, acc.email, '|');
        getline(ss, acc.phone, '|');
        getline(ss, acc.pin, '|');
        getline(ss, token, '|'); acc.balance = stod(token);
        getline(ss, token, '|'); acc.type = (AccountType)stoi(token);
        getline(ss, acc.createdAt, '|');
        
        int txCount;
        file >> txCount;
        file.ignore();
        for (int j = 0; j < txCount; j++) {
            Transaction tx;
            getline(file, line);
            stringstream tss(line);
            getline(tss, tx.timestamp, '|');
            getline(tss, tx.description, '|');
            getline(tss, token, '|'); tx.amount = stod(token);
            getline(tss, token, '|'); tx.balanceAfter = stod(token);
            acc.transactions.push_back(tx);
        }
        
        accounts[acc.id] = acc;
        avlRoot = avlInsert(avlRoot, acc.id, &accounts[acc.id]);
        trieInsert(acc.name, &accounts[acc.id]);
        
        if (acc.id >= nextAccountId) nextAccountId = acc.id + 1;
    }
    file.close();
}

bool createAccount() {
    clearScreen();
    cout << "\n╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║                    CREATE NEW ACCOUNT                          ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════╝\n\n";
    
    Account acc;
    acc.id = nextAccountId++;
    
    cout << "Full Name: ";
    cin.ignore();
    getline(cin, acc.name);
    
    while (true) {
        cout << "Email: ";
        getline(cin, acc.email);
        if (validateEmail(acc.email)) break;
        cout << "✗ Invalid email!\n";
    }
    
    while (true) {
        cout << "Phone: ";
        getline(cin, acc.phone);
        if (validatePhone(acc.phone)) break;
        cout << "✗ Invalid phone!\n";
    }
    
    while (true) {
        cout << "Set 4-digit PIN: ";
        getline(cin, acc.pin);
        if (acc.pin.length() == 4 && all_of(acc.pin.begin(), acc.pin.end(), ::isdigit)) break;
        cout << "✗ PIN must be 4 digits!\n";
    }
    
    cout << "\nAccount Type:\n";
    cout << "  1. Checking\n  2. Savings (3.5% interest)\n  3. Fixed Deposit\n";
    cout << "  4. Business\n  5. Premium\n  6. Student\nChoice: ";
    int typeChoice;
    readInt(typeChoice);
    acc.type = (AccountType)typeChoice;
    
    double deposit;
    cout << "\nInitial Deposit ($" << MIN_BALANCE << " min): $";
    readDouble(deposit);
    if (deposit < MIN_BALANCE) {
        cout << "✗ Minimum deposit is $" << MIN_BALANCE << "\n";
        return false;
    }
    
    acc.balance = deposit;
    acc.createdAt = currentTimestamp();
    
    accounts[acc.id] = acc;
    avlRoot = avlInsert(avlRoot, acc.id, &accounts[acc.id]);
    trieInsert(acc.name, &accounts[acc.id]);
    addTransaction(&accounts[acc.id], DEPOSIT, "Initial deposit", deposit);
    saveAccounts();
    
    cout << "\n✓ Account created! Number: " << acc.id << "\n";
    return true;
}

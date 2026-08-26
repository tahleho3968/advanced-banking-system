#ifndef BANKING_H
#define BANKING_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <deque>
#include <map>
#include <unordered_map>
#include <set>
#include <limits>
#include <iomanip>
#include <ctime>
#include <cmath>
#include <algorithm>
#include <functional>
#include <regex>

using namespace std;

// Constants
extern const string DATA_FILE;
extern const string ADMIN_PIN;
extern const string ADMIN_CRED_FILE;
extern const double SAVINGS_RATE;
extern const double PREMIUM_RATE;
extern const double MIN_BALANCE;
extern const double OVERDRAFT_LIMIT;
extern const int MAX_TX_HISTORY;

// Enums
enum AccountType { CHECKING = 1, SAVINGS = 2, FIXED_DEPOSIT = 3, BUSINESS = 4, PREMIUM = 5, STUDENT = 6 };
enum TxType { DEPOSIT = 1, WITHDRAWAL = 2, TRANSFER_IN = 3, TRANSFER_OUT = 4, INTEREST = 5 };
enum LoanType { PERSONAL_LOAN = 1, HOME_LOAN = 2, AUTO_LOAN = 3, EDUCATION_LOAN = 4, BUSINESS_LOAN = 5 };

// Structures
struct Transaction {
    string timestamp;
    string description;
    double amount;
    double balanceAfter;
};

struct Loan {
    double principal;
    double outstanding;
    string takenAt;
    bool active;
    Loan() : principal(0), outstanding(0), active(false) {}
};

struct Account {
    int id;
    string name;
    string email;
    string phone;
    string pin;
    double balance;
    AccountType type;
    string createdAt;
    deque<Transaction> transactions;
    Loan loan;
    
    Account() : id(0), balance(0), type(CHECKING) {}
};

// AVL Tree
struct AVLNode {
    int key;
    Account* account;
    AVLNode* left;
    AVLNode* right;
    int height;
    AVLNode(int k, Account* acc);
};

extern AVLNode* avlRoot;

// Trie
struct TrieNode {
    map<char, TrieNode*> children;
    vector<Account*> accounts;
    bool isEnd;
    TrieNode();
};

extern TrieNode* trieRoot;

// Global variables
extern unordered_map<int, Account> accounts;
extern queue<pair<int, int>> pendingTransfers;
extern stack<pair<string, Account>> undoStack;
extern int nextAccountId;

// Utility functions
string currentTimestamp();
string formatCurrency(double amount);
void clearInput();
bool readInt(int& val);
bool readDouble(double& val);
void clearScreen();
bool validateEmail(const string& email);
bool validatePhone(const string& phone);
string accountTypeName(AccountType t);
void toLower(string& s);

// AVL Tree functions
int getHeight(AVLNode* n);
int getBalance(AVLNode* n);
void updateHeight(AVLNode* n);
AVLNode* rotateRight(AVLNode* y);
AVLNode* rotateLeft(AVLNode* x);
AVLNode* balance(AVLNode* n);
AVLNode* avlInsert(AVLNode* n, int key, Account* acc);
Account* avlSearch(AVLNode* n, int key);
void avlDestroy(AVLNode* n);

// Trie functions
void trieInsert(const string& name, Account* acc);
void trieCollect(TrieNode* node, vector<Account*>& results);
vector<Account*> trieSearch(const string& prefix);
void trieDestroy(TrieNode* node);

// Authentication
bool authenticateAccount(Account* acc);
bool authenticateAdmin();
void changeAdminPassword();
void loadAdminCredentials();

// Account management
void addTransaction(Account* acc, TxType type, const string& desc, double amount);
void saveAccounts();
void loadAccounts();
bool createAccount();
bool deposit();
bool withdraw();
bool transfer();
void searchAccount();
void viewAllAccounts();
void viewTransactionHistory();

// Loan management
bool applyLoan();
bool repayLoan();
void viewLoanStatus();
double calculateEMI(double principal, double rate, int months);

// Interest
void applyInterest();
void calculateFDReturns();

// Reports
void displayStatistics();
void generateAccountStatement();
void generateTaxReport();

#endif


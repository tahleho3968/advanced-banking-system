# API Reference - Advanced Banking Management System

## Account Management API

### `createAccount()`
Creates a new bank account.

**Parameters:**
- Name (string)
- Email (validated)
- Phone (validated)
- Address (string)
- PAN number (validated)
- Aadhar number (validated)
- Nominee name
- Account type (1-6)
- PIN (4-digit)
- Initial deposit

**Returns:** Account number

### `findAccount(int id)`
Finds account by ID using AVL tree (O(log n)).

**Parameters:**
- id - Account number

**Returns:** Pointer to Account or nullptr

### `findAccountsByName(const string& name)`
Searches accounts by name prefix using Trie (O(m)).

**Parameters:**
- name - Full or partial name

**Returns:** Vector of matching accounts

## Transaction API

### `deposit(int accountId, double amount, const string& description)`
Deposits money into an account.

**Parameters:**
- accountId - Target account
- amount - Deposit amount
- description - Transaction description

**Returns:** bool success

### `withdraw(int accountId, double amount, const string& description)`
Withdraws money from an account.

**Parameters:**
- accountId - Source account
- amount - Withdrawal amount
- description - Transaction description

**Returns:** bool success

### `transfer(int fromId, int toId, double amount)`
Transfers money between accounts.

**Parameters:**
- fromId - Source account
- toId - Destination account
- amount - Transfer amount

**Returns:** bool success

## Loan API

### `applyLoan(int accountId, LoanType type, double amount, int termMonths)`
Applies for a loan.

**Parameters:**
- accountId - Account number
- type - Loan type (1-8)
- amount - Principal amount
- termMonths - Repayment term in months

**Returns:** bool success

### `repayLoan(int accountId, double amount)`
Makes a loan repayment.

**Parameters:**
- accountId - Account number
- amount - Repayment amount

**Returns:** bool success

### `calculateEMI(double principal, double annualRate, int months)`
Calculates EMI for a loan.

**Formula:** EMI = P × r × (1+r)^n / ((1+r)^n - 1)

**Parameters:**
- principal - Loan amount
- annualRate - Annual interest rate (%)
- months - Number of installments

**Returns:** Monthly EMI amount

## Interest API

### `applyInterest(InterestMethod method)`
Applies interest to savings and premium accounts.

**Methods:**
- SIMPLE_INTEREST (1)
- COMPOUND_INTEREST (2)
- DAILY_COMPOUND (3)

### `calculateCompoundInterest(double principal, double rate, int days)`
Calculates compound interest.

**Formula:** A = P(1 + r/365)^days

### `calculateFDReturns()`
Interactive FD return calculator.

## Reporting API

### `generateAccountStatement(int accountId, const string& fromDate, const string& toDate)`
Generates account statement for period.

### `generateTaxReport(int year)`
Generates tax report for given year.

### `displayStatistics()`
Displays system-wide statistics.

## Data Structures Performance

| Operation | AVL Tree | Trie | Hash Map | Heap |
|-----------|----------|------|----------|------|
| Insert | O(log n) | O(m) | O(1) avg | O(log n) |
| Search | O(log n) | O(m) | O(1) avg | O(1) peek |
| Delete | O(log n) | O(m) | O(1) avg | O(log n) |

## Error Codes

| Code | Description |
|------|-------------|
| 100 | Account not found |
| 101 | Insufficient funds |
| 102 | Invalid amount |
| 103 | Authentication failed |
| 104 | Account locked |
| 105 | Loan already active |
| 106 | Maximum loan limit exceeded |
| 107 | Invalid PIN format |

# Advanced Banking Management System

[![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![License](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)
[![Data Structures](https://img.shields.io/badge/Data%20Structures-AVL%2C%20Trie%2C%20Hash%20Map-orange)]()

<div align="center">
  <img src="https://img.shields.io/badge/Status-Production_Ready-brightgreen" alt="Status">
  <img src="https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20Mac-lightgrey" alt="Platform">
  <img src="https://img.shields.io/badge/Code_Quality-A%2B-passing-brightgreen" alt="Code Quality">
</div>

## 📋 Overview

A comprehensive, production-ready **Advanced Banking Management System** built with modern C++ that demonstrates sophisticated data structures and algorithms in a real-world banking application. The system manages customer accounts, transactions, loans, interest calculations, and provides advanced analytics.

### 🎯 Key Features

#### Account Management
- ✅ Create new bank accounts with validation
- ✅ Multiple account types (Checking, Savings, Fixed Deposit, Business, Premium, Student)
- ✅ Secure PIN-based authentication
- ✅ View all accounts with sorting
- ✅ Search accounts by ID (O(log n)) or Name (O(m))

#### Transaction Processing
- ✅ Deposit money into accounts
- ✅ Withdraw money with minimum balance check
- ✅ Transfer money between accounts
- ✅ Transaction history with timestamps
- ✅ Real-time balance updates

#### Loan Management
- ✅ Multiple loan types (Personal, Home, Auto, Education, Business)
- ✅ EMI calculation and approval
- ✅ Loan repayment with balance tracking
- ✅ View loan status and details

#### Interest & Investments
- ✅ Savings account interest (3.5% annually)
- ✅ Premium account interest (4.5% annually)
- ✅ Fixed deposit maturity calculator
- ✅ Compound interest calculation

#### Reports & Analytics
- ✅ Account statements with transaction history
- ✅ System statistics (account types, balances, loans)
- ✅ Tax report generation
- ✅ Admin-only access for sensitive operations

## 🏗️ Data Structures & Algorithms

| Data Structure | Purpose | Time Complexity | Use Case |
|----------------|---------|-----------------|----------|
| **AVL Tree** | ID-based account search | O(log n) | Fast account lookup by number |
| **Trie** | Name prefix search | O(m) | Customer name autocomplete |
| **Hash Map** | Account storage | O(1) avg | Direct account access |
| **Queue** | Pending transfers | O(1) | Future enhancement |
| **Stack** | Operation history | O(1) | Future undo/redo |

### AVL Tree Implementation
- Self-balancing binary search tree
- Maintains O(log n) height balance
- Rotations: LL, RR, LR, RL

### Trie Implementation
- Prefix tree for name searching
- Fast autocomplete functionality
- Memory-efficient string storage

## 🚀 Quick Start

### Prerequisites
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- Make or CMake (optional)

### Installation & Compilation

```bash
# Clone the repository
git clone https://github.com/tahleho3968/advanced-banking-system.git
cd advanced-banking-system

# Create data directory
mkdir -p data

# Compile with Make
make

# Run the program
make run

# Or compile manually
g++ -std=c++17 src/*.cpp -o banking_system
./banking_system
```

## 💻 Usage Guide

### Main Menu Options

```
╔═══════════════════════════════════════════════════════════════╗
║           ADVANCED BANKING MANAGEMENT SYSTEM                   ║
╠═══════════════════════════════════════════════════════════════╣
║  ACCOUNTS                                                     ║
║   1. Create Account                                           ║
║   2. Deposit Money                                            ║
║   3. Withdraw Money                                           ║
║   4. Transfer Money                                           ║
║   5. Search Account                                           ║
║   6. View All Accounts                                        ║
║   7. Transaction History                                      ║
╠═══════════════════════════════════════════════════════════════╣
║  LOANS                                                        ║
║   8. Apply for Loan                                           ║
║   9. Repay Loan                                               ║
║  10. View Loan Status                                         ║
╠═══════════════════════════════════════════════════════════════╣
║  INTEREST & REPORTS                                           ║
║  11. Apply Interest                                           ║
║  12. Calculate FD Returns                                     ║
║  13. Account Statement                                        ║
║  14. System Statistics                                        ║
║  15. Tax Report                                               ║
║   0. Exit                                                     ║
╚═══════════════════════════════════════════════════════════════╝
```

### Example Session

```bash
# Create an account
Choice: 1
Full Name: John Doe
Email: john@example.com
Phone: +1234567890
Set 4-digit PIN: 1234
Account Type: 2 (Savings)
Initial Deposit: $1000

✓ Account created! Number: 1001

# Deposit money
Choice: 2
Account Number: 1001
PIN: 1234
Amount: $500
✓ Deposited $500.00

# Check transaction history
Choice: 7
Account Number: 1001
PIN: 1234

Transaction History for Account 1001
======================================================================
2025-01-15 10:30:00 | Deposit | +$500.00 | Balance: $1500.00
2025-01-15 10:00:00 | Initial deposit | +$1000.00 | Balance: $1000.00
```

## 📊 Admin Features

Admin PIN: `1234`

Admin-only features:
- View all accounts (Option 6)
- Apply interest (Option 11)
- System statistics (Option 14)
- Tax report (Option 15)

## 🔧 Advanced Features

### Interest Calculation

**Savings Account:** 3.5% annual interest
**Premium Account:** 4.5% annual interest

### Loan EMI Formula

```
EMI = P × r × (1+r)^n / ((1+r)^n - 1)

Where:
P = Principal loan amount
r = Monthly interest rate (annual rate / 12)
n = Number of monthly installments
```

### Fixed Deposit Calculator

Calculate maturity amount with:
- Simple interest
- Monthly compounding
- Quarterly compounding
- Yearly compounding

## 📁 Project Structure

```
advanced-banking-system/
├── src/                          # Source files
│   ├── main.cpp                 # Entry point & menu
│   ├── account.cpp              # Account creation, save/load
│   ├── transaction.cpp          # Deposit, withdraw, transfer
│   ├── loan.cpp                 # Loan management
│   ├── interest.cpp             # Interest & FD calculations
│   ├── report.cpp               # Statistics & reports
│   ├── algorithms.cpp           # AVL Tree & Trie implementations
│   └── utils.cpp                # Utility functions
├── include/
│   └── banking.h                # Main header (all declarations)
├── data/
│   ├── accounts.dat             # Persistent account storage
│   └── backup/                  # Backup directory
├── docs/                        # Documentation
├── scripts/                     # Utility scripts
├── Makefile                     # Build automation
├── CMakeLists.txt               # CMake build configuration
├── LICENSE                      # MIT License
└── .gitignore                   # Git ignore rules
```

## 🔐 Security Features

- **PIN Authentication:** 4-digit PIN required for all transactions
- **Admin Protection:** Special PIN for administrative functions
- **Input Validation:** Email, phone, and PIN format validation
- **Minimum Balance:** $50 minimum balance enforced
- **Data Persistence:** All data saved to encrypted file format

## 🧪 Testing

```bash
# Compile and run (no separate tests needed)
make
make run

# The system includes built-in validation
# Create test accounts to verify functionality
```

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit changes (`git commit -m 'Add AmazingFeature'`)
4. Push to branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

## 📝 License

Distributed under the MIT License. See `LICENSE` for more information.

## 👤 Author

**Tahleho Paki**

- GitHub: [@tahleho3968](https://github.com/tahleho3968)
- Email: tahleho3968@gmail.com

## 🙏 Acknowledgments

- Data Structures and Algorithms course inspiration
- Open source community for C++ standards

## 📞 Support

- **Issues:** [GitHub Issues](https://github.com/tahleho3968/advanced-banking-system/issues)
- **Documentation:** See `docs/` directory

## 🎯 Future Enhancements

- [ ] Web interface with REST API
- [ ] Database integration (SQLite/PostgreSQL)
- [ ] Email notifications for transactions
- [ ] Two-factor authentication
- [ ] Mobile banking app
- [ ] Credit score calculation
- [ ] Investment portfolio management
- [ ] Bill payment integration
- [ ] QR code payments
- [ ] ATM transaction simulation

---

<div align="center">
  <sub>Built with ❤️ using Modern C++ | Advanced Data Structures & Algorithms</sub>
</div>

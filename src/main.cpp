#include "../include/banking.h"

void displayMenu() {
    clearScreen();
    cout << "\n╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║           ADVANCED BANKING MANAGEMENT SYSTEM                   ║\n";
    cout << "╠═══════════════════════════════════════════════════════════════╣\n";
    cout << "║  ACCOUNTS                                                     ║\n";
    cout << "║   1. Create Account                                           ║\n";
    cout << "║   2. Deposit Money                                            ║\n";
    cout << "║   3. Withdraw Money                                           ║\n";
    cout << "║   4. Transfer Money                                           ║\n";
    cout << "║   5. Search Account                                           ║\n";
    cout << "║   6. View All Accounts                                        ║\n";
    cout << "║   7. Transaction History                                      ║\n";
    cout << "╠═══════════════════════════════════════════════════════════════╣\n";
    cout << "║  LOANS                                                        ║\n";
    cout << "║   8. Apply for Loan                                           ║\n";
    cout << "║   9. Repay Loan                                               ║\n";
    cout << "║  10. View Loan Status                                         ║\n";
    cout << "╠═══════════════════════════════════════════════════════════════╣\n";
    cout << "║  INTEREST & REPORTS                                           ║\n";
    cout << "║  11. Apply Interest                                           ║\n";
    cout << "║  12. Calculate FD Returns                                     ║\n";
    cout << "║  13. Account Statement                                        ║\n";
    cout << "║  14. System Statistics                                        ║\n";
    cout << "║  15. Tax Report                                               ║\n";
    cout << "║   0. Exit                                                     ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════╝\n";
    cout << "\nChoice: ";
}

int main() {
    loadAccounts();
    cout << "Data loaded successfully!\n";
    
    int choice;
    do {
        displayMenu();
        if (!readInt(choice)) continue;
        
        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: transfer(); break;
            case 5: searchAccount(); break;
            case 6: viewAllAccounts(); break;
            case 7: viewTransactionHistory(); break;
            case 8: applyLoan(); break;
            case 9: repayLoan(); break;
            case 10: viewLoanStatus(); break;
            case 11: applyInterest(); break;
            case 12: calculateFDReturns(); break;
            case 13: generateAccountStatement(); break;
            case 14: displayStatistics(); break;
            case 15: generateTaxReport(); break;
            case 0:
                saveAccounts();
                cout << "\n✓ Data saved. Thank you!\n";
                break;
            default: cout << "\n✗ Invalid choice!\n";
        }
        
        if (choice != 0) {
            cout << "\nPress Enter to continue...";
            cin.get();
            cin.ignore();
        }
    } while (choice != 0);
    
    avlDestroy(avlRoot);
    trieDestroy(trieRoot);
    return 0;
}

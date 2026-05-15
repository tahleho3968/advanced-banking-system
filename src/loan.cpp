#include "../include/banking.h"

double calculateEMI(double principal, double rate, int months) {
    double monthlyRate = rate / 12.0;
    if (monthlyRate == 0) return principal / months;
    return principal * monthlyRate * pow(1 + monthlyRate, months) / (pow(1 + monthlyRate, months) - 1);
}

bool applyLoan() {
    cout << "\nAccount Number: ";
    int id;
    readInt(id);
    
    Account* acc = avlSearch(avlRoot, id);
    if (!acc) { cout << "✗ Account not found!\n"; return false; }
    if (!authenticateAccount(acc)) return false;
    
    if (acc->loan.active) {
        cout << "✗ You already have an active loan!\n";
        return false;
    }
    
    cout << "Loan Type:\n  1. Personal (12%)\n  2. Home (8.5%)\n  3. Auto (10%)\n  4. Education (9%)\n  5. Business (11%)\nChoice: ";
    int type;
    readInt(type);
    
    double rates[] = {0.12, 0.085, 0.10, 0.09, 0.11};
    double rate = rates[type - 1];
    double maxLoan = acc->balance * 5;
    
    cout << "Loan Amount (Max " << formatCurrency(maxLoan) << "): $";
    double amount;
    readDouble(amount);
    
    if (amount > maxLoan) {
        cout << "✗ Maximum loan amount is " << formatCurrency(maxLoan) << "\n";
        return false;
    }
    
    cout << "Term (months, 6-60): ";
    int months;
    readInt(months);
    if (months < 6 || months > 60) {
        cout << "✗ Term must be between 6 and 60 months\n";
        return false;
    }
    
    double emi = calculateEMI(amount, rate, months);
    
    acc->loan.principal = amount;
    acc->loan.outstanding = amount;
    acc->loan.takenAt = currentTimestamp();
    acc->loan.active = true;
    acc->balance += amount;
    
    addTransaction(acc, DEPOSIT, "Loan disbursement", amount);
    saveAccounts();
    
    cout << "\n✓ Loan approved!\n";
    cout << "  Amount: " << formatCurrency(amount) << "\n";
    cout << "  Monthly EMI: " << formatCurrency(emi) << "\n";
    cout << "  Total Repayable: " << formatCurrency(emi * months) << "\n";
    return true;
}

bool repayLoan() {
    cout << "\nAccount Number: ";
    int id;
    readInt(id);
    
    Account* acc = avlSearch(avlRoot, id);
    if (!acc) { cout << "✗ Account not found!\n"; return false; }
    if (!acc->loan.active) { cout << "✗ No active loan!\n"; return false; }
    if (!authenticateAccount(acc)) return false;
    
    cout << "Outstanding: " << formatCurrency(acc->loan.outstanding) << "\n";
    cout << "Repayment amount: $";
    double amount;
    readDouble(amount);
    
    if (amount <= 0) { cout << "✗ Invalid amount!\n"; return false; }
    if (amount > acc->balance - MIN_BALANCE) {
        cout << "✗ Insufficient funds!\n";
        return false;
    }
    if (amount > acc->loan.outstanding) amount = acc->loan.outstanding;
    
    acc->balance -= amount;
    acc->loan.outstanding -= amount;
    addTransaction(acc, WITHDRAWAL, "Loan repayment", -amount);
    
    if (acc->loan.outstanding <= 0.01) {
        acc->loan.active = false;
        cout << "✓ Loan fully repaid! Congratulations!\n";
    } else {
        cout << "✓ Repaid " << formatCurrency(amount) << "\n";
        cout << "  Remaining: " << formatCurrency(acc->loan.outstanding) << "\n";
    }
    
    saveAccounts();
    return true;
}

void viewLoanStatus() {
    cout << "\nAccount Number: ";
    int id;
    readInt(id);
    
    Account* acc = avlSearch(avlRoot, id);
    if (!acc) { cout << "✗ Account not found!\n"; return; }
    if (!authenticateAccount(acc)) return;
    
    if (!acc->loan.active) {
        cout << "No active loan.\n";
        return;
    }
    
    cout << "\nLoan Details:\n";
    cout << "─────────────────────────────────────────\n";
    cout << "Principal:   " << formatCurrency(acc->loan.principal) << "\n";
    cout << "Outstanding: " << formatCurrency(acc->loan.outstanding) << "\n";
    cout << "Taken On:    " << acc->loan.takenAt << "\n";
}

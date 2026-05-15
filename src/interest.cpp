#include "../include/banking.h"

void applyInterest() {
    if (!authenticateAdmin()) return;
    
    cout << "\nApplying interest to Savings and Premium accounts...\n";
    int count = 0;
    
    for (auto& pair : accounts) {
        Account& acc = pair.second;
        double rate = 0;
        
        if (acc.type == SAVINGS) rate = SAVINGS_RATE;
        else if (acc.type == PREMIUM) rate = PREMIUM_RATE;
        else continue;
        
        double interest = acc.balance * rate;
        acc.balance += interest;
        addTransaction(&acc, INTEREST, "Interest credited", interest);
        count++;
        
        cout << "  Account " << acc.id << ": +" << formatCurrency(interest) << "\n";
    }
    
    saveAccounts();
    cout << "\n✓ Interest applied to " << count << " accounts.\n";
}

void calculateFDReturns() {
    cout << "\n╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║              FIXED DEPOSIT RETURN CALCULATOR                   ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════╝\n\n";
    
    double principal;
    int months;
    double rate;
    
    cout << "Principal Amount: $";
    readDouble(principal);
    cout << "Tenure (months): ";
    readInt(months);
    cout << "Interest Rate (% per annum): ";
    readDouble(rate);
    rate /= 100.0;
    
    cout << "\nCompounding Frequency:\n";
    cout << "  1. Simple Interest\n  2. Monthly\n  3. Quarterly\n  4. Yearly\nChoice: ";
    int freq;
    readInt(freq);
    
    double maturity;
    switch (freq) {
        case 1: maturity = principal + principal * rate * months / 12.0; break;
        case 2: maturity = principal * pow(1 + rate / 12.0, months); break;
        case 3: maturity = principal * pow(1 + rate / 4.0, months / 3.0); break;
        case 4: maturity = principal * pow(1 + rate, months / 12.0); break;
        default: maturity = principal + principal * rate * months / 12.0;
    }
    
    double interest = maturity - principal;
    
    cout << "\n╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║                      FD CALCULATION RESULTS                    ║\n";
    cout << "╠═══════════════════════════════════════════════════════════════╣\n";
    cout << "║ Principal:   " << setw(30) << formatCurrency(principal) << "║\n";
    cout << "║ Interest:    " << setw(30) << formatCurrency(interest) << "║\n";
    cout << "║ Maturity:    " << setw(30) << formatCurrency(maturity) << "║\n";
    cout << "╚═══════════════════════════════════════════════════════════════╝\n";
}

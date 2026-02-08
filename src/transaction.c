/*
 * transaction.c - Transaction Implementation
 * Handles deposits, withdrawals, and transaction history
 */

#include <stdio.h>
#include <time.h>
#include "transaction.h"

/* Add transaction to history (internal helper) */
static void add_to_history(Account *acc, int type, float amount) {
    int i;
    Transaction tx;
    
    tx.type = type;
    tx.amount = amount;
    tx.timestamp = time(NULL);
    tx.balance_after = acc->balance;
    
    /* Shift history to make room for new transaction at index 0 */
    for (i = MAX_TRANSACTIONS - 1; i > 0; i--) {
        acc->history[i] = acc->history[i - 1];
    }
    acc->history[0] = tx;
    
    if (acc->transaction_count < MAX_TRANSACTIONS) {
        acc->transaction_count++;
    }
}

/* Deposit money into account */
int transaction_deposit(Account *acc, float amount) {
    if (acc == NULL || amount <= 0) {
        return 0;
    }
    
    acc->balance += amount;
    add_to_history(acc, TX_DEPOSIT, amount);
    
    /* Update statistics */
    if (amount > acc->max_deposit) {
        acc->max_deposit = amount;
    }
    if (acc->min_deposit < 0 || amount < acc->min_deposit) {
        acc->min_deposit = amount;
    }
    
    return 1;
}

/* Validate withdrawal amount */
int transaction_validate_withdrawal(Account *acc, float amount) {
    if (acc == NULL || amount <= 0) {
        return 0;
    }
    if ((int)amount % 10 != 0) {
        return 0; /* Must be divisible by 10 */
    }
    if (amount > acc->balance) {
        return 0; /* Insufficient funds */
    }
    return 1;
}

/* Withdraw money from account */
int transaction_withdraw(Account *acc, float amount) {
    if (!transaction_validate_withdrawal(acc, amount)) {
        return 0;
    }
    
    acc->balance -= amount;
    add_to_history(acc, TX_WITHDRAWAL, amount);
    
    /* Update statistics */
    if (amount > acc->max_withdrawal) {
        acc->max_withdrawal = amount;
    }
    if (acc->min_withdrawal < 0 || amount < acc->min_withdrawal) {
        acc->min_withdrawal = amount;
    }
    
    return 1;
}

/* Calculate and display denomination for withdrawal */
void transaction_show_denomination(int amount) {
    int remaining = amount;
    int notes[] = {5000, 1000, 500, 100, 50, 20, 10};
    int counts[7] = {0};
    int i;
    
    printf("\n  Cash Dispensed for Rs. %d:\n", amount);
    printf("  -------------------------\n");
    
    for (i = 0; i < 7; i++) {
        counts[i] = remaining / notes[i];
        remaining = remaining % notes[i];
        if (counts[i] > 0) {
            printf("  Rs. %4d  x  %d\n", notes[i], counts[i]);
        }
    }
    printf("\n");
}

/* Display transaction history for account */
void transaction_show_history(Account *acc) {
    int i, count;
    struct tm *tm_info;
    char date_buf[20];
    
    if (acc == NULL) {
        printf("  No account loaded.\n");
        return;
    }
    
    printf("\n  Transaction History for: %s\n", acc->username);
    printf("  Current Balance: Rs. %.2f\n", acc->balance);
    printf("  ----------------------------------------\n");
    printf("  #  | Date/Time        | Type       | Amount\n");
    printf("  ----------------------------------------\n");
    
    count = acc->transaction_count;
    if (count == 0) {
        printf("  No transactions yet.\n");
        return;
    }
    
    for (i = 0; i < count && i < 10; i++) {
        tm_info = localtime(&acc->history[i].timestamp);
        strftime(date_buf, 20, "%d/%m/%y %H:%M", tm_info);
        
        if (acc->history[i].type == TX_DEPOSIT) {
            printf("  %2d | %s | Deposit    | +Rs. %.2f\n", 
                   i + 1, date_buf, acc->history[i].amount);
        } else {
            printf("  %2d | %s | Withdrawal | -Rs. %.2f\n", 
                   i + 1, date_buf, acc->history[i].amount);
        }
    }
    printf("\n");
}

/* Display extreme (min/max) transaction values */
void transaction_show_extremes(Account *acc) {
    if (acc == NULL) {
        printf("  No account loaded.\n");
        return;
    }
    
    printf("\n  Transaction Statistics for: %s\n", acc->username);
    printf("  ---------------------------------\n");
    
    if (acc->max_deposit > 0) {
        printf("  Highest Deposit:    Rs. %.2f\n", acc->max_deposit);
    }
    if (acc->min_deposit > 0) {
        printf("  Lowest Deposit:     Rs. %.2f\n", acc->min_deposit);
    }
    if (acc->max_withdrawal > 0) {
        printf("  Highest Withdrawal: Rs. %.2f\n", acc->max_withdrawal);
    }
    if (acc->min_withdrawal > 0) {
        printf("  Lowest Withdrawal:  Rs. %.2f\n", acc->min_withdrawal);
    }
    
    if (acc->max_deposit == 0 && acc->max_withdrawal == 0) {
        printf("  No transactions recorded yet.\n");
    }
    printf("\n");
}

/*
 * types.h - ATM System Data Types
 * Defines all data structures used throughout the application
 */

#ifndef TYPES_H
#define TYPES_H

#include <time.h>

/* Configuration Constants */
#define MAX_ACCOUNTS      10
#define MAX_TRANSACTIONS  20
#define MAX_PASSWORD_LEN  20
#define MAX_USERNAME_LEN  20

/* Transaction Types */
#define TX_DEPOSIT    1
#define TX_WITHDRAWAL 2

/* Transaction Structure */
typedef struct {
    int type;           /* TX_DEPOSIT or TX_WITHDRAWAL */
    float amount;
    time_t timestamp;
    float balance_after;
} Transaction;

/* Account Structure */
typedef struct {
    int id;
    int active;         /* 1 if account exists, 0 otherwise */
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    float balance;
    Transaction history[MAX_TRANSACTIONS];
    int transaction_count;
    float max_deposit;
    float min_deposit;
    float max_withdrawal;
    float min_withdrawal;
} Account;

/* Global Bank State */
typedef struct {
    Account accounts[MAX_ACCOUNTS];
    int account_count;
    int logged_in_id;   /* -1 if no one logged in */
} Bank;

#endif /* TYPES_H */

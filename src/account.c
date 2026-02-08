/*
 * account.c - Account Management Implementation
 * Handles account creation, login, and validation
 */

#include <stdio.h>
#include <string.h>
#include "account.h"

/* Initialize the bank with empty accounts */
void bank_init(Bank *bank) {
    int i;
    bank->account_count = 0;
    bank->logged_in_id = -1;
    
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        bank->accounts[i].id = i;
        bank->accounts[i].active = 0;
        bank->accounts[i].balance = 0.0f;
        bank->accounts[i].transaction_count = 0;
        bank->accounts[i].max_deposit = 0.0f;
        bank->accounts[i].min_deposit = -1.0f;
        bank->accounts[i].max_withdrawal = 0.0f;
        bank->accounts[i].min_withdrawal = -1.0f;
        memset(bank->accounts[i].username, 0, MAX_USERNAME_LEN);
        memset(bank->accounts[i].password, 0, MAX_PASSWORD_LEN);
    }
}

/* Check if username already exists */
int account_exists(Bank *bank, const char *username) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (bank->accounts[i].active && 
            strcmp(bank->accounts[i].username, username) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Create a new account. Returns account ID on success, -1 on failure */
int account_create(Bank *bank, const char *username, const char *password, float initial_deposit) {
    int i;
    Account *acc;
    
    /* Check if username already exists */
    if (account_exists(bank, username)) {
        return -1;
    }
    
    /* Find first available slot */
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (!bank->accounts[i].active) {
            acc = &bank->accounts[i];
            acc->active = 1;
            acc->balance = initial_deposit;
            strncpy(acc->username, username, MAX_USERNAME_LEN - 1);
            strncpy(acc->password, password, MAX_PASSWORD_LEN - 1);
            acc->username[MAX_USERNAME_LEN - 1] = '\0';
            acc->password[MAX_PASSWORD_LEN - 1] = '\0';
            
            /* Record initial deposit if any */
            if (initial_deposit > 0) {
                acc->history[0].type = TX_DEPOSIT;
                acc->history[0].amount = initial_deposit;
                acc->history[0].timestamp = time(NULL);
                acc->history[0].balance_after = initial_deposit;
                acc->transaction_count = 1;
                acc->max_deposit = initial_deposit;
                acc->min_deposit = initial_deposit;
            }
            
            bank->account_count++;
            return i;
        }
    }
    
    return -1; /* No available slots */
}

/* Login to an account. Returns account ID on success, -1 on failure */
int account_login(Bank *bank, const char *username, const char *password) {
    int i;
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (bank->accounts[i].active &&
            strcmp(bank->accounts[i].username, username) == 0 &&
            strcmp(bank->accounts[i].password, password) == 0) {
            bank->logged_in_id = i;
            return i;
        }
    }
    return -1;
}

/* Logout current user */
void account_logout(Bank *bank) {
    bank->logged_in_id = -1;
}

/* Get pointer to currently logged in account, NULL if none */
Account* account_get_current(Bank *bank) {
    if (bank->logged_in_id >= 0 && bank->logged_in_id < MAX_ACCOUNTS) {
        return &bank->accounts[bank->logged_in_id];
    }
    return NULL;
}

/* Get account by ID */
Account* account_get_by_id(Bank *bank, int id) {
    if (id >= 0 && id < MAX_ACCOUNTS && bank->accounts[id].active) {
        return &bank->accounts[id];
    }
    return NULL;
}

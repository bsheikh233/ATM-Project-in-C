/*
 * admin.c - Admin Console Implementation
 * Handles admin authentication and reports
 */

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "admin.h"
#include "menu.h"

/* Verify admin password */
int admin_login(const char *password) {
    return strcmp(password, ADMIN_PASSWORD) == 0;
}

/* Display transaction report for all accounts */
void admin_transaction_report(Bank *bank) {
    int i;
    int total_tx = 0;
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char date_buf[20];
    
    strftime(date_buf, 20, "%d/%m/%Y %H:%M", tm_info);
    
    screen_clear();
    printf("\n");
    printf("  +---------------------------------------------------+\n");
    printf("  |           TRANSACTION REPORT                      |\n");
    printf("  +---------------------------------------------------+\n");
    printf("  |  Generated: %-30s     |\n", date_buf);
    printf("  +---------------------------------------------------+\n");
    printf("  |  Account           | Total Transactions           |\n");
    printf("  +---------------------------------------------------+\n");
    
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (bank->accounts[i].active) {
            printf("  |  %-18s | %-10d                   |\n", 
                   bank->accounts[i].username,
                   bank->accounts[i].transaction_count);
            total_tx += bank->accounts[i].transaction_count;
        }
    }
    
    printf("  +---------------------------------------------------+\n");
    printf("  |  TOTAL              | %-10d                   |\n", total_tx);
    printf("  +---------------------------------------------------+\n");
    printf("\n");
    screen_pause();
}

/* Helper: sort accounts by balance (selection sort) */
static void sort_accounts_by_balance(Account *sorted[], int count) {
    int i, j, min_idx;
    Account *temp;
    
    for (i = 0; i < count - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < count; j++) {
            if (sorted[j]->balance < sorted[min_idx]->balance) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            temp = sorted[i];
            sorted[i] = sorted[min_idx];
            sorted[min_idx] = temp;
        }
    }
}

/* Display balance report (sorted ascending) */
void admin_balance_report(Bank *bank) {
    int i, count = 0;
    Account *sorted[MAX_ACCOUNTS];
    float total = 0;
    
    /* Collect active accounts */
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (bank->accounts[i].active) {
            sorted[count++] = &bank->accounts[i];
        }
    }
    
    /* Sort by balance */
    sort_accounts_by_balance(sorted, count);
    
    screen_clear();
    printf("\n");
    printf("  +---------------------------------------------------+\n");
    printf("  |        BALANCE REPORT (Ascending Order)           |\n");
    printf("  +---------------------------------------------------+\n");
    printf("  |  #  | Account            | Balance                |\n");
    printf("  +---------------------------------------------------+\n");
    
    for (i = 0; i < count; i++) {
        printf("  |  %2d | %-18s | Rs. %-15.2f  |\n", 
               i + 1, sorted[i]->username, sorted[i]->balance);
        total += sorted[i]->balance;
    }
    
    printf("  +---------------------------------------------------+\n");
    printf("  |      TOTAL DEPOSITS    | Rs. %-15.2f  |\n", total);
    printf("  +---------------------------------------------------+\n");
    printf("\n");
    screen_pause();
}

/* Display all accounts overview */
void admin_all_accounts(Bank *bank) {
    int i;
    
    screen_clear();
    printf("\n");
    printf("  +---------------------------------------------------+\n");
    printf("  |              ALL ACCOUNTS                         |\n");
    printf("  +---------------------------------------------------+\n");
    printf("  |  ID | Username           | Balance       | TXs    |\n");
    printf("  +---------------------------------------------------+\n");
    
    for (i = 0; i < MAX_ACCOUNTS; i++) {
        if (bank->accounts[i].active) {
            printf("  |  %2d | %-18s | Rs. %-9.2f | %-5d  |\n",
                   bank->accounts[i].id + 1,
                   bank->accounts[i].username,
                   bank->accounts[i].balance,
                   bank->accounts[i].transaction_count);
        }
    }
    
    printf("  +---------------------------------------------------+\n");
    printf("  |  Total Accounts: %-5d                            |\n", bank->account_count);
    printf("  +---------------------------------------------------+\n");
    printf("\n");
    screen_pause();
}

/* Admin console menu loop */
void admin_console(Bank *bank) {
    char password[MAX_PASSWORD_LEN];
    int choice;
    int running = 1;
    
    screen_clear();
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |           ADMIN LOGIN                     |\n");
    printf("  +-------------------------------------------+\n");
    printf("\n");
    
    input_get_password("Enter admin password: ", password, MAX_PASSWORD_LEN);
    
    if (!admin_login(password)) {
        screen_message("ACCESS DENIED", "Invalid admin password.");
        screen_pause();
        return;
    }
    
    while (running) {
        screen_clear();
        printf("\n");
        printf("  +-------------------------------------------+\n");
        printf("  |           ADMIN CONSOLE                   |\n");
        printf("  +-------------------------------------------+\n");
        printf("  |                                           |\n");
        printf("  |   [1]  Transaction Report                 |\n");
        printf("  |   [2]  Balance Report (Sorted)            |\n");
        printf("  |   [3]  All Accounts                       |\n");
        printf("  |   [4]  Exit Admin Console                 |\n");
        printf("  |                                           |\n");
        printf("  +-------------------------------------------+\n");
        printf("\n");
        
        choice = input_get_int("Enter your choice (1-4): ", 1, 4);
        
        switch (choice) {
            case 1:
                admin_transaction_report(bank);
                break;
            case 2:
                admin_balance_report(bank);
                break;
            case 3:
                admin_all_accounts(bank);
                break;
            case 4:
                running = 0;
                break;
        }
    }
}

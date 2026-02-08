/*
 * main.c - ATM System Entry Point
 * 
 * ATM Banking Simulation
 * A modular C implementation of an ATM system with:
 * - Account creation and login
 * - Deposits and withdrawals with denomination display
 * - Transaction history and statistics
 * - Admin console with reports
 * 
 * Author: Bilal
 * Course: Programming Fundamentals
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "account.h"
#include "transaction.h"
#include "menu.h"
#include "admin.h"

/* Handle account creation flow */
static void handle_create_account(Bank *bank) {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    char confirm[MAX_PASSWORD_LEN];
    float deposit;
    int result;
    
    screen_clear();
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |         CREATE NEW ACCOUNT                |\n");
    printf("  +-------------------------------------------+\n");
    printf("\n");
    
    input_get_string("Enter username (3-19 chars): ", username, MAX_USERNAME_LEN);
    
    if (strlen(username) < 3) {
        screen_message("ERROR", "Username must be at least 3 characters.");
        screen_pause();
        return;
    }
    
    if (account_exists(bank, username)) {
        screen_message("ERROR", "Username already exists.");
        screen_pause();
        return;
    }
    
    input_get_password("Enter password: ", password, MAX_PASSWORD_LEN);
    input_get_password("Confirm password: ", confirm, MAX_PASSWORD_LEN);
    
    if (strcmp(password, confirm) != 0) {
        screen_message("ERROR", "Passwords do not match.");
        screen_pause();
        return;
    }
    
    if (strlen(password) < 4) {
        screen_message("ERROR", "Password must be at least 4 characters.");
        screen_pause();
        return;
    }
    
    deposit = input_get_float("Initial deposit (0 for none): ", 0);
    
    result = account_create(bank, username, password, deposit);
    
    if (result >= 0) {
        screen_message("SUCCESS", "Account created successfully!");
    } else {
        screen_message("ERROR", "Failed to create account. Bank full.");
    }
    screen_pause();
}

/* Handle login flow */
static void handle_login(Bank *bank) {
    char username[MAX_USERNAME_LEN];
    char password[MAX_PASSWORD_LEN];
    int result;
    Account *acc;
    char choice;
    float amount;
    int running = 1;
    
    screen_clear();
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |             ACCOUNT LOGIN                 |\n");
    printf("  +-------------------------------------------+\n");
    printf("\n");
    
    input_get_string("Enter username: ", username, MAX_USERNAME_LEN);
    input_get_password("Enter password: ", password, MAX_PASSWORD_LEN);
    
    result = account_login(bank, username, password);
    
    if (result < 0) {
        screen_message("LOGIN FAILED", "Invalid username or password.");
        screen_pause();
        return;
    }
    
    acc = account_get_current(bank);
    
    /* Operations menu loop */
    while (running && acc != NULL) {
        choice = menu_operations(acc);
        
        switch (choice) {
            case 'W':  /* Withdraw */
                screen_clear();
                printf("\n  Current Balance: Rs. %.2f\n\n", acc->balance);
                amount = input_get_float("Enter withdrawal amount: ", 0);
                
                if (amount == 0) {
                    break;
                }
                
                if (!transaction_validate_withdrawal(acc, amount)) {
                    if ((int)amount % 10 != 0) {
                        screen_message("ERROR", "Amount must be divisible by 10.");
                    } else {
                        screen_message("ERROR", "Insufficient balance.");
                    }
                    screen_pause();
                } else if (transaction_withdraw(acc, amount)) {
                    screen_message("SUCCESS", "Withdrawal successful!");
                    transaction_show_denomination((int)amount);
                    printf("  New Balance: Rs. %.2f\n\n", acc->balance);
                    screen_pause();
                }
                break;
                
            case 'D':  /* Deposit */
                screen_clear();
                printf("\n");
                amount = input_get_float("Enter deposit amount: ", 0);
                
                if (amount > 0 && transaction_deposit(acc, amount)) {
                    screen_message("SUCCESS", "Deposit successful!");
                    printf("  New Balance: Rs. %.2f\n\n", acc->balance);
                    screen_pause();
                }
                break;
                
            case 'R':  /* Request Balance */
                screen_clear();
                printf("\n");
                printf("  +-------------------------------------------+\n");
                printf("  |           ACCOUNT BALANCE                 |\n");
                printf("  +-------------------------------------------+\n");
                printf("  |  Account: %-20s           |\n", acc->username);
                printf("  |  Balance: Rs. %-15.2f            |\n", acc->balance);
                printf("  +-------------------------------------------+\n");
                printf("\n");
                screen_pause();
                break;
                
            case 'T':  /* Transaction History */
                screen_clear();
                transaction_show_history(acc);
                screen_pause();
                break;
                
            case 'E':  /* Extreme Values */
                screen_clear();
                transaction_show_extremes(acc);
                screen_pause();
                break;
                
            case 'M':  /* Main Menu (Logout) */
                account_logout(bank);
                running = 0;
                break;
                
            default:
                screen_message("ERROR", "Invalid option. Please try again.");
                screen_pause();
        }
    }
}

/* Main function - Entry point */
int main(void) {
    Bank bank;
    char choice;
    int running = 1;
    
    /* Initialize the bank */
    bank_init(&bank);
    
    /* Show welcome screen */
    menu_welcome();
    
    /* Main application loop */
    while (running) {
        choice = menu_main();
        
        switch (choice) {
            case 'C':  /* Create Account */
                handle_create_account(&bank);
                break;
                
            case 'L':  /* Login */
                handle_login(&bank);
                break;
                
            case 'A':  /* Admin Console */
                admin_console(&bank);
                break;
                
            case 'Q':  /* Quit */
                screen_clear();
                printf("\n");
                printf("  +-------------------------------------------+\n");
                printf("  |                                           |\n");
                printf("  |     Thank you for using SecureBank ATM    |\n");
                printf("  |              Goodbye!                     |\n");
                printf("  |                                           |\n");
                printf("  +-------------------------------------------+\n");
                printf("\n");
                running = 0;
                break;
                
            default:
                screen_message("ERROR", "Invalid option. Please try again.");
                screen_pause();
        }
    }
    
    return 0;
}

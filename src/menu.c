/*
 * menu.c - Menu and User Interface Implementation
 * Handles all user interaction and input validation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "menu.h"

/* Platform-specific includes for password masking */
#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

/* Clear the screen (cross-platform) */
void screen_clear(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

/* Wait for user to press Enter */
void screen_pause(void) {
    printf("  Press Enter to continue...\n");
    fflush(stdout);
    getchar();
}

/* Clear input buffer */
static void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Display welcome screen */
void menu_welcome(void) {
    screen_clear();
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |                                           |\n");
    printf("  |        WELCOME TO SECUREBANK ATM          |\n");
    printf("  |                                           |\n");
    printf("  |       Your Trusted Banking Partner        |\n");
    printf("  |                                           |\n");
    printf("  +-------------------------------------------+\n");
    printf("\n");
    printf("  Press Enter to continue...\n");
    fflush(stdout);
    getchar();
}

/* Display main menu and get user choice */
char menu_main(void) {
    char choice;
    
    screen_clear();
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |              MAIN MENU                    |\n");
    printf("  +-------------------------------------------+\n");
    printf("  |                                           |\n");
    printf("  |   [C]  Create New Account                 |\n");
    printf("  |   [L]  Login to Account                   |\n");
    printf("  |   [A]  Admin Console                      |\n");
    printf("  |   [Q]  Quit                               |\n");
    printf("  |                                           |\n");
    printf("  +-------------------------------------------+\n");
    printf("\n");
    printf("  Enter your choice: ");
    fflush(stdout);
    
    scanf(" %c", &choice);
    clear_input_buffer();
    
    return toupper(choice);
}

/* Display operations menu and get choice */
char menu_operations(Account *acc) {
    char choice;
    
    screen_clear();
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |            OPERATIONS MENU                |\n");
    printf("  +-------------------------------------------+\n");
    printf("  |  User: %-20s              |\n", acc->username);
    printf("  |  Balance: Rs. %-15.2f            |\n", acc->balance);
    printf("  +-------------------------------------------+\n");
    printf("  |                                           |\n");
    printf("  |   [W]  Withdraw Money                     |\n");
    printf("  |   [D]  Deposit Money                      |\n");
    printf("  |   [R]  Request Balance                    |\n");
    printf("  |   [T]  Transaction History                |\n");
    printf("  |   [E]  Extreme Values (Statistics)        |\n");
    printf("  |   [M]  Main Menu (Logout)                 |\n");
    printf("  |                                           |\n");
    printf("  +-------------------------------------------+\n");
    printf("\n");
    printf("  Enter your choice: ");
    fflush(stdout);
    
    scanf(" %c", &choice);
    clear_input_buffer();
    
    return toupper(choice);
}

/* Get validated integer input within range */
int input_get_int(const char *prompt, int min, int max) {
    int value;
    int valid = 0;
    
    while (!valid) {
        printf("  %s", prompt);
        fflush(stdout);
        if (scanf("%d", &value) != 1) {
            clear_input_buffer();
            printf("  Error: Please enter a valid number.\n");
            continue;
        }
        clear_input_buffer();
        
        if (value < min || value > max) {
            printf("  Error: Value must be between %d and %d.\n", min, max);
            continue;
        }
        valid = 1;
    }
    return value;
}

/* Get validated float input */
float input_get_float(const char *prompt, float min) {
    float value;
    int valid = 0;
    
    while (!valid) {
        printf("  %s", prompt);
        fflush(stdout);
        if (scanf("%f", &value) != 1) {
            clear_input_buffer();
            printf("  Error: Please enter a valid number.\n");
            continue;
        }
        clear_input_buffer();
        
        if (value < min) {
            printf("  Error: Value must be at least %.2f.\n", min);
            continue;
        }
        valid = 1;
    }
    return value;
}

/* Get string input */
void input_get_string(const char *prompt, char *buffer, int max_len) {
    printf("  %s", prompt);
    fflush(stdout);
    if (fgets(buffer, max_len, stdin) != NULL) {
        /* Remove trailing newline */
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

/* Get password input (masked with asterisks) */
void input_get_password(const char *prompt, char *buffer, int max_len) {
    int i = 0;
    char ch;
    
    printf("  %s", prompt);
    fflush(stdout);
    
    #ifdef _WIN32
        /* Windows: use _getch for masked input */
        while (i < max_len - 1) {
            ch = _getch();
            if (ch == '\r' || ch == '\n') {
                break;
            } else if (ch == '\b' && i > 0) {
                printf("\b \b");
                i--;
            } else if (ch >= 32 && ch <= 126) {
                buffer[i++] = ch;
                printf("*");
            }
        }
        printf("\n");
    #else
        /* Unix: disable echo temporarily */
        struct termios old, new;
        tcgetattr(STDIN_FILENO, &old);
        new = old;
        new.c_lflag &= ~ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &new);
        
        if (fgets(buffer, max_len, stdin) != NULL) {
            size_t len = strlen(buffer);
            if (len > 0 && buffer[len - 1] == '\n') {
                buffer[len - 1] = '\0';
            }
        }
        
        tcsetattr(STDIN_FILENO, TCSANOW, &old);
        printf("\n");
    #endif
    
    buffer[i] = '\0';
}

/* Display a boxed message */
void screen_message(const char *title, const char *message) {
    printf("\n");
    printf("  +-------------------------------------------+\n");
    printf("  |  %-40s |\n", title);
    printf("  +-------------------------------------------+\n");
    printf("  |  %-40s |\n", message);
    printf("  +-------------------------------------------+\n");
    printf("\n");
}

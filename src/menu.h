/*
 * menu.h - Menu and User Interface Interface
 */

#ifndef MENU_H
#define MENU_H

#include "types.h"

/* Display Methods */
void menu_welcome(void);
char menu_main(void);
char menu_operations(Account *acc);
void screen_clear(void);
void screen_pause(void);
void screen_message(const char *title, const char *message);

/* Input Methods */
int input_get_int(const char *prompt, int min, int max);
float input_get_float(const char *prompt, float min);
void input_get_string(const char *prompt, char *buffer, int max_len);
void input_get_password(const char *prompt, char *buffer, int max_len);

#endif /* MENU_H */

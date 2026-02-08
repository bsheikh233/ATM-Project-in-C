/*
 * account.h - Account Management Interface
 */

#ifndef ACCOUNT_H
#define ACCOUNT_H

#include "types.h"

/* Initialize the bank system */
void bank_init(Bank *bank);

/* Account Management */
int account_create(Bank *bank, const char *username, const char *password, float initial_deposit);
int account_login(Bank *bank, const char *username, const char *password);
void account_logout(Bank *bank);
int account_exists(Bank *bank, const char *username);

/* Account Access */
Account* account_get_current(Bank *bank);
Account* account_get_by_id(Bank *bank, int id);

#endif /* ACCOUNT_H */

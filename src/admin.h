/*
 * admin.h - Admin Console Interface
 */

#ifndef ADMIN_H
#define ADMIN_H

#include "types.h"

/* Admin Configuration */
#define ADMIN_PASSWORD "admin123"

/* Admin Operations */
int admin_login(const char *password);
void admin_console(Bank *bank);

/* Reports */
void admin_transaction_report(Bank *bank);
void admin_balance_report(Bank *bank);
void admin_all_accounts(Bank *bank);

#endif /* ADMIN_H */

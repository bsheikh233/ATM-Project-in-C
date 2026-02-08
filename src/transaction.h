/*
 * transaction.h - Transaction Management Interface
 */

#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "types.h"

/* Transaction Operations */
int transaction_deposit(Account *acc, float amount);
int transaction_withdraw(Account *acc, float amount);
int transaction_validate_withdrawal(Account *acc, float amount);

/* Reporting */
void transaction_show_history(Account *acc);
void transaction_show_extremes(Account *acc);
void transaction_show_denomination(int amount);

#endif /* TRANSACTION_H */

#ifndef DATABASE_H
#define DATABASE_H

#include <mariadb/mysql.h>

MYSQL *connectDatabase(void);
void closeDatabase(MYSQL *conn);

void addTransaction(MYSQL *conn, const char *type);
void viewTransactions(MYSQL *conn);
void categoryWiseChart(MYSQL *conn);
void totalIncomeExpenses(MYSQL *conn);
void remainingBalance(MYSQL *conn);
void monthlyReport(MYSQL *conn);
void annualReport(MYSQL *conn);

#endif
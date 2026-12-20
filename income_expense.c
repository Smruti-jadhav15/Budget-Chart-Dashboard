#include <stdio.h>
#include <stdlib.h>
#include "database.h"

void totalIncomeExpenses(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    const char *query =
        "SELECT "
        "SUM(CASE WHEN type = 'Salary' THEN amount ELSE 0 END), "
        "SUM(CASE WHEN type = 'Dividend' THEN amount ELSE 0 END), "
        "SUM(CASE WHEN type = 'Commission' THEN amount ELSE 0 END), "
        "SUM(CASE WHEN type = 'Expense' THEN amount ELSE 0 END) "
        "FROM transactions";

    if (mysql_query(conn, query))
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve data!\n");
        return;
    }

    row = mysql_fetch_row(result);

    printf("\n====================================\n");
    printf("       INCOME AND EXPENSE SUMMARY\n");
    printf("====================================\n");

    printf("\nTotal Salary      : Rs. %s", row[0] ? row[0] : "0");
    printf("\nTotal Dividend    : Rs. %s", row[1] ? row[1] : "0");
    printf("\nTotal Commission  : Rs. %s", row[2] ? row[2] : "0");
    printf("\n------------------------------------\n");

    double salary = row[0] ? atof(row[0]) : 0;
    double dividend = row[1] ? atof(row[1]) : 0;
    double commission = row[2] ? atof(row[2]) : 0;
    double expenses = row[3] ? atof(row[3]) : 0;

    double totalIncome = salary + dividend + commission;

    printf("\nTotal Income      : Rs. %.2f", totalIncome);
    printf("\nTotal Expenses    : Rs. %.2f", expenses);

    printf("\n====================================\n");

    mysql_free_result(result);
}
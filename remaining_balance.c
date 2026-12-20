#include <stdio.h>
#include <stdlib.h>
#include "database.h"

void remainingBalance(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    const char *query =
        "SELECT "
        "SUM(CASE WHEN type IN "
        "('Salary','Dividend','Commission') "
        "THEN amount ELSE 0 END), "
        "SUM(CASE WHEN type = 'Expense' "
        "THEN amount ELSE 0 END) "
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

    double income = row[0] ? atof(row[0]) : 0;
    double expenses = row[1] ? atof(row[1]) : 0;
    double balance = income - expenses;

    printf("\n====================================\n");
    printf("          REMAINING BALANCE\n");
    printf("====================================\n");

    printf("\nTotal Income   : Rs. %.2f", income);
    printf("\nTotal Expenses : Rs. %.2f", expenses);
    printf("\n------------------------------------\n");
    printf("\nRemaining Balance: Rs. %.2f\n", balance);

    printf("\n====================================\n");

    mysql_free_result(result);
}
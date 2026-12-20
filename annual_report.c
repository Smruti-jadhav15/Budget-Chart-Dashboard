#include <stdio.h>
#include <stdlib.h>
#include "database.h"

void annualReport(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;
    int year;
    char query[500];

    printf("\nEnter year (YYYY): ");
    scanf("%d", &year);

    if (year < 2000 || year > 2100)
    {
        printf("Invalid year!\n");
        return;
    }

    snprintf(query, sizeof(query),
        "SELECT "
        "SUM(CASE WHEN type IN "
        "('Salary','Dividend','Commission') "
        "THEN amount ELSE 0 END), "
        "SUM(CASE WHEN type = 'Expense' "
        "THEN amount ELSE 0 END) "
        "FROM transactions "
        "WHERE YEAR(transaction_date) = %d",
        year);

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

    printf("\n====================================\n");
    printf("          ANNUAL BUDGET REPORT\n");
    printf("====================================\n");

    printf("\nYear           : %d", year);
    printf("\nTotal Income   : Rs. %.2f", income);
    printf("\nTotal Expenses : Rs. %.2f", expenses);
    printf("\nRemaining      : Rs. %.2f",
           income - expenses);

    printf("\n====================================\n");

    mysql_free_result(result);
}
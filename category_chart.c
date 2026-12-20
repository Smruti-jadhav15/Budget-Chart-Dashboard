#include <stdio.h>
#include <stdlib.h>
#include "database.h"

void categoryWiseChart(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;
    double amount;
    int stars;
    int i;

    const char *query =
        "SELECT category, SUM(amount) "
        "FROM transactions "
        "WHERE type = 'Expense' "
        "GROUP BY category "
        "ORDER BY SUM(amount) DESC";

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

    printf("\n================================================\n");
    printf("             CATEGORY-WISE SPENDING\n");
    printf("================================================\n");

    printf("%-15s %-15s %s\n",
           "CATEGORY", "AMOUNT", "CHART");

    printf("------------------------------------------------\n");

    if (mysql_num_rows(result) == 0)
    {
        printf("No expenses found!\n");
    }

    while ((row = mysql_fetch_row(result)))
    {
        amount = atof(row[1]);
        stars = (int)(amount / 500);

        if (stars < 1 && amount > 0)
            stars = 1;

        printf("%-15s Rs. %-10.2f [",
               row[0], amount);

        for (i = 0; i < stars; i++)
        {
            printf("*");
        }

        printf("]\n");
    }

    printf("================================================\n");
    printf("\nEach * represents Rs. 500 in spending.\n");

    mysql_free_result(result);
}
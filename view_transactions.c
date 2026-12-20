#include <stdio.h>
#include "database.h"

void viewTransactions(MYSQL *conn)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    const char *query =
        "SELECT id, type, category, amount, "
        "description, transaction_date "
        "FROM transactions ORDER BY transaction_date DESC";

    if (mysql_query(conn, query))
    {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to retrieve transactions.\n");
        return;
    }

    printf("\n========== ALL TRANSACTIONS ==========\n");

    if (mysql_num_rows(result) == 0)
    {
        printf("No transactions found.\n");
    }

    while ((row = mysql_fetch_row(result)))
    {
        printf("\nTransaction ID : %s", row[0]);
        printf("\nType           : %s", row[1]);
        printf("\nCategory       : %s", row[2]);
        printf("\nAmount         : Rs. %s", row[3]);
        printf("\nDescription    : %s",
               row[4] ? row[4] : "N/A");
        printf("\nDate           : %s\n", row[5]);
        printf("--------------------------------------\n");
    }

    mysql_free_result(result);
}
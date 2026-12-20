#include <stdio.h>
#include <string.h>
#include "database.h"

void addTransaction(MYSQL *conn, const char *type)
{
    char category[50];
    char description[200];
    char date[11];
    char query[1000];
    char safeCategory[101];
    char safeDescription[401];
    double amount;

    printf("\nEnter category: ");
    scanf(" %49[^\n]", category);

    printf("Enter amount: ");
    if (scanf("%lf", &amount) != 1 || amount <= 0)
    {
        printf("Invalid amount!\n");
        return;
    }

    printf("Enter description: ");
    scanf(" %199[^\n]", description);

    printf("Enter date (YYYY-MM-DD): ");
    scanf("%10s", date);

    if (strlen(date) != 10 ||
        date[4] != '-' || date[7] != '-')
    {
        printf("Invalid date format!\n");
        return;
    }

    mysql_real_escape_string(conn, safeCategory,
                             category, strlen(category));

    mysql_real_escape_string(conn, safeDescription,
                             description, strlen(description));

    snprintf(query, sizeof(query),
        "INSERT INTO transactions "
        "(type, category, amount, description, transaction_date) "
        "VALUES ('%s','%s',%.2f,'%s','%s')",
        type, safeCategory, amount, safeDescription, date);

    if (mysql_query(conn, query) == 0)
    {
        printf("\nTransaction saved successfully!\n");
    }
    else
    {
        printf("\nError: %s\n", mysql_error(conn));
    }
}
#include <stdio.h>
#include <stdlib.h>
#include "database.h"

MYSQL *connectDatabase(void)
{
    MYSQL *conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return NULL;
    }
    const char *password = getenv("DB_PASSWORD");

    if (password == NULL || password[0] == '\0')
    {
        printf("DB_PASSWORD environment variable is not set!\n");
        mysql_close(conn);
        return NULL;
    }
    
    if (mysql_real_connect(
            conn,
            "localhost",
            "root",
            password,
            "budget_dashboard",
            3306,
            NULL,
            0) == NULL)
    {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return NULL;
    }

    printf("MySQL Database Connected Successfully!\n");

    return conn;
}
void closeDatabase(MYSQL *conn)
{
    if (conn != NULL)
    {
        mysql_close(conn);
    }
}

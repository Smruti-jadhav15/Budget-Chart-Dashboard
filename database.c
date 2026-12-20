#include <stdio.h>
#include "database.h"

MYSQL *connectDatabase(void)
{
    MYSQL *conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return NULL;
    }

    if (mysql_real_connect(
            conn,
            "localhost",
            "root",
            "Sam2808",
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
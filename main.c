#include <stdio.h>
#include "database.h"

void displayMenu()
{
    printf("\n");
    printf("============================================\n");
    printf("          BUDGET CHART DASHBOARD\n");
    printf("============================================\n");
    printf("       PERSONAL INCOME & EXPENSE MANAGER\n");
    printf("--------------------------------------------\n");
    printf("  1.  Add Income\n");
    printf("  2.  Add Expense\n");
    printf("  3.  View All Transactions\n");
    printf("  4.  Category-wise Spending Chart\n");
    printf("  5.  Total Income and Expenses\n");
    printf("  6.  Remaining Balance\n");
    printf("  7.  Monthly Budget Report\n");
    printf("  8.  Annual Budget Report\n");
    printf("  9.  Exit\n");
    printf("--------------------------------------------\n");
    printf(" Enter your choice: ");
}

int main()
{
    MYSQL *conn;
    int choice;

    conn = connectDatabase();

    if (conn == NULL)
    {
        printf("Database connection failed!\n");
        return 1;
    }

    printf("\nWelcome to Budget Chart Dashboard!\n");

    do
    {
        displayMenu();

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Enter a number.\n");
            while (getchar() != '\n');
            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
            {
                int incomeChoice;

                printf("\n--- SELECT INCOME TYPE ---\n");
                printf("1. Salary\n");
                printf("2. Dividend\n");
                printf("3. Commission\n");
                printf("Select income type: ");

                if (scanf("%d", &incomeChoice) != 1)
                {
                    printf("Invalid income choice!\n");
                    while (getchar() != '\n');
                    break;
                }

                if (incomeChoice == 1)
                    addTransaction(conn, "Salary");
                else if (incomeChoice == 2)
                    addTransaction(conn, "Dividend");
                else if (incomeChoice == 3)
                    addTransaction(conn, "Commission");
                else
                    printf("Invalid income type!\n");

                break;
            }

            case 2:
                addTransaction(conn, "Expense");
                break;

            case 3:
                viewTransactions(conn);
                break;

            case 4:
                categoryWiseChart(conn);
                break;

            case 5:
                totalIncomeExpenses(conn);
                break;

            case 6:
                remainingBalance(conn);
                break;

            case 7:
                monthlyReport(conn);
                break;

            case 8:
                annualReport(conn);
                break;

            case 9:
                printf("\n============================================\n");
                printf(" Thank you for using Budget Chart Dashboard!\n");
                printf("============================================\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 9);

    closeDatabase(conn);

    return 0;
}
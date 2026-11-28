
#include <stdio.h>
#include "stocks.h"

int main() {
    int choice;

    initializeMarket();

    printf("\n====================================\n");
    printf("     STOCK MARKET SIMULATOR\n");
    printf("====================================\n");

    printf("Welcome to Virtual Stock Trading!\n");

    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. View Stock Market\n");
        printf("2. Buy Stocks\n");
        printf("3. Sell Stocks\n");
        printf("4. View Portfolio\n");
        printf("5. Check Account Balance\n");
        printf("6. Transaction History\n");
        printf("7. Update Stock Prices\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);

            continue;
        }

        switch (choice) {
            case 1:
                displayStocks();
                break;

            case 2:
                buyStock();
                break;

            case 3:
                sellStock();
                break;

            case 4:
                displayPortfolio();
                break;

            case 5:
                displayBalance();
                break;

            case 6:
                displayHistory();
                break;

            case 7:
                updatePrices();
                printf("Stock prices updated successfully!\n");
                break;

            case 8:
                saveData();
                printf("\nThank you for using Stock Market Simulator!\n");
                printf("Your data has been saved.\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 8);

    return 0;
}



#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "stocks.h"

Stock market[TOTAL_STOCKS] = {
    {"Reliance Industries", "RELIANCE", 1450, 0, 0},
    {"TCS", "TCS", 3200, 0, 0},
    {"Infosys", "INFY", 1500, 0, 0},
    {"HDFC Bank", "HDFCBANK", 1700, 0, 0},
    {"ITC", "ITC", 450, 0, 0},
    {"Wipro", "WIPRO", 550, 0, 0},
    {"Tata Motors", "TATAMOTORS", 800, 0, 0}
};

float balance = 100000.0;

void initializeMarket() {
    srand((unsigned int)time(NULL));
    loadData();
    updatePrices();
}

void loadData() {
    FILE *fp = fopen("account.txt", "r");

    if (fp == NULL) {
        return;
    }

    fscanf(fp, "%f", &balance);

    for (int i = 0; i < TOTAL_STOCKS; i++) {
        fscanf(fp, "%d %f",
               &market[i].quantity,
               &market[i].avgPrice);
    }

    fclose(fp);
}

void saveData() {
    FILE *fp = fopen("account.txt", "w");

    if (fp == NULL) {
        printf("Error saving account data!\n");
        return;
    }

    fprintf(fp, "%.2f\n", balance);

    for (int i = 0; i < TOTAL_STOCKS; i++) {
        fprintf(fp, "%d %.2f\n",
                market[i].quantity,
                market[i].avgPrice);
    }

    fclose(fp);
}

void updatePrices() {
    for (int i = 0; i < TOTAL_STOCKS; i++) {
        float change = ((rand() % 601) - 300) / 10000.0;
        market[i].price *= (1 + change);

        if (market[i].price < 1) {
            market[i].price = 1;
        }
    }

    saveData();
}

void displayStocks() {
    printf("\n========== STOCK MARKET ==========\n");

    printf("%-20s %-12s %-12s\n",
           "Company", "Symbol", "Price");

    for (int i = 0; i < TOTAL_STOCKS; i++) {
        printf("%-20s %-12s Rs. %.2f\n",
               market[i].name,
               market[i].symbol,
               market[i].price);
    }
}

void buyStock() {
    int choice, qty;

    displayStocks();

    printf("\nEnter stock number (1-7): ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return;
    }

    if (choice < 1 || choice > TOTAL_STOCKS) {
        printf("Invalid stock selection!\n");
        return;
    }

    printf("Enter quantity: ");
    if (scanf("%d", &qty) != 1 || qty <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    int i = choice - 1;
    float cost = market[i].price * qty;

    if (cost > balance) {
        printf("Insufficient balance!\n");
        return;
    }

    float oldValue = market[i].avgPrice *
                     market[i].quantity;

    balance -= cost;

    market[i].quantity += qty;

    market[i].avgPrice =
        (oldValue + cost) / market[i].quantity;

    printf("\nPurchase successful!\n");
    printf("Shares purchased: %d\n", qty);
    printf("Amount paid: Rs. %.2f\n", cost);

    FILE *fp = fopen("transactions.txt", "a");

    if (fp != NULL) {
        fprintf(fp, "BOUGHT %d shares of %s for Rs. %.2f\n",
                qty, market[i].symbol, cost);
        fclose(fp);
    }

    saveData();
}

void sellStock() {
    int choice, qty;

    displayPortfolio();

    printf("\nEnter stock number (1-7): ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input!\n");
        return;
    }

    if (choice < 1 || choice > TOTAL_STOCKS) {
        printf("Invalid stock selection!\n");
        return;
    }

    int i = choice - 1;

    if (market[i].quantity == 0) {
        printf("You do not own this stock!\n");
        return;
    }

    printf("Enter quantity to sell: ");

    if (scanf("%d", &qty) != 1 || qty <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    if (qty > market[i].quantity) {
        printf("You do not have enough shares!\n");
        return;
    }

    float revenue = market[i].price * qty;

    balance += revenue;
    market[i].quantity -= qty;

    if (market[i].quantity == 0) {
        market[i].avgPrice = 0;
    }

    printf("\nShares sold successfully!\n");
    printf("Amount received: Rs. %.2f\n", revenue);

    FILE *fp = fopen("transactions.txt", "a");

    if (fp != NULL) {
        fprintf(fp, "SOLD %d shares of %s for Rs. %.2f\n",
                qty, market[i].symbol, revenue);
        fclose(fp);
    }

    saveData();
}

void displayPortfolio() {
    float investment = 0;
    float currentValue = 0;

    printf("\n========== MY PORTFOLIO ==========\n");

    printf("%-12s %-10s %-12s %-12s\n",
           "Symbol", "Quantity", "Invested", "Value");

    for (int i = 0; i < TOTAL_STOCKS; i++) {
        if (market[i].quantity > 0) {
            float invested =
                market[i].avgPrice * market[i].quantity;

            float value =
                market[i].price * market[i].quantity;

            investment += invested;
            currentValue += value;

            printf("%-12s %-10d Rs.%-9.2f Rs.%-9.2f\n",
                   market[i].symbol,
                   market[i].quantity,
                   invested,
                   value);
        }
    }

    printf("\nTotal Investment: Rs. %.2f\n", investment);
    printf("Current Value: Rs. %.2f\n", currentValue);
    printf("Unrealized Profit/Loss: Rs. %.2f\n",
           currentValue - investment);
}

void displayBalance() {
    printf("\n========== ACCOUNT BALANCE ==========\n");
    printf("Available Cash: Rs. %.2f\n", balance);
}

void displayHistory() {
    FILE *fp = fopen("transactions.txt", "r");
    char line[200];

    printf("\n========== TRANSACTION HISTORY ==========\n");

    if (fp == NULL) {
        printf("No transactions found.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    fclose(fp);
}


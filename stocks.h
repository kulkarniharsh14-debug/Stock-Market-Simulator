

#ifndef STOCKS_H
#define STOCKS_H

#define TOTAL_STOCKS 7

typedef struct {
    char name[30];
    char symbol[15];
    float price;
    int quantity;
    float avgPrice;
} Stock;

extern Stock market[TOTAL_STOCKS];
extern float balance;

void initializeMarket();
void loadData();
void saveData();
void updatePrices();
void displayStocks();
void buyStock();
void sellStock();
void displayPortfolio();
void displayBalance();
void displayHistory();

#endif

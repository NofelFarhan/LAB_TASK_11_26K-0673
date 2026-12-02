#include <stdio.h>

typedef struct {
    char customerName[30];
    int cardNumber, cupsBought;
    float totalSpent;
} LoyaltyCard;

void printCard(LoyaltyCard c) {
    printf("\n============================\n");
    printf("       BREW HAVEN CARD\n");
    printf("============================\n");
    printf("Name: %s\nCard #: %d\nCups: %d\nSpent: Rs. %.2f\n",
           c.customerName, c.cardNumber, c.cupsBought, c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main() {
    LoyaltyCard first, second;
    int extraCups, bonus;

    printf("Enter first customer name, card number, cups and total spent:\n");
    scanf(" %29[^\n]", first.customerName);
    scanf("%d%d%f", &first.cardNumber, &first.cupsBought, &first.totalSpent);

    printf("Enter second customer name, card number, cups and total spent:\n");
    scanf(" %29[^\n]", second.customerName);
    scanf("%d%d%f", &second.cardNumber, &second.cupsBought, &second.totalSpent);

    if (first.cupsBought > second.cupsBought)
        printf("%s bought more cups.\n", first.customerName);
    else if (second.cupsBought > first.cupsBought)
        printf("%s bought more cups.\n", second.customerName);
    else
        printf("Both customers bought the same number of cups.\n");

    printCard(first);
    printCard(second);

    if (first.cupsBought > 0)
        printf("%s average per cup: Rs. %.2f\n", first.customerName,
               first.totalSpent / first.cupsBought);
    if (second.cupsBought > 0)
        printf("%s average per cup: Rs. %.2f\n", second.customerName,
               second.totalSpent / second.cupsBought);

    printf("\nCustomer tiers:\n");
    switch (first.cupsBought < 10 ? 0 : first.cupsBought < 25 ? 1 : first.cupsBought < 50 ? 2 : 3) {
        case 0: printf("%s: Bronze\n", first.customerName); break;
        case 1: printf("%s: Silver\n", first.customerName); break;
        case 2: printf("%s: Gold\n", first.customerName); break;
        default: printf("%s: Platinum\n", first.customerName);
    }
    switch (second.cupsBought < 10 ? 0 : second.cupsBought < 25 ? 1 : second.cupsBought < 50 ? 2 : 3) {
        case 0: printf("%s: Bronze\n", second.customerName); break;
        case 1: printf("%s: Silver\n", second.customerName); break;
        case 2: printf("%s: Gold\n", second.customerName); break;
        default: printf("%s: Platinum\n", second.customerName);
    }

    printf("\nEnter extra cups and price per cup for first customer: ");
    {
        float price;
        scanf("%d%f", &extraCups, &price);
        addCups(&first, extraCups, price);
    }

    printf("Enter extra cups for second customer and price per cup: ");
    {
        float price;
        scanf("%d%f", &extraCups, &price);
        addCups(&second, extraCups, price);
    }

    bonus = 0;
    {
        int cupsLeft = first.cupsBought;
        while (cupsLeft >= 10) { cupsLeft -= 10; bonus++; }
    }
    first.cupsBought += bonus; /* one free cup for every ten purchased */
    bonus = 0;
    {
        int cupsLeft = second.cupsBought;
        while (cupsLeft >= 10) { cupsLeft -= 10; bonus++; }
    }
    second.cupsBought += bonus;

    printf("\nUpdated cards:\n");
    printCard(first);
    printCard(second);
    return 0;
}

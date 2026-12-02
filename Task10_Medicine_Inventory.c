#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct Date { int month, year; };
typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    struct Date expiry;
} Medicine;

int sameName(char a[], char b[]) {
    int i = 0;
    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i] == b[i];
}
int main() {
    Medicine *stock = NULL, *bigger, temp;
    int count = 0, choice, i, j, quantity, currentMonth, currentYear, found;
    char name[40];
    float totalValue, highestValue;
    int highestIndex;
    while (1) {
        printf("\n1 Add  2 Remove  3 Sell  4 Restock  5 Search  6 Report  0 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice == 1) {
            printf("Medicine name: "); scanf(" %39[^\n]", name);
            for (i = 0; i < count; i++) if (sameName(stock[i].medicineName, name)) break;
            if (i < count) { printf("Medicine already exists.\n"); continue; }
            bigger = realloc(stock, (count + 1) * sizeof(Medicine));
            if (!bigger) break;
            stock = bigger;
            strcpy(stock[count].medicineName, name);
            printf("Quantity, unit price, reorder level: ");
            scanf("%d%f%d", &stock[count].quantityAvailable, &stock[count].unitPrice, &stock[count].reorderLevel);
            printf("Expiry month and year: "); scanf("%d%d", &stock[count].expiry.month, &stock[count].expiry.year);
            count++;
        } else if (choice == 2) {
            printf("Medicine name to remove: "); scanf(" %39[^\n]", name);
            for (i = 0; i < count; i++) if (sameName(stock[i].medicineName, name)) break;
            if (i == count) printf("Medicine not found.\n");
            else {
                for (j = i; j < count - 1; j++) stock[j] = stock[j + 1];
                count--;
                if (count == 0) { free(stock); stock = NULL; }
                else { bigger = realloc(stock, count * sizeof(Medicine)); if (bigger) stock = bigger; }
                printf("Medicine removed.\n");
            }
        } else if (choice == 3 || choice == 4) {
            printf("Medicine name: "); scanf(" %39[^\n]", name);
            for (i = 0; i < count; i++) if (sameName(stock[i].medicineName, name)) break;
            if (i == count) { printf("Medicine not found.\n"); continue; }
            printf("Quantity: "); scanf("%d", &quantity);
            if (quantity <= 0) continue;
            if (choice == 3) {
                if (quantity > stock[i].quantityAvailable) printf("Not enough stock.\n");
                else {
                    stock[i].quantityAvailable -= quantity;
                    printf("Bill amount: Rs. %.2f\n", quantity * stock[i].unitPrice);
                }
            } else stock[i].quantityAvailable += quantity;
        } else if (choice == 5) {
            printf("Medicine name: "); scanf(" %39[^\n]", name);
            for (i = 0; i < count; i++) if (sameName(stock[i].medicineName, name)) break;
            if (i == count) printf("Medicine not found.\n");
            else printf("%s | Quantity: %d | Price: %.2f | Reorder: %d | Expiry: %02d/%d\n",
                stock[i].medicineName, stock[i].quantityAvailable, stock[i].unitPrice,
                stock[i].reorderLevel, stock[i].expiry.month, stock[i].expiry.year);
        } else if (choice == 6) {
            printf("Current month and year: "); scanf("%d%d", &currentMonth, &currentYear);
            totalValue = 0; highestValue = -1; highestIndex = -1;
            printf("\nMEDICINE              QTY   VALUE       EXPIRY       STATUS\n");
            for (i = 0; i < count; i++) {
                float value = stock[i].quantityAvailable * stock[i].unitPrice;
                int monthsLeft = (stock[i].expiry.year - currentYear) * 12 +
                                 stock[i].expiry.month - currentMonth;
                totalValue += value;
                if (value > highestValue) { highestValue = value; highestIndex = i; }
                printf("%-21s %-5d Rs.%-8.2f %02d/%d ", stock[i].medicineName,
                    stock[i].quantityAvailable, value, stock[i].expiry.month, stock[i].expiry.year);
                if (monthsLeft < 0) printf("EXPIRED");
                else if (monthsLeft <= 3) printf("Expires within 3 months");
                if (stock[i].quantityAvailable < stock[i].reorderLevel) printf(" LOW STOCK");
                printf("\n");
            }
            printf("Total inventory value: Rs. %.2f\n", totalValue);
            if (highestIndex >= 0)
                printf("Highest stock value: %s (Rs. %.2f)\n",
                    stock[highestIndex].medicineName, highestValue);
        }
    }
    if (count > 0) {
        printf("\nFinal inventory:\n");
        for (i = 0; i < count; i++)
            printf("%s | Quantity: %d | Unit price: Rs. %.2f\n",
                stock[i].medicineName, stock[i].quantityAvailable, stock[i].unitPrice);
    }
    free(stock);
    return 0;
}

#include <stdio.h>

struct Address {
    char street[40], city[30], postalCode[10];
};
struct TimeStamp {
    int hour, minute, second;
};
struct PizzaOrder {
    int orderID;
    char customerName[30];
    struct Address address;
    struct TimeStamp orderTime, deliveryTime;
    char pizzaSize;
    float price;
};

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\nFIELD              ORDER 1              ORDER 2\n");
    printf("Customer           %-20s %-20s\n", a->customerName, b->customerName);
    printf("City               %-20s %-20s\n", a->address.city, b->address.city);
    printf("Street             %-20s %-20s\n", a->address.street, b->address.street);
    printf("Price              %-20.2f %-20.2f\n", a->price, b->price);
    printf("Pizza size         %-20c %-20c\n", a->pizzaSize, b->pizzaSize);
}

int main() {
    struct PizzaOrder order[2];
    int i, j, seconds1, seconds2, minutes;
    for (i = 0; i < 2; i++) {
        printf("\nOrder %d ID: ", i + 1); scanf("%d", &order[i].orderID);
        printf("Customer name: "); scanf(" %29[^\n]", order[i].customerName);
        printf("Street: "); scanf(" %39[^\n]", order[i].address.street);
        printf("City: "); scanf(" %29[^\n]", order[i].address.city);
        printf("Postal code: "); scanf("%9s", order[i].address.postalCode);
        printf("Order time (hour minute second): ");
        scanf("%d%d%d", &order[i].orderTime.hour, &order[i].orderTime.minute, &order[i].orderTime.second);
        printf("Pizza size (S/M/L) and price: ");
        scanf(" %c%f", &order[i].pizzaSize, &order[i].price);
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; order[0].address.city[j] && order[1].address.city[j]; j++) {
            if (order[0].address.city[j] != order[1].address.city[j]) break;
        }
    }
    if (order[0].address.city[j] < order[1].address.city[j])
        printf("\n%s comes first alphabetically.\n", order[0].address.city);
    else
        printf("\n%s comes first alphabetically (or both are equal).\n", order[1].address.city);

    for (i = 0; i < 2; i++) {
        int valid = 1;
        j = 0;
        while (order[i].address.postalCode[j]) {
            if (order[i].address.postalCode[j] < '0' || order[i].address.postalCode[j] > '9')
                valid = 0;
            j++;
        }
        printf("Order %d postal code: %s\n", i + 1, valid ? "Valid" : "Invalid");
    }

    seconds1 = order[0].orderTime.hour * 3600 + order[0].orderTime.minute * 60 + order[0].orderTime.second;
    seconds2 = order[1].orderTime.hour * 3600 + order[1].orderTime.minute * 60 + order[1].orderTime.second;
    if (seconds1 < seconds2) printf("Order %d was placed earlier.\n", order[0].orderID);
    else printf("Order %d was placed earlier (or at the same time).\n", order[1].orderID);

    printf("\nBefore swap: %s and %s\n", order[0].customerName, order[1].customerName);
    swapOrders(&order[0], &order[1]);
    printf("After swap: %s and %s\n", order[0].customerName, order[1].customerName);

    for (i = 0; i < 2; i++) {
        do {
            printf("Minutes to add to order %d (1-120): ", order[i].orderID);
            scanf("%d", &minutes);
        } while (minutes < 1 || minutes > 120);

        order[i].deliveryTime = order[i].orderTime;
        order[i].deliveryTime.minute += minutes;
        while (order[i].deliveryTime.minute >= 60) {
            order[i].deliveryTime.minute -= 60;
            order[i].deliveryTime.hour++;
        }
        if (order[i].deliveryTime.hour >= 24) {
            order[i].deliveryTime.hour %= 24;
            printf("Next day delivery for order %d\n", order[i].orderID);
        }
    }

    printComparison(&order[0], &order[1]);
    if (order[0].price > order[1].price)
        printf("Order %d costs Rs. %.2f more.\n", order[0].orderID, order[0].price - order[1].price);
    else
        printf("Order %d costs Rs. %.2f more (or equal).\n", order[1].orderID, order[1].price - order[0].price);
    return 0;
}

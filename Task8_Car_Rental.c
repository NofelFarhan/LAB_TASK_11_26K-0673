#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char customerName[50];
    char carType, unit;
    int duration;
    float totalCost;
} Rental;

int main() {
    Rental *rentals = NULL, *bigger;
    int count = 0, choice, i, j, hours, highestHours = 0, highestIndex = 0;
    int fleetE = 5, fleetS = 5, fleetL = 3;
    float rate, discount, tax, subtotal, revenue = 0, totalHours = 0;
    float typeRevenueE = 0, typeRevenueS = 0, typeRevenueL = 0;
    while (1) {
        printf("\n1 Add rental  2 Daily report  0 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice == 1) {
            Rental newRental;
            printf("Customer name: "); scanf(" %49[^\n]", newRental.customerName);
            printf("Car type E=Economy S=Sedan L=Luxury: "); scanf(" %c", &newRental.carType);
            printf("Duration and unit H=hours D=days: "); scanf("%d %c", &newRental.duration, &newRental.unit);
            if (newRental.duration <= 0) { printf("Invalid duration.\n"); continue; }
            if (newRental.carType == 'E' && fleetE > 0) { rate = newRental.unit == 'D' ? 8000 : 500; fleetE--; }
            else if (newRental.carType == 'S' && fleetS > 0) { rate = newRental.unit == 'D' ? 12000 : 750; fleetS--; }
            else if (newRental.carType == 'L' && fleetL > 0) { rate = newRental.unit == 'D' ? 20000 : 1200; fleetL--; }
            else { printf("No car of this type is available.\n"); continue; }
            hours = newRental.unit == 'D' ? newRental.duration * 24 : newRental.duration;
            subtotal = newRental.unit == 'D' ? newRental.duration * rate : newRental.duration * rate;
            discount = hours > 7 * 24 ? subtotal * 0.10f : hours > 3 * 24 ? subtotal * 0.05f : 0;
            tax = (subtotal - discount) * 0.16f;
            newRental.totalCost = subtotal - discount + tax;
            bigger = realloc(rentals, (count + 1) * sizeof(Rental));
            if (!bigger) break;
            rentals = bigger;
            rentals[count] = newRental;
            printf("\nINVOICE\nCustomer: %s\nDuration: %d %s\nRate: Rs. %.2f per %s\n",
                newRental.customerName, newRental.duration,
                newRental.unit == 'D' ? "days" : "hours", rate,
                newRental.unit == 'D' ? "day" : "hour");
            printf("Amount: Rs. %.2f\nDiscount: Rs. %.2f\nTax: Rs. %.2f\nTotal: Rs. %.2f\n",
                subtotal, discount, tax, newRental.totalCost);
            count++;
        } else if (choice == 2) {
            revenue = totalHours = typeRevenueE = typeRevenueS = typeRevenueL = 0;
            for (i = 0; i < count; i++) {
                Rental *ptr = &rentals[i];
                hours = ptr->unit == 'D' ? ptr->duration * 24 : ptr->duration;
                totalHours += hours;
                revenue += ptr->totalCost;
                if (hours > highestHours) { highestHours = hours; highestIndex = i; }
                if (ptr->carType == 'E') typeRevenueE += ptr->totalCost;
                else if (ptr->carType == 'S') typeRevenueS += ptr->totalCost;
                else typeRevenueL += ptr->totalCost;
            }
            printf("Total rental hours: %.0f\n", totalHours);
            if (count) {
                printf("Longest rental: %s (%d hours)\n", rentals[highestIndex].customerName, highestHours);
                printf("Average duration: %.2f hours\n", totalHours / count);
            }
            printf("Total revenue: Rs. %.2f\n", revenue);
            printf("Economy revenue: Rs. %.2f\nSedan revenue: Rs. %.2f\nLuxury revenue: Rs. %.2f\n",
                   typeRevenueE, typeRevenueS, typeRevenueL);
        }
    }
    free(rentals);
    return 0;
}

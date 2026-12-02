#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date { int day, month, year; };
typedef struct {
    char bookTitle[60], memberID[10];
    struct Date checkoutTime;
    int returnDueDays;
    struct Date dueDate;
} Checkout;

int leapYear(int year) {
    return (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0));
}
int daysInMonth(int month, int year) {
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (month == 2 && leapYear(year)) return 29;
    return days[month - 1];
}
void calculateDueDate(Checkout *c) {
    int i;
    c->dueDate = c->checkoutTime;
    for (i = 0; i < c->returnDueDays; i++) {
        c->dueDate.day++;
        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;
            if (c->dueDate.month > 12) { c->dueDate.month = 1; c->dueDate.year++; }
        }
    }
}
int dateNumber(struct Date d) {
    int year, total = d.day;
    for (year = 1; year < d.year; year++) total += leapYear(year) ? 366 : 365;
    for (year = 1; year < d.month; year++) total += daysInMonth(year, d.year);
    return total;
}
int main() {
    Checkout *books = NULL, *bigger;
    int count = 0, choice, i, j, sameMember, returnIndex;
    struct Date today;
    char member[10], title[60];
    while (1) {
        printf("\n1 Checkout  2 Return book  3 Report  0 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice == 1) {
            printf("Member ID: "); scanf("%9s", member);
            sameMember = 0;
            for (i = 0; i < count; i++) if (strcmp(books[i].memberID, member) == 0) sameMember++;
            if (sameMember >= 3) { printf("Member already has three books.\n"); continue; }
            bigger = realloc(books, (count + 1) * sizeof(Checkout));
            if (!bigger) break;
            books = bigger;
            printf("Book title: "); scanf(" %59[^\n]", books[count].bookTitle);
            strcpy(books[count].memberID, member);
            printf("Checkout date (day month year): ");
            scanf("%d%d%d", &books[count].checkoutTime.day, &books[count].checkoutTime.month, &books[count].checkoutTime.year);
            printf("Return period in days: "); scanf("%d", &books[count].returnDueDays);
            calculateDueDate(&books[count]);
            count++;
            printf("Book checked out.\n");
        } else if (choice == 2) {
            printf("Book title to return: "); scanf(" %59[^\n]", title);
            for (i = 0; i < count; i++) if (strcmp(books[i].bookTitle, title) == 0) break;
            if (i == count) printf("Book not found.\n");
            else {
                for (j = i; j < count - 1; j++) books[j] = books[j + 1];
                count--;
                if (count == 0) { free(books); books = NULL; }
                else { bigger = realloc(books, count * sizeof(Checkout)); if (bigger) books = bigger; }
                printf("Book returned.\n");
            }
        } else if (choice == 3) {
            printf("Today's date (day month year): "); scanf("%d%d%d", &today.day, &today.month, &today.year);
            printf("\nTITLE                         MEMBER     DUE DATE       STATUS\n");
            for (i = 0; i < count; i++) {
                int late = dateNumber(today) - dateNumber(books[i].dueDate);
                printf("%-29s %-10s %02d/%02d/%04d ",
                    books[i].bookTitle, books[i].memberID,
                    books[i].dueDate.day, books[i].dueDate.month, books[i].dueDate.year);
                if (late > 0) printf("OVERDUE - Fine Rs. %d\n", late * 20);
                else printf("On time\n");
            }
            for (i = 0; i < count; i++) {
                int alreadyShown = 0;
                for (j = 0; j < i; j++) if (strcmp(books[i].memberID, books[j].memberID) == 0) alreadyShown = 1;
                if (!alreadyShown) {
                    int total = 0;
                    for (j = 0; j < count; j++) if (strcmp(books[i].memberID, books[j].memberID) == 0) total++;
                    printf("Member %s currently has %d book(s).\n", books[i].memberID, total);
                }
            }
        }
    }
    free(books);
    return 0;
}

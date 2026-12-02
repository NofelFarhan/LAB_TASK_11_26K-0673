#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

int isValidRoll(const char *roll) {
    int i, length = strlen(roll);
    if (length < 6 || length > 12) return 0;
    for (i = 0; roll[i]; i++)
        if (!isalnum((unsigned char)roll[i])) return 0;
    return 1;
}
int sameRoll(char a[], char b[]) {
    int i = 0;
    while (a[i] && b[i]) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) return 0;
        i++;
    }
    return a[i] == b[i];
}
void makeSeats(Seat *students, int n, int capacity) {
    int i;
    for (i = 0; i < n; i++) {
        students[i].hallNumber = i / capacity + 1;
        sprintf(students[i].seatNumber, "H%d-S%02d", students[i].hallNumber, i % capacity + 1);
    }
}
int main() {
    Seat *students = NULL, temp;
    int count = 0, capacity, i, j, choice, removeIndex;
    char name[100], roll[15], searchRoll[15];
    printf("Seats in each hall: "); scanf("%d", &capacity);
    if (capacity < 1) return 0;

    while (1) {
        printf("\n1 Add student  2 Remove student  3 Search  4 Display  0 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 0) break;

        if (choice == 1) {
            printf("Student name: "); scanf(" %99[^\n]", name);
            printf("Roll number (6-12 letters/digits): "); scanf("%14s", roll);
            if (!isValidRoll(roll)) { printf("Invalid roll number.\n"); continue; }
            for (i = 0; i < count; i++)
                if (sameRoll(students[i].rollNumber, roll)) break;
            if (i < count) { printf("Duplicate roll number.\n"); continue; }

            Seat *bigger = realloc(students, (count + 1) * sizeof(Seat));
            if (!bigger) { printf("Memory allocation failed.\n"); break; }
            students = bigger;
            students[count].studentName = malloc(strlen(name) + 1);
            if (!students[count].studentName) break;
            strcpy(students[count].studentName, name);
            strcpy(students[count].rollNumber, roll);
            count++;
            /* Sort by roll number before assigning seats. */
            for (i = 0; i < count - 1; i++)
                for (j = i + 1; j < count; j++)
                    if (strcmp(students[i].rollNumber, students[j].rollNumber) > 0) {
                        temp = students[i]; students[i] = students[j]; students[j] = temp;
                    }
            makeSeats(students, count, capacity);
            printf("Student added.\n");
        } else if (choice == 2) {
            printf("Roll number to remove: "); scanf("%14s", searchRoll);
            for (i = 0; i < count; i++) if (sameRoll(students[i].rollNumber, searchRoll)) break;
            if (i == count) printf("Student not found.\n");
            else {
                free(students[i].studentName);
                for (j = i; j < count - 1; j++) students[j] = students[j + 1];
                count--;
                if (count == 0) { free(students); students = NULL; }
                else {
                    Seat *smaller = realloc(students, count * sizeof(Seat));
                    if (smaller) students = smaller;
                    makeSeats(students, count, capacity);
                }
                printf("Student removed.\n");
            }
        } else if (choice == 3) {
            printf("Roll number to search: "); scanf("%14s", searchRoll);
            for (i = 0; i < count; i++)
                if (sameRoll(students[i].rollNumber, searchRoll)) {
                    printf("%s - %s - Hall %d\n", students[i].studentName,
                           students[i].seatNumber, students[i].hallNumber); break;
                }
            if (i == count) printf("Student not found.\n");
        } else if (choice == 4) {
            makeSeats(students, count, capacity);
            for (i = 0; i < count; i++)
                printf("Hall %d | %-12s | %-14s | %s\n", students[i].hallNumber,
                       students[i].seatNumber, students[i].rollNumber, students[i].studentName);
        }
    }
    for (i = 0; i < count; i++) free(students[i].studentName);
    free(students);
    return 0;
}

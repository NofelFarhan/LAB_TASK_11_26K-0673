#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int hour, minute;
    float temperature;
} Reading;

int main() {
    Reading *readings = NULL, *larger;
    int count = 0, choice, hour, minute, i, j, highCount = 0, lowCount = 0;
    int highRun = 0, longestRun = 0, highIndex = 0, lowIndex = 0;
    float temperature, highLimit, lowLimit, sum = 0, highest, lowest;
    printf("High alert threshold: "); scanf("%f", &highLimit);
    printf("Low alert threshold: "); scanf("%f", &lowLimit);

    while (1) {
        printf("\n1 Add reading  2 Delete reading  3 Report  0 Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice == 1) {
            printf("Enter hour minute temperature: "); scanf("%d%d%f", &hour, &minute, &temperature);
            if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
                printf("Invalid time.\n"); continue;
            }
            if (count > 0) {
                int oldTime = readings[count-1].hour * 60 + readings[count-1].minute;
                if (hour * 60 + minute < oldTime) { printf("Time is earlier than previous reading.\n"); continue; }
            }
            larger = realloc(readings, (count + 1) * sizeof(Reading));
            if (!larger) { printf("Memory error.\n"); break; }
            readings = larger;
            readings[count].hour = hour;
            readings[count].minute = minute;
            readings[count].temperature = temperature;
            count++;
        } else if (choice == 2) {
            printf("Reading number to delete (1-%d): ", count); scanf("%d", &i);
            if (i < 1 || i > count) { printf("Invalid number.\n"); continue; }
            for (j = i - 1; j < count - 1; j++) readings[j] = readings[j + 1];
            count--;
            if (count == 0) { free(readings); readings = NULL; }
            else {
                larger = realloc(readings, count * sizeof(Reading));
                if (larger) readings = larger;
            }
        } else if (choice == 3) {
            if (count == 0) { printf("No readings available.\n"); continue; }
            highest = lowest = readings[0].temperature;
            highIndex = lowIndex = 0; sum = 0;
            highCount = lowCount = highRun = longestRun = 0;
            for (i = 0; i < count; i++) {
                sum += readings[i].temperature;
                if (readings[i].temperature > highest) { highest = readings[i].temperature; highIndex = i; }
                if (readings[i].temperature < lowest) { lowest = readings[i].temperature; lowIndex = i; }
                if (readings[i].temperature > highLimit) {
                    highCount++; highRun++;
                    if (highRun > longestRun) longestRun = highRun;
                } else highRun = 0;
                if (readings[i].temperature < lowLimit) lowCount++;
                if (i > 0 && (readings[i].temperature - readings[i-1].temperature > 5 ||
                              readings[i-1].temperature - readings[i].temperature > 5))
                    printf("Sudden change between readings %d and %d.\n", i, i + 1);
            }
            printf("\nTIME     TEMP\n");
            for (i = 0; i < count; i++)
                printf("%02d:%02d   %.2f C\n", readings[i].hour, readings[i].minute, readings[i].temperature);
            printf("Highest: %.2f C at %02d:%02d\n", highest, readings[highIndex].hour, readings[highIndex].minute);
            printf("Lowest: %.2f C at %02d:%02d\n", lowest, readings[lowIndex].hour, readings[lowIndex].minute);
            printf("High alerts: %d  Low alerts: %d\n", highCount, lowCount);
            printf("Average: %.2f C  Range: %.2f C\n", sum / count, highest - lowest);
            printf("Longest consecutive high-alert readings: %d\n", longestRun);
        }
    }
    free(readings);
    return 0;
}

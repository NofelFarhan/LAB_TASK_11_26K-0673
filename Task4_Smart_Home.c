#include <stdio.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn, level;
    float hoursUsed;
} Device;

void toggleDevice(Device *d) {
    if (d->isOn) { d->isOn = 0; d->level = 0; }
    else { d->isOn = 1; d->level = 3; }
}
void setLevel(Device *d, int newLevel) {
    if (newLevel < 0 || newLevel > 5) printf("Level must be 0-5.\n");
    else if (!d->isOn) printf("Turn the device ON first.\n");
    else d->level = newLevel;
}
float calculatePowerUsage(Device *d, float hours) {
    if (d->isOn) return d->powerRating * hours * (d->level / 5.0f);
    return 0;
}
void updateHours(Device *d, float hours) {
    if (d->isOn) d->hoursUsed += hours;
}
void printDeviceStatus(Device *d) {
    char *type = d->deviceType == 'L' ? "Light" : d->deviceType == 'F' ? "Fan" : "AC";
    printf("%s [%s] : %s (Level %d) : %.2fW : %.2f hrs\n",
           d->deviceName, type, d->isOn ? "ON" : "OFF",
           d->level, d->powerRating, d->hoursUsed);
}
void masterOff(Device *devices, int n) {
    Device *ptr;
    for (ptr = devices; ptr < devices + n; ptr++) {
        ptr->isOn = 0;
        ptr->level = 0;
    }
}
int main() {
    Device devices[30], *ptr, *highestDevice = NULL;
    int n, i, onCount = 0;
    float totalPower = 0, highestPower = -1, hours, cost;
    printf("Number of devices (1-30): "); scanf("%d", &n);
    if (n < 1 || n > 30) return 0;

    for (i = 0; i < n; i++) {
        printf("\nDevice name: "); scanf(" %29[^\n]", devices[i].deviceName);
        printf("Type L=Light F=Fan C=AC: "); scanf(" %c", &devices[i].deviceType);
        printf("Power rating in watts: "); scanf("%f", &devices[i].powerRating);
        printf("State (1 ON, 0 OFF): "); scanf("%d", &devices[i].isOn);
        printf("Level (0-5): "); scanf("%d", &devices[i].level);
        printf("Hours already used: "); scanf("%f", &devices[i].hoursUsed);
        if (!devices[i].isOn) devices[i].level = 0;
    }

    for (ptr = devices; ptr < devices + n; ptr++) {
        printf("\nControl %s (toggle 1/0): ", ptr->deviceName);
        {
            int change;
            scanf("%d", &change);
            if (change == 1) toggleDevice(ptr);
        }
        if (ptr->isOn) onCount++;
        printf("New level (0-5): ");
        { int level; scanf("%d", &level); setLevel(ptr, level); }
        printf("Hours to add: "); scanf("%f", &hours);
        updateHours(ptr, hours);
        totalPower += calculatePowerUsage(ptr, hours);
        if (calculatePowerUsage(ptr, hours) > highestPower) {
            highestPower = calculatePowerUsage(ptr, hours);
            highestDevice = ptr;
        }
        printDeviceStatus(ptr);
    }

    printf("\nDevices ON: %d\nTotal energy: %.2f Wh\n", onCount, totalPower);
    if (highestDevice) printf("Highest power device: %s (%.2f Wh)\n", highestDevice->deviceName, highestPower);
    {
        Device *longest = &devices[0];
        for (ptr = devices; ptr < devices + n; ptr++)
            if (ptr->hoursUsed > longest->hoursUsed) longest = ptr;
        printf("Most hours used: %s (%.2f hrs)\n", longest->deviceName, longest->hoursUsed);
        if (longest->hoursUsed > 8) printf("Warning: device used more than 8 hours.\n");
    }
    cost = (totalPower / 1000.0f) * 15.0f;
    printf("Daily energy cost: Rs. %.2f\n", cost);
    masterOff(devices, n);
    printf("All devices have been turned OFF.\n");
    return 0;
}

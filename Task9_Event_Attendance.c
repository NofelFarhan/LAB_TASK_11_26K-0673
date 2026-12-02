#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID, entries, exits, isOpen;
} Gate;

int main() {
    Gate *gates = NULL, *bigger, temp;
    int count, capacity, choice, i, selected, peopleInside, totalEntries, totalExits;
    printf("Maximum venue capacity: "); scanf("%d", &capacity);
    printf("Number of starting gates: "); scanf("%d", &count);
    if (capacity < 1 || count < 1) return 0;
    gates = malloc(count * sizeof(Gate));
    if (!gates) return 0;
    for (i = 0; i < count; i++) {
        gates[i].gateID = i + 1; gates[i].entries = 0; gates[i].exits = 0; gates[i].isOpen = 1;
    }

    while (1) {
        printf("\n1 Entry  2 Exit  3 Add gate  4 Close gate  5 Report  0 Quit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice == 3) {
            bigger = realloc(gates, (count + 1) * sizeof(Gate));
            if (!bigger) break;
            gates = bigger;
            gates[count].gateID = count + 1;
            gates[count].entries = gates[count].exits = 0;
            gates[count].isOpen = 1;
            count++;
            printf("New gate added.\n");
        } else if (choice >= 1 && choice <= 2) {
            printf("Gate ID: "); scanf("%d", &selected);
            for (i = 0; i < count; i++) if (gates[i].gateID == selected) break;
            if (i == count) { printf("Gate not found.\n"); continue; }
            if (!gates[i].isOpen && choice == 1) { printf("Gate is closed.\n"); continue; }
            peopleInside = 0;
            for (int k = 0; k < count; k++) peopleInside += gates[k].entries - gates[k].exits;
            if (choice == 1) {
                if (peopleInside + 1 > capacity) printf("Capacity reached. Entry rejected.\n");
                else { gates[i].entries++; printf("Entry recorded.\n"); }
            } else {
                if (gates[i].exits >= gates[i].entries || peopleInside <= 0)
                    printf("Exit rejected: no person available to leave through this gate.\n");
                else { gates[i].exits++; printf("Exit recorded.\n"); }
            }
        } else if (choice == 4) {
            printf("Gate ID to close: "); scanf("%d", &selected);
            for (i = 0; i < count; i++) if (gates[i].gateID == selected) break;
            if (i < count) { gates[i].isOpen = 0; printf("Gate closed.\n"); }
            else printf("Gate not found.\n");
        } else if (choice == 5) {
            totalEntries = totalExits = 0;
            for (i = 0; i < count; i++) { totalEntries += gates[i].entries; totalExits += gates[i].exits; }
            peopleInside = totalEntries - totalExits;
            printf("Total entries: %d  Total exits: %d  Currently inside: %d\n", totalEntries, totalExits, peopleInside);
            if (peopleInside >= capacity * 0.9) printf("WARNING: 90%% of capacity reached.\n");
            for (i = 0; i < count; i++)
                for (int j = i + 1; j < count; j++)
                    if (gates[j].entries > gates[i].entries) { temp = gates[i]; gates[i] = gates[j]; gates[j] = temp; }
            printf("\nGATE  ENTRIES  EXITS  SHARE  STATUS\n");
            for (i = 0; i < count; i++) {
                float share = totalEntries ? gates[i].entries * 100.0f / totalEntries : 0;
                printf("%-5d %-8d %-6d %5.1f%% %s\n", gates[i].gateID, gates[i].entries,
                       gates[i].exits, share, gates[i].isOpen ? "Open" : "Closed");
            }
        }
    }
    free(gates);
    return 0;
}

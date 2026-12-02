#include <stdio.h>
#include <ctype.h>
#include <string.h>

typedef struct {
    char name[30];
    char classType;
    int health, attack, defense, speed;
    float powerScore;
} Character;

void printRoster(Character *arr, int n) {
    int i;
    printf("\nNAME                 CLASS HP   ATK  DEF  SPD  SCORE\n");
    for (i = 0; i < n; i++)
        printf("%-20s %c     %-4d %-4d %-4d %-4d %.2f\n",
        arr[i].name, arr[i].classType, arr[i].health, arr[i].attack,
        arr[i].defense, arr[i].speed, arr[i].powerScore);
}
void printCharacterCard(Character *c) {
    printf("\n===== CHARACTER CARD =====\n");
    printf("Name: %s\nClass: %c\nHealth: %d\nAttack: %d\nDefense: %d\nSpeed: %d\nPower: %.2f\n",
           c->name, c->classType, c->health, c->attack, c->defense, c->speed, c->powerScore);
}

int main() {
    Character team[50];
    int n, i, j, highest = 0, warriors = 0, mages = 0, archers = 0;
    printf("How many characters (1-50)? "); scanf("%d", &n);
    if (n < 1 || n > 50) return 0;

    for (i = 0; i < n; i++) {
        do {
            printf("Character %d name: ", i + 1);
            scanf(" %29[^\n]", team[i].name);
            for (j = 0; j < i; j++) {
                int k = 0, same = 1;
                while (team[i].name[k] && team[j].name[k]) {
                    if (tolower((unsigned char)team[i].name[k]) != tolower((unsigned char)team[j].name[k])) {
                        same = 0; break;
                    }
                    k++;
                }
                if (team[i].name[k] != team[j].name[k]) same = 0;
                if (same) break;
            }
            if (j < i) printf("Name already exists. Enter another name.\n");
        } while (j < i);

        printf("Class (W/M/A): "); scanf(" %c", &team[i].classType);
        printf("Health (100-1000): "); scanf("%d", &team[i].health);
        while (team[i].health < 100 || team[i].health > 1000) {
            printf("Enter health 100-1000: "); scanf("%d", &team[i].health);
        }
        printf("Attack (10-100): "); scanf("%d", &team[i].attack);
        while (team[i].attack < 10 || team[i].attack > 100) {
            printf("Enter attack 10-100: "); scanf("%d", &team[i].attack);
        }
        printf("Defense (10-100): "); scanf("%d", &team[i].defense);
        while (team[i].defense < 10 || team[i].defense > 100) {
            printf("Enter defense 10-100: "); scanf("%d", &team[i].defense);
        }
        printf("Speed (10-100): "); scanf("%d", &team[i].speed);
        while (team[i].speed < 10 || team[i].speed > 100) {
            printf("Enter speed 10-100: "); scanf("%d", &team[i].speed);
        }
        team[i].powerScore = team[i].health * 0.3f + team[i].attack * 0.3f +
                             team[i].defense * 0.2f + team[i].speed * 0.2f;
    }

    i = 1;
    while (i < n) {
        if (team[i].powerScore > team[highest].powerScore) highest = i;
        i++;
    }
    printf("\nHighest power: %s (%.2f)\n", team[highest].name, team[highest].powerScore);

    for (i = 0; i < n; i++) {
        if (team[i].classType == 'W' || team[i].classType == 'w') warriors++;
        else if (team[i].classType == 'M' || team[i].classType == 'm') mages++;
        else if (team[i].classType == 'A' || team[i].classType == 'a') archers++;
    }
    printf("Warriors: %d  Mages: %d  Archers: %d\n", warriors, mages, archers);
    for (i = 0; i < n; i++)
        if (team[i].powerScore > 700 && team[i].attack > 80)
            printf("Warning: %s is overpowered.\n", team[i].name);

    printRoster(team, n);
    printCharacterCard(&team[highest]);
    return 0;
}

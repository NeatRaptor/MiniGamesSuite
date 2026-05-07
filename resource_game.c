#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "game.h"

const char* getAdvisorSuggestion(int energy, int water, int pollution) {
    if (pollution >= 70 && energy > 15) {
        return "Advisor: Prioritize pollution control this turn.";
    }
    if (energy <= 25) {
        return "Advisor: Generate energy to avoid power shortage.";
    }
    if (water <= 25) {
        return "Advisor: Conserve water before drought risk increases.";
    }
    return "Advisor: Stable city. Protect your weakest metric.";
}

void applyRandomEvent(int *energy, int *water, int *pollution, int *satisfaction) {
    int eventRoll = rand() % 100;
    if (eventRoll < 20) {
        *water -= 8;
        *satisfaction -= 1;
        printf("\nEvent: Heatwave! Water demand increased.\n");
    } else if (eventRoll < 40) {
        *energy += 6;
        *satisfaction += 1;
        printf("\nEvent: Windy day! Renewable output improved.\n");
    } else if (eventRoll < 55) {
        *pollution += 7;
        *satisfaction -= 2;
        printf("\nEvent: Traffic surge! Emissions increased.\n");
    } else if (eventRoll < 65) {
        *pollution -= 6;
        *satisfaction += 2;
        printf("\nEvent: Community cleanup drive successful.\n");
    } else {
        printf("\nEvent: No major event this turn.\n");
    }
}

void startResourceGame() {
    int energy = 50, water = 50, pollution = 30, satisfaction = 60;
    int choice, turn = 0;
    int maxTurns = 12;
    char statusMessage[120] = "Choose an action each turn.";

    srand((unsigned int)time(NULL));

    while (1) {
        clearScreen();
        printf("=== Smart City Resource Manager ===\n\n");
        printf("Turn: %d / %d\n", turn + 1, maxTurns);
        printf("Energy: %d\nWater: %d\nPollution: %d\nCitizen Satisfaction: %d\n\n",
               energy, water, pollution, satisfaction);
        printf("%s\n\n", getAdvisorSuggestion(energy, water, pollution));
        printf("Status: %s\n\n", statusMessage);

        printf("Choose an action:\n");
        printf("1. Increase Power Supply (+12 energy, +8 pollution)\n");
        printf("2. Water Conservation Campaign (+12 water, -2 satisfaction)\n");
        printf("3. Pollution Control Drive (-12 pollution, -6 energy, +3 satisfaction)\n");
        printf("4. Public Services Upgrade (-6 energy, -4 water, +7 satisfaction)\n");
        printf("5. Do Nothing\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            strcpy(statusMessage, "Invalid input. Enter a number from 1 to 5.");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (choice == 1) {
            energy += 12; pollution += 8;
            strcpy(statusMessage, "Action applied: Increased power supply.");
        } else if (choice == 2) {
            water += 12; satisfaction -= 2;
            strcpy(statusMessage, "Action applied: Water conservation campaign started.");
        } else if (choice == 3) {
            pollution -= 12; energy -= 6; satisfaction += 3;
            strcpy(statusMessage, "Action applied: Pollution control drive launched.");
        } else if (choice == 4) {
            energy -= 6; water -= 4; satisfaction += 7;
            strcpy(statusMessage, "Action applied: Public services upgraded.");
        } else if (choice == 5) {
            satisfaction -= 1;
            strcpy(statusMessage, "Action applied: No major intervention this turn.");
        } else {
            strcpy(statusMessage, "Invalid choice. Please enter 1 to 5.");
            continue;
        }

        energy -= 5;
        water -= 5;
        pollution += 3;
        satisfaction -= 1;

        applyRandomEvent(&energy, &water, &pollution, &satisfaction);

        if (pollution > 80) satisfaction -= 4;
        if (pollution < 35) satisfaction += 2;

        if (energy > 100) energy = 100;
        if (water > 100) water = 100;
        if (pollution < 0) pollution = 0;
        if (pollution > 100) pollution = 100;
        if (satisfaction > 100) satisfaction = 100;
        if (satisfaction < 0) satisfaction = 0;

        turn++;

        if (energy <= 0 || water <= 0 || pollution >= 100 || satisfaction <= 0) {
            printf("\nCity collapsed due to poor management.\n");
            break;
        }
        if (turn == maxTurns) {
            printf("\nCity managed successfully for %d turns!\n", maxTurns);
            printf("Final civic index: %d\n",
                   (energy + water + (100 - pollution) + satisfaction) / 4);
            break;
        }
        pauseScreen();
    }
}
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "game.h"

const char* getAdvisorSuggestion(int energyMW, int waterMLD, int pollutionAQI) {
    if (pollutionAQI >= 300 && energyMW > 1600) {
        return "Advisor: AQI is unhealthy. Prioritize emissions control.";
    }
    if (energyMW <= 1580) {
        return "Advisor: Grid reserve is low. Increase power reliability.";
    }
    if (waterMLD <= 1280) {
        return "Advisor: Water supply is stressed. Start conservation action.";
    }
    return "Advisor: City stable. Balance long-term sustainability investments.";
}

void applyRandomEvent(int *energyMW, int *waterMLD, int *pollutionAQI, int *satisfaction) {
    int eventRoll = rand() % 100;
    if (eventRoll < 18) {
        *waterMLD -= 140;
        *satisfaction -= 1;
        printf("\nEvent: Heatwave across Bengaluru! Water demand surged (-140 MLD).\n");
    } else if (eventRoll < 35) {
        *energyMW += 90;
        *satisfaction += 1;
        printf("\nEvent: Strong wind over outskirts! Renewable output increased (+90 MW).\n");
    } else if (eventRoll < 52) {
        *pollutionAQI += 16;
        *satisfaction -= 2;
        printf("\nEvent: Traffic surge in CBD corridor! AQI worsened (+16).\n");
    } else if (eventRoll < 68) {
        *pollutionAQI -= 16;
        *satisfaction += 2;
        printf("\nEvent: Lake belt cleanup and dust control successful (-16 AQI).\n");
    } else {
        printf("\nEvent: No major event this turn.\n");
    }
}

void startResourceGame() {
    int energyMW = 1860;
    int waterMLD = 1660;
    int pollutionAQI = 220;
    int satisfaction = 62;
    int choice, turn = 0;
    int maxTurns = 12;
    char statusMessage[120] = "Choose an action each turn.";

    srand((unsigned int)time(NULL));

    while (1) {
        clearScreen();
        printf("=== Smart City Resource Manager (Bengaluru) ===\n\n");
        printf("Turn: %d / %d\n", turn + 1, maxTurns);
        printf("Grid Reserve: %d MW\n", energyMW);
        printf("Water Supply: %d MLD\n", waterMLD);
        printf("Air Quality: AQI %d\n", pollutionAQI);
        printf("Citizen Satisfaction Index: %d / 100\n\n", satisfaction);
        printf("%s\n\n", getAdvisorSuggestion(energyMW, waterMLD, pollutionAQI));
        printf("Status: %s\n\n", statusMessage);

        printf("Choose an action:\n");
        printf("1. Buy peaking power (+160 MW, +20 AQI)\n");
        printf("2. Aggressive water conservation (+210 MLD, -2 satisfaction)\n");
        printf("3. Clean-air enforcement (-30 AQI, -60 MW, +3 satisfaction)\n");
        printf("4. Upgrade bus + public services (-40 MW, -30 MLD, +8 satisfaction, -12 AQI)\n");
        printf("5. Do Nothing\n");
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            strcpy(statusMessage, "Invalid input. Enter a number from 1 to 5.");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        if (choice == 1) {
            energyMW += 160;
            pollutionAQI += 20;
            strcpy(statusMessage, "Action applied: Purchased short-term thermal power.");
        } else if (choice == 2) {
            waterMLD += 210;
            satisfaction -= 2;
            strcpy(statusMessage, "Action applied: City-wide water conservation campaign.");
        } else if (choice == 3) {
            pollutionAQI -= 30;
            energyMW -= 60;
            satisfaction += 3;
            strcpy(statusMessage, "Action applied: Industrial and transport emissions crackdown.");
        } else if (choice == 4) {
            energyMW -= 40;
            waterMLD -= 30;
            satisfaction += 8;
            pollutionAQI -= 12;
            strcpy(statusMessage, "Action applied: Public mobility and services upgraded.");
        } else if (choice == 5) {
            satisfaction -= 1;
            strcpy(statusMessage, "Action applied: No major intervention this turn.");
        } else {
            strcpy(statusMessage, "Invalid choice. Please enter 1 to 5.");
            continue;
        }

        energyMW -= 45;
        waterMLD -= 35;
        pollutionAQI += 8;
        satisfaction -= 1;

        applyRandomEvent(&energyMW, &waterMLD, &pollutionAQI, &satisfaction);

        if (pollutionAQI > 300) satisfaction -= 4;
        if (pollutionAQI < 170) satisfaction += 2;

        if (energyMW > 2400) energyMW = 2400;
        if (waterMLD > 2400) waterMLD = 2400;
        if (pollutionAQI < 40) pollutionAQI = 40;
        if (pollutionAQI > 350) pollutionAQI = 350;
        if (satisfaction > 100) satisfaction = 100;
        if (satisfaction < 0) satisfaction = 0;

        turn++;

        if (energyMW <= 1500 || waterMLD <= 1200 || pollutionAQI >= 350 || satisfaction <= 15) {
            printf("\nCity collapsed due to poor management.\n");
            break;
        }
        if (turn == maxTurns) {
            printf("\nCity managed successfully for %d turns!\n", maxTurns);
            printf("Final civic index: %d\n",
                   ((energyMW / 12) + (waterMLD / 20) + (350 - pollutionAQI) + satisfaction) / 4);
            break;
        }
        pauseScreen();
    }
}
#include <stdio.h>
#include <stdlib.h>
#include "game.h"

void showMenu() {
    printf("=====================================\n");
    printf("   INTERACTIVE MINI GAMES SUITE\n");
    printf("=====================================\n");
    printf("1. Bengaluru Emergency Response Navigator\n");
    printf("2. Smart City Resource Manager (Bengaluru)\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    int choice;
    configureConsoleOutput();

    while (1) {
        clearScreen();
        showMenu();

        scanf("%d", &choice);
        getchar(); // clear buffer

        switch (choice) {
            case 1:
                clearScreen();
                startMazeGame();
                pauseScreen();
                break;

            case 2:
                clearScreen();
                startResourceGame();
                pauseScreen();
                break;

            case 3:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
                pauseScreen();
        }
    }

    return 0;
}
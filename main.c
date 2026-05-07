#include <stdio.h>
#include <stdlib.h>
#include "game.h"

#define PHASE1_MODE 1

void showMenu() {
    printf("=====================================\n");
    printf("   INTERACTIVE MINI GAMES SUITE\n");
    printf("=====================================\n");
#if PHASE1_MODE
    printf("1. The Void Walker (Coming Soon)\n");
    printf("2. Logistics Logic Solver (Coming Soon)\n");
#else
    printf("1. The Void Walker (Dungeon Crawler)\n");
    printf("2. Logistics Logic Solver\n");
#endif
    printf("3. Smart City Resource Manager\n");
    printf("4. Exit\n");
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
#if PHASE1_MODE
                printf("\nThe Void Walker is Coming Soon (Phase 2).\n");
                pauseScreen();
                break;
#else
                clearScreen();
                startMazeGame();
                pauseScreen();
                break;
#endif

            case 2:
#if PHASE1_MODE
                printf("\nLogistics Logic Solver is Coming Soon (Phase 2).\n");
                pauseScreen();
                break;
#else
                clearScreen();
                startLogicSolverGame();
                pauseScreen();
                break;
#endif

            case 3:
                clearScreen();
                startResourceGame();
                pauseScreen();
                break;

            case 4:
                printf("Exiting program...\n");
                exit(0);

            default:
                printf("Invalid choice! Try again.\n");
                pauseScreen();
        }
    }

    return 0;
}
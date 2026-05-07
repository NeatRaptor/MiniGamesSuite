#include <stdio.h>
#include "game.h"
#include <stdlib.h>

void configureConsoleOutput() {
    /* Disable stdout buffering so prompts/messages appear immediately in IDE consoles. */
    setvbuf(stdout, NULL, _IONBF, 0);
}

// Clear screen (works on most terminals)

void clearScreen() {
    system("cls");   // For Windows
    // system("clear"); // For Linux/Mac
}

// Pause screen
void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
}
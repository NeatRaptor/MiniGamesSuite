#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "game.h"

#define ROWS 12
#define COLS 12
#define MAX_TRAFFIC 8
#define MAX_RECHARGE 5
#define SAVE_FILE "city_navigator_save.txt"

typedef struct {
    int x;
    int y;
    int battery;
    int vehicleCondition;
} ResponseVehicle;

typedef struct {
    int x;
    int y;
    int active;
} TrafficPoint;

typedef struct {
    int x;
    int y;
    int active;
} RechargePoint;

static char cityMap[ROWS][COLS];
static int visible[ROWS][COLS];
static int incidentX, incidentY;
static TrafficPoint trafficPoints[MAX_TRAFFIC];
static RechargePoint rechargePoints[MAX_RECHARGE];

int inBounds(int x, int y) {
    return x >= 0 && x < ROWS && y >= 0 && y < COLS;
}

int isRoad(int x, int y) {
    return inBounds(x, y) && cityMap[x][y] == '.';
}

int findTrafficAt(int x, int y) {
    int i;
    for (i = 0; i < MAX_TRAFFIC; i++) {
        if (trafficPoints[i].active && trafficPoints[i].x == x && trafficPoints[i].y == y) return i;
    }
    return -1;
}

int findRechargeAt(int x, int y) {
    int i;
    for (i = 0; i < MAX_RECHARGE; i++) {
        if (rechargePoints[i].active && rechargePoints[i].x == x && rechargePoints[i].y == y) return i;
    }
    return -1;
}

int routeExistsDFS(int x, int y, int visited[ROWS][COLS]) {
    if (!inBounds(x, y) || cityMap[x][y] == '#' || visited[x][y]) return 0;
    if (x == incidentX && y == incidentY) return 1;
    visited[x][y] = 1;
    if (routeExistsDFS(x - 1, y, visited)) return 1;
    if (routeExistsDFS(x + 1, y, visited)) return 1;
    if (routeExistsDFS(x, y - 1, visited)) return 1;
    if (routeExistsDFS(x, y + 1, visited)) return 1;
    return 0;
}

int manhattanDistance(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

int isTrafficCell(int x, int y) {
    return findTrafficAt(x, y) != -1;
}

char getAStarNextMove(int startX, int startY) {
    int g[ROWS][COLS];
    int f[ROWS][COLS];
    int visited[ROWS][COLS] = {{0}};
    int parentX[ROWS][COLS];
    int parentY[ROWS][COLS];
    int i, j;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            g[i][j] = 1000000;
            f[i][j] = 1000000;
            parentX[i][j] = -1;
            parentY[i][j] = -1;
        }
    }

    g[startX][startY] = 0;
    f[startX][startY] = manhattanDistance(startX, startY, incidentX, incidentY);

    while (1) {
        int curX = -1, curY = -1;
        int bestF = 1000000;
        int nx, ny, stepCost, tentativeG;

        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (!visited[i][j] && f[i][j] < bestF) {
                    bestF = f[i][j];
                    curX = i;
                    curY = j;
                }
            }
        }

        if (curX == -1) return 'x';
        if (curX == incidentX && curY == incidentY) break;

        visited[curX][curY] = 1;

        /* Up */
        nx = curX - 1; ny = curY;
        if (inBounds(nx, ny) && cityMap[nx][ny] != '#' && !visited[nx][ny]) {
            stepCost = 2 + (isTrafficCell(nx, ny) ? 4 : 0);
            tentativeG = g[curX][curY] + stepCost;
            if (tentativeG < g[nx][ny]) {
                g[nx][ny] = tentativeG;
                f[nx][ny] = tentativeG + manhattanDistance(nx, ny, incidentX, incidentY);
                parentX[nx][ny] = curX;
                parentY[nx][ny] = curY;
            }
        }

        /* Down */
        nx = curX + 1; ny = curY;
        if (inBounds(nx, ny) && cityMap[nx][ny] != '#' && !visited[nx][ny]) {
            stepCost = 2 + (isTrafficCell(nx, ny) ? 4 : 0);
            tentativeG = g[curX][curY] + stepCost;
            if (tentativeG < g[nx][ny]) {
                g[nx][ny] = tentativeG;
                f[nx][ny] = tentativeG + manhattanDistance(nx, ny, incidentX, incidentY);
                parentX[nx][ny] = curX;
                parentY[nx][ny] = curY;
            }
        }

        /* Left */
        nx = curX; ny = curY - 1;
        if (inBounds(nx, ny) && cityMap[nx][ny] != '#' && !visited[nx][ny]) {
            stepCost = 2 + (isTrafficCell(nx, ny) ? 4 : 0);
            tentativeG = g[curX][curY] + stepCost;
            if (tentativeG < g[nx][ny]) {
                g[nx][ny] = tentativeG;
                f[nx][ny] = tentativeG + manhattanDistance(nx, ny, incidentX, incidentY);
                parentX[nx][ny] = curX;
                parentY[nx][ny] = curY;
            }
        }

        /* Right */
        nx = curX; ny = curY + 1;
        if (inBounds(nx, ny) && cityMap[nx][ny] != '#' && !visited[nx][ny]) {
            stepCost = 2 + (isTrafficCell(nx, ny) ? 4 : 0);
            tentativeG = g[curX][curY] + stepCost;
            if (tentativeG < g[nx][ny]) {
                g[nx][ny] = tentativeG;
                f[nx][ny] = tentativeG + manhattanDistance(nx, ny, incidentX, incidentY);
                parentX[nx][ny] = curX;
                parentY[nx][ny] = curY;
            }
        }
    }

    {
        int tx = incidentX, ty = incidentY;
        while (parentX[tx][ty] != -1 && !(parentX[tx][ty] == startX && parentY[tx][ty] == startY)) {
            int px = parentX[tx][ty];
            int py = parentY[tx][ty];
            tx = px;
            ty = py;
        }

        if (tx == startX - 1 && ty == startY) return 'w';
        if (tx == startX + 1 && ty == startY) return 's';
        if (tx == startX && ty == startY - 1) return 'a';
        if (tx == startX && ty == startY + 1) return 'd';
    }

    return 'x';
}

void clearVisibility() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) visible[i][j] = 0;
    }
}

void revealNearby(int x, int y, int depth) {
    if (!inBounds(x, y) || depth < 0 || visible[x][y]) return;
    visible[x][y] = 1;
    if (depth == 0) return;
    revealNearby(x - 1, y, depth - 1);
    revealNearby(x + 1, y, depth - 1);
    revealNearby(x, y - 1, depth - 1);
    revealNearby(x, y + 1, depth - 1);
}

void buildCityMap(ResponseVehicle *vehicle) {
    int i, j, attempts = 0;
    while (attempts < 250) {
        int visited[ROWS][COLS] = {{0}};
        for (i = 0; i < ROWS; i++) {
            for (j = 0; j < COLS; j++) {
                if (i == 0 || j == 0 || i == ROWS - 1 || j == COLS - 1) {
                    cityMap[i][j] = '#';
                } else {
                    cityMap[i][j] = (rand() % 100 < 25) ? '#' : '.';
                }
            }
        }

        vehicle->x = 1 + rand() % (ROWS - 2);
        vehicle->y = 1 + rand() % (COLS - 2);
        incidentX = 1 + rand() % (ROWS - 2);
        incidentY = 1 + rand() % (COLS - 2);

        cityMap[vehicle->x][vehicle->y] = '.';
        cityMap[incidentX][incidentY] = '.';

        if ((vehicle->x != incidentX || vehicle->y != incidentY) &&
            routeExistsDFS(vehicle->x, vehicle->y, visited)) {
            return;
        }
        attempts++;
    }
}

void placeCityElements(ResponseVehicle *vehicle) {
    int i;
    for (i = 0; i < MAX_TRAFFIC; i++) {
        do {
            trafficPoints[i].x = 1 + rand() % (ROWS - 2);
            trafficPoints[i].y = 1 + rand() % (COLS - 2);
        } while (!isRoad(trafficPoints[i].x, trafficPoints[i].y) ||
                 (trafficPoints[i].x == vehicle->x && trafficPoints[i].y == vehicle->y) ||
                 (trafficPoints[i].x == incidentX && trafficPoints[i].y == incidentY));
        trafficPoints[i].active = 1;
    }

    for (i = 0; i < MAX_RECHARGE; i++) {
        do {
            rechargePoints[i].x = 1 + rand() % (ROWS - 2);
            rechargePoints[i].y = 1 + rand() % (COLS - 2);
        } while (!isRoad(rechargePoints[i].x, rechargePoints[i].y) ||
                 (rechargePoints[i].x == vehicle->x && rechargePoints[i].y == vehicle->y) ||
                 (rechargePoints[i].x == incidentX && rechargePoints[i].y == incidentY) ||
                 findTrafficAt(rechargePoints[i].x, rechargePoints[i].y) != -1);
        rechargePoints[i].active = 1;
    }
}

void renderCity(ResponseVehicle *vehicle, const char *status, int minutesUsed) {
    int i, j;
    clearVisibility();
    revealNearby(vehicle->x, vehicle->y, 3);

    printf("=== Bengaluru Emergency Response Navigator ===\n");
    printf("Battery: %d%% | Vehicle Condition: %d%% | Response Time: %d minutes\n",
           vehicle->battery, vehicle->vehicleCondition, minutesUsed);
    printf("Commands: W A S D, ai hint, save, load, help, quit\n");
    printf("AI Pathfinding: A* Search (A-star)\n");
    printf("Legend: @=Responder I=Incident T=Traffic C=Charging Hub #=Blocked Road .=Open Road ?=Unmapped\n");
    printf("Status: %s\n\n", status);

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            char out = '?';
            if (visible[i][j]) {
                out = cityMap[i][j];
                if (i == incidentX && j == incidentY) out = 'I';
                if (findTrafficAt(i, j) != -1) out = 'T';
                if (findRechargeAt(i, j) != -1) out = 'C';
                if (i == vehicle->x && j == vehicle->y) out = '@';
            }
            printf("%c ", out);
        }
        printf("\n");
    }
}

void saveNavigatorGame(ResponseVehicle *vehicle, int minutesUsed) {
    int i, j;
    FILE *fp = fopen(SAVE_FILE, "w");
    if (!fp) return;

    fprintf(fp, "%d %d %d %d %d %d %d\n",
            vehicle->x, vehicle->y, vehicle->battery, vehicle->vehicleCondition,
            incidentX, incidentY, minutesUsed);

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) fputc(cityMap[i][j], fp);
        fputc('\n', fp);
    }
    for (i = 0; i < MAX_TRAFFIC; i++) {
        fprintf(fp, "%d %d %d\n", trafficPoints[i].x, trafficPoints[i].y, trafficPoints[i].active);
    }
    for (i = 0; i < MAX_RECHARGE; i++) {
        fprintf(fp, "%d %d %d\n", rechargePoints[i].x, rechargePoints[i].y, rechargePoints[i].active);
    }
    fclose(fp);
}

int loadNavigatorGame(ResponseVehicle *vehicle, int *minutesUsed) {
    int i, j;
    FILE *fp = fopen(SAVE_FILE, "r");
    if (!fp) return 0;

    if (fscanf(fp, "%d %d %d %d %d %d %d",
               &vehicle->x, &vehicle->y, &vehicle->battery, &vehicle->vehicleCondition,
               &incidentX, &incidentY, minutesUsed) != 7) {
        fclose(fp);
        return 0;
    }
    fgetc(fp);

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) cityMap[i][j] = (char)fgetc(fp);
        fgetc(fp);
    }
    for (i = 0; i < MAX_TRAFFIC; i++) {
        fscanf(fp, "%d %d %d", &trafficPoints[i].x, &trafficPoints[i].y, &trafficPoints[i].active);
    }
    for (i = 0; i < MAX_RECHARGE; i++) {
        fscanf(fp, "%d %d %d", &rechargePoints[i].x, &rechargePoints[i].y, &rechargePoints[i].active);
    }

    fclose(fp);
    return 1;
}

int applyMove(ResponseVehicle *vehicle, char move, char *status, int *minutesUsed) {
    int nx = vehicle->x;
    int ny = vehicle->y;

    if (move == 'w') nx--;
    else if (move == 's') nx++;
    else if (move == 'a') ny--;
    else if (move == 'd') ny++;
    else {
        strcpy(status, "Invalid movement command.");
        return 0;
    }

    if (!inBounds(nx, ny) || cityMap[nx][ny] == '#') {
        strcpy(status, "Road blocked. Choose another route.");
        return 0;
    }

    vehicle->x = nx;
    vehicle->y = ny;
    vehicle->battery -= 3;
    (*minutesUsed) += 2;
    strcpy(status, "Moved to next junction.");

    if (findTrafficAt(nx, ny) != -1) {
        int t = findTrafficAt(nx, ny);
        trafficPoints[t].active = 0;
        vehicle->battery -= 4;
        vehicle->vehicleCondition -= 5;
        (*minutesUsed) += 6;
        strcpy(status, "Heavy traffic encountered: delay and battery drain.");
    } else if (findRechargeAt(nx, ny) != -1) {
        int c = findRechargeAt(nx, ny);
        rechargePoints[c].active = 0;
        vehicle->battery += 20;
        if (vehicle->battery > 100) vehicle->battery = 100;
        (*minutesUsed) += 3;
        strcpy(status, "Charging hub reached: battery restored.");
    }

    return 1;
}

void startMazeGame() {
    ResponseVehicle vehicle;
    char input[80];
    char status[120] = "Dispatch active. Reach incident zone quickly.";
    int minutesUsed = 0;

    srand((unsigned int)time(NULL));

    vehicle.battery = 85;
    vehicle.vehicleCondition = 90;
    buildCityMap(&vehicle);
    placeCityElements(&vehicle);

    while (1) {
        clearScreen();
        renderCity(&vehicle, status, minutesUsed);

        if (vehicle.x == incidentX && vehicle.y == incidentY) {
            printf("\nIncident reached in %d minutes. Response mission successful.\n", minutesUsed);
            break;
        }
        if (vehicle.battery <= 0 || vehicle.vehicleCondition <= 0) {
            printf("\nMission failed: vehicle unavailable before reaching incident.\n");
            remove(SAVE_FILE);
            break;
        }
        if (minutesUsed > 75) {
            printf("\nMission failed: response exceeded acceptable emergency window.\n");
            break;
        }

        printf("\nCommand > ");
        if (!fgets(input, sizeof(input), stdin)) {
            strcpy(status, "Input error.");
            continue;
        }
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 1 && strchr("WASDwasd", input[0])) {
            char move = input[0];
            if (move >= 'A' && move <= 'Z') move = (char)(move - 'A' + 'a');
            applyMove(&vehicle, move, status, &minutesUsed);
        } else if (strcmp(input, "ai hint") == 0) {
            char next = getAStarNextMove(vehicle.x, vehicle.y);
            if (next == 'x') {
                strcpy(status, "A* could not compute a route from current position.");
            } else {
                snprintf(status, 120, "A* Search suggests next move: %c", next);
            }
        } else if (strcmp(input, "save") == 0) {
            saveNavigatorGame(&vehicle, minutesUsed);
            strcpy(status, "Mission snapshot saved.");
        } else if (strcmp(input, "load") == 0) {
            if (loadNavigatorGame(&vehicle, &minutesUsed)) {
                strcpy(status, "Saved mission snapshot loaded.");
            } else {
                strcpy(status, "No saved mission snapshot found.");
            }
        } else if (strcmp(input, "help") == 0) {
            strcpy(status, "Use W/A/S/D to route. Use 'ai hint' for A* recommendation.");
        } else if (strcmp(input, "quit") == 0) {
            strcpy(status, "Mission aborted by user.");
            break;
        } else {
            strcpy(status, "Unknown command.");
        }
    }
}
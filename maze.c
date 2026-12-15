#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#define MAX_SIZE 25
#define MAX_QUEUE (MAX_SIZE * MAX_SIZE)

char maze[MAX_SIZE][MAX_SIZE];
int rows = 15, cols = 15;

int dr[4] = {-2, 2, 0, 0};
int dc[4] = {0, 0, -2, 2};

int sr[4] = {-1, 1, 0, 0};
int sc[4] = {0, 0, -1, 1};

typedef struct {
    int r, c;
} Point;

void initMaze() {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = '#';
        }
    }
}

void generateMaze(int r, int c) {
    maze[r][c] = ' ';

    int dirs[4] = {0, 1, 2, 3};
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp = dirs[i];
        dirs[i] = dirs[j];
        dirs[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int d = dirs[i];
        int nr = r + dr[d];
        int nc = c + dc[d];

        if (nr > 0 && nr < rows - 1 && nc > 0 && nc < cols - 1 && maze[nr][nc] == '#') {
            int wallR = r + dr[d] / 2;
            int wallC = c + dc[d] / 2;
            maze[wallR][wallC] = ' ';

            generateMaze(nr, nc);
        }
    }
}

void printMaze(int moves) {
    system("cls");
    printf(" *** MAZE GAME *** \n");
    printf("Moves: %d\n", moves);
    printf("Controls: U D L F = Move | H = Hint (*) | R = Robot Auto-Solve\n");
    printf("P = Player, E = Exit, # = Wall, * = Shortest Path\n\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int findShortestPath(int startR, int startC, int exitR, int exitC, Point path[]) {
    int visited[MAX_SIZE][MAX_SIZE] = {0};
    int parentR[MAX_SIZE][MAX_SIZE];
    int parentC[MAX_SIZE][MAX_SIZE];

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            parentR[i][j] = -1;
            parentC[i][j] = -1;
        }
    }

    Point queue[MAX_QUEUE];
    int front = 0, rear = 0;

    visited[startR][startC] = 1;
    queue[rear++] = (Point){startR, startC};

    int found = 0;

    while (front < rear) {
        Point curr = queue[front++];

        if (curr.r == exitR && curr.c == exitC) {
            found = 1;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nr = curr.r + sr[i];
            int nc = curr.c + sc[i];

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                !visited[nr][nc] && maze[nr][nc] != '#') {
                visited[nr][nc] = 1;
                parentR[nr][nc] = curr.r;
                parentC[nr][nc] = curr.c;
                queue[rear++] = (Point){nr, nc};
            }
        }
    }

    if (!found) return 0;

    int len = 0;
    int cr = exitR, cc = exitC;
    while (!(cr == startR && cc == startC)) {
        path[len++] = (Point){cr, cc};
        int pr = parentR[cr][cc];
        int pc = parentC[cr][cc];
        cr = pr;
        cc = pc;
    }

    return len;
}

void showSolutionHint(int playerR, int playerC, int exitR, int exitC, int moves) {
    Point path[MAX_QUEUE];
    int len = findShortestPath(playerR, playerC, exitR, exitC, path);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == '*') maze[i][j] = ' ';
        }
    }

    for (int i = 0; i < len; i++) {
        int r = path[i].r;
        int c = path[i].c;
        if (!(r == exitR && c == exitC) && !(r == playerR && c == playerC)) {
            maze[r][c] = '*';
        }
    }

    printMaze(moves);
    printf("\nShortest path steps: %d\n", len);
    printf("Press Enter to continue...");
    getchar();
    getchar();
}

void runRobotMode(int *playerR, int *playerC, int exitR, int exitC, int *moves) {
    Point path[MAX_QUEUE];
    int len = findShortestPath(*playerR, *playerC, exitR, exitC, path);

    for (int i = len - 1; i >= 0; i--) {
        int nextR = path[i].r;
        int nextC = path[i].c;

        maze[*playerR][*playerC] = ' ';
        *playerR = nextR;
        *playerC = nextC;
        maze[*playerR][*playerC] = 'P';
        (*moves)++;

        printMaze(*moves);
        printf("\n[ROBOT] Solving... Step %d/%d\n", len - i, len);
        Sleep(150);
    }
}

int main() {
    srand((unsigned int)time(NULL));

    int level = 2;
    printf("=== SELECT Level ===\n");
    printf("1. Easy   \n"); //(11x11)
    printf("2. Medium \n"); //(15x15)
    printf("3. Hard   \n"); //(21x21)
    printf("Enter choice (1-3): ");
    if (scanf("%d", &level) != 1) {
        level = 2;
    }

    if (level == 1) {
        rows = 11; cols = 11;
    } else if (level == 3) {
        rows = 21; cols = 21;
    } else {
        rows = 15; cols = 15;
    }

    initMaze();
    generateMaze(1, 1);

    int playerR = 1, playerC = 1;
    int exitR = rows - 2, exitC = cols - 2;

    maze[playerR][playerC] = 'P';
    maze[exitR][exitC] = 'E';

    int moves = 0;
    char input;

    while (1) {
        printMaze(moves);

        if (playerR == exitR && playerC == exitC) {
            printf("\nCongratulations!\n You won ! \n Total moves: %d\n", moves);
            break;
        }

        printf("\nChoice enter karo (U/D/L/F/H/R): ");
        scanf(" %c", &input);

        if (input == 'h' || input == 'H') {
            showSolutionHint(playerR, playerC, exitR, exitC, moves);
            continue;
        }

        if (input == 'r' || input == 'R') {
            runRobotMode(&playerR, &playerC, exitR, exitC, &moves);
            continue;
        }

        int nextR = playerR;
        int nextC = playerC;

        if (input == 'u' || input == 'U') nextR--;
        else if (input == 'd' || input == 'D') nextR++;
        else if (input == 'l' || input == 'L') nextC--;
        else if (input == 'f' || input == 'F') nextC++;
        else {
            printf("Wrong key! Press: U, L, D, F, H, or R .\n");
            Sleep(500);
            continue;
        }

        if (maze[nextR][nextC] == '#') {
            printf("Aage wall (#) hai!\n");
            Sleep(500);
        } else {
            maze[playerR][playerC] = ' ';
            playerR = nextR;
            playerC = nextC;
            maze[playerR][playerC] = 'P';
            moves++;
        }
    }

    return 0;
}
// Snake Game 
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <ctype.h>
#include <time.h>
#include <sys/ioctl.h>

#define HEIGHT 20
#define WIDTH 40

int snakeTX[100], snakeTY[100];
int snakeTLen = 0;
int gameover = 0, key = 0, score = 0;
int x, y, fruitX, fruitY;

struct termios orig_termios;

void disableRawMode() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
}

void enableRawMode() {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(disableRawMode);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int kbhit() {
    int bytesWaiting;
    ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting);
    return bytesWaiting;
}

int getch() {
    char c;
    if (read(STDIN_FILENO, &c, 1) < 0) return 0;
    return c;
}

int getInput() {
    if (!kbhit()) return 0;
    int c = getch();
    if (c == 27) { 
        if (kbhit() && getch() == 91) {
            if (kbhit()) {
                switch(getch()) {
                    case 65: return 3; // Up
                    case 66: return 4; // Down
                    case 67: return 2; // Right
                    case 68: return 1; // Left
                }
            }
        }
    } else if (tolower(c) == 'x') return 5; // Quit
    return 0;
}

void setup() {
    srand(time(NULL));
    gameover = 0;
    x = WIDTH / 2;
    y = HEIGHT / 2;

    snakeTLen = 0;
    snakeTX[0] = x;
    snakeTY[0] = y;

    fruitX = rand() % WIDTH;
    fruitY = rand() % HEIGHT;
    score = 0;
    key = 0;
}

void draw() {
    printf("\033[H\033[J"); 

    for (int i = 0; i < WIDTH + 2; i++) printf("-");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j <= WIDTH; j++) {
            if (j == 0 || j == WIDTH)
                printf("#");
            else if (i == y && j == x)
                printf("O");
            else if (i == fruitY && j == fruitX)
                printf("*");
            else {
                int prTail = 0;
                for (int k = 0; k < snakeTLen; k++) {
                    if (snakeTX[k] == j && snakeTY[k] == i) {
                        printf("o");
                        prTail = 1;
                    }
                }
                if (!prTail) printf(" ");
            }
        }
        printf("\n");
    }

    for (int i = 0; i < WIDTH + 2; i++) printf("-");
    printf("\n");

    printf("Score = %d\n", score);
    printf("Use Arrow Keys to move. Press X to quit. Press R to restart. \n");
}

void input() {
    int in = getInput();
    switch(in) {
        case 1: if (key != 2) key = 1; break; // Left
        case 2: if (key != 1) key = 2; break; // Right
        case 3: if (key != 4) key = 3; break; // Up
        case 4: if (key != 3) key = 4; break; // Down
        case 5: gameover = 1; break;         // Quit
    }
}

void logic() {
    int prevX = snakeTX[0];
    int prevY = snakeTY[0];
    int prev2X, prev2Y;
    snakeTX[0] = x;
    snakeTY[0] = y;
    for (int i = 1; i < snakeTLen; i++) {
        prev2X = snakeTX[i];
        prev2Y = snakeTY[i];
        snakeTX[i] = prevX;
        snakeTY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (key) {
        case 1: x--; break; // Left
        case 2: x++; break; // Right
        case 3: y--; break; // Up
        case 4: y++; break; // Down
    }

    if (x <= 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        gameover = 1;

    for (int i = 0; i < snakeTLen; i++)
        if (snakeTX[i] == x && snakeTY[i] == y)
            gameover = 1;

    if (x == fruitX && y == fruitY) {
        fruitX = rand() % WIDTH;
        fruitY = rand() % HEIGHT;
        score += 10;
        snakeTLen++;
    }
}

int main() {
    enableRawMode();

    while (1) {
        setup();
        while (!gameover) {
            draw();
            input();
            logic();
            usleep(180000); // 180 ms
        }

        printf("\nGame Over! Final Score: %d\n", score);
        printf("Press R to restart or X to exit: ");

        while (1) {
            int c = tolower(getch());
            if (c == 'r') break; // Restart
            if (c == 'x') return 0; // Exit
        }
    }

    return 0;
}

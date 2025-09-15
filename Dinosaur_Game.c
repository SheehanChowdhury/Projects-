#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <termios.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/ioctl.h>

/* -------------------- Terminal helpers -------------------- */

static struct termios orig_termios;
static int termWidth = 80;
static int termHeight = 25;

void initTermios(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
    struct termios newt = orig_termios;
    newt.c_lflag &= ~(ICANON | ECHO); /* non-canonical, no echo */
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void resetTermios(void) {
    tcsetattr(STDIN_FILENO, TCSANOW, &orig_termios);
}

/* check if a key is waiting (non-blocking) */
int kbhit(void) {
    struct timeval tv = {0L, 0L};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}

/* read a single character */
int getch(void) {
    return getchar();
}

/* move cursor (1-based coordinates) */
void cursor(int x, int y) {
    printf("\033[%d;%dH", y, x);
    fflush(stdout);
}

/* clear screen */
void clearScreen(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

/* Delay busy-wait */
void delay(unsigned int milsec) {
    clock_t goal = milsec + clock();
    while (goal > clock());
}

/* Detect terminal size */
void detectTerminalSize(void) {
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
        termWidth = w.ws_col > 40 ? w.ws_col : 40;   /* enforce min size */
        termHeight = w.ws_row > 20 ? w.ws_row : 20;
    }
}

/* -------------------- Game display -------------------- */

void displayGame(void) {
    clearScreen();
    cursor(termWidth/4, 2);
    printf("Click Space Bar to Jump, Press 'X' to Exit");
    cursor(termWidth - 15, 2);
    printf("Score: ");
    cursor(1, termHeight - 1);
    for (int x = 0; x < termWidth - 1; x++) putchar('_');
    fflush(stdout);
}

/* -------------------- Dino rendering -------------------- */

static int jumpH = 0;
static int speed = 40;

void displayDino(int jumpT) {
    static int animateState = 1;
    int baseY = termHeight - 6;  /* ground Y position */
    int dinoX = 2;               /* left position of dino */

    if (jumpT == 0) jumpH = 0;
    else if (jumpT == 2) jumpH--;
    else jumpH++;

    cursor(dinoX, baseY - jumpH - 4); printf("     мллл      ");
    cursor(dinoX, baseY - jumpH - 3); printf("    ллллллл     ");
    cursor(dinoX, baseY - jumpH - 2); printf("   ллллллллл    ");
    cursor(dinoX, baseY - jumpH - 1); printf("  лллллплллл   ");
    cursor(dinoX, baseY - jumpH);     printf(" млллллппллллм  ");
    cursor(dinoX, baseY + 1 - jumpH); printf(" ллллллпплллллл ");
    cursor(dinoX, baseY + 2 - jumpH); printf(" пллллллппллллп ");

    if (jumpT == 1 || jumpT == 2) {
        cursor(dinoX, baseY + 3 - jumpH); printf("   ллп плпппл   ");
        cursor(dinoX, baseY + 4 - jumpH); printf("   лм   лм      ");
    } else if (animateState == 1) {
        cursor(dinoX, baseY + 3 - jumpH); printf("  пллп  ппп     ");
        cursor(dinoX, baseY + 4 - jumpH); printf("     лм         ");
        animateState = 2;
    } else {
        cursor(dinoX, baseY + 3 - jumpH); printf("   плм пл       ");
        cursor(dinoX, baseY + 4 - jumpH); printf("         лм     ");
        animateState = 1;
    }

    fflush(stdout);
    delay(speed);
}

/* -------------------- Obstacle & collision -------------------- */

int displayOb(void) {
    static int obX = 0;
    static int prevX = 0;
    static int score = 0;

    int baseY = termHeight - 6;
    int dinoRight = 18; /* approx width of dino */

    if (obX == 0) { /* initialize */
        obX = termWidth - 6;
        prevX = obX;
    }

    /* erase previous */
    if (prevX > 0 && prevX < termWidth) {
        cursor(prevX, baseY + 1);
        printf("       ");
    }

    /* collision check */
    if (obX <= dinoRight && obX >= 2 && jumpH < 4) {
        cursor(termWidth/2 - 5, baseY - 4);
        printf("Game Over! Final Score: %d", score);
        fflush(stdout);
        return 0;
    }

    /* draw obstacle */
    if (obX > 0 && obX < termWidth) {
        cursor(obX, baseY + 1);
        printf("л    л ");
    }

    prevX = obX;
    obX--;

    if (obX < 1) {
        obX = termWidth - 6;
        score++;
        cursor(termWidth - 8, 2);
        printf("%d", score);
        fflush(stdout);
        if (speed > 20) speed--;
    }

    return 1;
}

/* -------------------- Main loop -------------------- */

int main(void) {
    char input;
    int i, running = 1;

    detectTerminalSize();
    initTermios();
    atexit(resetTermios);

    displayGame();

    while (running) {
        while (!kbhit()) {
            displayDino(0);
            if (!displayOb()) { running = 0; break; }
        }
        if (!running) break;

        input = getch();
        if (input == ' ') {
            for (i = 0; i < 10; i++) {
                displayDino(1);
                if (!displayOb()) { running = 0; break; }
            }
            for (i = 0; i < 10 && running; i++) {
                displayDino(2);
                if (!displayOb()) { running = 0; break; }
            }
        } else if (input == 'x' || input == 'X') {
            break;
        }
    }

    resetTermios();
    cursor(1, termHeight);
    printf("\nThanks for playing!\n");
    return 0;
}

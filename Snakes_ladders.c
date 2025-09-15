// Snakes and ladders game
#include <stdio.h>
#include <stdlib.h> 
#include <time.h>

int rolldie () {
    return rand() % 6 + 1;
    }

int player1 = 0, player2 = 0;

void boarddim() {
    int board [101];
    for (int i = 1; i <= 100; i++) {
        board[i] = i;
    }

    int alt = 0; 
    int LefR = 101;
    int RigL = 80;

    int val = 100;
    while (val--) {
        if (alt == 0) {
            LefR--;
            if (LefR == player1) {
                printf("Player 1  \n");
            }
            else if (LefR == player2) {
                printf("Player 1  \n");
            }
            else 
                printf ("%d ", board[LefR]);
            if (LefR % 10 == 1) {
                printf("\n\n");
                alt = 1;
                LefR -= 10;
            }
        }
        else {
            RigL++;
            if (RigL == player1) {
                printf("Player 2  \n");
            }
            else if (RigL == player2) {
                printf("Player 2  \n");
            }
            else 
                printf ("%d ", board[RigL]);
            if (RigL % 10 == 0) {
                printf("\n\n");
                alt = 0;
                RigL -= 30;
            }
        }
        if (RigL == 10)
            break;
    }
    printf("\n");
}

int playermov (int curplayer, int roll) {
    int newPos = curplayer + roll;
    int SAL[101];
    for (int i = 0; i <= 100; i++) {
        SAL[i] = 0;
    }

    SAL[6] = 40;
    SAL[23] = -10;
    SAL[45] = -7;
    SAL[61] = -18;
    SAL[65] = -8;
    SAL[77] = 5;
    SAL[98] = -10;

    int newSquare = newPos + SAL[newPos];
    if (newSquare > 100) {
        return curplayer;
    }
    return newSquare; 
}

int main() {
    srand(time(0));
    int curplayer = 1;
    int won = 0;

    printf("Snakes and Ladders\n");

    while (!won) {
        printf( "\nPLayer %d, click enter to roll the die", curplayer);
        getchar(); 
        
        int roll = rolldie();
        printf("You rolled a %d.\n", roll);

        if (curplayer == 1) {
            player1 = playermov(player1, roll);
            printf("Player 1 in now on sqaure %d\n\n", player1);
            
            boarddim();
            if (player1 == 100) {
                printf("Player 1 wins!\n");
                won = 1;
            }
        }
        else {
            player2 = playermov(player2, roll);
            printf("Player 2 in now on sqaure %d\n\n", player2);
            
            boarddim();
            if (player2 == 100) {
                printf("Player 2 wins!\n");
                won = 1;
            }
        }
        curplayer = (curplayer == 1) ? 2 : 1;
    }
    return 0;
}


// Voting System 
#include <stdio.h>

#define maxCandi 100

// Candidate structure
typedef struct candi {
    char name[100];
    int votes;
    char symbol[10];
} candi;

// Globals
candi allCandi[maxCandi];
int candiCount = 0;

// Functions
void fillCandi(int);
void displayCandis();
void votes(int);
void results();

int main() {
    printf("Enter the number of Candidates (1-%d): ", maxCandi);
    scanf("%d", &candiCount);

    if (candiCount <= 0 || candiCount > maxCandi) {
        printf("Invalid number...ERROR\n");
        return 0;
    }

    for (int i = 0; i < candiCount; i++) {
        fillCandi(i);
    }

    int voteNum;
    printf("Enter the number of Voters: ");
    scanf("%d", &voteNum);

    for (int i = 0; i < voteNum; i++) {
        votes(i);
    }

    results();
    return 0;
}

void fillCandi(int cNum) {
    sprintf(allCandi[cNum].symbol, "CAN%d", cNum + 1);

    printf("Enter the name of candidate %d: ", cNum + 1);
    scanf("%s", allCandi[cNum].name);

    allCandi[cNum].votes = 0;

    printf("Assigned Symbol: %s\n", allCandi[cNum].symbol);
}

void displayCandis() {
    if (candiCount == 0) {
        printf("Candidates Unavailable\n");
        return;
    }

    printf("\nCandidates:\n");
    for (int j = 0; j < candiCount; j++) {
        printf("%d. %s (Symbol: %s)\n", j + 1, allCandi[j].name, allCandi[j].symbol); 
    }
    printf("\n");
}

void votes(int voteCount) {
    displayCandis();
    printf("Voter %d, Enter a Candidate (1-%d): ", voteCount + 1, candiCount);
    int choice;
    scanf("%d", &choice);

    if (choice >= 1 && choice <= candiCount) {
        allCandi[choice - 1].votes++;
    } else {
        printf("Invalid, Recast Vote!\n");
        votes(voteCount);
    }
}

void results() {
    int maxVote = 0;
    int winIndex = -1;
    int winFreq = 0;

    for (int i = 0; i < candiCount; i++) {
        if (allCandi[i].votes > maxVote) {
            maxVote = allCandi[i].votes;
            winIndex = i;
        }
    }

    for (int i = 0; i < candiCount; i++) {
        if (allCandi[i].votes == maxVote) {
            winFreq++;
        }
    }

    printf("\n-----RESULT-----\n");

    if (winFreq > 1) {
        printf("No candidate has majority vote resulting in a tie.\n");
    } else if (winIndex != -1) {
        printf("The winner is: %s\nCandidate Symbol: %s\nwith %d votes!\n",
               allCandi[winIndex].name,
               allCandi[winIndex].symbol, maxVote);
    } else {
        printf("No winner.\n");
    }
}

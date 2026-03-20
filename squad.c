#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct playerNode {
    char name[20];
    int age;
    char role[20];
    int matches_played;
    float batting_avg;
    float bowling_avg;
    float strike_rate;
    float economy_rate;
    int total_runs;
    int total_wickets;
    int highest_score;
    char best_bowling[10];
    int is_available;
    int jersey_number;
    struct playerNode* next;
} playerNode;

void insertPlayer(playerNode** head, playerNode* newP) {
    if (*head == NULL) {
        *head = newP;
        return;
    }

    playerNode* cur = *head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = newP;
}

int removePlayer(playerNode** head, char name[]) {
    playerNode *cur = *head, *prev = NULL;

    if (cur == NULL) {
        printf("List is empty.\n");
        return 0;
    }

    if (strcmp(cur->name, name) == 0) {
        *head = cur->next;
        free(cur);
        printf("Player removed successfully.\n");
        return 1;
    }

    while (cur != NULL && strcmp(cur->name, name) != 0) {
        prev = cur;
        cur = cur->next;
    }

    if (cur == NULL) {
        printf("Player not found.\n");
        return 0;
    }

    prev->next = cur->next;
    free(cur);

    printf("Player removed successfully.\n");
    return 1;
}

playerNode* createPlayer() {
    playerNode* newP = (playerNode*)malloc(sizeof(playerNode));

    if (newP == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    printf("\n--- Enter replacement player details ---\n");

    printf("Name: ");
    scanf("%s", newP->name);

    printf("Age: ");
    scanf("%d", &newP->age);

    printf("Role: ");
    scanf("%s", newP->role);

    printf("Matches Played: ");
    scanf("%d", &newP->matches_played);

    printf("Batting Average: ");
    scanf("%f", &newP->batting_avg);

    printf("Bowling Average: ");
    scanf("%f", &newP->bowling_avg);

    printf("Strike Rate: ");
    scanf("%f", &newP->strike_rate);

    printf("Economy Rate: ");
    scanf("%f", &newP->economy_rate);

    printf("Total Runs: ");
    scanf("%d", &newP->total_runs);

    printf("Total Wickets: ");
    scanf("%d", &newP->total_wickets);

    printf("Highest Score: ");
    scanf("%d", &newP->highest_score);

    printf("Best Bowling: ");
    scanf("%s", newP->best_bowling);

    printf("Is Available (1/0): ");
    scanf("%d", &newP->is_available);

    printf("Jersey Number: ");
    scanf("%d", &newP->jersey_number);

    newP->next = NULL;

    return newP;
}


void display(playerNode* head) {
    printf("\n--- Player List ---\n");

    if (head == NULL) {
        printf("No players in the list.\n");
        return;
    }

    while (head != NULL) {
        printf("Name: %s | Role: %s | Runs: %d | Wickets: %d\n",
               head->name, head->role, head->total_runs, head->total_wickets);
        head = head->next;
    }
}

//find top scorer
playerNode* topScorer(playerNode* head) {
    if (head == NULL) return NULL;

    playerNode* best = head;

    while (head != NULL) {
        if (head->total_runs > best->total_runs) {
            best = head;
        }
        head = head->next;
    }
    return best;
}



int main() {
    int n;
    playerNode* head = NULL;

    printf("Enter the number of players: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\n--- Enter details for player %d ---\n", i + 1);
        playerNode* newP = createPlayer();
        insertPlayer(&head, newP);
    }

    // loop for looking for injury players
    while (1) {
        char name[20];
        printf("\nEnter injured/suspended player name (or 0 to stop): ");
        scanf("%s", name);
        if (strcmp(name, "0") == 0) {
            break;
        }

        int removed = removePlayer(&head, name);

        if (removed) {
            playerNode* replacement = createPlayer();
            insertPlayer(&head, replacement);
            printf("Replacement player added successfully.\n");
        }
    }

    display(head);

    playerNode* best = topScorer(head);
    if (best != NULL) {
        printf("\nTop Scorer: %s with %d runs\n", best->name, best->total_runs);
    }



    return 0;
}
#include "solver.h"
#include <stdio.h>
#include <string.h>

void solver_play(const char *target) {
    char candidates[MAX_WORDS][WORD_LENGTH + 1];
    int candidate_count = word_count;

    for (int i = 0; i < word_count; i++)
        strcpy(candidates[i], dictionary[i]);

    for (int attempt = 1; attempt <= 6; attempt++) {
        char guess[WORD_LENGTH + 1];
        strcpy(guess, candidates[0]);

        Feedback feedback[WORD_LENGTH];
        get_feedback(guess, target, feedback);

        printf("Attempt %d: %s -> ", attempt, guess);
        for (int i = 0; i < WORD_LENGTH; i++) {
            if (feedback[i] == GREEN) printf("G ");
            else if (feedback[i] == YELLOW) printf("Y ");
            else printf("X ");
        }
        printf("\n");

        if (strcmp(guess, target) == 0) {
            printf("Solver won in %d attempts!\n", attempt);
            return;
        }

        char new_candidates[MAX_WORDS][WORD_LENGTH + 1];
        int new_count = 0;

        for (int i = 0; i < candidate_count; i++) {
            int valid = 1;
            for (int j = 0; j < WORD_LENGTH; j++) {
                if (feedback[j] == GREEN && candidates[i][j] != guess[j])
                    valid = 0;
                if (feedback[j] == GRAY && strchr(candidates[i], guess[j]))
                    valid = 0;
            }
            if (valid)
                strcpy(new_candidates[new_count++], candidates[i]);
        }

        for (int i = 0; i < new_count; i++)
            strcpy(candidates[i], new_candidates[i]);

        candidate_count = new_count;
    }

    printf("Solver failed to guess the word.\n");
}

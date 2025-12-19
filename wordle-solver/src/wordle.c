#include "wordle.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

char dictionary[MAX_WORDS][WORD_LENGTH + 1];
int word_count = 0;

void load_dictionary(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open dictionary file.\n");
        exit(1);
    }

    while (fscanf(file, "%5s", dictionary[word_count]) != EOF) {
        word_count++;
    }
    fclose(file);
}

void choose_random_word(char *target) {
    srand(time(NULL));
    strcpy(target, dictionary[rand() % word_count]);
}

int is_valid_word(const char *word) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(dictionary[i], word) == 0)
            return 1;
    }
    return 0;
}

void get_feedback(const char *guess, const char *target, Feedback feedback[]) {
    for (int i = 0; i < WORD_LENGTH; i++) {
        if (guess[i] == target[i]) {
            feedback[i] = GREEN;
        } else if (strchr(target, guess[i])) {
            feedback[i] = YELLOW;
        } else {
            feedback[i] = GRAY;
        }
    }
}

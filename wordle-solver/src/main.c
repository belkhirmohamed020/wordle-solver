#include "wordle.h"
#include "solver.h"
#include <stdio.h>

int main() {
    char target[WORD_LENGTH + 1];

    load_dictionary("words.txt");
    choose_random_word(target);

    printf("Wordle Solver Starting...\n");
    solver_play(target);

    return 0;
}

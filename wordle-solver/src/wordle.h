#ifndef WORDLE_H
#define WORDLE_H

#define WORD_LENGTH 5
#define MAX_WORDS 10000

typedef enum {
    GRAY,
    YELLOW,
    GREEN
} Feedback;

void load_dictionary(const char *filename);
void choose_random_word(char *target);
void get_feedback(const char *guess, const char *target, Feedback feedback[]);
int is_valid_word(const char *word);
int play_wordle();

extern char dictionary[MAX_WORDS][WORD_LENGTH + 1];
extern int word_count;

#endif

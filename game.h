#ifndef GAME_H
#define GAME_H

#include "word.h"

#define MAX_ATTEMPTS 6
#define ALPHABET_SIZE 32

enum Letter {
    letter_umknown,
    letter_absent,
    letter_present,
    correct
};

typedef struct {
    word word;
    word guesses[MAX_ATTEMPTS];
    int results[MAX_ATTEMPTS][WORD_LEN];
    int attempts;
    int won;
    int keys[ALPHABET_SIZE];
} game;

void game_start(game *g, const word *game_word);
void game_check(const word *game_word, const word *guess, int result[WORD_LEN]);

void game_make_guess(game *g, const word *guess);

int is_game_over(const game *g);

#endif
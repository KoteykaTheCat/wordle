#include <stdio.h>
#include "display.h"

#define COLOR_RESET "\x1b[0m"
#define COLOR_CORRECT "\x1b[42;30m" 
#define COLOR_PRESENT "\x1b[43;30m"
#define COLOR_ABSENT "\x1b[100;97m"

const char *keyboard_rows[3] = {
    "йцукенгшщзхъ",
    "фывапролджэ",
    "ячсмитьбю"
};

const char *color_for(int status) {
    switch (status) {
    	case correct: return COLOR_CORRECT;
   		case letter_present: return COLOR_PRESENT;
    	case letter_absent: return COLOR_ABSENT;
    	default: return COLOR_RESET;
    }
}

void print_cell(int letter, int status) {
    printf("%s ", color_for(status));
    print_letter(letter);
    printf(" %s", COLOR_RESET);
}

void print_grid(const game *game) {
    for (int row = 0; row < MAX_ATTEMPTS; row++) {
        printf("  ");
        for (int col = 0; col < WORD_LEN; col++) {
            if (row < game->attempts) print_cell(game->guesses[row].letters[col], game->results[row][col]);
            else printf(" - ");
            printf(" ");
        }
        printf("\n");
    }
}

void print_keyboard(const game *game) {
    int row, cp;
    const char *p;
    for (row = 0; row < 3; row++) {
        printf("%*s", row * 2 + 1, "");
        p = keyboard_rows[row];
        while ((cp = utf8_next(&p)) > 0) print_cell(cp, game->keys[cp - 0x430]);
        printf("\n");
    }
}

void display_game(const game *game) {
    printf("\n");
    print_grid(game);

    printf("\n");
    print_keyboard(game);

    printf("\n");
}
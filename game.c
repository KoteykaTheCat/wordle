#include "game.h"

void game_start(game *game, const word *word) {
	game->word = *word;
	game->attempts = 0;
	game->won = 0;
	for (int i = 0; i < ALPHABET_SIZE; i++) game->keys[i] = letter_umknown;
}

void game_check(const word *secret, const word *guess, int result[WORD_LEN]) {
	int used[WORD_LEN] = {0};
	for (int i = 0; i < WORD_LEN; i++) result[i] = letter_absent;
	for (int i = 0; i < WORD_LEN; i++) {
		if (guess->letters[i] == secret->letters[i]) {
			result[i] = correct;
			used[i] = 1;
		}
	}
	for (int i = 0; i < WORD_LEN; i++) {
		if (result[i] == correct) continue;
		for (int j = 0; j < WORD_LEN; j++) {
			if (!used[j] && guess->letters[i] == secret->letters[j]) {
				result[i] = letter_present;
				used[j] = 1;
				break;
			}
		}
	}
}

void game_make_guess(game *game, const word *guess) {
	int n = game->attempts;
	int i, idx;
	game->guesses[n] = *guess;
	game_check(&game->word, guess, game->results[n]);
	for (i = 0; i < WORD_LEN; i++) {
		idx = guess->letters[i] - 0x430;
		if (game->results[n][i] > game->keys[idx]) game->keys[idx] = game->results[n][i];
	}
	game->attempts++;
	if (word_equal(&game->word, guess)) game->won = 1;
}

int is_game_over(const game *game) { return game->won || game->attempts >= MAX_ATTEMPTS; }
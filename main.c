#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "word.h"
#include "dict.h"
#include "game.h"
#include "scores.h"
#include "display.h"

#define WORDS_FILE  "words.txt"
#define SCORES_FILE "scores.txt"

int play_round(const dict *dict) {
	game game;
	word guess;
	char line[256];
	const char *message = "";

	game_start(&game, dict_random(dict));

	while (!is_game_over(&game)) {
		display_game(&game);
		if (message[0] != '\0') printf("\n%s\n", message);
		message = "";

		printf("\nпопытка %d/%d:\n", game.attempts + 1, MAX_ATTEMPTS);
		if (scanf("%255s", line) != 1) return -1;

		if (!word_from_string(line, &guess)) {
			message = "нужно ввести слово из 5 русских букв";
			continue;
		}
		if (!dict_contains(dict, &guess)) {
			message = "такого слова нет в словаре";
			continue;
		}
		game_make_guess(&game, &guess);
	}

	display_game(&game);
	if (game.won) printf("\nугадал с %d попытки\n", game.attempts);
	else {
		printf("\nпопытки закончились, загаданное слово: ");
		word_print(&game.word);
		printf("\n");
	}
	return game.won;
}

int main() {
	dict dict;
	scores scores;
	int result;

	srand(time(NULL));

	if (dict_load(&dict, WORDS_FILE) == 0) {
		printf("не удалось загрузить слова из файла\n");
		return 1;
	}
	scores_load(&scores, SCORES_FILE);

	result = play_round(&dict);
	scores_add_result(&scores, result);
	if (!scores_save(&scores, SCORES_FILE)) printf("не удалось сохранить статистику");
	printf("\n");
	scores_print(&scores);

	return 0;
}
#include <stdio.h>
#include "scores.h"

void scores_load(scores *scores, const char *filename) {
	FILE *file;

	scores->played = 0;
	scores->wins = 0;
	scores->streak = 0;
	scores->best_streak = 0;

	file = fopen(filename, "r");
	if (file == NULL) return;

	if (fscanf(file, "%d %d %d %d", &scores->played, &scores->wins, &scores->streak, &scores->best_streak) != 4) {
		scores->played = 0;
		scores->wins = 0;
		scores->streak = 0;
		scores->best_streak = 0;
	}
	fclose(file);
}

int scores_save(const scores *scores, const char *filename) {
	FILE *file = fopen(filename, "w");
	if (file == NULL) return 0;
	fprintf(file, "%d %d %d %d\n", scores->played, scores->wins, scores->streak, scores->best_streak);
	fclose(file);
	return 1;
}

void scores_add_result(scores *scores, int won) {
	scores->played++;
	if (won) {
		scores->wins++;
		scores->streak++;
		if (scores->streak > scores->best_streak) scores->best_streak = scores->streak;
	}
	else scores->streak = 0;
}

void scores_print(const scores *scores) {
	int percent = 0;
	if (scores->played > 0) percent = scores->wins * 100 / scores->played;
	printf("   статистика\n\n");
	printf("сыграно:      %d\n", scores->played);
	printf("побед:        %d (%d%%)\n", scores->wins, percent);
	printf("серия побед:  %d\n", scores->streak);
	printf("лучшая серия: %d\n", scores->best_streak);
}
#ifndef SCORES_H
#define SCORES_H

typedef struct {
    int played;
    int wins;
    int streak;
    int best_streak;
} scores;

void scores_load(scores *scores, const char *filename);

int scores_save(const scores *scores, const char *filename);

void scores_add_result(scores *scores, int won);

void scores_print(const scores *scores);

#endif
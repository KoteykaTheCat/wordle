#ifndef WORD_H
#define WORD_H

#define WORD_LEN 5

typedef struct {
   int letters[WORD_LEN];
} word;

int utf8_next(const char **p);

int normalize_letter(int letter);

int word_from_string(const char *string, word *word);

int word_equal(const word *a, const word *b);

void print_letter(int cp);
void word_print(const word *w);

#endif
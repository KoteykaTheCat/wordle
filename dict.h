#ifndef DICTIONARY_H
#define DICTIONARY_H

#include "word.h"

#define MAX_WORDS 5000

typedef struct {
    word words[MAX_WORDS];
    int count;
} dict;

int dict_load(dict *d, const char *filename);

const word *dict_random(const dict *d);

int dict_contains(const dict *d, const word *w);

#endif
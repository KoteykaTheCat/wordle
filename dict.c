#include <stdio.h>
#include <stdlib.h>
#include "dict.h"

int dict_load(dict *dict, const char *filename) {
	FILE *f;
	char line[100];
	word w;
	dict->count = 0;
	f = fopen(filename, "r");
	if (f == NULL) return 0;
	while (fgets(line, sizeof line, f) != NULL && dict->count < MAX_WORDS) {
		if (word_from_string(line, &w)) {
			dict->words[dict->count] = w;
			dict->count++;
		}
	}
	fclose(f);
	return dict->count;
}

const word *dict_random(const dict *dict) { return &dict->words[rand() % dict->count]; }

int dict_contains(const dict *dict, const word *word) {
	for (int i = 0; i < dict->count; i++) if (word_equal(&dict->words[i], word)) return 1;
	return 0;
}
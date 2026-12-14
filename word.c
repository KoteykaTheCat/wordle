#include <stdio.h>
#include "word.h"

int utf8_next(const char **p) {
	const unsigned char *s = (const unsigned char *)*p;
	int letter;
	if (s[0] == 0) return 0;
	if (s[0] < 0x80) { // обычный ascii 
		letter = s[0];
		*p += 1;
	}
	else if ((s[0] & 0xE0) == 0xC0 && (s[1] & 0xC0) == 0x80) {
		letter = ((s[0] & 0x1F) << 6) | (s[1] & 0x3F); // 2 байта
		*p += 2;
	}
	else { // остальное не поддерживаем
		*p += 1;
		letter = -1;
	}
	return letter;
}

int normalize_letter(int letter) {
	if (letter >= 0x410 && letter <= 0x42F) letter += 0x20; // А-Я -> а-я
	if (letter == 0x401 || letter == 0x451) letter = 0x435; // Ё, ё -> е
	if (letter >= 0x430 && letter <= 0x44F) return letter;
	return 0;
}

int word_from_string(const char *string, word *word) {
	int count = 0;
	int letter;
	while (*string == ' ') string++;
	while (*string != '\0' && *string != '\n' && *string != '\r' && *string != ' ') {
		letter = utf8_next(&string);
		if (letter == -1) continue;
		letter = normalize_letter(letter);
		if (letter == 0) return 0;
		if (count < WORD_LEN) {
			word->letters[count] = letter;
			count++;
		}
		else return 0;
	}
	return count == WORD_LEN;
}

int word_equal(const word *a, const word *b) {
	for (int i = 0; i < WORD_LEN; i++) if (a->letters[i] != b->letters[i]) return 0;
	return 1;
}

void print_letter(int letter) {
	if (letter < 0x80) putchar(letter);
	else {
		putchar(0xC0 | (letter >> 6));
		putchar(0x80 | (letter & 0x3F));
	}
}

void word_print(const word *word) {
	int i;
	for (i = 0; i < WORD_LEN; i++) print_letter(word->letters[i]);
}
wordle: main.c word.c dict.c game.c scores.c display.c
	gcc -o wordle main.c word.c dict.c game.c scores.c display.c

clean:
	rm -f wordle
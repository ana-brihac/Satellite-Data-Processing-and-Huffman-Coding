build:
	gcc -Wall -g tema2.c biblioteca.c -o tema2

clean:
	rm -rf tema2

all: build

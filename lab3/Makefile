all: parent child

parent: parent.c common.h
	cc -Wall -Wextra parent.c -o parent

child: child.c common.h
	cc -Wall -Wextra child.c -o child

clean:
	rm -f parent child

.PHONY: all clean

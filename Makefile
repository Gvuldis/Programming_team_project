CC = gcc
CFLAGS = -Wall -Wextra -std=c99

test: post_manager.c post_manager.h test.c
	$(CC) $(CFLAGS) post_manager.c test.c -o test
	./test

clean:
	rm -f test tmp_blog.html

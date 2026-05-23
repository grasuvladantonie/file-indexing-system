CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
TARGET = search_index
SRCS = main.c fisiere.c trie.c
OBJS = $(SRCS:.c=.o)

build: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: build clean
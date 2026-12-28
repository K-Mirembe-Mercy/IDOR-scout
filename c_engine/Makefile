
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Werror -O2

TARGET = response_analyzer
SOURCE = response_analyzer.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean

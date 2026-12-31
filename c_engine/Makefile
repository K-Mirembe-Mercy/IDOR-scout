
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Werror -O2

TARGET = response_analyzer

SOURCES = response_analyzer.c \
          endpoint_parser.c \
          idor_detector.c \
          response_fingerprint.c \
          evidence_report.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean

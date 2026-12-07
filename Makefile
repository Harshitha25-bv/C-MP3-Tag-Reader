CC = gcc
CFLAGS = -Wall -Wextra

SOURCES = main.c view.c edit.c
TARGET = a.out

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) temp.mp3

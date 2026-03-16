CC = gcc
CFLAGS = -g -Wall
TARGET = leak_test

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

clean:
	rm -f $(TARGET)

run: all
	./$(TARGET)

check: all
	valgrind --leak-check=full ./$(TARGET)

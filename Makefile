CC = gcc
CFLAGS = -Wall -Wextra -O2
TARGET = main
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET) /home/vorob/

clean:
	rm -f $(TARGET)

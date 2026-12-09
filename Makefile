CC = cc
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lm

TARGET = prac3
SRC = VergesMarc-Prac3.c
A ?= 1

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET) $(A)

plot: run
	gnuplot plot.gp

clean:
	rm -f $(TARGET) out.txt

.PHONY: all run plot clean

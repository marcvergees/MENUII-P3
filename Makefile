CC = cc
CFLAGS = -Wall -Wextra -O2
LDFLAGS = -lm

TARGET = prac3
SRC = VergesMarc-Prac3.c
A ?= 3
A_VALUES = 1 2 3 4 5

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET) $(A)

run_all: $(TARGET)
	@for a in $(A_VALUES); do \
		./$(TARGET) $$a; \
		if [ -f out.txt ]; then mv out.txt out_$$a.txt; fi; \
	done

plot: run
	gnuplot plot.gp

plot_all: run_all
	gnuplot plot_all.gp

clean:
	rm -f $(TARGET) out.txt out_*.txt

.PHONY: all run run_all plot plot_all clean

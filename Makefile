CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -O2 -I include -D_POSIX_C_SOURCE=200809L
TARGET  = babyfoot
SRCS    = src/main.c src/init.c src/input.c src/physics.c \
          src/render.c src/skills.c src/menu.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $^ -lm

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)

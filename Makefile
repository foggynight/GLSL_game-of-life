PROG   := game-of-life
SRCS   := src/main.c
CFLAGS := -g
CWARNS := -Wall -Wextra -Wpedantic
CLIBS  := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

.PHONY: all
all:
	gcc -o $(PROG) $(CFLAGS) $(CWARNS) $(SRCS) $(CLIBS)

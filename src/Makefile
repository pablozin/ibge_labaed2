CC = gcc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic -I.
LDFLAGS = -L. -libge -Wl,-rpath,'$$ORIGIN' -lm

SRCS = $(wildcard q*.c)
BINS = $(SRCS:.c=)

.RECIPEPREFIX = >

all: $(BINS)

%: %.c
> $(CC) $(CFLAGS) $< $(LDFLAGS) -o $@

clean:
> rm -f $(BINS)

.PHONY: all clean

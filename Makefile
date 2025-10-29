
CC      := gcc
CSTD    := -std=c11
PTHREAD := -pthread
CFLAGS  := $(CSTD) -O2 -Wall -Wextra -Wpedantic $(PTHREAD)
LDLIBS  := $(PTHREAD)

TARGETS := challenge02 challenge03 challenge05 challenge06 challenge07 challenge08 challenge09

all: $(TARGETS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

run%: %
	./$<

clean:
	rm -f $(TARGETS) *.o

.PHONY: all clean

config ?= debug

CC := clang
CFLAGS := -Wall -Wextra -std=c11
DEBUG_FLAGS := -DDEBUG -g
RELEASE_FLAGS := -DNDEBUG -O3
IFLAGS := -I./include

ifeq ($(OS),Windows_NT)
else
	CFLAGS += -lm
	DEBUG_FLAGS += -fsanitize=address
endif

ifeq ($(config), debug)
	CFLAGS += $(DEBUG_FLAGS)
else
	CFLAGS += $(RELEASE_FLAGS)
endif

all: build run

run:
	./build/main.bin

.PHONY: build
build:
	@-mkdir build
	$(CC) src/main.c -o build/main.bin $(IFLAGS) $(CFLAGS)


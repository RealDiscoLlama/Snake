# Simple Makefile for GBDK-2020
# Usage:
# 1) Install GBDK-2020 and set GBDK_HOME to its path (e.g., /usr/local/gbdk)
# 2) Run: make
# Result: build/snake.gb

GBDK_HOME ?= /opt/gbdk
LCC = $(GBDK_HOME)/bin/lcc

PROJECT = snake
SRC = src/main.c
BUILD = build
OBJ = $(BUILD)/main.o

CFLAGS = -Wa-l -Wl-m -Wl-j -Wf-bo0 -Wf-ba0 -Wf-pm
# -Wf-bo0/-ba0 tries to keep code/data in bank 0 for a tiny game

all: $(BUILD)/$(PROJECT).gb

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(LCC) -c -o $@ $<

$(BUILD)/$(PROJECT).gb: $(OBJ)
	$(LCC) -o $@ $(OBJ)

clean:
	rm -rf $(BUILD)

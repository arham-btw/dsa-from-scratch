CC       ?= gcc
AR       ?= ar
CPPFLAGS += -Iinclude
CFLAGS   ?= -std=c11 -Wall -Wextra -g -fsanitize=address,undefined
BUILD    := build

LIB_SOURCES := \
	src/queue.c \
	src/generic_avl.c \
	src/int_avl.c \
	src/bst.c \
	src/hashmap.c \
	src/treemap.c
LIB_OBJECTS := $(patsubst src/%.c,$(BUILD)/%.o,$(LIB_SOURCES))
LIBRARY     := $(BUILD)/libdsa.a

.PHONY: all library generic-avl int-avl bst hashmap run run-generic-avl \
	run-int-avl run-bst run-hashmap clean

all: generic-avl int-avl bst hashmap

library: $(LIBRARY)

generic-avl: $(BUILD)/generic_avl
int-avl: $(BUILD)/int_avl
bst: $(BUILD)/bst
hashmap: $(BUILD)/hashmap

$(BUILD)/generic_avl: binary_search_trees/main.c $(LIBRARY) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIBRARY) -o $@

$(BUILD)/int_avl: binary_search_trees/int_avl_demo.c $(LIBRARY) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIBRARY) -o $@

$(BUILD)/bst: binary_search_trees/bst_demo.c $(LIBRARY) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIBRARY) -o $@

$(BUILD)/hashmap: hashtable/separate_chaining.c $(LIBRARY) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIBRARY) -o $@

$(LIBRARY): $(LIB_OBJECTS) | $(BUILD)
	$(AR) rcs $@ $^

$(BUILD)/%.o: src/%.c $(wildcard include/dsa/*.h) | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD):
	mkdir -p $@

run: run-generic-avl

run-generic-avl: generic-avl
	LSAN_OPTIONS=use_stacks=0:use_registers=0 ./$(BUILD)/generic_avl

run-int-avl: int-avl
	./$(BUILD)/int_avl

run-bst: bst
	./$(BUILD)/bst

run-hashmap: hashmap
	./$(BUILD)/hashmap

clean:
	rm -rf $(BUILD)

CC      = gcc
CFLAGS  = -Wall -Wextra -g -fsanitize=address,undefined
BUILD   = build

TARGET  = $(BUILD)/generic_avl
SRCS    = main.c generic_avl.c queue.c
OBJS    = $(SRCS:%.c=$(BUILD)/%.o)

.PHONY: all run clean

all: $(TARGET)

# Link all .o files into the final executable
$(TARGET): $(OBJS) | $(BUILD)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

# Compile each .c file into build/*.o
$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

# Recompile automatically when headers change
$(BUILD)/main.o $(BUILD)/generic_avl.o: generic_avl.h
$(BUILD)/generic_avl.o $(BUILD)/queue.o: queue.h

# Create the build/ folder if it doesn't exist
$(BUILD):
	mkdir -p $(BUILD)

run: $(TARGET)
	LSAN_OPTIONS=use_stacks=0:use_registers=0 ./$(TARGET)

clean:
	rm -rf $(BUILD)

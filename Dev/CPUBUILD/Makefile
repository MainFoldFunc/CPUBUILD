CC      := gcc
SRC_DIR := src
INC_DIR := include
OBJ_DIR := build
BIN_DIR := bin

# Automatically find all subdirectories inside include/ and pass them as -I flags
INC_FLAGS := $(addprefix -I,$(shell find $(INC_DIR) -type d 2>/dev/null))

CFLAGS  := -Wall -Wextra -std=c11 -g $(INC_FLAGS)
LDFLAGS := 
LDLIBS  := 

TARGET  := $(BIN_DIR)/emulator

SRCS    := $(shell find $(SRC_DIR) -name '*.c')
INCS    := $(shell find $(INC_DIR) -name '*.h' 2>/dev/null)
OBJS    := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS    := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(INCS)
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

run: all
	./$(TARGET)

-include $(DEPS)

.PHONY: all clean run

TARGET_EXEC = addressbook

SRC_DIR := ./src
INC_DIRS := ./include
BUILD_DIR := ./build
BIN_DIR := ./bin

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)
INC_FLAGS := $(addprefix -I,$(INC_DIRS))

CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror -g

.PHONY: all clean

all: $(BIN_DIR)/$(TARGET_EXEC)

$(BIN_DIR)/$(TARGET_EXEC): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@

$(BUILD_DIR)/%.o:$(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c -MMD -MP $(CPPFLAGS) $(CFLAGS) $(INC_FLAGS) $< -o $@

-include $(DEPS)

clean:
	rm -rf ./bin ./build

CC := gcc
TARGET_EXEC = addressbook

SRC_DIR   := .
BIN_DIR   := ../build/bin
BUILD_DIR := ../build/src
INC_DIRS  := ../include
LIB_DIR   := ../build/lib
LIB_REL   := ../lib

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

INC_FLAGS := $(addprefix -I,$(INC_DIRS))
LDFLAGS   := -L$(LIB_DIR) -Wl,-rpath,'$$ORIGIN/$(LIB_REL)'
LDLIBS    := -laddress_list

CFLAGS_DEBUG   := -Wall -Wextra -Werror -g -O0
CFLAGS_RELEASE := -Wall -Wextra -Werror -O2
CFLAGS := $(CFLAGS_DEBUG)


.PHONY: all clean release debug strip


all: $(BIN_DIR)/$(TARGET_EXEC)

debug:
	@$(MAKE) clean
	@$(MAKE) CFLAGS="$(CFLAGS_DEBUG)" all

release:
	@$(MAKE) clean
	@$(MAKE) CFLAGS="$(CFLAGS_RELEASE)" all
	@strip $(BIN_DIR)/$(TARGET_EXEC)

$(BIN_DIR)/$(TARGET_EXEC): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $^ -o $@ $(LDFLAGS) $(LDLIBS)

$(BUILD_DIR)/%.o:$(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) -c -MMD -MP $(CPPFLAGS) $(CFLAGS) $(INC_FLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)


-include $(DEPS)

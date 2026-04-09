CC := gcc

LIBNAME   := address_list
VERSION   := 1.0.0
SONAME    := lib$(LIBNAME).so.1
REALNAME  := lib$(LIBNAME).so.$(VERSION)
LINKNAME  := lib$(LIBNAME).so

BUILD_DIR := ../build/lib
INC_DIRS  := ../include

SRCS := address_list.c
OBJS := $(BUILD_DIR)/address_list.o
DEPS := $(OBJS:.o=.d)

CPPFLAGS := -I$(INC_DIRS)
CFLAGS   := -Wall -Wextra -Werror -fPIC
LDFLAGS  := -shared -Wl,-soname,$(SONAME)

.PHONY: all clean

all: $(BUILD_DIR)/$(REALNAME)

$(BUILD_DIR)/$(REALNAME): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^
	ln -sf $(REALNAME) $(BUILD_DIR)/$(SONAME)
	ln -sf $(SONAME)   $(BUILD_DIR)/$(LINKNAME)

$(OBJS): $(SRCS) | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

clean:
	rm -rf $(BUILD_DIR)

-include $(DEPS)

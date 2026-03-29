CC      := gcc
CFLAGS  := -g -Wall -Wextra -Wno-unused-parameter -std=c11 -I..
AR      := ar
ARFLAGS := rcs

SRC := $(wildcard *.c)
OBJ := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

TP_INC := -I../../third_party/include

BUILD_DIR ?= build
LIB := $(BUILD_DIR)/libgame.a

all: $(LIB)

$(LIB): $(OBJ)
	mkdir -p $(dir $@)
	$(AR) $(ARFLAGS) $@ $^

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(TP_INC) -MMD -MP -c $< -o $@

-include $(DEP)

clean:
	rm -f *.o *.d $(LIB)

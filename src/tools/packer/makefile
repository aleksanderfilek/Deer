CC      := gcc
CFLAGS  := -g -Wall -Wextra -Wno-unused-parameter -std=c11 -I..

SRC := $(wildcard *.c)
OBJ := $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

TP_INC := -I../../. -I../../../third_party/include
TP_LIB := -L../../../third_party/lib

BUILD_DIR ?= build
ENGINE_LIB := $(BUILD_DIR)/../engine/libengine.a
GLEX_LIB   := $(BUILD_DIR)/../glex/libglex.a

TARGET := $(BIN_DIR)/packer

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(TP_LIB) -o $@ $^ $(ENGINE_LIB) $(GLEX_LIB) -lSDL3 -lSDL3_ttf

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(TP_INC) $(INC_DIR) -MMD -MP -c $< -o $@	

-include $(DEP)

clean:
	rm -f *.o *.d

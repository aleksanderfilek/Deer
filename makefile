CC      := gcc
CFLAGS  := -g -Wall -Wextra -Wno-unused-parameter -std=c11 -Isrc
AR      := ar
ARFLAGS := rcs

THIRD_PARTY := third_party
TP_INC := -I$(THIRD_PARTY)/include
TP_LIB := -L$(THIRD_PARTY)/lib
LIBS := -lSDL3 -lopengl32 -lglu32
DLLS := $(wildcard $(THIRD_PARTY)/lib/*.dll)
RESOURCES  := $(wildcard resources/*.ted)

BUILD_DIR := build
BIN_DIR   := bin

ENGINE_LIB := $(BUILD_DIR)/engine/libengine.a
GAME_LIB   := $(BUILD_DIR)/game/libgame.a
GLEX_LIB   := $(BUILD_DIR)/glex/libglex.a

TARGET := $(BIN_DIR)/deer

.PHONY: all clean copy_dlls dirs

all: dirs glex engine tools game copy_dlls $(TARGET) copy_resources

dirs:
	mkdir -p $(BUILD_DIR)/engine
	mkdir -p $(BUILD_DIR)/game
	mkdir -p $(BIN_DIR)

glex:
	$(MAKE) -C src/glex \
		BUILD_DIR=../../$(BUILD_DIR)/glex

engine:
	$(MAKE) -C src/engine \
		BUILD_DIR=../../$(BUILD_DIR)/engine

tools:
	mkdir -p $(BUILD_DIR)/tools
	$(MAKE) -C src/tools \
		BUILD_DIR=../../$(BUILD_DIR)/tools \
		BIN_DIR=../../$(BIN_DIR)

game:
	$(MAKE) -C src/game \
		BUILD_DIR=../../$(BUILD_DIR)/game

$(TARGET): src/main.c $(GAME_LIB) $(ENGINE_LIB) $(GLEX_LIB)
	$(CC) $(CFLAGS) $(TP_INC) $(TP_LIB) $^ -o $@ $(LIBS)

copy_dlls:
	@if [ -n "$(DLLS)" ]; then \
		cp -u $(DLLS) $(BIN_DIR); \
	fi

copy_resources:
	@if [ -n "$(RESOURCES)" ]; then \
		cp -u $(RESOURCES) $(BIN_DIR); \
	fi

clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

run: $(TARGET)
	./$(TARGET)

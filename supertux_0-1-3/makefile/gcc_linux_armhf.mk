#--------------------------------------------------
# Game: SuperTux (0.1.3)
# Additional Programing: Fernando D. S.
# https://linktr.ee/suikazeraider
# Compiler: GCC
# Platfom: Linux (ARM 32 Bits)
#--------------------------------------------------
CXX = arm-linux-gnueabihf-g++-14
CXXFLAGS = -w -Os -s -static-libgcc -static-libstdc++ -std=gnu++2a
CXXMACROS = -DARCH_ARMHF -DOPTIMIZE
CXXLIBS = -lSDL_image -lSDL_mixer -lz -lSDL -lGL
LDFLAGS = -Wl,-rpath,'$$ORIGIN'

SRC_DIR = ../src
OBJ_DIR = ../obj
BIN_DIR = ../binarmhf
TARGET = $(BIN_DIR)/supertux

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))

.PHONY: all clean

all: $(TARGET)

$(OBJ_DIR):
	mkdir -p "$@"

$(BIN_DIR):
	mkdir -p "$@"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(CXXMACROS) -c $< -o $@

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJECTS) -o $@ $(CXXLIBS)

clean:
	rm -f $(OBJECTS)
	rm -f $(TARGET)

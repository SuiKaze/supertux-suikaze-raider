#--------------------------------------------------
# Game: SuperTux (0.1.3)
# Additional Programing: Fernando D. S.
# https://linktr.ee/suikazeraider
# Compiler: GCC
# Platfom: Linux (64 Bits)
#--------------------------------------------------
CXX = g++
SYSROOT = /opt/sysroots/glibc-2.3.2
CXXFLAGS = -m64 -w -Os -s -static-libgcc -static-libstdc++ -std=gnu++20
CXXFLAGS += --sysroot=$(SYSROOT)
CXXMACROS = -DARCH_X64 -DOPTIMIZE
CXXLIBS = -lSDL_image -lSDL_mixer -lz -lSDL -lGL
LDFLAGS = -Wl,-rpath,'$$ORIGIN'

SRC_DIR = ../src
OBJ_DIR = ../obj
BIN_DIR = ../bin64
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

#--------------------------------------------------
# Game: SuperTux (0.1.3)
# Additional Programing: Fernando D. S.
# https://linktr.ee/suikazeraider
# Compiler: Clang
# Platfom: MacOS - Intel (64 Bits)
#--------------------------------------------------
CXX = clang++
CXXFLAGS = -m64 -w -Os -s -std=gnu++26
CXXMACROS = -DARCH_X64 -DOPTIMIZE -D__LINUX__
CXXLIBS = -lSDL_image -lSDL_mixer -lz -lSDL -framework OpenGL -framework Cocoa
LDFLAGS = -Wl,-rpath,@executable_path

SRC_DIR = ../src
OBJ_DIR = ../obj
BIN_DIR = ../bin64
TARGET = $(BIN_DIR)/supertux

SDL_PREFIX ?= $(shell brew --prefix sdl12-compat)
CXXFLAGS += -I$(SDL_PREFIX)/include -I$(SDL_PREFIX)/include/SDL
LDFLAGS += -L$(SDL_PREFIX)/lib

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
=======
#--------------------------------------------------
# Game: SuperTux (0.1.3)
# Additional Programing: Fernando D. S.
# https://linktr.ee/suikazeraider
# Compiler: Clang
# Platfom: MacOS - Intel (64 Bits)
#--------------------------------------------------
CXX = clang++
CXXFLAGS = -m64 -w -Os -s -std=gnu++26
CXXMACROS = -DARCH_X64 -DOPTIMIZE -D__LINUX__
CXXLIBS = -lSDL_image -lSDL_mixer -lz -lSDL -framework OpenGL -framework Cocoa
LDFLAGS = -Wl,-rpath,@executable_path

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

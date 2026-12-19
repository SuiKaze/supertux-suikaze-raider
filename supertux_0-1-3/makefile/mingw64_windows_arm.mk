#--------------------------------------------------
# Game: SuperTux (0.1.3)
# Additional Programing: Fernando D. S.
# https://linktr.ee/suikazeraider
# Compiler: Mingw64 (14.0.0)
# Platfom: Windows (ARM 64 Bits)
#--------------------------------------------------
CXX = clang++
CXXFLAGS = -march=armv8-a -mwindows -municode -w -Os -s -static-libgcc -static-libstdc++ -std=c++26
CXXFLAGS += -Wno-register -Wl,--allow-multiple-definition
CXXMACROS = -DARCH_ARM64 -D_UNICODE -DOPTIMIZE
CXXLIBS = -Wl,-Bstatic -Wl,--whole-archive -lwinpthread -Wl,--no-whole-archive -Wl,-Bdynamic
CXXLIBS += -lSDLmain -lSDL_image -lSDL_mixer -lz -lSDL -lopengl32
WINDRES = llvm-windres
WINDRESFLAGS =

SRC_DIR = ../src
OBJ_DIR = ../obj
BIN_DIR = ../binarm64
TARGET = $(BIN_DIR)/supertux.exe

RESOURCE_SRC = $(SRC_DIR)/resource.rc
RESOURCE_OBJ = $(OBJ_DIR)/resource.o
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

ifneq ($(wildcard $(RESOURCE_SRC)),)
$(RESOURCE_OBJ): $(RESOURCE_SRC) | $(OBJ_DIR)
	$(WINDRES) $(WINDRESFLAGS) $(CXXMACROS) "$<" -o "$@"
OBJECTS += $(RESOURCE_OBJ)
endif

$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $@ $(CXXLIBS)

clean:
ifeq ($(OS),Windows_NT)
	del /Q $(subst /,\,$(OBJECTS))
	del /Q $(TARGET)
else
	rm -f $(OBJECTS)
	rm -f $(TARGET)
endif

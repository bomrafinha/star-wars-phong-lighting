CXX      ?= g++
CXXFLAGS ?= -std=c++14 -Wall -O2 -Iinclude
TARGET    = build/star-wars-phong-lighting

SRCS := $(wildcard src/*.cpp)

ifeq ($(OS),Windows_NT)
    EXE     := $(TARGET).exe
    LDFLAGS := -lglew32 -lglfw3 -lopengl32 -lgdi32 -luser32 -lshell32
    MKDIR    = if not exist build mkdir build
    RM       = if exist build rmdir /s /q build
else
    EXE     := $(TARGET)
    LDFLAGS := -lGL -lGLEW -lglfw -lGLU -ldl -lpthread
    MKDIR    = mkdir -p build
    RM       = rm -rf build
endif

.PHONY: all run clean debug

all: $(EXE)

debug: CXXFLAGS = -std=c++14 -Wall -g -O0 -Iinclude
debug: $(EXE)

$(EXE): $(SRCS)
	$(MKDIR)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(EXE) $(LDFLAGS)

run: all
	./$(EXE)

clean:
	$(RM)

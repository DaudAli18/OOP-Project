# Makefile for Parcel Panic: The Midnight Journey (SFML 3.1, C++17)

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

SRCS = main.cpp Game.cpp Player.cpp Vehicle.cpp Traffic.cpp \
       Obstacle.cpp Package.cpp Road.cpp HUD.cpp SoundManager.cpp
OBJS = $(SRCS:.cpp=.o)

ifeq ($(OS),Windows_NT)
    TARGET   = ParcelPanic.exe
    SFML_DIR ?= C:/SFML-3.1.0
    INCLUDES = -I"$(SFML_DIR)/include"
    LDFLAGS  = -L"$(SFML_DIR)/lib" -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
else
    TARGET   = ParcelPanic
    INCLUDES =
    LDFLAGS  = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean

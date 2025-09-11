CXX ?= g++
CXXFLAGS = -Wall -Wextra -std=c++11
BIN_DIR = ./bin

compile:
        ${CXX} engine/main.cpp engine/*.cpp engine/core/*.cpp engine/core/entities/camera/*.cpp engine/core/statics/*.cpp engine/core/entities/cube/*.cpp engine/core/visuals/*.cpp lib/src/glad.cpp -Ilib -Iengine $(CXXFLAGS) -o $(BIN_DIR)/main -ldl -lglfw -lm

run: compile
        $(BIN_DIR)/main

clean:
        rm -f $(BIN_DIR)/main
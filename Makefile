CXX ?= g++
CXXFLAGS = -Wall -Wextra -std=c++11
BIN_DIR = ./bin

compile:
	${CXX} engine/main.cpp engine/core/*.cpp lib/src/glad.cpp -Ilib -Iengine $(CXXFLAGS) -o $(BIN_DIR)/main -ldl -lglfw -lm

run: compile
	$(BIN_DIR)/main

clean:
	rm -f $(BIN_DIR)/main
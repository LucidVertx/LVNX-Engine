CXX ?= g++
CXXFLAGS = -Wall -Wextra -std=c++11
BIN_DIR = ./bin
SOURCES = engine/main.cpp engine/input/*.cpp engine/core/*.cpp engine/core/entities/camera/*.cpp engine/core/statics/*.cpp engine/core/entities/cube/*.cpp engine/core/visuals/*.cpp engine/core/systems/*.cpp lib/src/glad.cpp
INCLUDES = -Ilib -Iengine
LIBS = -ldl -lglfw -lm

compile:
	mkdir -p $(BIN_DIR)
	${CXX} $(SOURCES) $(INCLUDES) $(CXXFLAGS) $(LIBS) -o $(BIN_DIR)/main

# Compilación optimizada para release (Linux binary)
build-release:
	mkdir -p $(BIN_DIR) release
	${CXX} $(SOURCES) $(INCLUDES) -O3 -DNDEBUG -march=native -Wall -Wextra -std=c++11 $(LIBS) -o release/LVNX_Engine_Linux
	cp -r res/ release/
	@echo "✅ Linux release build created in release/ directory"
	@echo "📁 Transfer release/ folder to Windows for .exe compilation"

# Preparar código fuente para compilación externa a .exe
prepare-windows:
	mkdir -p windows_build
	cp -r engine/ lib/ res/ windows_build/
	cp COMPILATION.md Makefile windows_build/
	@echo "✅ Source code prepared in windows_build/ directory"
	@echo "💻 Transfer this folder to Windows machine and follow COMPILATION.md"

run: compile
	$(BIN_DIR)/main

clean:
	rm -f $(BIN_DIR)/main
	rm -rf release/ windows_build/

.PHONY: compile build-release prepare-windows run clean
# LVNX Engine - Compilation Guide

## Compilar a .exe (Windows)

### Requisitos
- **MinGW-w64** (GCC para Windows)
- **GLFW** (bibliotecas de ventana)
- **OpenGL** (drivers gráficos)
- **cglm** (matemáticas de matrices)

### Paso 1: Instalar MinGW-w64
```bash
# Descargar desde: https://www.mingw-w64.org/downloads/
# O usar MSYS2:
pacman -S mingw-w64-x86_64-gcc
pacman -S mingw-w64-x86_64-glfw
pacman -S mingw-w64-x86_64-cglm
```

### Paso 2: Compilar el .exe
```bash
# Compilación básica a .exe
x86_64-w64-mingw32-g++ \
  engine/main.cpp \
  engine/input/*.cpp \
  engine/core/*.cpp \
  engine/core/entities/camera/*.cpp \
  engine/core/statics/*.cpp \
  engine/core/entities/cube/*.cpp \
  engine/core/visuals/*.cpp \
  lib/src/glad.cpp \
  -Ilib -Iengine \
  -Wall -Wextra -std=c++11 \
  -lglfw3 -lgdi32 -lopengl32 -lm \
  -o LVNX_Engine.exe
```

### Paso 3: Compilación optimizada para Release
```bash
# Versión optimizada con mejor rendimiento
x86_64-w64-mingw32-g++ \
  engine/main.cpp \
  engine/input/*.cpp \
  engine/core/*.cpp \
  engine/core/entities/camera/*.cpp \
  engine/core/statics/*.cpp \
  engine/core/entities/cube/*.cpp \
  engine/core/visuals/*.cpp \
  lib/src/glad.cpp \
  -Ilib -Iengine \
  -O3 -DNDEBUG -march=native \
  -Wall -Wextra -std=c++11 \
  -lglfw3 -lgdi32 -lopengl32 -lm \
  -static-libgcc -static-libstdc++ \
  -o LVNX_Engine_Release.exe
```

### Paso 4: Crear distribución completa
```bash
# Crear carpeta de distribución
mkdir LVNX_Engine_Win64
cp LVNX_Engine_Release.exe LVNX_Engine_Win64/
cp -r res/ LVNX_Engine_Win64/

# Copiar DLLs necesarias (si no usas -static)
cp /mingw64/bin/glfw3.dll LVNX_Engine_Win64/
```

## Makefile para Windows (.exe)

Crear `Makefile.win`:
```makefile
CXX = x86_64-w64-mingw32-g++
CXXFLAGS = -Wall -Wextra -std=c++11 -O3 -DNDEBUG -march=native
BIN_DIR = ./bin
TARGET = LVNX_Engine.exe

SOURCES = engine/main.cpp \
          engine/input/*.cpp \
          engine/core/*.cpp \
          engine/core/entities/camera/*.cpp \
          engine/core/statics/*.cpp \
          engine/core/entities/cube/*.cpp \
          engine/core/visuals/*.cpp \
          lib/src/glad.cpp

INCLUDES = -Ilib -Iengine
LIBS = -lglfw3 -lgdi32 -lopengl32 -lm -static-libgcc -static-libstdc++

compile:
	$(CXX) $(SOURCES) $(INCLUDES) $(CXXFLAGS) $(LIBS) -o $(BIN_DIR)/$(TARGET)

release: compile
	mkdir -p release
	cp $(BIN_DIR)/$(TARGET) release/
	cp -r res/ release/
	cp README.txt release/

clean:
	rm -f $(BIN_DIR)/$(TARGET)
	rm -rf release/

.PHONY: compile release clean
```

## Uso del Makefile
```bash
# Compilar .exe
make -f Makefile.win compile

# Crear release completo
make -f Makefile.win release

# Limpiar archivos
make -f Makefile.win clean
```

## Distribución Final
La estructura final para distribuir:
```
LVNX_Engine_Win64/
├── LVNX_Engine.exe          # Ejecutable principal
├── res/                     # Recursos del juego
│   ├── shaders/
│   │   ├── shaders.vertx
│   │   └── shaders.frag
│   └── textures/
│       ├── fl0.png          # Textura del piso
│       └── cb.png           # Textura del jugador
└── README.txt               # Instrucciones
```

## Controles del Juego
- **WASD**: Movimiento (estilo Project Zomboid)
- **SPACE**: Saltar
- **F11**: Alternar pantalla completa
- **ESC**: Salir

## Requisitos del Sistema
- **Windows 10/11** (64-bit)
- **OpenGL 3.3+** compatible GPU
- **4GB RAM** mínimo
- **DirectX 11** compatible graphics

## Solución de Problemas

### Error "glfw3.dll not found"
```bash
# Copiar DLL al directorio del .exe
cp /mingw64/bin/glfw3.dll ./
```

### Error "OpenGL context creation failed"
- Actualizar drivers gráficos
- Verificar soporte OpenGL 3.3+

### Rendimiento bajo
- Usar compilación Release (`-O3`)
- Verificar que VSync esté funcionando
- Cerrar aplicaciones que usen GPU
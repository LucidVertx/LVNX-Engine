# LVNX Engine - 3D Graphics Engine

## Overview

LVNX Engine es un motor gráfico 3D desarrollado en C++ con OpenGL. El proyecto incluye:
- Motor de renderizado 3D con soporte para shaders avanzados
- Sistema de cámara y control de jugador estilo Project Zomboid (WASD + salto)
- Efectos visuales CRT retro (scanlines, vignette, flicker, noise)
- Sistema de iluminación con halos y orbes de luz
- Compatibilidad headless para entornos sin pantalla

**Versión actual**: 0.5.49 DEV

## User Preferences

Preferred communication style: Simple, everyday language.

## System Architecture

### Graphics Engine (C++/OpenGL)
- **Framework**: GLFW 3.x para gestión de ventanas
- **OpenGL Loading**: GLAD para funciones OpenGL
- **Matemáticas**: CGLM para operaciones de matrices y vectores
- **Rendering**: OpenGL 3.3 Core Profile con fallback a 2.1
- **Context Creation**: EGL primario con fallback a OSMesa para compatibilidad headless

### Core Components
- **GraphicsEngine.cpp**: Motor principal, inicialización OpenGL, loop de juego
- **Camera**: Sistema de cámara 3D con control de aspectRatio y matrices view/projection
- **Ground**: Renderizado del terreno/piso
- **Cube**: Entidad jugador con movimiento y renderizado
- **InputManager**: Gestión de entrada de teclado (WASD, SPACE, ESC, F11)
- **Shader System**: Carga y gestión de shaders con efectos CRT avanzados

### Rendering Pipeline
- **Vertex Shaders**: Transformaciones de matrices (model, view, projection)
- **Fragment Shaders**: Efectos CRT, iluminación, fog, scanlines, noise
- **Uniforms**: Tiempo, resolución, posición jugador, configuración efectos
- **Buffers**: VAO/VBO/EBO para geometría optimizada

### Resource Management
- **Shaders**: `res/shaders/` (shaders.vertx, shaders.frag)
- **Textures**: `res/textures/` (fl0.png para piso, cb.png para jugador)
- **Audio**: `res/music/` (efectos y música de fondo)
- **Models**: `res/models/` (modelos 3D en formato FBX)
- **Fonts**: `res/fonts/` (LettersDance.ttf)

## Development Environment

### Build System
- **Makefile**: Compilación con g++ y flags optimizados
- **Dependencies**: GLFW, OpenGL, CGLM, GLAD incluidas en `/lib`
- **Target Platforms**: Linux (nativo), Windows (cross-compilation con MinGW)

### Dependencies Management
- **Included Libraries**: GLAD, CGLM, STB_Image en `/lib`
- **System Libraries**: GLFW, OpenGL, libdl, libm
- **Compilation**: `-std=c++11 -Wall -Wextra` con optimización `-O3` para release

### Workflow Configuration
- **Development**: `make compile && xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 ./main`
- **Headless Execution**: Mesa software rendering con llvmpipe
- **Cross-platform**: EGL + OSMesa fallback para máxima compatibilidad

## Controls
- **WASD**: Movimiento del jugador
- **SPACE**: Saltar
- **SHIFT**: Correr
- **R**: Respawn
- **M**: Modo top-down
- **F4**: Alternar modo wireframe (nuevo)
- **F7**: Alternar día/noche
- **F11**: Alternar pantalla completa
- **ESC**: Salir del juego

## Technical Achievements

### Recent Updates (2025-09-11)
- ✅ Resuelto: Errores de compilación por orden incorrecto de headers (GLAD antes GLFW)
- ✅ Resuelto: Segmentation faults en entorno headless con EGL + OSMesa fallback
- ✅ Implementado: Sistema robusto de inicialización OpenGL con validaciones defensivas
- ✅ Mejorado: Compatibilidad headless para ejecución en servidores sin pantalla
- ✅ **NUEVO**: Shaders atmosféricos con baja luz y niebla densa implementados
- ✅ **NUEVO**: Sistemas dinámicos: partículas, power-ups, audio 3D, UI, día/noche
- ✅ **NUEVO**: Efectos visuales avanzados: screen shake, CRT retro, atmósfera neblinosa
- ✅ **NUEVO**: Modo wireframe activable con F4 para debug y visualización 3D
- ✅ **ARREGLADO**: Colisiones de piso perfectas - jugador ya no se hunde en el suelo

### Architecture Decisions
- **Header Order**: GLAD → GLFW → CGLM para evitar conflictos OpenGL
- **Context Strategy**: EGL primario, OSMesa fallback para máxima estabilidad
- **Memory Safety**: Validaciones defensivas en inicialización OpenGL
- **Cross-platform**: Mismo código base para Windows/Linux con diferente target de compilación

---

*Motor desarrollado para renderizado 3D en tiempo real con enfoque en compatibilidad y efectos visuales retro.*
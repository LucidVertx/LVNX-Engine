#ifndef TEXTURELOADER_H
#define TEXTURELOADER_H

#include "glad/glad.h"

#ifdef __cplusplus
extern "C" {
#endif

// Carga una textura desde disco y devuelve su ID
unsigned int loadTexture(const char* path);

// Elimina la textura de OpenGL
void deleteTexture(unsigned int textureID);

#ifdef __cplusplus
}
#endif

#endif

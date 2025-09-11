#ifndef TEXTURELOADER_H
#define TEXTURELOADER_H

#include "glad/glad.h"
#include <string>

#ifdef __cplusplus
extern "C" {
#endif

// Texture loading function
unsigned int loadTexture(const char* path);
void deleteTexture(unsigned int textureID);

#ifdef __cplusplus
}
#endif

#endif
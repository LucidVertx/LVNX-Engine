#include "ParticleSystem.h"
#include "../../../lib/glad/glad.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>

// Simple vertex shader for particles
static const char* particleVertexShader = 
"#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 aColor;\n"
"layout (location = 2) in float aSize;\n"
"uniform mat4 view;\n"
"uniform mat4 projection;\n"
"out vec3 particleColor;\n"
"void main() {\n"
"    gl_Position = projection * view * vec4(aPos, 1.0);\n"
"    gl_PointSize = aSize;\n"
"    particleColor = aColor;\n"
"}\n";

// Simple fragment shader for particles
static const char* particleFragmentShader =
"#version 330 core\n"
"in vec3 particleColor;\n"
"out vec4 FragColor;\n"
"void main() {\n"
"    vec2 coord = gl_PointCoord - vec2(0.5);\n"
"    float dist = length(coord);\n"
"    if (dist > 0.5) discard;\n"
"    float alpha = 1.0 - (dist * 2.0);\n"
"    FragColor = vec4(particleColor, alpha);\n"
"}\n";

static unsigned int createShader(unsigned int type, const char* source) {
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        printf("[ParticleSystem] Error compilando shader: %s\n", infoLog);
    }
    return shader;
}

void initParticleSystem(struct ParticleSystem* system) {
    // Initialize particle array
    memset(system->particles, 0, sizeof(system->particles));
    system->activeParticles = 0;
    system->gravity = -9.8f;
    glm_vec3_copy((vec3){0.1f, 0.0f, 0.0f}, system->windForce);
    system->totalParticlesSpawned = 0;
    system->lastSpawnTime = 0.0f;
    
    // Create shader program
    unsigned int vertexShader = createShader(GL_VERTEX_SHADER, particleVertexShader);
    unsigned int fragmentShader = createShader(GL_FRAGMENT_SHADER, particleFragmentShader);
    
    system->shaderProgram = glCreateProgram();
    glAttachShader(system->shaderProgram, vertexShader);
    glAttachShader(system->shaderProgram, fragmentShader);
    glLinkProgram(system->shaderProgram);
    
    int success;
    glGetProgramiv(system->shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(system->shaderProgram, 512, NULL, infoLog);
        printf("[ParticleSystem] Error enlazando programa: %s\n", infoLog);
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    // Create OpenGL objects
    glGenVertexArrays(1, &system->VAO);
    glGenBuffers(1, &system->VBO);
    
    // Initialize random seed
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned int)time(NULL) + 42); // Different seed from other systems
        seeded = true;
    }
    
    printf("[ParticleSystem] Sistema de partículas inicializado - Máximo: %d partículas\n", MAX_PARTICLES);
}

void updateParticleSystem(struct ParticleSystem* system, float deltaTime) {
    system->activeParticles = 0;
    
    for (int i = 0; i < MAX_PARTICLES; i++) {
        struct Particle* p = &system->particles[i];
        
        if (!p->active) continue;
        
        // Update life
        p->life -= deltaTime;
        if (p->life <= 0.0f) {
            p->active = false;
            continue;
        }
        
        // Apply forces - gravity stronger to keep particles close to ground
        p->velocity[1] += system->gravity * deltaTime * 1.2f;  // Más gravedad
        p->velocity[0] += system->windForce[0] * deltaTime;
        p->velocity[2] += system->windForce[2] * deltaTime;
        
        // Update position
        p->position[0] += p->velocity[0] * deltaTime;
        p->position[1] += p->velocity[1] * deltaTime;
        p->position[2] += p->velocity[2] * deltaTime;
        
        // Fade color based on life
        float lifeRatio = p->life / p->maxLife;
        p->color[0] *= (0.8f + lifeRatio * 0.2f);
        p->color[1] *= (0.8f + lifeRatio * 0.2f);
        p->color[2] *= (0.8f + lifeRatio * 0.2f);
        
        // Update size based on life (particles shrink over time)
        p->size = 3.0f + lifeRatio * 5.0f;
        
        system->activeParticles++;
    }
}

void renderParticleSystem(struct ParticleSystem* system, mat4 view, mat4 projection) {
    if (system->activeParticles == 0) return;
    
    glUseProgram(system->shaderProgram);
    glUniformMatrix4fv(glGetUniformLocation(system->shaderProgram, "view"), 1, GL_FALSE, (float*)view);
    glUniformMatrix4fv(glGetUniformLocation(system->shaderProgram, "projection"), 1, GL_FALSE, (float*)projection);
    
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_PROGRAM_POINT_SIZE);
    
    // Prepare data for active particles
    float particleData[MAX_PARTICLES * 7]; // position(3) + color(3) + size(1)
    int dataIndex = 0;
    
    for (int i = 0; i < MAX_PARTICLES; i++) {
        struct Particle* p = &system->particles[i];
        if (!p->active) continue;
        
        particleData[dataIndex++] = p->position[0];
        particleData[dataIndex++] = p->position[1];
        particleData[dataIndex++] = p->position[2];
        particleData[dataIndex++] = p->color[0];
        particleData[dataIndex++] = p->color[1];
        particleData[dataIndex++] = p->color[2];
        particleData[dataIndex++] = p->size;
    }
    
    glBindVertexArray(system->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, system->VBO);
    glBufferData(GL_ARRAY_BUFFER, dataIndex * sizeof(float), particleData, GL_DYNAMIC_DRAW);
    
    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    // Color attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    // Size attribute
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    
    glDrawArrays(GL_POINTS, 0, system->activeParticles);
    
    glDisable(GL_PROGRAM_POINT_SIZE);
    glDisable(GL_BLEND);
}

void spawnParticles(struct ParticleSystem* system, vec3 position, int count, 
                   vec3 baseVelocity, vec3 color, float lifespan) {
    for (int i = 0; i < count; i++) {
        // Find inactive particle
        int index = -1;
        for (int j = 0; j < MAX_PARTICLES; j++) {
            if (!system->particles[j].active) {
                index = j;
                break;
            }
        }
        
        if (index == -1) return; // No available particles
        
        struct Particle* p = &system->particles[index];
        
        // Set position with offset closer to ground (rozando el piso)
        glm_vec3_copy(position, p->position);
        p->position[0] += ((float)rand() / RAND_MAX - 0.5f) * 3.0f;
        p->position[1] = 0.3f + (float)rand() / RAND_MAX * 0.5f; // Cerca del piso
        p->position[2] += ((float)rand() / RAND_MAX - 0.5f) * 3.0f;
        
        // Set velocity with less vertical movement (más horizontal)
        glm_vec3_copy(baseVelocity, p->velocity);
        p->velocity[0] += ((float)rand() / RAND_MAX - 0.5f) * 4.0f;
        p->velocity[1] += (float)rand() / RAND_MAX * 1.5f; // Menos altura
        p->velocity[2] += ((float)rand() / RAND_MAX - 0.5f) * 4.0f;
        
        // Set color
        glm_vec3_copy(color, p->color);
        
        // Set life
        p->life = lifespan + ((float)rand() / RAND_MAX - 0.5f) * lifespan * 0.5f;
        p->maxLife = p->life;
        p->size = 2.0f + (float)rand() / RAND_MAX * 4.0f;
        p->active = true;
        
        system->totalParticlesSpawned++;
    }
}

// Pre-defined particle effects
void spawnFootstepParticles(struct ParticleSystem* system, vec3 position) {
    vec3 velocity = {0.0f, 1.0f, 0.0f}; // Velocidad más baja
    vec3 dustColor = {0.4f, 0.6f, 0.2f}; // Verde tierra
    spawnParticles(system, position, 8, velocity, dustColor, 2.0f);
}

void spawnJumpParticles(struct ParticleSystem* system, vec3 position) {
    vec3 velocity = {0.0f, 2.0f, 0.0f}; // Velocidad más baja
    vec3 jumpColor = {0.6f, 0.4f, 0.2f}; // Marrón tierra
    spawnParticles(system, position, 10, velocity, jumpColor, 1.8f);
}

void spawnLandingParticles(struct ParticleSystem* system, vec3 position) {
    vec3 velocity = {0.0f, 1.5f, 0.0f}; // Velocidad más baja
    vec3 landColor = {0.3f, 0.7f, 0.3f}; // Verde intenso  
    spawnParticles(system, position, 15, velocity, landColor, 2.5f);
}

void spawnEnvironmentalParticles(struct ParticleSystem* system, vec3 position) {
    vec3 velocity = {0.0f, 0.8f, 0.0f}; // Velocidad más baja
    vec3 envColor = {0.5f, 0.3f, 0.1f}; // Marrón oscuro
    spawnParticles(system, position, 5, velocity, envColor, 3.0f);
}

void cleanupParticleSystem(struct ParticleSystem* system) {
    glDeleteVertexArrays(1, &system->VAO);
    glDeleteBuffers(1, &system->VBO);
    glDeleteProgram(system->shaderProgram);
    
    printf("[ParticleSystem] Sistema limpiado - Total de partículas generadas: %d\n", 
           system->totalParticlesSpawned);
}
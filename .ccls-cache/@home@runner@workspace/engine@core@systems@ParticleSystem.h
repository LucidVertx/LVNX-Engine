#ifndef PARTICLE_SYSTEM_H
#define PARTICLE_SYSTEM_H

#include <cglm/cglm.h>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_PARTICLES 1000

// Individual particle structure
struct Particle {
    vec3 position;      // Current position
    vec3 velocity;      // Velocity vector
    vec3 color;         // Particle color (RGB)
    float size;         // Particle size
    float life;         // Remaining life (0.0 to 1.0)
    float maxLife;      // Original life span
    bool active;        // Whether particle is active
};

// Particle system manager
struct ParticleSystem {
    struct Particle particles[MAX_PARTICLES];
    int activeParticles;        // Count of active particles
    float gravity;              // Global gravity effect
    vec3 windForce;            // Wind effect
    
    // OpenGL rendering data
    unsigned int VAO, VBO;
    unsigned int shaderProgram;
    
    // System statistics
    int totalParticlesSpawned;
    float lastSpawnTime;
};

// Initialize particle system
void initParticleSystem(struct ParticleSystem* system);

// Update all particles (call every frame)
void updateParticleSystem(struct ParticleSystem* system, float deltaTime);

// Render all active particles
void renderParticleSystem(struct ParticleSystem* system, mat4 view, mat4 projection);

// Spawn particles at a location
void spawnParticles(struct ParticleSystem* system, vec3 position, int count, 
                   vec3 baseVelocity, vec3 color, float lifespan);

// Pre-defined particle effects
void spawnFootstepParticles(struct ParticleSystem* system, vec3 position);
void spawnJumpParticles(struct ParticleSystem* system, vec3 position);
void spawnLandingParticles(struct ParticleSystem* system, vec3 position);
void spawnEnvironmentalParticles(struct ParticleSystem* system, vec3 position);

// Cleanup particle system
void cleanupParticleSystem(struct ParticleSystem* system);

#ifdef __cplusplus
}
#endif

#endif
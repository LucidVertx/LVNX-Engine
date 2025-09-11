#ifndef POWER_UPS_H
#define POWER_UPS_H

#include <cglm/cglm.h>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_POWER_UPS 20

// Different types of power-ups
enum PowerUpType {
    POWERUP_SPEED_BOOST,    // Temporary speed increase
    POWERUP_JUMP_BOOST,     // Temporary jump height increase
    POWERUP_GLOW_ORB,       // Temporary extra lighting
    POWERUP_HEALTH,         // Health restoration
    POWERUP_MYSTERY         // Random effect
};

// Individual power-up structure
struct PowerUp {
    vec3 position;          // World position
    vec3 rotation;          // Rotation for animation
    vec3 color;             // Visual color
    enum PowerUpType type;  // What kind of power-up
    float bobOffset;        // For bobbing animation
    float glowIntensity;    // Glow effect
    bool active;            // Whether it's active
    bool collected;         // Whether it's been collected
};

// Power-up system manager
struct PowerUpSystem {
    struct PowerUp powerUps[MAX_POWER_UPS];
    int activePowerUps;
    float spawnTimer;
    float lastSpawnTime;
    
    // Player effects from collected power-ups
    float speedBoostTimer;
    float jumpBoostTimer;
    float glowOrbTimer;
    float healthRegenTimer;
    
    // Enhanced abilities
    float currentSpeedMultiplier;
    float currentJumpMultiplier;
    float currentGlowRadius;
    
    // Statistics
    int totalPowerUpsCollected;
    int powerUpsCollectedByType[5];
};

// Initialize power-up system
void initPowerUpSystem(struct PowerUpSystem* system);

// Update power-ups (call every frame)
void updatePowerUpSystem(struct PowerUpSystem* system, float deltaTime, vec3 playerPos);

// Spawn a random power-up at a location
void spawnPowerUp(struct PowerUpSystem* system, vec3 position);

// Check collision and collect power-ups
void checkPowerUpCollision(struct PowerUpSystem* system, vec3 playerPos, float collisionRadius);

// Apply power-up effects to player
float getPowerUpSpeedMultiplier(struct PowerUpSystem* system);
float getPowerUpJumpMultiplier(struct PowerUpSystem* system);
float getPowerUpGlowRadius(struct PowerUpSystem* system);

// Render power-ups (basic, could be enhanced with proper 3D models)
void renderPowerUps(struct PowerUpSystem* system, unsigned int shaderProgram, mat4 view, mat4 projection);

// Get power-up info for UI
void getPowerUpStats(struct PowerUpSystem* system, int* collected, int* active);

#ifdef __cplusplus
}
#endif

#endif
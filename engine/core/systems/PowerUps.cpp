#include "PowerUps.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>

void initPowerUpSystem(struct PowerUpSystem* system) {
    // Initialize power-up array
    memset(system->powerUps, 0, sizeof(system->powerUps));
    system->activePowerUps = 0;
    system->spawnTimer = 0.0f;
    system->lastSpawnTime = 0.0f;
    
    // Initialize player effects
    system->speedBoostTimer = 0.0f;
    system->jumpBoostTimer = 0.0f;
    system->glowOrbTimer = 0.0f;
    system->healthRegenTimer = 0.0f;
    
    system->currentSpeedMultiplier = 1.0f;
    system->currentJumpMultiplier = 1.0f;
    system->currentGlowRadius = 15.0f;
    
    system->totalPowerUpsCollected = 0;
    memset(system->powerUpsCollectedByType, 0, sizeof(system->powerUpsCollectedByType));
    
    // Spawn some initial power-ups around the world
    for (int i = 0; i < 8; i++) {
        vec3 spawnPos = {
            ((float)rand() / RAND_MAX - 0.5f) * 80.0f,  // X: -40 to 40
            2.0f,                                        // Y: above ground
            ((float)rand() / RAND_MAX - 0.5f) * 80.0f   // Z: -40 to 40
        };
        spawnPowerUp(system, spawnPos);
    }
    
    printf("[PowerUps] Sistema de power-ups inicializado - %d power-ups iniciales spawneados\n", 
           system->activePowerUps);
}

void updatePowerUpSystem(struct PowerUpSystem* system, float deltaTime, vec3 playerPos) {
    // Update active power-ups (bobbing animation, rotation)
    for (int i = 0; i < MAX_POWER_UPS; i++) {
        struct PowerUp* p = &system->powerUps[i];
        if (!p->active || p->collected) continue;
        
        // Bobbing animation
        p->bobOffset += deltaTime * 2.0f;
        p->position[1] = 2.0f + sinf(p->bobOffset) * 0.5f;
        
        // Rotation animation
        p->rotation[1] += deltaTime * 1.5f; // Rotate around Y axis
        if (p->rotation[1] > 6.28f) p->rotation[1] -= 6.28f;
        
        // Pulsing glow
        p->glowIntensity = 0.8f + sinf(p->bobOffset * 1.5f) * 0.3f;
        
        // Check distance to player for magnetic effect
        float distToPlayer = sqrtf(
            (p->position[0] - playerPos[0]) * (p->position[0] - playerPos[0]) +
            (p->position[2] - playerPos[2]) * (p->position[2] - playerPos[2])
        );
        
        // Magnetic attraction when close
        if (distToPlayer < 8.0f) {
            vec3 direction = {
                playerPos[0] - p->position[0],
                0.0f,
                playerPos[2] - p->position[2]
            };
            float attractionSpeed = (8.0f - distToPlayer) * 2.0f * deltaTime;
            glm_normalize(direction);
            p->position[0] += direction[0] * attractionSpeed;
            p->position[2] += direction[2] * attractionSpeed;
        }
    }
    
    // Update player effect timers
    if (system->speedBoostTimer > 0.0f) {
        system->speedBoostTimer -= deltaTime;
        system->currentSpeedMultiplier = 1.5f; // 50% speed boost
        if (system->speedBoostTimer <= 0.0f) {
            system->currentSpeedMultiplier = 1.0f;
            printf("[PowerUps] Speed boost terminado\n");
        }
    }
    
    if (system->jumpBoostTimer > 0.0f) {
        system->jumpBoostTimer -= deltaTime;
        system->currentJumpMultiplier = 1.3f; // 30% jump boost
        if (system->jumpBoostTimer <= 0.0f) {
            system->currentJumpMultiplier = 1.0f;
            printf("[PowerUps] Jump boost terminado\n");
        }
    }
    
    if (system->glowOrbTimer > 0.0f) {
        system->glowOrbTimer -= deltaTime;
        system->currentGlowRadius = 25.0f; // Extended glow
        if (system->glowOrbTimer <= 0.0f) {
            system->currentGlowRadius = 15.0f;
            printf("[PowerUps] Glow orb terminado\n");
        }
    }
    
    // Spawn new power-ups occasionally
    system->spawnTimer += deltaTime;
    if (system->spawnTimer > 15.0f && system->activePowerUps < MAX_POWER_UPS) { // Every 15 seconds
        vec3 spawnPos = {
            ((float)rand() / RAND_MAX - 0.5f) * 60.0f,  // Random position
            2.0f,
            ((float)rand() / RAND_MAX - 0.5f) * 60.0f
        };
        spawnPowerUp(system, spawnPos);
        system->spawnTimer = 0.0f;
    }
}

void spawnPowerUp(struct PowerUpSystem* system, vec3 position) {
    // Find inactive slot
    int index = -1;
    for (int i = 0; i < MAX_POWER_UPS; i++) {
        if (!system->powerUps[i].active) {
            index = i;
            break;
        }
    }
    
    if (index == -1) return; // No available slots
    
    struct PowerUp* p = &system->powerUps[index];
    
    // Set position
    glm_vec3_copy(position, p->position);
    glm_vec3_zero(p->rotation);
    
    // Random power-up type
    p->type = (enum PowerUpType)(rand() % 5);
    
    // Set properties based on type
    switch (p->type) {
        case POWERUP_SPEED_BOOST:
            glm_vec3_copy((vec3){0.2f, 1.0f, 0.2f}, p->color); // Green
            printf("[PowerUps] Speed boost spawneado en (%.1f, %.1f, %.1f)\n", 
                   position[0], position[1], position[2]);
            break;
        case POWERUP_JUMP_BOOST:
            glm_vec3_copy((vec3){1.0f, 0.6f, 0.2f}, p->color); // Orange
            printf("[PowerUps] Jump boost spawneado en (%.1f, %.1f, %.1f)\n", 
                   position[0], position[1], position[2]);
            break;
        case POWERUP_GLOW_ORB:
            glm_vec3_copy((vec3){1.0f, 1.0f, 0.4f}, p->color); // Yellow
            printf("[PowerUps] Glow orb spawneado en (%.1f, %.1f, %.1f)\n", 
                   position[0], position[1], position[2]);
            break;
        case POWERUP_HEALTH:
            glm_vec3_copy((vec3){1.0f, 0.2f, 0.2f}, p->color); // Red
            printf("[PowerUps] Health boost spawneado en (%.1f, %.1f, %.1f)\n", 
                   position[0], position[1], position[2]);
            break;
        case POWERUP_MYSTERY:
            glm_vec3_copy((vec3){0.8f, 0.2f, 1.0f}, p->color); // Purple
            printf("[PowerUps] Mystery power-up spawneado en (%.1f, %.1f, %.1f)\n", 
                   position[0], position[1], position[2]);
            break;
    }
    
    p->bobOffset = (float)rand() / RAND_MAX * 6.28f; // Random start phase
    p->glowIntensity = 1.0f;
    p->active = true;
    p->collected = false;
    
    system->activePowerUps++;
}

void checkPowerUpCollision(struct PowerUpSystem* system, vec3 playerPos, float collisionRadius) {
    for (int i = 0; i < MAX_POWER_UPS; i++) {
        struct PowerUp* p = &system->powerUps[i];
        if (!p->active || p->collected) continue;
        
        // Check collision
        float distance = sqrtf(
            (p->position[0] - playerPos[0]) * (p->position[0] - playerPos[0]) +
            (p->position[1] - playerPos[1]) * (p->position[1] - playerPos[1]) +
            (p->position[2] - playerPos[2]) * (p->position[2] - playerPos[2])
        );
        
        if (distance < collisionRadius) {
            // Power-up collected!
            p->collected = true;
            p->active = false;
            system->activePowerUps--;
            system->totalPowerUpsCollected++;
            system->powerUpsCollectedByType[p->type]++;
            
            // Apply effect based on type
            switch (p->type) {
                case POWERUP_SPEED_BOOST:
                    system->speedBoostTimer = 10.0f; // 10 second duration
                    printf("[PowerUps] ¡Speed boost recolectado! (+50%% velocidad por 10s)\n");
                    break;
                case POWERUP_JUMP_BOOST:
                    system->jumpBoostTimer = 8.0f;  // 8 second duration
                    printf("[PowerUps] ¡Jump boost recolectado! (+30%% salto por 8s)\n");
                    break;
                case POWERUP_GLOW_ORB:
                    system->glowOrbTimer = 12.0f;   // 12 second duration
                    printf("[PowerUps] ¡Glow orb recolectado! (Radio de luz extendido por 12s)\n");
                    break;
                case POWERUP_HEALTH:
                    // Instant effect (could be used for health system later)
                    printf("[PowerUps] ¡Health boost recolectado! (+25 salud)\n");
                    break;
                case POWERUP_MYSTERY:
                    // Random effect
                    int randomEffect = rand() % 3;
                    if (randomEffect == 0) {
                        system->speedBoostTimer += 5.0f;
                        printf("[PowerUps] ¡Mystery power-up! Bonus de velocidad\n");
                    } else if (randomEffect == 1) {
                        system->jumpBoostTimer += 5.0f;
                        printf("[PowerUps] ¡Mystery power-up! Bonus de salto\n");
                    } else {
                        system->glowOrbTimer += 8.0f;
                        printf("[PowerUps] ¡Mystery power-up! Bonus de luz\n");
                    }
                    break;
            }
        }
    }
}

float getPowerUpSpeedMultiplier(struct PowerUpSystem* system) {
    return system->currentSpeedMultiplier;
}

float getPowerUpJumpMultiplier(struct PowerUpSystem* system) {
    return system->currentJumpMultiplier;
}

float getPowerUpGlowRadius(struct PowerUpSystem* system) {
    return system->currentGlowRadius;
}

void renderPowerUps(struct PowerUpSystem* system, unsigned int shaderProgram, mat4 view, mat4 projection) {
    // This is a basic implementation - in a real engine you'd have proper 3D models
    // For now, this function would integrate with the existing cube rendering
    // but with different colors and effects for each power-up type
    
    // The actual rendering would be handled by the main graphics engine
    // using the position, rotation, and color data from each active power-up
    (void)system; (void)shaderProgram; (void)view; (void)projection;
}

void getPowerUpStats(struct PowerUpSystem* system, int* collected, int* active) {
    *collected = system->totalPowerUpsCollected;
    *active = system->activePowerUps;
}
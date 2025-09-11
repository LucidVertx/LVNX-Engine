#include "ScreenShake.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

void initScreenShake(struct ScreenShake* shake) {
    shake->intensity = 0.0f;
    shake->duration = 0.0f;
    shake->frequency = 20.0f;      // 20 Hz default
    shake->dampening = 5.0f;       // Decay factor
    shake->timer = 0.0f;
    shake->active = false;
    
    glm_vec3_zero(shake->offset);
    
    // Initialize random seed for shake
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = true;
    }
    
    printf("[ScreenShake] Sistema de temblor de pantalla inicializado\n");
}

void triggerScreenShake(struct ScreenShake* shake, float intensity, float duration) {
    if (intensity > shake->intensity) {  // Only override if stronger
        shake->intensity = intensity;
        shake->duration = duration;
        shake->timer = 0.0f;
        shake->active = true;
        printf("[ScreenShake] Temblor activado: intensidad=%.2f duración=%.2f\n", 
               intensity, duration);
    }
}

void updateScreenShake(struct ScreenShake* shake, float deltaTime) {
    if (!shake->active) {
        glm_vec3_zero(shake->offset);
        return;
    }
    
    shake->timer += deltaTime;
    
    // Calculate current intensity with dampening
    float progress = shake->timer / shake->duration;
    if (progress >= 1.0f) {
        shake->active = false;
        glm_vec3_zero(shake->offset);
        return;
    }
    
    // Exponential decay
    float currentIntensity = shake->intensity * (1.0f - progress) * (1.0f - progress);
    
    // Generate random shake offset
    float angle = shake->timer * shake->frequency * 2.0f * 3.14159f;
    float randomX = ((float)rand() / RAND_MAX - 0.5f) * 2.0f;
    float randomY = ((float)rand() / RAND_MAX - 0.5f) * 2.0f;
    float randomZ = ((float)rand() / RAND_MAX - 0.5f) * 2.0f;
    
    shake->offset[0] = currentIntensity * (sinf(angle) + randomX * 0.3f);
    shake->offset[1] = currentIntensity * (cosf(angle * 1.3f) + randomY * 0.2f);
    shake->offset[2] = currentIntensity * (sinf(angle * 0.8f) + randomZ * 0.1f);
}

void getShakeOffset(struct ScreenShake* shake, vec3 offset) {
    glm_vec3_copy(shake->offset, offset);
}

// Pre-defined shake effects
void triggerJumpShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 0.1f, 0.15f);  // Light, quick shake
}

void triggerLandingShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 0.3f, 0.4f);   // Medium shake on landing
}

void triggerRunningShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 0.05f, 0.1f);  // Subtle continuous shake
}
#include "ScreenShake.h"
#include <cmath>
#include <cstdlib>
#include <ctime>

void initScreenShake(struct ScreenShake* shake) {
    shake->intensity = 0.0f;
    shake->duration = 0.0f;
    shake->frequency = 25.0f;      // Más frecuencia para mejor efecto
    shake->dampening = 4.0f;       // Decay factor mejorado
    shake->timer = 0.0f;
    shake->active = false;
    
    // Nuevos parámetros mejorados
    shake->trauma = 0.0f;          // Sistema de trauma (0.0 - 1.0)
    shake->maxOffset = 2.0f;       // Máximo desplazamiento
    shake->rotationStrength = 0.05f; // Fuerza de rotación
    
    glm_vec3_zero(shake->offset);
    glm_vec3_zero(shake->rotation);
    
    // Initialize random seed for shake
    static bool seeded = false;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = true;
    }
    
    printf("[ScreenShake] Sistema de temblor mejorado inicializado\n");
}

void triggerScreenShake(struct ScreenShake* shake, float intensity, float duration) {
    if (intensity > shake->intensity) {  // Only override if stronger
        shake->intensity = intensity;
        shake->duration = duration;
        shake->timer = 0.0f;
        shake->active = true;
        shake->trauma = fminf(shake->trauma + intensity, 1.0f); // Add trauma
        printf("[ScreenShake] Temblor mejorado: intensidad=%.2f duración=%.2f trauma=%.2f\n", 
               intensity, duration, shake->trauma);
    }
}

void updateScreenShake(struct ScreenShake* shake, float deltaTime) {
    if (!shake->active && shake->trauma <= 0.01f) {
        glm_vec3_zero(shake->offset);
        glm_vec3_zero(shake->rotation);
        return;
    }
    
    shake->timer += deltaTime;
    
    // Decay trauma over time
    shake->trauma = fmaxf(shake->trauma - shake->dampening * deltaTime, 0.0f);
    
    // Calculate current intensity with trauma system
    float progress = 0.0f;
    if (shake->duration > 0.0001f) {  // Avoid division by zero
        progress = shake->timer / shake->duration;
    }
    if (progress >= 1.0f && shake->trauma <= 0.01f) {
        shake->active = false;
        glm_vec3_zero(shake->offset);
        glm_vec3_zero(shake->rotation);
        return;
    }
    
    // Trauma-based intensity (squared for more dramatic falloff)
    float currentIntensity = shake->trauma * shake->trauma;
    
    // Multi-frequency shake for more realistic feel
    float time = shake->timer;
    float freq1 = shake->frequency;
    float freq2 = shake->frequency * 1.7f;
    float freq3 = shake->frequency * 2.3f;
    
    // Perlin-like noise for smoother shake
    float noise1 = sinf(time * freq1) * 0.5f + sinf(time * freq1 * 1.1f) * 0.3f;
    float noise2 = cosf(time * freq2) * 0.4f + cosf(time * freq2 * 0.9f) * 0.2f;
    float noise3 = sinf(time * freq3) * 0.3f;
    
    // Random component for unpredictability
    float randomX = ((float)rand() / RAND_MAX - 0.5f) * 2.0f;
    float randomY = ((float)rand() / RAND_MAX - 0.5f) * 2.0f;
    float randomZ = ((float)rand() / RAND_MAX - 0.5f) * 2.0f;
    
    // Combine different noise sources
    shake->offset[0] = currentIntensity * shake->maxOffset * (noise1 + randomX * 0.2f);
    shake->offset[1] = currentIntensity * shake->maxOffset * (noise2 + randomY * 0.15f);
    shake->offset[2] = currentIntensity * shake->maxOffset * (noise3 + randomZ * 0.1f);
    
    // Rotational shake for added realism
    shake->rotation[0] = currentIntensity * shake->rotationStrength * (noise2 + randomY * 0.3f);
    shake->rotation[1] = currentIntensity * shake->rotationStrength * (noise1 + randomX * 0.2f);
    shake->rotation[2] = currentIntensity * shake->rotationStrength * (noise3 + randomZ * 0.4f);
}

void getShakeOffset(struct ScreenShake* shake, vec3 offset) {
    glm_vec3_copy(shake->offset, offset);
}

void getShakeRotation(struct ScreenShake* shake, vec3 rotation) {
    glm_vec3_copy(shake->rotation, rotation);
}

float getShakeTrauma(struct ScreenShake* shake) {
    return shake->trauma;
}

// Pre-defined improved shake effects
void triggerJumpShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 0.15f, 0.2f);  // Más intenso y duradero
}

void triggerLandingShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 0.5f, 0.6f);   // Shake fuerte al aterrizar
}

void triggerRunningShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 0.08f, 0.15f);  // Shake sutil continuo
}

void triggerExplosionShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 1.0f, 1.2f);   // Explosión masiva
}

void triggerHitShake(struct ScreenShake* shake) {
    triggerScreenShake(shake, 0.3f, 0.4f);   // Golpe/impacto
}

void addTrauma(struct ScreenShake* shake, float trauma) {
    shake->trauma = fminf(shake->trauma + trauma, 1.0f);
    if (!shake->active && trauma > 0.1f) {
        shake->active = true;
        shake->timer = 0.0f;
    }
}
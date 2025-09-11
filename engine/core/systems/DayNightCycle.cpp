#include "DayNightCycle.h"
#include <cmath>

void initDayNightCycle(struct DayNightCycle* cycle) {
    cycle->timeOfDay = 12.0f;        // Start at noon
    cycle->timeSpeed = 1.0f;         // Real-time speed (adjust for faster/slower)
    cycle->isNight = false;
    cycle->transitionSpeed = 2.0f;
    
    // Initialize colors (will be updated in first update call)
    glm_vec3_copy((vec3){0.6f, 0.8f, 1.0f}, cycle->skyColor);   // Day blue
    glm_vec3_copy((vec3){0.5f, 0.6f, 0.8f}, cycle->fogColor);   // Light fog
    glm_vec3_copy((vec3){1.0f, 0.95f, 0.8f}, cycle->sunColor);  // Warm sun
    cycle->sunIntensity = 1.0f;
    
    printf("[DayNightCycle] Sistema día/noche inicializado - Hora: %.1f:00\n", cycle->timeOfDay);
}

void updateDayNightCycle(struct DayNightCycle* cycle, float deltaTime) {
    // Advance time
    cycle->timeOfDay += cycle->timeSpeed * deltaTime * 0.1f; // 0.1 = speed factor
    if (cycle->timeOfDay >= 24.0f) {
        cycle->timeOfDay -= 24.0f;
        printf("[DayNightCycle] ¡Nuevo día! Hora: %.1f:00\n", cycle->timeOfDay);
    }
    
    // Determine if it's night
    bool wasNight = cycle->isNight;
    cycle->isNight = (cycle->timeOfDay < 6.0f || cycle->timeOfDay > 20.0f);
    
    if (wasNight != cycle->isNight) {
        printf("[DayNightCycle] Transición a %s - Hora: %.1f:00\n", 
               cycle->isNight ? "noche" : "día", cycle->timeOfDay);
    }
    
    // Calculate sun position (0.0 to 1.0, peaks at noon)
    float sunPos = (sinf((cycle->timeOfDay - 6.0f) * 3.14159f / 12.0f) + 1.0f) * 0.5f;
    if (sunPos < 0.0f) sunPos = 0.0f;
    if (sunPos > 1.0f) sunPos = 1.0f;
    
    // Update sun intensity
    cycle->sunIntensity = sunPos * 0.8f + 0.2f; // Never completely dark
    
    // Calculate target colors based on time of day
    vec3 targetSkyColor, targetFogColor, targetSunColor;
    
    if (cycle->isNight) {
        // Night colors - darker and cooler
        glm_vec3_copy((vec3){0.05f, 0.05f, 0.2f}, targetSkyColor);   // Dark blue
        glm_vec3_copy((vec3){0.02f, 0.02f, 0.1f}, targetFogColor);   // Very dark
        glm_vec3_copy((vec3){0.7f, 0.7f, 1.0f}, targetSunColor);     // Cool moonlight
    } else {
        // Day colors - warm and bright
        float dayIntensity = sunPos;
        targetSkyColor[0] = 0.4f + dayIntensity * 0.3f;  // Red
        targetSkyColor[1] = 0.6f + dayIntensity * 0.3f;  // Green  
        targetSkyColor[2] = 0.8f + dayIntensity * 0.2f;  // Blue
        
        targetFogColor[0] = 0.3f + dayIntensity * 0.3f;
        targetFogColor[1] = 0.4f + dayIntensity * 0.3f;
        targetFogColor[2] = 0.6f + dayIntensity * 0.2f;
        
        targetSunColor[0] = 1.0f;
        targetSunColor[1] = 0.9f + dayIntensity * 0.05f;
        targetSunColor[2] = 0.7f + dayIntensity * 0.1f;
    }
    
    // Smooth color transitions
    float lerpSpeed = cycle->transitionSpeed * deltaTime;
    
    cycle->skyColor[0] += (targetSkyColor[0] - cycle->skyColor[0]) * lerpSpeed;
    cycle->skyColor[1] += (targetSkyColor[1] - cycle->skyColor[1]) * lerpSpeed;
    cycle->skyColor[2] += (targetSkyColor[2] - cycle->skyColor[2]) * lerpSpeed;
    
    cycle->fogColor[0] += (targetFogColor[0] - cycle->fogColor[0]) * lerpSpeed;
    cycle->fogColor[1] += (targetFogColor[1] - cycle->fogColor[1]) * lerpSpeed;
    cycle->fogColor[2] += (targetFogColor[2] - cycle->fogColor[2]) * lerpSpeed;
    
    cycle->sunColor[0] += (targetSunColor[0] - cycle->sunColor[0]) * lerpSpeed;
    cycle->sunColor[1] += (targetSunColor[1] - cycle->sunColor[1]) * lerpSpeed;
    cycle->sunColor[2] += (targetSunColor[2] - cycle->sunColor[2]) * lerpSpeed;
}

float getAmbientLightFactor(struct DayNightCycle* cycle) {
    return cycle->sunIntensity;
}

void getSunDirection(struct DayNightCycle* cycle, vec3 sunDir) {
    // Calculate sun direction based on time of day
    float angle = (cycle->timeOfDay - 12.0f) * 3.14159f / 12.0f; // -π to π
    sunDir[0] = sinf(angle);
    sunDir[1] = cosf(angle) * 0.7f + 0.3f; // Keep sun above horizon
    sunDir[2] = 0.2f;
    glm_normalize(sunDir);
}

void getAtmosphereColors(struct DayNightCycle* cycle, vec3 skyColor, vec3 fogColor) {
    glm_vec3_copy(cycle->skyColor, skyColor);
    glm_vec3_copy(cycle->fogColor, fogColor);
}

void toggleDayNight(struct DayNightCycle* cycle) {
    // Alternar entre día (12:00) y noche (0:00/24:00)
    if (cycle->isNight) {
        cycle->timeOfDay = 12.0f;  // Cambiar a mediodía
        cycle->isNight = false;
        printf("[DayNightCycle] ¡MANUAL! Cambiado a DÍA - Hora: %.1f:00\n", cycle->timeOfDay);
    } else {
        cycle->timeOfDay = 0.0f;   // Cambiar a medianoche  
        cycle->isNight = true;
        printf("[DayNightCycle] ¡MANUAL! Cambiado a NOCHE - Hora: %.1f:00\n", cycle->timeOfDay);
    }
}
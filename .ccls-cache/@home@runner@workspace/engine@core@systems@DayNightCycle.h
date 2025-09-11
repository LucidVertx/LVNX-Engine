#ifndef DAY_NIGHT_CYCLE_H
#define DAY_NIGHT_CYCLE_H

#include <cglm/cglm.h>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

// Day/Night cycle system for dynamic lighting
struct DayNightCycle {
    float timeOfDay;        // 0.0 to 24.0 (hours)
    float timeSpeed;        // Speed multiplier for time passage
    vec3 skyColor;          // Current sky color
    vec3 fogColor;          // Current fog color
    vec3 sunColor;          // Current sun light color
    float sunIntensity;     // Current sun brightness
    bool isNight;           // True if currently night time
    float transitionSpeed;  // Speed of color transitions
};

// Initialize the day/night cycle system
void initDayNightCycle(struct DayNightCycle* cycle);

// Update the day/night cycle (call every frame)
void updateDayNightCycle(struct DayNightCycle* cycle, float deltaTime);

// Get current ambient lighting factor (0.0 to 1.0)
float getAmbientLightFactor(struct DayNightCycle* cycle);

// Get current sun direction vector
void getSunDirection(struct DayNightCycle* cycle, vec3 sunDir);

// Get current atmosphere colors for rendering
void getAtmosphereColors(struct DayNightCycle* cycle, vec3 skyColor, vec3 fogColor);

// Manual toggle between day and night
void toggleDayNight(struct DayNightCycle* cycle);

#ifdef __cplusplus
}
#endif

#endif
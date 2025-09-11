#ifndef SCREEN_SHAKE_H
#define SCREEN_SHAKE_H

#include <cglm/cglm.h>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

// Enhanced screen shake system for dynamic camera effects
struct ScreenShake {
    float intensity;        // Current shake intensity
    float duration;         // How long the shake lasts
    float frequency;        // Shake frequency (oscillations per second)
    float dampening;        // How quickly shake reduces over time
    vec3 offset;           // Current camera position offset from shake
    vec3 rotation;         // Current camera rotation offset from shake
    float timer;           // Internal timer
    bool active;           // Whether shake is currently active
    
    // Enhanced parameters
    float trauma;          // Trauma level (0.0 to 1.0) for more realistic decay
    float maxOffset;       // Maximum position displacement
    float rotationStrength; // Strength of rotational shake
};

// Initialize enhanced screen shake system
void initScreenShake(struct ScreenShake* shake);

// Trigger a screen shake effect
void triggerScreenShake(struct ScreenShake* shake, float intensity, float duration);

// Update screen shake (call every frame)
void updateScreenShake(struct ScreenShake* shake, float deltaTime);

// Get current shake offset to apply to camera position
void getShakeOffset(struct ScreenShake* shake, vec3 offset);

// Get current shake rotation to apply to camera
void getShakeRotation(struct ScreenShake* shake, vec3 rotation);

// Get current trauma level (useful for other effects)
float getShakeTrauma(struct ScreenShake* shake);

// Add trauma to the system (accumulative)
void addTrauma(struct ScreenShake* shake, float trauma);

// Enhanced pre-defined shake types
void triggerJumpShake(struct ScreenShake* shake);      // Player jump
void triggerLandingShake(struct ScreenShake* shake);   // Player landing
void triggerRunningShake(struct ScreenShake* shake);   // Continuous running
void triggerExplosionShake(struct ScreenShake* shake); // Large explosion
void triggerHitShake(struct ScreenShake* shake);       // Hit/impact effect

#ifdef __cplusplus
}
#endif

#endif
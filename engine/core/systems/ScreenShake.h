#ifndef SCREEN_SHAKE_H
#define SCREEN_SHAKE_H

#include <cglm/cglm.h>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

// Screen shake system for dynamic camera effects
struct ScreenShake {
    float intensity;        // Current shake intensity
    float duration;         // How long the shake lasts
    float frequency;        // Shake frequency (oscillations per second)
    float dampening;        // How quickly shake reduces over time
    vec3 offset;           // Current camera offset from shake
    float timer;           // Internal timer
    bool active;           // Whether shake is currently active
};

// Initialize screen shake system
void initScreenShake(struct ScreenShake* shake);

// Trigger a screen shake effect
void triggerScreenShake(struct ScreenShake* shake, float intensity, float duration);

// Update screen shake (call every frame)
void updateScreenShake(struct ScreenShake* shake, float deltaTime);

// Get current shake offset to apply to camera
void getShakeOffset(struct ScreenShake* shake, vec3 offset);

// Pre-defined shake types for common events
void triggerJumpShake(struct ScreenShake* shake);
void triggerLandingShake(struct ScreenShake* shake);
void triggerRunningShake(struct ScreenShake* shake);

#ifdef __cplusplus
}
#endif

#endif
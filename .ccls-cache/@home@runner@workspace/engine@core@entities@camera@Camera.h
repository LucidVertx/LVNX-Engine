#ifndef CAMERA_H
#define CAMERA_H

#include "cglm/cglm.h"
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C" {
#endif

// Project Zomboid style camera (like Java Cam class)
struct Camera {
    vec3 position;
    vec3 target;
    vec3 up;
    mat4 viewMatrix;
    mat4 projectionMatrix;
    
    // Configurable settings (like Java)
    float camHeight;     // Height above player (12f in Java)
    float camDistance;   // Distance from player (14f in Java)
    float angleDeg;      // Angle in X/Z (45f for isometric)
    
    // Projection settings
    float fov;           // 60 degrees like Java
    float aspectRatio;
    float nearPlane;
    float farPlane;
    
    // Smooth following variables
    float targetY;       // Target Y position for smooth following
    float smoothSpeed;   // Speed for camera interpolation
    
    // Top-down mode variables
    bool isTopDown;      // Current camera mode
    float normalHeight;  // Normal camera height
    float topDownHeight; // Top-down camera height
    float currentHeight; // Current interpolated height
};

// Camera functions (matching Java Cam class)
void initCamera(struct Camera* camera, float angleDeg);
struct ScreenShake;
void updateCamera(struct Camera* camera, float* playerPos, float deltaTime, struct ScreenShake* screenShake);
mat4* getViewMatrix(struct Camera* camera);
mat4* getProjectionMatrix(struct Camera* camera, float aspect);

// Getters/Setters (like Java)
float getCamHeight(struct Camera* camera);
void setCamHeight(struct Camera* camera, float camHeight);
float getCamDistance(struct Camera* camera);
void setCamDistance(struct Camera* camera, float camDistance);
float getAngleDeg(struct Camera* camera);
void setAngleDeg(struct Camera* camera, float angleDeg);
vec3* getCameraPosition(struct Camera* camera);
vec3* getCameraTarget(struct Camera* camera);
void setCameraTarget(struct Camera* camera, vec3 newTarget);

#ifdef __cplusplus
}
#endif

#endif
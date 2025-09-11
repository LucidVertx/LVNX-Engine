#include "Camera.h"
#include <cglm/cglm.h>
#include <cmath>
#include <cstdio>
#include "../../../input/InputManager.h"
#include "../../systems/ScreenShake.h"

void initCamera(struct Camera* camera, float angleDeg) {
    // Initialize like Java constructor: new Cam(45f)
    glm_vec3_copy((vec3){0.0f, 12.0f, 0.0f}, camera->position);
    glm_vec3_copy((vec3){0.0f, 0.0f, 0.0f}, camera->target);
    glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, camera->up);
    
    // Configurable settings (exactly like Java)
    camera->camHeight = 14.0f;     // Height above player
    camera->camDistance = 11.0f;   // Distance from player  
    camera->angleDeg = angleDeg;   // Angle in X/Z (isometric)
    
    camera->fov = 60.0f;
    camera->aspectRatio = 1280.0f / 720.0f;
    camera->nearPlane = 0.01f;
    camera->farPlane = 100.0f;
    
    // Initialize smooth following variables
    camera->targetY = 2.0f;
    camera->smoothSpeed = 8.0f;
    
    // Initialize top-down mode variables
    camera->isTopDown = false;
    camera->normalHeight = 10.0f;
    camera->topDownHeight = 85.0f;  // SÚPER ALTO para vista top-down como pediste
    camera->currentHeight = camera->normalHeight;
    
}

void updateCamera(struct Camera* camera, float* playerPos, float deltaTime) {
    // External screen shake reference
    extern struct ScreenShake screenShake;
    // Check for top-down mode toggle
    static bool wasTopDownPressed = false;
    bool topDownPressed = shouldToggleTopDown();
    if (topDownPressed && !wasTopDownPressed) {
        camera->isTopDown = !camera->isTopDown;
    }
    wasTopDownPressed = topDownPressed;
    
    // Smooth transition between camera heights
    float targetHeight = camera->isTopDown ? camera->topDownHeight : camera->normalHeight;
    camera->currentHeight += (targetHeight - camera->currentHeight) * camera->smoothSpeed * deltaTime;
    
    // Update camera position with smooth height transition
    float rad = glm_rad(camera->angleDeg);
    
    float x = playerPos[0] + camera->camDistance * cosf(rad);
    float z = playerPos[2] + camera->camDistance * sinf(rad);
    // ARREGLADO: Cámara estable - no sigue saltos
    float y = camera->currentHeight + 2.0f; // Altura fija relativa al nivel del suelo
    
    // Apply screen shake to camera position and rotation
    vec3 shakeOffset, shakeRotation;
    getShakeOffset(&screenShake, shakeOffset);
    getShakeRotation(&screenShake, shakeRotation);
    
    camera->position[0] = x + shakeOffset[0];
    camera->position[1] = y + shakeOffset[1];
    camera->position[2] = z + shakeOffset[2];
    
    // Target estable - no sigue saltos
    float desiredTargetY = 2.0f; // Altura fija del suelo donde está parado el jugador
    camera->targetY += (desiredTargetY - camera->targetY) * (camera->smoothSpeed * 0.5f) * deltaTime;
    
    // Target follows player smoothly with shake and rotation
    camera->target[0] = playerPos[0] + shakeOffset[0] * 0.3f + shakeRotation[1] * 5.0f;
    camera->target[1] = camera->targetY + shakeOffset[1] * 0.2f + shakeRotation[0] * 3.0f;
    camera->target[2] = playerPos[2] + shakeOffset[2] * 0.3f + shakeRotation[2] * 4.0f;
    
    // Create view matrix with screen shake applied (like Java lookAt)
    glm_lookat(camera->position, camera->target, camera->up, camera->viewMatrix);
}

mat4* getViewMatrix(struct Camera* camera) {
    return &camera->viewMatrix;
}

mat4* getProjectionMatrix(struct Camera* camera, float aspect) {
    // Update aspect ratio and create perspective projection (like Java)
    camera->aspectRatio = aspect;
    glm_perspective(glm_rad(camera->fov), camera->aspectRatio, 
                   camera->nearPlane, camera->farPlane, 
                   camera->projectionMatrix);
    return &camera->projectionMatrix;
}

// Getters/Setters (exactly like Java class)
float getCamHeight(struct Camera* camera) {
    return camera->camHeight;
}

void setCamHeight(struct Camera* camera, float camHeight) {
    camera->camHeight = camHeight;
}

float getCamDistance(struct Camera* camera) {
    return camera->camDistance;
}

void setCamDistance(struct Camera* camera, float camDistance) {
    camera->camDistance = camDistance;
}

float getAngleDeg(struct Camera* camera) {
    return camera->angleDeg;
}

void setAngleDeg(struct Camera* camera, float angleDeg) {
    camera->angleDeg = angleDeg;
}

vec3* getCameraPosition(struct Camera* camera) {
    return &camera->position;
}

vec3* getCameraTarget(struct Camera* camera) {
    return &camera->target;
}

void setCameraTarget(struct Camera* camera, vec3 newTarget) {
    glm_vec3_copy(newTarget, camera->target);
}
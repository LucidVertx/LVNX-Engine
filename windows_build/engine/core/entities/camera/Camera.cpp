#include "Camera.h"
#include <cmath>
#include <cstdio>

void initCamera(struct Camera* camera, float angleDeg) {
    // Initialize like Java constructor: new Cam(45f)
    glm_vec3_copy((vec3){0.0f, 12.0f, 0.0f}, camera->position);
    glm_vec3_copy((vec3){0.0f, 0.0f, 0.0f}, camera->target);
    glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, camera->up);
    
    // Configurable settings (exactly like Java)
    camera->camHeight = 12.0f;     // Height above player
    camera->camDistance = 14.0f;   // Distance from player  
    camera->angleDeg = angleDeg;   // Angle in X/Z (isometric)
    
    // Projection settings (like Java getProjectionMatrix)
    camera->fov = 60.0f;          // 60 degrees FOV like Java
    camera->aspectRatio = 1280.0f / 720.0f;  // Will be updated
    camera->nearPlane = 0.01f;    // Same as Java
    camera->farPlane = 100.0f;    // Same as Java
    
    printf("[Camera] Initialized Project Zomboid style camera with angle %.1f°\\n", angleDeg);
}

void updateCamera(struct Camera* camera, vec3 playerPos) {
    // Update camera in isometric mode (exactly like Java update method)
    float rad = glm_rad(camera->angleDeg);
    
    float x = playerPos[0] + camera->camDistance * cosf(rad);
    float z = playerPos[2] + camera->camDistance * sinf(rad);
    float y = camera->camHeight;
    
    camera->position[0] = x;
    camera->position[1] = y;
    camera->position[2] = z;
    
    // Target is player position with slight Y offset (like Java: playerPos.x, 2f, playerPos.z)
    camera->target[0] = playerPos[0];
    camera->target[1] = 2.0f;
    camera->target[2] = playerPos[2];
    
    // Create view matrix (like Java lookAt)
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
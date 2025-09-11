#include "Camera.h"
#include <cmath>
#include <cstdio>

void initCamera(struct Camera* camera, float aspectRatio) {
    // Initialize camera position for isometric view
    glm_vec3_copy((vec3){0.0f, 10.0f, 10.0f}, camera->position);
    glm_vec3_copy((vec3){0.0f, 0.0f, 0.0f}, camera->target);
    glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, camera->up);
    
    camera->fov = 45.0f;
    camera->aspectRatio = aspectRatio;
    camera->nearPlane = 0.1f;
    camera->farPlane = 100.0f;
    
    // Pizza Tower style - isometric with 45-degree X rotation
    camera->isometricMode = true;
    camera->isometricSize = 10.0f;
    camera->rotationX = 45.0f; // 45 degrees
    
    updateCameraView(camera);
    printf("[Camera] Initialized with isometric view (45° X rotation)\n");
}

void updateCameraView(struct Camera* camera) {
    if (camera->isometricMode) {
        // Create isometric projection matrix
        float size = camera->isometricSize;
        glm_ortho(-size * camera->aspectRatio, size * camera->aspectRatio, 
                  -size, size, camera->nearPlane, camera->farPlane, 
                  camera->projectionMatrix);
        
        // Set camera position for 45-degree X rotation isometric view
        float radX = glm_rad(camera->rotationX);
        camera->position[0] = camera->target[0];
        camera->position[1] = camera->target[1] + sin(radX) * 15.0f;
        camera->position[2] = camera->target[2] + cos(radX) * 15.0f;
    } else {
        // Perspective projection
        glm_perspective(glm_rad(camera->fov), camera->aspectRatio, 
                       camera->nearPlane, camera->farPlane, 
                       camera->projectionMatrix);
    }
    
    // Create view matrix
    glm_lookat(camera->position, camera->target, camera->up, camera->viewMatrix);
}

void setCameraIsometric(struct Camera* camera, bool isometric) {
    camera->isometricMode = isometric;
    updateCameraView(camera);
}

void updateCameraTarget(struct Camera* camera, vec3 playerPos) {
    // Smoothly follow player position
    glm_vec3_copy(playerPos, camera->target);
    updateCameraView(camera);
}

mat4* getCameraViewMatrix(struct Camera* camera) {
    return &camera->viewMatrix;
}

mat4* getCameraProjectionMatrix(struct Camera* camera) {
    return &camera->projectionMatrix;
}
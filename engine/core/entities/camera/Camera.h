#ifndef CAMERA_H
#define CAMERA_H

#include "cglm/cglm.h"
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C" {
#endif

struct Camera {
    vec3 position;
    vec3 target;
    vec3 up;
    mat4 viewMatrix;
    mat4 projectionMatrix;
    float fov;
    float aspectRatio;
    float nearPlane;
    float farPlane;
    
    // Isometric settings
    bool isometricMode;
    float isometricSize;
    float rotationX;  // 45 degrees for pizza tower style
};

// Camera functions
void initCamera(struct Camera* camera, float aspectRatio);
void updateCameraView(struct Camera* camera);
void setCameraIsometric(struct Camera* camera, bool isometric);
void updateCameraTarget(struct Camera* camera, vec3 playerPos);
mat4* getCameraViewMatrix(struct Camera* camera);
mat4* getCameraProjectionMatrix(struct Camera* camera);

#ifdef __cplusplus
}
#endif

#endif
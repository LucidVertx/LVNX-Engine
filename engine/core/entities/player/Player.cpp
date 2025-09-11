#include "Player.h"
#include <cstdio>
#include <cmath>

void initPlayer(struct Player* player) {
    // Initialize player at origin
    glm_vec3_copy((vec3){0.0f, 0.0f, 0.0f}, player->position);
    glm_vec3_copy((vec3){0.0f, 0.0f, 0.0f}, player->velocity);
    glm_vec3_copy((vec3){1.0f, 2.0f, 1.0f}, player->size);
    
    player->speed = 5.0f;
    player->onGround = true;
    
    // Initialize input states
    player->moveLeft = false;
    player->moveRight = false;
    player->moveUp = false;
    player->moveDown = false;
    player->jump = false;
    
    printf("[Player] Initialized at origin with WASD controls\n");
}

void handlePlayerInput(struct Player* player, GLFWwindow* window) {
    // WASD movement
    player->moveLeft = (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS);
    player->moveRight = (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS);
    player->moveUp = (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS);
    player->moveDown = (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS);
    player->jump = (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS);
}

void movePlayer(struct Player* player, float deltaTime) {
    vec3 movement = {0.0f, 0.0f, 0.0f};
    
    // Calculate movement based on input (isometric-friendly)
    if (player->moveLeft) {
        movement[0] -= 1.0f;
    }
    if (player->moveRight) {
        movement[0] += 1.0f;
    }
    if (player->moveUp) {
        movement[2] -= 1.0f; // Z-axis for forward/backward in isometric
    }
    if (player->moveDown) {
        movement[2] += 1.0f;
    }
    
    // Normalize diagonal movement
    float length = sqrt(movement[0] * movement[0] + movement[2] * movement[2]);
    if (length > 0.0f) {
        movement[0] /= length;
        movement[2] /= length;
    }
    
    // Apply speed and delta time
    glm_vec3_scale(movement, player->speed * deltaTime, movement);
    glm_vec3_add(player->position, movement, player->position);
    
    // Simple gravity/jumping (if needed)
    if (player->jump && player->onGround) {
        player->velocity[1] = 8.0f;
        player->onGround = false;
    }
    
    // Apply gravity
    if (!player->onGround) {
        player->velocity[1] -= 20.0f * deltaTime; // gravity
        player->position[1] += player->velocity[1] * deltaTime;
        
        // Ground check (simple)
        if (player->position[1] <= 0.0f) {
            player->position[1] = 0.0f;
            player->velocity[1] = 0.0f;
            player->onGround = true;
        }
    }
}

void updatePlayer(struct Player* player, float deltaTime) {
    movePlayer(player, deltaTime);
}

vec3* getPlayerPosition(struct Player* player) {
    return &player->position;
}
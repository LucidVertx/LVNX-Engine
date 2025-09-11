#include "GameUI.h"
#include <cmath>
#include <cstring>
#include <cstdlib>

void initGameUISystem(struct GameUISystem* system) {
    // Initialize UI elements
    system->elementCount = 0;
    
    // Player stats
    system->playerHealth = 100.0f;
    system->playerMaxHealth = 100.0f;
    glm_vec3_zero(system->playerDirection);
    system->powerUpsCollected = 0;
    system->activePowerUps = 0;
    system->timeOfDay = 6.0f; // Start at dawn
    system->isNight = false;
    
    // UI state
    system->showStats = true;
    system->showMinimap = true;
    system->showCompass = true;
    system->hudOpacity = 0.8f;
    
    // Animation timers
    system->healthBarPulse = 0.0f;
    system->compassSpin = 0.0f;
    system->minimapUpdate = 0.0f;
    
    // Performance stats
    system->currentFPS = 60;
    system->particleCount = 0;
    system->audioSources = 0;
    
    // Create default UI elements
    
    // Health bar (top-left)
    if (system->elementCount < 16) {
        struct UIElement* healthBar = &system->elements[system->elementCount++];
        healthBar->type = UI_HEALTH_BAR;
        healthBar->position[0] = 0.05f;  // 5% from left
        healthBar->position[1] = 0.05f;  // 5% from top
        healthBar->size[0] = 0.25f;      // 25% width
        healthBar->size[1] = 0.04f;      // 4% height
        glm_vec4_copy((vec4){1.0f, 0.2f, 0.2f, 0.8f}, healthBar->color); // Red
        healthBar->visible = true;
        healthBar->animationTimer = 0.0f;
        strcpy(healthBar->text, "Health");
    }
    
    // Compass (top-center)
    if (system->elementCount < 16) {
        struct UIElement* compass = &system->elements[system->elementCount++];
        compass->type = UI_COMPASS;
        compass->position[0] = 0.475f;   // Centered
        compass->position[1] = 0.05f;    // Top
        compass->size[0] = 0.05f;        // Small square
        compass->size[1] = 0.05f;
        glm_vec4_copy((vec4){1.0f, 1.0f, 0.4f, 0.9f}, compass->color); // Yellow
        compass->visible = true;
        compass->animationTimer = 0.0f;
        strcpy(compass->text, "N");
    }
    
    // Time display (top-right)
    if (system->elementCount < 16) {
        struct UIElement* timeDisplay = &system->elements[system->elementCount++];
        timeDisplay->type = UI_TIME_DISPLAY;
        timeDisplay->position[0] = 0.75f; // Right side
        timeDisplay->position[1] = 0.05f; // Top
        timeDisplay->size[0] = 0.2f;
        timeDisplay->size[1] = 0.04f;
        glm_vec4_copy((vec4){0.8f, 0.9f, 1.0f, 0.8f}, timeDisplay->color); // Light blue
        timeDisplay->visible = true;
        timeDisplay->animationTimer = 0.0f;
        strcpy(timeDisplay->text, "06:00");
    }
    
    // Power-up indicator (bottom-left)
    if (system->elementCount < 16) {
        struct UIElement* powerUpIndicator = &system->elements[system->elementCount++];
        powerUpIndicator->type = UI_POWER_UP_INDICATOR;
        powerUpIndicator->position[0] = 0.05f;  // Left side
        powerUpIndicator->position[1] = 0.85f;  // Bottom
        powerUpIndicator->size[0] = 0.3f;
        powerUpIndicator->size[1] = 0.1f;
        glm_vec4_copy((vec4){0.2f, 1.0f, 0.2f, 0.7f}, powerUpIndicator->color); // Green
        powerUpIndicator->visible = true;
        powerUpIndicator->animationTimer = 0.0f;
        strcpy(powerUpIndicator->text, "Power-ups: 0/0");
    }
    
    // Stats panel (bottom-right)
    if (system->elementCount < 16) {
        struct UIElement* statsPanel = &system->elements[system->elementCount++];
        statsPanel->type = UI_STATS_PANEL;
        statsPanel->position[0] = 0.65f;  // Right side
        statsPanel->position[1] = 0.8f;   // Bottom
        statsPanel->size[0] = 0.3f;
        statsPanel->size[1] = 0.15f;
        glm_vec4_copy((vec4){0.3f, 0.3f, 0.3f, 0.6f}, statsPanel->color); // Dark gray
        statsPanel->visible = false; // Hidden by default
        statsPanel->animationTimer = 0.0f;
        strcpy(statsPanel->text, "Stats");
    }
    
    printf("[GameUI] Sistema de interfaz inicializado\n");
    printf("[GameUI] - %d elementos de UI creados\n", system->elementCount);
    printf("[GameUI] - HUD dinámico con estadísticas en tiempo real\n");
    printf("[GameUI] - Brújula, barra de salud, indicadores de power-ups activos\n");
}

void updateGameUISystem(struct GameUISystem* system, float deltaTime) {
    // Update animation timers
    system->healthBarPulse += deltaTime * 2.0f;
    system->compassSpin += deltaTime * 0.5f;
    system->minimapUpdate += deltaTime;
    
    // Update UI elements
    for (int i = 0; i < system->elementCount; i++) {
        struct UIElement* element = &system->elements[i];
        element->animationTimer += deltaTime;
        
        switch (element->type) {
            case UI_HEALTH_BAR: {
                // Pulse effect when health is low
                if (system->playerHealth / system->playerMaxHealth < 0.3f) {
                    float pulse = 0.5f + 0.5f * sinf(system->healthBarPulse);
                    element->color[3] = 0.6f + pulse * 0.3f; // Vary alpha
                } else {
                    element->color[3] = 0.8f; // Normal alpha
                }
                
                // Update health bar color based on health percentage
                float healthRatio = system->playerHealth / system->playerMaxHealth;
                if (healthRatio > 0.6f) {
                    glm_vec3_copy((vec3){0.2f, 1.0f, 0.2f}, element->color); // Green
                } else if (healthRatio > 0.3f) {
                    glm_vec3_copy((vec3){1.0f, 1.0f, 0.2f}, element->color); // Yellow
                } else {
                    glm_vec3_copy((vec3){1.0f, 0.2f, 0.2f}, element->color); // Red
                }
                
                snprintf(element->text, 64, "Health: %.0f/%.0f", 
                        system->playerHealth, system->playerMaxHealth);
                break;
            }
                
            case UI_COMPASS:
                // Animate compass rotation (just for visual effect)
                if (system->compassSpin > 6.28f) system->compassSpin -= 6.28f;
                break;
                
            case UI_TIME_DISPLAY: {
                // Format time display
                int hours = (int)system->timeOfDay;
                int minutes = (int)((system->timeOfDay - hours) * 60.0f);
                snprintf(element->text, 64, "%02d:%02d %s", hours, minutes, 
                        system->isNight ? "PM" : "AM");
                
                // Change color for day/night
                if (system->isNight) {
                    glm_vec4_copy((vec4){0.6f, 0.6f, 1.0f, 0.8f}, element->color); // Blue tint
                } else {
                    glm_vec4_copy((vec4){1.0f, 0.9f, 0.6f, 0.8f}, element->color); // Warm tint
                }
                break;
            }
                
            case UI_POWER_UP_INDICATOR:
                snprintf(element->text, 64, "Power-ups: %d/%d", 
                        system->powerUpsCollected, system->activePowerUps);
                
                // Glow effect when power-ups are available
                if (system->activePowerUps > 0) {
                    float glow = 0.7f + 0.3f * sinf(element->animationTimer * 3.0f);
                    element->color[3] = glow;
                } else {
                    element->color[3] = 0.5f;
                }
                break;
                
            case UI_STATS_PANEL:
                snprintf(element->text, 64, "FPS: %d\nParticles: %d\nAudio: %d", 
                        system->currentFPS, system->particleCount, system->audioSources);
                break;
                
            case UI_MINIMAP:
                // Minimap would be updated here
                break;
        }
    }
}

void updateUIPlayerStats(struct GameUISystem* system, float health, float maxHealth, 
                        vec3 playerDir, int powerUps, int activePowerUps) {
    system->playerHealth = health;
    system->playerMaxHealth = maxHealth;
    glm_vec3_copy(playerDir, system->playerDirection);
    system->powerUpsCollected = powerUps;
    system->activePowerUps = activePowerUps;
}

void updateUIWorldStats(struct GameUISystem* system, float timeOfDay, bool isNight, 
                       int fps, int particles, int audio) {
    system->timeOfDay = timeOfDay;
    system->isNight = isNight;
    system->currentFPS = fps;
    system->particleCount = particles;
    system->audioSources = audio;
}

void renderGameUI(struct GameUISystem* system, int screenWidth, int screenHeight) {
    // This function would integrate with your OpenGL rendering system
    // For now, it's a placeholder that could render UI elements
    // using either immediate mode GUI or prepared UI textures/sprites
    
    (void)system; (void)screenWidth; (void)screenHeight;
    
    // In a real implementation, this would:
    // 1. Set up 2D rendering mode
    // 2. Render each visible UI element at its normalized position
    // 3. Apply animations, colors, and transparency
    // 4. Render text using a font system
    // 5. Return to 3D rendering mode
}

void toggleUIElement(struct GameUISystem* system, enum UIElementType type, bool visible) {
    for (int i = 0; i < system->elementCount; i++) {
        if (system->elements[i].type == type) {
            system->elements[i].visible = visible;
            
            const char* typeName = "Unknown";
            switch (type) {
                case UI_HEALTH_BAR: typeName = "Health Bar"; break;
                case UI_COMPASS: typeName = "Compass"; break;
                case UI_MINIMAP: typeName = "Minimap"; break;
                case UI_POWER_UP_INDICATOR: typeName = "Power-up Indicator"; break;
                case UI_TIME_DISPLAY: typeName = "Time Display"; break;
                case UI_STATS_PANEL: typeName = "Stats Panel"; break;
            }
            
            printf("[GameUI] %s %s\n", typeName, visible ? "mostrado" : "oculto");
            break;
        }
    }
}

void addFloatingText(struct GameUISystem* system, const char* text, vec2 screenPos, 
                    vec4 color, float duration) {
    // This would add temporary floating text elements
    // For power-up collection notifications, etc.
    
    printf("[GameUI] Texto flotante: '%s' en (%.2f, %.2f) por %.1fs\n", 
           text, screenPos[0], screenPos[1], duration);
    
    (void)system; (void)text; (void)screenPos; (void)color; (void)duration;
}
#ifndef GAME_UI_H
#define GAME_UI_H

#include <cglm/cglm.h>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

// UI element types
enum UIElementType {
    UI_HEALTH_BAR,
    UI_COMPASS,
    UI_MINIMAP,
    UI_POWER_UP_INDICATOR,
    UI_TIME_DISPLAY,
    UI_STATS_PANEL
};

// Individual UI element
struct UIElement {
    enum UIElementType type;
    vec2 position;          // Screen position (0-1 normalized)
    vec2 size;              // Size (0-1 normalized)
    vec4 color;             // RGBA color
    bool visible;           // Whether to render
    float animationTimer;   // For animated elements
    char text[64];          // Text content if applicable
};

// Game UI system
struct GameUISystem {
    struct UIElement elements[16];
    int elementCount;
    
    // Player stats for display
    float playerHealth;
    float playerMaxHealth;
    vec3 playerDirection;
    int powerUpsCollected;
    int activePowerUps;
    float timeOfDay;
    bool isNight;
    
    // UI state
    bool showStats;
    bool showMinimap;
    bool showCompass;
    float hudOpacity;
    
    // Animation timers
    float healthBarPulse;
    float compassSpin;
    float minimapUpdate;
    
    // Performance stats
    int currentFPS;
    int particleCount;
    int audioSources;
};

// Initialize UI system
void initGameUISystem(struct GameUISystem* system);

// Update UI system (call every frame)
void updateGameUISystem(struct GameUISystem* system, float deltaTime);

// Update player stats for UI display
void updateUIPlayerStats(struct GameUISystem* system, float health, float maxHealth, 
                        vec3 playerDir, int powerUps, int activePowerUps);

// Update world stats for UI display  
void updateUIWorldStats(struct GameUISystem* system, float timeOfDay, bool isNight, 
                       int fps, int particles, int audio);

// Render UI elements (this would integrate with your rendering system)
void renderGameUI(struct GameUISystem* system, int screenWidth, int screenHeight);

// Toggle UI elements
void toggleUIElement(struct GameUISystem* system, enum UIElementType type, bool visible);

// Add floating text (for power-up collection, etc.)
void addFloatingText(struct GameUISystem* system, const char* text, vec2 screenPos, 
                    vec4 color, float duration);

#ifdef __cplusplus
}
#endif

#endif
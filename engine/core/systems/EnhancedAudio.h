#ifndef ENHANCED_AUDIO_H
#define ENHANCED_AUDIO_H

#include <cglm/cglm.h>
#include <cstdio>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_AUDIO_SOURCES 32

// Audio source types
enum AudioType {
    AUDIO_FOOTSTEP,
    AUDIO_JUMP,
    AUDIO_LANDING,
    AUDIO_POWERUP_COLLECT,
    AUDIO_AMBIENT_NATURE,
    AUDIO_WIND,
    AUDIO_NIGHT_SOUNDS
};

// 3D positioned audio source
struct AudioSource {
    vec3 position;          // 3D world position
    enum AudioType type;    // What kind of sound
    float volume;           // Volume level
    float pitch;            // Pitch modifier
    float range;            // How far the sound travels
    bool playing;           // Currently playing
    bool looping;           // Should loop
    float duration;         // How long to play
    float timer;            // Current playback timer
};

// Enhanced audio system
struct EnhancedAudioSystem {
    struct AudioSource sources[MAX_AUDIO_SOURCES];
    int activeSources;
    
    // Environmental audio
    float ambientVolume;
    float windStrength;
    float nightAmbientLevel;
    
    // Player-based audio
    vec3 listenerPosition;
    vec3 listenerVelocity;
    
    // Audio settings
    float masterVolume;
    float effectsVolume;
    float ambientVolumeLevel;
    
    // Statistics
    int totalSoundsPlayed;
};

// Initialize enhanced audio system
void initEnhancedAudioSystem(struct EnhancedAudioSystem* system);

// Update audio system (call every frame)
void updateEnhancedAudioSystem(struct EnhancedAudioSystem* system, float deltaTime, 
                              vec3 playerPos, vec3 playerVel, bool isNight);

// Play a sound at a 3D position
void playSound3D(struct EnhancedAudioSystem* system, enum AudioType type, 
                 vec3 position, float volume, float pitch);

// Play a sound relative to player (2D)
void playSoundPlayer(struct EnhancedAudioSystem* system, enum AudioType type, 
                     float volume, float pitch);

// Update environmental audio based on conditions
void updateEnvironmentalAudio(struct EnhancedAudioSystem* system, bool isNight, float windStrength);

// Set master audio levels
void setAudioLevels(struct EnhancedAudioSystem* system, float master, float effects, float ambient);

#ifdef __cplusplus
}
#endif

#endif
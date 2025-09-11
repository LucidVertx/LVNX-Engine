#include "EnhancedAudio.h"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>

void initEnhancedAudioSystem(struct EnhancedAudioSystem* system) {
    // Initialize audio sources
    memset(system->sources, 0, sizeof(system->sources));
    system->activeSources = 0;
    
    // Environmental audio settings
    system->ambientVolume = 0.3f;
    system->windStrength = 0.2f;
    system->nightAmbientLevel = 0.4f;
    
    // Player audio
    glm_vec3_zero(system->listenerPosition);
    glm_vec3_zero(system->listenerVelocity);
    
    // Audio levels
    system->masterVolume = 0.8f;
    system->effectsVolume = 0.7f;
    system->ambientVolumeLevel = 0.5f;
    
    system->totalSoundsPlayed = 0;
    
    printf("[EnhancedAudio] Sistema de audio mejorado inicializado\n");
    printf("[EnhancedAudio] - Audio 3D posicional habilitado\n");
    printf("[EnhancedAudio] - Efectos ambientales dinámicos activos\n");
    printf("[EnhancedAudio] - %d fuentes de audio disponibles\n", MAX_AUDIO_SOURCES);
}

void updateEnhancedAudioSystem(struct EnhancedAudioSystem* system, float deltaTime, 
                              vec3 playerPos, vec3 playerVel, bool isNight) {
    // Update listener position
    glm_vec3_copy(playerPos, system->listenerPosition);
    glm_vec3_copy(playerVel, system->listenerVelocity);
    
    // Update active audio sources
    system->activeSources = 0;
    for (int i = 0; i < MAX_AUDIO_SOURCES; i++) {
        struct AudioSource* source = &system->sources[i];
        if (!source->playing) continue;
        
        // Update timer
        source->timer += deltaTime;
        
        // Calculate distance-based volume
        float distance = glm_vec3_distance(source->position, playerPos);
        float volumeMultiplier = fmaxf(0.0f, 1.0f - (distance / source->range));
        // Audio processing would use this volume
        (void)(source->volume * volumeMultiplier * system->effectsVolume * system->masterVolume);
        
        // Check if sound should stop
        if (!source->looping && source->timer >= source->duration) {
            source->playing = false;
            continue;
        }
        
        // Simulate 3D audio processing here
        // In a real implementation, this would interface with an audio library
        // For now, we just track that the sound is "playing"
        
        system->activeSources++;
    }
    
    // Update environmental audio
    updateEnvironmentalAudio(system, isNight, system->windStrength);
    
    // Dynamic wind strength based on movement
    float movementSpeed = glm_vec3_norm(playerVel);
    system->windStrength = 0.1f + movementSpeed * 0.1f;
}

void playSound3D(struct EnhancedAudioSystem* system, enum AudioType type, 
                 vec3 position, float volume, float pitch) {
    // Find available audio source
    int index = -1;
    for (int i = 0; i < MAX_AUDIO_SOURCES; i++) {
        if (!system->sources[i].playing) {
            index = i;
            break;
        }
    }
    
    if (index == -1) return; // No available sources
    
    struct AudioSource* source = &system->sources[index];
    
    // Configure source
    glm_vec3_copy(position, source->position);
    source->type = type;
    source->volume = volume;
    source->pitch = pitch;
    source->timer = 0.0f;
    source->playing = true;
    source->looping = false;
    
    // Set properties based on type
    switch (type) {
        case AUDIO_FOOTSTEP:
            source->duration = 0.3f;
            source->range = 8.0f;
            break;
        case AUDIO_JUMP:
            source->duration = 0.5f;
            source->range = 12.0f;
            break;
        case AUDIO_LANDING:
            source->duration = 0.8f;
            source->range = 15.0f;
            break;
        case AUDIO_POWERUP_COLLECT:
            source->duration = 1.0f;
            source->range = 20.0f;
            source->pitch = 1.2f + (float)rand() / RAND_MAX * 0.3f; // Random pitch variation
            break;
        case AUDIO_AMBIENT_NATURE:
            source->duration = 5.0f;
            source->range = 25.0f;
            source->looping = true;
            break;
        case AUDIO_WIND:
            source->duration = 3.0f;
            source->range = 30.0f;
            source->looping = true;
            break;
        case AUDIO_NIGHT_SOUNDS:
            source->duration = 8.0f;
            source->range = 40.0f;
            source->looping = true;
            break;
    }
    
    system->totalSoundsPlayed++;
    
    // Debug output for interesting sounds
    if (type == AUDIO_POWERUP_COLLECT) {
        printf("[EnhancedAudio] ¡Power-up collect sound! Pitch: %.2f\n", source->pitch);
    }
}

void playSoundPlayer(struct EnhancedAudioSystem* system, enum AudioType type, 
                     float volume, float pitch) {
    // Play sound at player position
    playSound3D(system, type, system->listenerPosition, volume, pitch);
}

void updateEnvironmentalAudio(struct EnhancedAudioSystem* system, bool isNight, float windStrength) {
    static float ambientTimer = 0.0f;
    static float windTimer = 0.0f;
    static float nightTimer = 0.0f;
    
    ambientTimer += 0.016f; // Approximate frame time
    windTimer += 0.016f;
    nightTimer += 0.016f;
    
    // Ambient nature sounds (birds, rustling)
    if (ambientTimer > 8.0f && !isNight) {
        vec3 randomPos = {
            system->listenerPosition[0] + ((float)rand() / RAND_MAX - 0.5f) * 40.0f,
            system->listenerPosition[1],
            system->listenerPosition[2] + ((float)rand() / RAND_MAX - 0.5f) * 40.0f
        };
        playSound3D(system, AUDIO_AMBIENT_NATURE, randomPos, 0.2f, 1.0f);
        ambientTimer = 0.0f;
    }
    
    // Wind sounds
    if (windTimer > 12.0f) {
        vec3 windPos = {
            system->listenerPosition[0] + ((float)rand() / RAND_MAX - 0.5f) * 30.0f,
            system->listenerPosition[1] + 5.0f,
            system->listenerPosition[2] + ((float)rand() / RAND_MAX - 0.5f) * 30.0f
        };
        playSound3D(system, AUDIO_WIND, windPos, windStrength, 0.8f + windStrength * 0.4f);
        windTimer = 0.0f;
    }
    
    // Night sounds (owls, crickets, etc.)
    if (isNight && nightTimer > 15.0f) {
        vec3 nightPos = {
            system->listenerPosition[0] + ((float)rand() / RAND_MAX - 0.5f) * 50.0f,
            system->listenerPosition[1],
            system->listenerPosition[2] + ((float)rand() / RAND_MAX - 0.5f) * 50.0f
        };
        playSound3D(system, AUDIO_NIGHT_SOUNDS, nightPos, system->nightAmbientLevel, 
                   0.7f + (float)rand() / RAND_MAX * 0.6f);
        nightTimer = 0.0f;
        
        static bool firstNightSound = true;
        if (firstNightSound) {
            printf("[EnhancedAudio] Sonidos nocturnos activados - ambiente nocturno\n");
            firstNightSound = false;
        }
    }
    
    // Reset night sound flag during day
    if (!isNight) {
        static bool firstDaySound = true;
        if (firstDaySound) {
            printf("[EnhancedAudio] Sonidos diurnos activados - ambiente de día\n");
            firstDaySound = false;
        }
    }
}

void setAudioLevels(struct EnhancedAudioSystem* system, float master, float effects, float ambient) {
    system->masterVolume = fmaxf(0.0f, fminf(1.0f, master));
    system->effectsVolume = fmaxf(0.0f, fminf(1.0f, effects));
    system->ambientVolumeLevel = fmaxf(0.0f, fminf(1.0f, ambient));
    
    printf("[EnhancedAudio] Niveles de audio actualizados: Master=%.2f, Effects=%.2f, Ambient=%.2f\n",
           master, effects, ambient);
}
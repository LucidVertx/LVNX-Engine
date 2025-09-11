// engine/main.cpp
#include "core/GE.h"

#include <cstdio>
#include <cstdlib>

void clearScreen() {
    try {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    } catch (...) {
        for (int i = 0; i < 50; i++) {
            printf("\n");
        }
    }
    printf("Debugging SYS:\n\n");
    printf("Game                : LucasWorld\n");
    printf("Game Version        : 0.10.31 DEV\n");
    printf("----------------------------------\n");
}

int main() {
    // Initialize graphics engine
    init();
    clearScreen();
    
    // Debugs
    printf("GE Initialized...\n");
    printf("IM Initialized...\n");
    printf("[GE] Render Scene/Obj/Cube/Shaders\n");
    
    // Start game loop
    loop();
    
    return 0;
}

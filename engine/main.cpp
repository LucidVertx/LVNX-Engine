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
    printf("Game                : LVNX Engine\n");
    printf("Game Version        : 0.5.28 internDEV\n");
    printf("----------------------------------\n");
    printf("GE Initialized...\n");
    printf("IM Initialized...\n");
    
}

int main() {
    // Initialize graphics engine
    init();
    clearScreen();
    
    // Start game loop
    loop();
    
    return 0;
}

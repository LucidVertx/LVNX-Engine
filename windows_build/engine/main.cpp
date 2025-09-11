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
}

int main() {
    clearScreen();
    printf("\n\nLVNX Engine Starting...\n");
    
    // Initialize graphics engine
    init();
    
    // Start game loop
    loop();
    
    return 0;
}

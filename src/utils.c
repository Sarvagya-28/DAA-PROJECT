#include "utils.h"
#include <stdio.h>

Color GetColorForIndex(int index) {
    if (index == 0) return LIGHTGRAY; // uncolored

    // Pre-defined pleasing colors for low k
    static const Color palette[] = {
        (Color){ 230, 57, 70, 255 },   // Red
        (Color){ 69, 123, 157, 255 },  // Blue
        (Color){ 42, 157, 143, 255 },  // Green
        (Color){ 244, 162, 97, 255 },  // Orange
        (Color){ 155, 93, 229, 255 },  // Purple
        (Color){ 241, 91, 181, 255 },  // Pink
        (Color){ 254, 228, 64, 255 },  // Yellow
        (Color){ 0, 187, 249, 255 },   // Cyan
        (Color){ 0, 245, 212, 255 },   // Mint
        (Color){ 106, 76, 147, 255 }   // Dark Purple
    };

    int paletteSize = sizeof(palette) / sizeof(palette[0]);
    
    if (index <= paletteSize) {
        return palette[index - 1];
    }

    // Procedurally generate additional colors using HSV
    // Hue varies to keep colors distinct, Saturation and Value kept high
    float hue = (index * 137.508f); // Golden angle approximation
    while (hue >= 360.0f) hue -= 360.0f;
    
    return ColorFromHSV(hue, 0.7f, 0.9f);
}

const char* FormatTime(double timeMs) {
    static char buffer[32];
    if (timeMs < 1.0) {
        snprintf(buffer, sizeof(buffer), "%.2f us", timeMs * 1000.0);
    } else if (timeMs < 1000.0) {
        snprintf(buffer, sizeof(buffer), "%.2f ms", timeMs);
    } else {
        snprintf(buffer, sizeof(buffer), "%.2f s", timeMs / 1000.0);
    }
    return buffer;
}

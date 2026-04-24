#ifndef UTILS_H
#define UTILS_H

#include <raylib.h>

// Generate a visually distinct color based on index
Color GetColorForIndex(int index);

// Formats time in ms to a string
const char* FormatTime(double timeMs);

#endif // UTILS_H

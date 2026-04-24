#ifndef UI_H
#define UI_H

#include <raylib.h>
#include <stdbool.h>

// Draw a simple button, returns true if clicked
bool GuiButton(Rectangle bounds, const char* text);

// Draw a slider, updates value and returns true if changed
bool GuiSlider(Rectangle bounds, float* value, float min, float max, const char* label);

// Draw a checkbox, updates checked state and returns true if toggled
bool GuiCheckbox(Rectangle bounds, bool* checked, const char* label);

// Theme colors
#define UI_BG_COLOR (Color){ 30, 30, 35, 255 }
#define UI_PANEL_COLOR (Color){ 45, 45, 50, 255 }
#define UI_HOVER_COLOR (Color){ 70, 70, 80, 255 }
#define UI_PRESS_COLOR (Color){ 100, 100, 110, 255 }
#define UI_TEXT_COLOR (Color){ 240, 240, 245, 255 }
#define UI_ACCENT_COLOR (Color){ 42, 157, 143, 255 } // A nice green

#endif // UI_H

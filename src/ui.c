#include "ui.h"
#include <stdio.h>

bool GuiButton(Rectangle bounds, const char* text) {
    bool clicked = false;
    Vector2 mousePoint = GetMousePosition();
    bool isHover = CheckCollisionPointRec(mousePoint, bounds);
    bool isPressed = isHover && IsMouseButtonDown(MOUSE_LEFT_BUTTON);
    bool isReleased = isHover && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);

    Color bgColor = UI_PANEL_COLOR;
    if (isPressed) {
        bgColor = UI_PRESS_COLOR;
    } else if (isHover) {
        bgColor = UI_HOVER_COLOR;
    }

    if (isReleased) {
        clicked = true;
    }

    DrawRectangleRounded(bounds, 0.2f, 8, bgColor);
    DrawRectangleRoundedLinesEx(bounds, 0.2f, 8, 1, UI_HOVER_COLOR);

    int textWidth = MeasureText(text, 16);
    DrawText(text, bounds.x + bounds.width/2 - textWidth/2, bounds.y + bounds.height/2 - 8, 16, UI_TEXT_COLOR);

    return clicked;
}

bool GuiSlider(Rectangle bounds, float* value, float min, float max, const char* label) {
    bool changed = false;
    Vector2 mousePoint = GetMousePosition();
    bool isHover = CheckCollisionPointRec(mousePoint, bounds);
    
    if (isHover && IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
        float percent = (mousePoint.x - bounds.x) / bounds.width;
        if (percent < 0.0f) percent = 0.0f;
        if (percent > 1.0f) percent = 1.0f;
        
        float newValue = min + percent * (max - min);
        if (*value != newValue) {
            *value = newValue;
            changed = true;
        }
    }

    // Draw track
    DrawRectangleRounded(bounds, 0.5f, 8, UI_PANEL_COLOR);
    
    // Draw fill
    float percent = (*value - min) / (max - min);
    Rectangle fillRect = { bounds.x, bounds.y, bounds.width * percent, bounds.height };
    DrawRectangleRounded(fillRect, 0.5f, 8, UI_ACCENT_COLOR);

    // Draw label
    DrawText(label, bounds.x, bounds.y - 18, 14, UI_TEXT_COLOR);
    
    // Draw current value
    char valText[32];
    snprintf(valText, sizeof(valText), "%.0f", *value);
    DrawText(valText, bounds.x + bounds.width + 10, bounds.y + bounds.height/2 - 7, 14, UI_TEXT_COLOR);

    return changed;
}

bool GuiCheckbox(Rectangle bounds, bool* checked, const char* label) {
    bool toggled = false;
    Vector2 mousePoint = GetMousePosition();
    
    Rectangle clickArea = { bounds.x, bounds.y, bounds.width + 10 + MeasureText(label, 16), bounds.height };
    bool isHover = CheckCollisionPointRec(mousePoint, clickArea);
    
    if (isHover && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        *checked = !(*checked);
        toggled = true;
    }

    DrawRectangleRounded(bounds, 0.2f, 8, UI_PANEL_COLOR);
    
    if (*checked) {
        Rectangle inner = { bounds.x + 4, bounds.y + 4, bounds.width - 8, bounds.height - 8 };
        DrawRectangleRounded(inner, 0.2f, 8, UI_ACCENT_COLOR);
    }
    
    if (isHover) {
        DrawRectangleRoundedLinesEx(bounds, 0.2f, 8, 1, UI_TEXT_COLOR);
    }

    DrawText(label, bounds.x + bounds.width + 10, bounds.y + bounds.height/2 - 8, 16, UI_TEXT_COLOR);

    return toggled;
}

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>

#define WIN_W 360
#define WIN_H 540

typedef struct {
    Rectangle rect;
    const char *label;
    Color baseColor;
    Color hoverColor;
} Button;

// Calculator state
char display[32] = "0";
char expression[64] = "";
double firstNum = 0.0;
char currentOp = '\0';
bool resetDisplay = false;
bool hasError = false;

void ClearAll(void) {
    strcpy(display, "0");
    strcpy(expression, "");
    firstNum = 0.0;
    currentOp = '\0';
    resetDisplay = false;
    hasError = false;
}

void FormatNumber(double val, char *out, size_t size) {
    if (fabs(val) < 1e-12) val = 0.0;
    snprintf(out, size, "%.10g", val);
}

void CalculateResult(void) {
    if (currentOp == '\0' || hasError) return;

    double secondNum = strtod(display, NULL);
    double result = 0.0;

    snprintf(expression, sizeof(expression), "%.10g %c %.10g =", firstNum, currentOp, secondNum);

    switch (currentOp) {
        case '+': result = firstNum + secondNum; break;
        case '-': result = firstNum - secondNum; break;
        case '*': result = firstNum * secondNum; break;
        case '/':
            if (secondNum == 0.0) {
                strcpy(display, "Error");
                hasError = true;
                currentOp = '\0';
                return;
            }
            result = firstNum / secondNum;
            break;
    }

    FormatNumber(result, display, sizeof(display));
    firstNum = result;
    currentOp = '\0';
    resetDisplay = true;
}

void HandleInput(const char *key) {
    if (strcmp(key, "C") == 0) {
        ClearAll();
        return;
    }

    if (hasError) ClearAll();

    // Digits
    if (strlen(key) == 1 && key[0] >= '0' && key[0] <= '9') {
        if (resetDisplay || strcmp(display, "0") == 0) {
            strcpy(display, key);
            resetDisplay = false;
        } else if (strlen(display) < 14) {
            strcat(display, key);
        }
        return;
    }

    // Decimal point
    if (strcmp(key, ".") == 0) {
        if (resetDisplay) {
            strcpy(display, "0.");
            resetDisplay = false;
        } else if (strchr(display, '.') == NULL && strlen(display) < 14) {
            strcat(display, ".");
        }
        return;
    }

    // Backspace
    if (strcmp(key, "<-") == 0) {
        size_t len = strlen(display);
        if (len > 1) {
            display[len - 1] = '\0';
        } else {
            strcpy(display, "0");
        }
        return;
    }

    // Toggle sign
    if (strcmp(key, "+/-") == 0) {
        double val = strtod(display, NULL);
        FormatNumber(-val, display, sizeof(display));
        return;
    }

    // Percentage
    if (strcmp(key, "%") == 0) {
        double val = strtod(display, NULL) / 100.0;
        FormatNumber(val, display, sizeof(display));
        return;
    }

    // Operators
    if (strcmp(key, "+") == 0 || strcmp(key, "-") == 0 ||
        strcmp(key, "*") == 0 || strcmp(key, "/") == 0) {
        if (currentOp != '\0' && !resetDisplay) {
            CalculateResult();
        }
        firstNum = strtod(display, NULL);
        currentOp = key[0];
        snprintf(expression, sizeof(expression), "%.10g %c", firstNum, currentOp);
        resetDisplay = true;
        return;
    }

    // Equals
    if (strcmp(key, "=") == 0) {
        CalculateResult();
    }
}

void CheckKeyboard(void) {
    for (int k = KEY_ZERO; k <= KEY_NINE; k++) {
        if (IsKeyPressed(k)) {
            char buf[2] = { (char)('0' + (k - KEY_ZERO)), '\0' };
            HandleInput(buf);
        }
    }
    if (IsKeyPressed(KEY_PERIOD))    HandleInput(".");
    if (IsKeyPressed(KEY_BACKSPACE)) HandleInput("<-");
    if (IsKeyPressed(KEY_ESCAPE))    HandleInput("C");
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_EQUAL)) HandleInput("=");
    if (IsKeyPressed(KEY_KP_ADD))      HandleInput("+");
    if (IsKeyPressed(KEY_KP_SUBTRACT) || IsKeyPressed(KEY_MINUS)) HandleInput("-");
    if (IsKeyPressed(KEY_KP_MULTIPLY)) HandleInput("*");
    if (IsKeyPressed(KEY_KP_DIVIDE) || IsKeyPressed(KEY_SLASH))   HandleInput("/");
}

int main(void) {
    InitWindow(WIN_W, WIN_H, "C-Calc | Interactive GUI Calculator");
    SetTargetFPS(60);

    // AMOLED Dark Theme Colors
    Color bgColor      = (Color){ 12, 12, 16, 255 };
    Color panelColor   = (Color){ 22, 22, 28, 255 };
    Color numBtn       = (Color){ 34, 36, 44, 255 };
    Color numHover     = (Color){ 52, 56, 68, 255 };
    Color opBtn        = (Color){ 235, 140, 30, 255 };
    Color opHover      = (Color){ 255, 165, 60, 255 };
    Color utilBtn      = (Color){ 60, 64, 76, 255 };
    Color utilHover    = (Color){ 82, 88, 104, 255 };
    Color eqBtn        = (Color){ 36, 160, 100, 255 };
    Color eqHover      = (Color){ 50, 190, 120, 255 };

    const char *labels[5][4] = {
        { "C",   "<-", "%", "/" },
        { "7",   "8",  "9", "*" },
        { "4",   "5",  "6", "-" },
        { "1",   "2",  "3", "+" },
        { "+/-", "0",  ".", "=" }
    };

    Button buttons[20];
    int padding = 12;
    int startY = 165;
    int btnW = (WIN_W - padding * 5) / 4;
    int btnH = 62;

    int idx = 0;
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 4; c++) {
            const char *lbl = labels[r][c];
            Color bCol = numBtn, hCol = numHover;

            if (strcmp(lbl, "=") == 0) {
                bCol = eqBtn; hCol = eqHover;
            } else if (c == 3) {
                bCol = opBtn; hCol = opHover;
            } else if (r == 0) {
                bCol = utilBtn; hCol = utilHover;
            }

            buttons[idx++] = (Button){
                .rect = {
                    (float)(padding + c * (btnW + padding)),
                    (float)(startY + r * (btnH + padding)),
                    (float)btnW,
                    (float)btnH
                },
                .label = lbl,
                .baseColor = bCol,
                .hoverColor = hCol
            };
        }
    }

    while (!WindowShouldClose()) {
        CheckKeyboard();
        Vector2 mouse = GetMousePosition();

        for (int i = 0; i < 20; i++) {
            if (CheckCollisionPointRec(mouse, buttons[i].rect) &&
                IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                HandleInput(buttons[i].label);
            }
        }

        BeginDrawing();
        ClearBackground(bgColor);

        // Display Panel
        Rectangle displayBox = { 12, 16, WIN_W - 24, 130 };
        DrawRectangleRounded(displayBox, 0.14f, 12, panelColor);

        // Expression (top-right)
        int exprW = MeasureText(expression, 20);
        DrawText(expression, WIN_W - 28 - exprW, 38, 20, (Color){ 150, 155, 170, 255 });

        // Main Display (bottom-right)
        int fontSize = (strlen(display) > 10) ? 30 : 44;
        int dispW = MeasureText(display, fontSize);
        DrawText(display, WIN_W - 28 - dispW, 84, fontSize, RAYWHITE);

        // Draw Buttons
        for (int i = 0; i < 20; i++) {
            bool hovered = CheckCollisionPointRec(mouse, buttons[i].rect);
            bool pressed = hovered && IsMouseButtonDown(MOUSE_LEFT_BUTTON);

            Color drawCol = hovered ? buttons[i].hoverColor : buttons[i].baseColor;
            Rectangle r = buttons[i].rect;
            if (pressed) {
                r.y += 2; // Subtle press animation
            }

            DrawRectangleRounded(r, 0.28f, 10, drawCol);

            int textW = MeasureText(buttons[i].label, 24);
            DrawText(
                buttons[i].label,
                (int)(r.x + (r.width - textW) / 2),
                (int)(r.y + (r.height - 24) / 2),
                24,
                RAYWHITE
            );
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
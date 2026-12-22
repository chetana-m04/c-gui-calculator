![Uploading Screenshot .png…]()
# C-Calc: Interactive GUI Calculator in C

A modern, dark-mode desktop calculator built from scratch in **C** using the **Raylib** graphics library.

## Features
- **Interactive GUI:** Custom-rendered rounded buttons with hover and click animations.
- **Dual Input:** Supports both mouse clicks and keyboard shortcuts (`0-9`, `+`, `-`, `*`, `/`, `Enter`, `Backspace`, `Esc`).
- **Live Expression Preview:** Shows the active operation above the main display.
- **Error Handling:** Safely catches division-by-zero and floating-point precision edge cases.

## Tech Stack
- **Language:** C (C99)
- **Graphics:** Raylib

## Build & Run
### Linux (Fedora)
\`\`\`bash
sudo dnf install raylib-devel
gcc main.c -o calculator -lraylib -lm -lpthread -ldl -lrt -lX11
./calculator
\`\`\`

### Windows (MinGW)
\`\`\`bash
gcc main.c -o calculator.exe -lraylib -lopengl32 -lgdi32 -lwinmm
./calculator.exe
\`\`\`
https://raysan5.itch.io/raylib/download/eyJpZCI6ODUzMzEsImV4cGlyZXMiOjE3OTc5NjM4MTN9.WIdwYOmKLFveiL9PYl7jas1fHqw%3D

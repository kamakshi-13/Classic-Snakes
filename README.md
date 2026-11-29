# Snake (C++ / SDL2)

Classic Snake on a green checkered board. Eat the apple, grow longer, avoid the walls and yourself.

## Controls
| Key | Action |
|---|---|
| Arrow keys | Move the snake |
| Space | Restart after game over |
| Esc | Quit |

## Structure
- `src/Snake.*` – snake body, direction and movement
- `src/Game.*` – window, input, game loop, rendering
- `src/main.cpp` – entry point

## Build (Windows)

### Option A: CMake + vcpkg
```
vcpkg install sdl2:x64-windows
cmake -B build -DCMAKE_TOOLCHAIN_FILE=<vcpkg-root>/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Release
```

### Option B: MinGW g++
Download the SDL2 MinGW development package, then:
```
g++ -std=c++17 src/*.cpp -o snake.exe -I<SDL2>/include/SDL2 -L<SDL2>/lib -lmingw32 -lSDL2main -lSDL2
```
Place `SDL2.dll` next to `snake.exe`.

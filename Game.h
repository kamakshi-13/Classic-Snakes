#pragma once
#include <SDL.h>
#include "Snake.h"

class Game {
public:
    Game();
    ~Game();
    void run();

private:
    static constexpr int COLS = 20, ROWS = 20, CELL = 30, TICK_MS = 120;

    void reset();
    void update();
    void render();
    void placeApple();
    void updateTitle();
    void fillCell(Point p, Uint8 r, Uint8 g, Uint8 b, int inset = 0);

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;
    Snake snake_;
    Point apple_{0, 0};
    int score_ = 0;
    bool over_ = false;
};

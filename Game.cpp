#include "Game.h"
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <string>

Game::Game() : snake_(COLS / 2, ROWS / 2) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) throw std::runtime_error(SDL_GetError());
    window_ = SDL_CreateWindow("Snake", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               COLS * CELL, ROWS * CELL, 0);
    renderer_ = window_ ? SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED) : nullptr;
    if (!renderer_) throw std::runtime_error(SDL_GetError());
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    reset();
}

Game::~Game() {
    if (renderer_) SDL_DestroyRenderer(renderer_);
    if (window_) SDL_DestroyWindow(window_);
    SDL_Quit();
}

void Game::reset() {
    snake_ = Snake(COLS / 2, ROWS / 2);
    score_ = 0;
    over_ = false;
    placeApple();
    updateTitle();
}

void Game::placeApple() {
    do {
        apple_ = {std::rand() % COLS, std::rand() % ROWS};
    } while (snake_.occupies(apple_));
}

void Game::updateTitle() {
    std::string t = "Snake - Score: " + std::to_string(score_);
    if (over_) t += " - Game Over (Space to restart)";
    SDL_SetWindowTitle(window_, t.c_str());
}

void Game::update() {
    Point h = snake_.nextHead();
    if (h.x < 0 || h.x >= COLS || h.y < 0 || h.y >= ROWS || snake_.occupies(h)) {
        over_ = true;
        updateTitle();
        return;
    }
    bool ate = (h == apple_);
    snake_.move(ate);
    if (ate) {
        score_++;
        placeApple();
        updateTitle();
    }
}

void Game::fillCell(Point p, Uint8 r, Uint8 g, Uint8 b, int inset) {
    SDL_Rect rect{p.x * CELL + inset, p.y * CELL + inset, CELL - 2 * inset, CELL - 2 * inset};
    SDL_SetRenderDrawColor(renderer_, r, g, b, 255);
    SDL_RenderFillRect(renderer_, &rect);
}

void Game::render() {
    for (int y = 0; y < ROWS; y++)
        for (int x = 0; x < COLS; x++)
            ((x + y) % 2 == 0) ? fillCell({x, y}, 170, 215, 81) : fillCell({x, y}, 162, 209, 73);

    fillCell(apple_, 220, 30, 30, 5);
    SDL_Rect stem{apple_.x * CELL + CELL / 2 - 1, apple_.y * CELL + 2, 3, 6};
    SDL_SetRenderDrawColor(renderer_, 100, 60, 20, 255);
    SDL_RenderFillRect(renderer_, &stem);

    for (const Point& p : snake_.body()) fillCell(p, 40, 100, 220, 2);
    fillCell(snake_.body().front(), 20, 60, 170, 1);

    SDL_RenderPresent(renderer_);
}

void Game::run() {
    bool running = true;
    Uint32 last = SDL_GetTicks();
    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
            else if (e.type == SDL_KEYDOWN) {
                switch (e.key.keysym.sym) {
                    case SDLK_UP:     snake_.setDirection(Dir::Up); break;
                    case SDLK_DOWN:   snake_.setDirection(Dir::Down); break;
                    case SDLK_LEFT:   snake_.setDirection(Dir::Left); break;
                    case SDLK_RIGHT:  snake_.setDirection(Dir::Right); break;
                    case SDLK_SPACE:  if (over_) reset(); break;
                    case SDLK_ESCAPE: running = false; break;
                }
            }
        }
        Uint32 now = SDL_GetTicks();
        if (!over_ && now - last >= TICK_MS) {
            last = now;
            update();
        }
        render();
        SDL_Delay(5);
    }
}

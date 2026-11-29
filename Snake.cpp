#include "Snake.h"
#include <algorithm>

Snake::Snake(int startX, int startY) : dir_(Dir::Right), pending_(Dir::Right) {
    body_ = {{startX, startY}, {startX - 1, startY}, {startX - 2, startY}};
}

void Snake::setDirection(Dir d) {
    bool opposite = (d == Dir::Up && dir_ == Dir::Down) || (d == Dir::Down && dir_ == Dir::Up) ||
                    (d == Dir::Left && dir_ == Dir::Right) || (d == Dir::Right && dir_ == Dir::Left);
    if (!opposite) pending_ = d;
}

Point Snake::nextHead() const {
    Point h = body_.front();
    switch (pending_) {
        case Dir::Up:    h.y--; break;
        case Dir::Down:  h.y++; break;
        case Dir::Left:  h.x--; break;
        case Dir::Right: h.x++; break;
    }
    return h;
}

void Snake::move(bool grow) {
    body_.push_front(nextHead());
    dir_ = pending_;
    if (!grow) body_.pop_back();
}

bool Snake::occupies(Point p) const {
    return std::find(body_.begin(), body_.end(), p) != body_.end();
}

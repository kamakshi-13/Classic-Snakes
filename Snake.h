#pragma once
#include <deque>

struct Point {
    int x, y;
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

enum class Dir { Up, Down, Left, Right };

class Snake {
public:
    Snake(int startX, int startY);
    void setDirection(Dir d);
    Point nextHead() const;
    void move(bool grow);
    bool occupies(Point p) const;
    const std::deque<Point>& body() const { return body_; }

private:
    std::deque<Point> body_;
    Dir dir_, pending_;
};

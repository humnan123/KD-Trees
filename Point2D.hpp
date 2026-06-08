#pragma once

#include <iostream>

class Point2D {
    public:
    Point2D(double x, double y) : x_(x), y_(y) {}

    double x() const {
        return x_;
    }

    double y() const {
        return y_;
    }

    double distanceSquaredTo(const Point2D& that) const {
        double dx = this->x_ - that.x_;
        double dy = this->y_ - that.y_;
        return dx * dx + dy * dy;
    }

    bool operator==(const Point2D& other) const {
        return x_ == other.x_ && y_ == other.y_;
    }

    bool operator<(const Point2D& other) const {
        if (y_ < other.y_) return 1;
        if (y_ > other.y_) return 0;
        if (x_ < other.x_) return 1;
        if (x_ > other.x_) return 0;
        return 0;
    }

    bool operator!=(const Point2D& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const Point2D& point);

private:
    double x_, y_;
};

inline std::ostream& operator<<(std::ostream& os, const Point2D& point) {
    os << "(" << point.x_ << ", " << point.y_ << ")";
    return os;
}

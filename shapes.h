#pragma once

struct Point {
    double x;
    double y;
};

class Shape {
public:
    virtual ~Shape() = default;
    virtual void move(double dx, double dy) = 0;
};

class Line : public Shape {
private:
    Point startPoint;
    Point endPoint;

public:
    Line(Point start, Point end)
        : startPoint(start), endPoint(end) {}

    const Point& start() const {
        return startPoint;
    }

    const Point& end() const {
        return endPoint;
    }

    void move(double dx, double dy) override {
        startPoint.x += dx;
        startPoint.y += dy;
        endPoint.x += dx;
        endPoint.y += dy;
    }
};

class Circle : public Shape {
private:
    Point centerPoint;
    double circleRadius;

public:
    Circle(Point center, double radius)
        : centerPoint(center), circleRadius(radius) {}

    const Point& center() const {
        return centerPoint;
    }

    double radius() const {
        return circleRadius;
    }

    void move(double dx, double dy) override {
        centerPoint.x += dx;
        centerPoint.y += dy;
    }
};

class Rectangle : public Shape {
private:
    Point topLeftPoint;
    double rectangleWidth;
    double rectangleHeight;

public:
    Rectangle(Point topLeft, double width, double height)
        : topLeftPoint(topLeft),
          rectangleWidth(width),
          rectangleHeight(height) {}

    const Point& topLeft() const {
        return topLeftPoint;
    }

    double width() const {
        return rectangleWidth;
    }

    double height() const {
        return rectangleHeight;
    }

    void move(double dx, double dy) override {
        topLeftPoint.x += dx;
        topLeftPoint.y += dy;
    }
};
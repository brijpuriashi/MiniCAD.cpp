#include <iostream>
#include <cmath>
#include <memory>
#include <vector>

struct Point {
    double x;
    double y;
};
class Shape {
public:
    virtual ~Shape() = default;

    virtual void move(double dx, double dy) = 0;
    virtual void display() const = 0;
};

class Line : public Shape {
private:
    Point start;
    Point end;

public:
    Line(Point startPoint, Point endPoint)
        : start(startPoint), end(endPoint) {}

    double length() const {
        return std::hypot(end.x - start.x, end.y - start.y);
    }

    void move(double dx, double dy) override{
        start.x += dx;
        start.y += dy;
        end.x += dx;
        end.y += dy;
    }

    void display() const override{
        std::cout << "Start: (" << start.x << ", " << start.y << ")\n";
        std::cout << "End: (" << end.x << ", " << end.y << ")\n";
        std::cout << "Length: " << length() << '\n';
    }
};

class Circle : public Shape {
private:
    Point center;
    double radius;

public:
    Circle(Point centerPoint, double circleRadius)
        : center(centerPoint), radius(circleRadius) {}

    double area() const {
        return 3.141592653589793 * radius * radius;
    }

    double circumference() const {
        return 2 * 3.141592653589793 * radius;
    }

    void move(double dx, double dy) override{
        center.x += dx;
        center.y += dy;
    }

    void display() const override{
        std::cout << "Center: (" << center.x << ", " << center.y << ")\n";
        std::cout << "Radius: " << radius << '\n';
        std::cout << "Area: " << area() << '\n';
        std::cout << "Circumference: " << circumference() << '\n';
    }
};
class Rectangle : public Shape {
private:
    Point topLeft;
    double width;
    double height;

public:
    Rectangle(Point corner, double rectangleWidth, double rectangleHeight)
        : topLeft(corner),
          width(rectangleWidth),
          height(rectangleHeight) {}

    double area() const {
        return width * height;
    }

    void move(double dx, double dy) override {
        topLeft.x += dx;
        topLeft.y += dy;
    }

    void display() const override {
        std::cout << "Rectangle top-left: ("
                  << topLeft.x << ", " << topLeft.y << ")\n";
        std::cout << "Width: " << width << '\n';
        std::cout << "Height: " << height << '\n';
        std::cout << "Area: " << area() << '\n';
    }
};

int main() {
    std::vector<std::unique_ptr<Shape>> shapes;

shapes.push_back(std::make_unique<Line>(Point{0, 0}, Point{3, 4}));
shapes.push_back(std::make_unique<Circle>(Point{1, 2}, 3));
shapes.push_back(std::make_unique<Rectangle>(Point{5, 6}, 4, 3)
);

for (const auto& shape : shapes) {
    shape->display();
    std::cout << '\n';
}

for (auto& shape : shapes) {
    shape->move(2, 1);
}

std::cout << "After moving every shape:\n";

for (const auto& shape : shapes) {
    shape->display();
    std::cout << '\n';
}
}
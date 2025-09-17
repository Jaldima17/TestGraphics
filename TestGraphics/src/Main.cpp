#include <iostream>
#include <cmath>
#include <cassert>

const double MY_PI = 3.141592653;

struct Point {
    double X;
    double Y;
};

// поворот вектора относительно center на grad
Point ternVector(Point center, Point point, double grad, bool ternLeft) {
    double sinAlpha = std::sin(grad * MY_PI / 180);
    double cosAlpha = std::cos(grad * MY_PI / 180);

    double x = point.X - center.X;
    double y = point.Y - center.Y;

    Point result;

    if (ternLeft) {
        result.X = center.X + x * cosAlpha - y * sinAlpha;
        result.Y = center.Y + x * sinAlpha + y * cosAlpha;
    }
    else {
        result.X = center.X + x * cosAlpha + y * sinAlpha;
        result.Y = center.Y - x * sinAlpha + y * cosAlpha;
    }

    return result;
}

//рисует линию по точкам в системе координат
void drawLine(Point point1, Point point2) {    
}

// рисует точку в системе координат
void drawPoint(Point point1) {
}

class Figure {
public:
    Figure() {
    }

    Figure(Point center)
    : _center(center) {
    }

    virtual ~Figure(){}

    virtual void moveUp() = 0;      // подвинуть вверх
    virtual void moveDown() = 0;    // подвинуть вниз
    virtual void moveLeft() = 0;    // подвинуть влево
    virtual void moveRight() = 0;   // подвинуть вправо

    virtual void turnRight(double grad) = 0;   // поворот вправо относительно центра масс на grad градусов
    virtual void turnLeft(double grad) = 0;    // поворот влево относительно центра масс на grad градусов

    Point getCenter() const {
        return _center;
    }

protected:
    Point _center;
};

class Rectangle : public Figure {
public:
    Rectangle(Point point1, Point point2, Point point3)
    : _point1(point1)
    , _point2(point2)
    , _point3(point3)
    {
        calculateCenter();
        draw();
    }

    virtual void moveUp() override {
        _point1.Y--;
        _point1.Y--;
        _point1.Y--;

        calculateCenter();
        draw();
    }

    virtual void moveDown() override {
        _point1.Y++;
        _point1.Y++;
        _point1.Y++;

        calculateCenter();
        draw();
    }

    virtual void moveLeft() override {
        _point1.X--;
        _point1.X--;
        _point1.X--;

        calculateCenter();
        draw();
    }

    virtual void moveRight() override {
        _point1.X++;
        _point1.X++;
        _point1.X++;

        calculateCenter();
        draw();
    }

    virtual void turnRight(double grad) override {
        _point1 = ternVector(_center, _point1, grad, false);
        _point2 = ternVector(_center, _point2, grad, false);
        _point3 = ternVector(_center, _point3, grad, false);

        draw();
    }

    virtual void turnLeft(double grad) override {
        _point1 = ternVector(_center, _point1, grad, true);
        _point2 = ternVector(_center, _point2, grad, true);
        _point3 = ternVector(_center, _point3, grad, true);

        draw();
    }

    void getCoordinates(Point& point1, Point& point2, Point& point3) const {
        point1 = _point1;
        point2 = _point2;
        point3 = _point3;
    }

private:
    void calculateCenter() {
        _center.X = (_point1.X + _point2.X + _point3.X) / 3;
        _center.Y = (_point1.Y + _point2.Y + _point3.Y) / 3;
    }

    void draw() const {
        drawLine(_point1, _point2);
        drawLine(_point3, _point2);
        drawLine(_point1, _point3);
    }

    Point _point1;
    Point _point2;
    Point _point3;
};

class Cirle : public Figure {
public:
    Cirle(Point center, double redius)
    : Figure(center)
    , _radius(redius)
    {
        draw();
    }

    virtual void moveUp() override {
        _center.Y++;
        draw();
    }

    virtual void moveDown() override {
        _center.Y--;
        draw();
    }

    virtual void moveLeft() override
    {
        _center.X--;
        draw();
    }

    virtual void moveRight() override
    {
        _center.X++;
        draw();
    }

    virtual void turnRight(double grad) override {}
    virtual void turnLeft(double grad) override {}

private:
    double _radius;

    void draw() const {
        for (double i =  -_radius; i < _radius; i += 0.005) {
            Point point1;
            point1.X = i + _center.X;
            point1.Y = _center.Y + std::sqrt(_radius * _radius - i * i);

            drawPoint(point1);

            point1.Y = _center.Y - std::sqrt(_radius * _radius - i * i);

            drawPoint(point1);
        }
    }
};

int main() {
    Rectangle rectangle(Point{ 120, 120 }, Point{ 200, 200 }, Point{ 120, 200 });

    Point point1;
    Point point2;
    Point point3;

    rectangle.getCoordinates(point1, point2, point3);

    assert(abs(point1.X - 120.0) < 0.00001);
    assert(abs(point1.Y - 120.0) < 0.00001);
    assert(abs(point2.X - 200.0) < 0.00001);
    assert(abs(point2.Y - 200.0) < 0.00001);
    assert(abs(point3.X - 120.0) < 0.00001);
    assert(abs(point3.Y - 200.0) < 0.00001);

    rectangle.turnLeft(180);    //поворот на 180
    rectangle.getCoordinates(point1, point2, point3);

    assert(abs(point1.X - 120.0) > 0.00001);
    assert(abs(point1.Y - 120.0) > 0.00001);
    assert(abs(point2.X - 200.0) > 0.00001);
    assert(abs(point2.Y - 200.0) > 0.00001);
    assert(abs(point3.X - 120.0) > 0.00001);
    assert(abs(point3.Y - 200.0) > 0.00001);

    rectangle.turnLeft(180);    //поворот на 180
    rectangle.getCoordinates(point1, point2, point3);

    assert(abs(point1.X - 120.0) < 0.00001);
    assert(abs(point1.Y - 120.0) < 0.00001);
    assert(abs(point2.X - 200.0) < 0.00001);
    assert(abs(point2.Y - 200.0) < 0.00001);
    assert(abs(point3.X - 120.0) < 0.00001);
    assert(abs(point3.Y - 200.0) < 0.00001);


    Cirle circle(Point{ 300, 300 }, 50);
    circle.moveDown();

    Point center = circle.getCenter();
    assert(abs(center.X - 300.0) < 0.00001);
    assert(abs(center.Y - 299.0) < 0.00001);
    
    std::cout << "OK";
}
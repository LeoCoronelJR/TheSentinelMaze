#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <iostream>

class Point {
private:
    int x;
    int y;

public:
    // Funciona como constructor por defecto Point() y con parametros Point(x, y)
    Point(int xVal = 0, int yVal = 0) : x(xVal), y(yVal) {}

    // Accessors (const)
    int getx() const { return x; }
    int gety() const { return y; }

    // Mutators
    void setx(int xVal) { x = xVal; }
    void sety(int yVal) { y = yVal; }

    // Sobrecarga de operadores para comparar coordenadas facilmente
    bool operator==(const Point& other) const {
        return (x == other.x && y == other.y);
    }

    bool operator!=(const Point& other) const {
        return !(*this == other);
    }

    // Permite hacer: std::cout << posicion;
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }
};

class Rectangle {
private:
    Point p1; // Esquina minima (ej. 0, 0)
    Point p2; // Esquina maxima (ej. 5, 5)

public:
    Rectangle(const Point& corner1 = Point(0, 0), const Point& corner2 = Point(5, 5))
        : p1(corner1), p2(corner2) {}

    Point getP1() const { return p1; }
    Point getP2() const { return p2; }

    int area() const {
        int base = p2.getx() - p1.getx();
        int altura = p2.gety() - p1.gety();
        return base * altura;
    }

    bool contains(const Point& p) const {
        return (p.getx() >= p1.getx() && p.getx() <= p2.getx() &&
                p.gety() >= p1.gety() && p.gety() <= p2.gety());
    }

    bool notContain(const Point& p) const {
        return !contains(p);
    }
};

#endif // GEOMETRY_H
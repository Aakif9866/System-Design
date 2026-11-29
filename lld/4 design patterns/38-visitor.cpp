#include <cmath>
#include <iostream>
#include <memory>
#include <vector>
using namespace std;

class Circle; class Rectangle; class Triangle;

class ShapeVisitor {
public:
    virtual void visit(Circle& c) = 0;
    virtual void visit(Rectangle& r) = 0;
    virtual void visit(Triangle& t) = 0;
    virtual ~ShapeVisitor() = default;
};

class Shape {
public:
    virtual void accept(ShapeVisitor& v) = 0;   // 1st dispatch
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    double r;
    explicit Circle(double radius) : r(radius) {}
    void accept(ShapeVisitor& v) override { v.visit(*this); }   // 2nd dispatch
};
class Rectangle : public Shape {
public:
    double w, h;
    Rectangle(double width, double height) : w(width), h(height) {}
    void accept(ShapeVisitor& v) override { v.visit(*this); }
};
class Triangle : public Shape {
public:
    double a, b, c;
    Triangle(double x, double y, double z) : a(x), b(y), c(z) {}
    void accept(ShapeVisitor& v) override { v.visit(*this); }
};

// New operations = new classes. Shapes never change.
class AreaVisitor : public ShapeVisitor {
public:
    double total = 0;
    void visit(Circle& c) override { total += M_PI * c.r * c.r; }
    void visit(Rectangle& r) override { total += r.w * r.h; }
    void visit(Triangle& t) override {
        double s = (t.a + t.b + t.c) / 2;
        total += sqrt(s * (s - t.a) * (s - t.b) * (s - t.c));   // Heron's formula
    }
};
class SvgExportVisitor : public ShapeVisitor {
public:
    void visit(Circle& c) override { cout << "  <circle r=\"" << c.r << "\"/>\n"; }
    void visit(Rectangle& r) override { cout << "  <rect width=\"" << r.w << "\" height=\"" << r.h << "\"/>\n"; }
    void visit(Triangle& t) override { cout << "  <polygon sides=\"" << t.a << "," << t.b << "," << t.c << "\"/>\n"; }
};

int main() {
    vector<unique_ptr<Shape>> shapes;
    shapes.push_back(make_unique<Circle>(1));
    shapes.push_back(make_unique<Rectangle>(3, 4));
    shapes.push_back(make_unique<Triangle>(3, 4, 5));

    AreaVisitor area;
    for (auto& s : shapes) s->accept(area);
    cout << "Total area: " << area.total << "\n";

    cout << "SVG export:\n";
    SvgExportVisitor svg;
    for (auto& s : shapes) s->accept(svg);
}

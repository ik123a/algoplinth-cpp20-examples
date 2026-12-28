// Companion to: https://algoplinth.pages.dev/visualizers/cpp-traps/
// Compile: g++ -std=c++20 -Wall -Wextra -Wpedantic object_slicing.cpp -o object_slicing

#include <iostream>
#include <memory>
#include <string_view>
#include <variant>
#include <vector>

struct Shape {
    virtual ~Shape() = default;
    virtual std::string_view name() const noexcept { return "Shape"; }
    virtual double area() const noexcept { return 0.0; }
};

struct Circle : Shape {
    double radius = 0.0;
    explicit Circle(double r) : radius(r) {}
    std::string_view name() const noexcept override { return "Circle"; }
    double area() const noexcept override { return 3.141592653589793 * radius * radius; }
};

struct Rectangle : Shape {
    double width = 0.0;
    double height = 0.0;
    Rectangle(double w, double h) : width(w), height(h) {}
    std::string_view name() const noexcept override { return "Rectangle"; }
    double area() const noexcept override { return width * height; }
};

// Trap: taking base class by value slices off derived data and vptr!
void describe_by_value(Shape s) {
    std::cout << "  by value: " << s.name() << ", area=" << s.area() << '\n';
}

// Fix 1: pass by const reference to preserve dynamic dispatch.
void describe_by_ref(const Shape& s) {
    std::cout << "  by ref:   " << s.name() << ", area=" << s.area() << '\n';
}

int main() {
    Circle circle(3.0);
    std::cout << "sizeof(Shape)=" << sizeof(Shape)
              << ", sizeof(Circle)=" << sizeof(Circle)
              << ", sizeof(Rectangle)=" << sizeof(Rectangle) << '\n';

    std::cout << "\n=== Trap: object slicing by value ===\n";
    describe_by_value(circle);

    std::cout << "\n=== Fix 1: pass by const reference ===\n";
    describe_by_ref(circle);

    std::cout << "\n=== Fix 2: std::vector<std::unique_ptr<Shape>> (open hierarchy) ===\n";
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(3.0));
    shapes.push_back(std::make_unique<Rectangle>(4.0, 5.0));
    for (const auto& s : shapes) {
        describe_by_ref(*s);
    }

    std::cout << "\n=== Fix 3: std::variant (closed set, value semantics, no heap) ===\n";
    using ClosedShape = std::variant<Circle, Rectangle>;
    const std::vector<ClosedShape> values{Circle(2.0), Rectangle(3.0, 6.0)};
    for (const ClosedShape& entry : values) {
        std::visit([](const auto& sh) {
            std::cout << "  variant:  " << sh.name() << ", area=" << sh.area() << '\n';
        }, entry);
    }
    return 0;
}

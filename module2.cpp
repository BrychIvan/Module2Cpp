#include <iostream>
#include <cmath>

class Curve2ndOrder {
protected:
    // Coefficients 
    double a11, a12, a22, b1, b2, c;

public:
    // Default constructor, set 0 to all coefficients
    Curve2ndOrder() {
        a11 = a12 = a22 = b1 = b2 = c = 0;
    }

    // Method which determine coefficients
    void setCoefficients(double A11, double A12, double A22,
                         double B1, double B2, double C) {
        a11 = A11;
        a12 = A12;
        a22 = A22;
        b1  = B1;
        b2  = B2;
        c   = C;
    }

    // Method for output coefficients. Use virtual to ensure polymorphism
    virtual void printCoefficients() const {
        std::cout << "Curve of 2nd order:\n";
        std::cout << "a11 = " << a11 << "\n";
        std::cout << "a12 = " << a12 << "\n";
        std::cout << "a22 = " << a22 << "\n";
        std::cout << "b1  = " << b1  << "\n";
        std::cout << "b2  = " << b2  << "\n";
        std::cout << "c   = " << c   << "\n";
    }

    // Solve equation at point (x, y)
    double valueAt(double x, double y) const {
        return a11*x*x + 2*a12*x*y + a22*y*y + b1*x + b2*y + c;
    };

    virtual bool containsPoint(double x, double y) const {
        return std::fabs(valueAt(x, y)) < 1e-9;
    }

    // Destructor
    virtual ~Curve2ndOrder() {}
};

class Ellipse : public Curve2ndOrder {
private:
    double a, b;

public:
    Ellipse() {
        a = b = 0;
    }

    // overloaded method
    void setCoefficients(double A, double B) {
        if (A <= 0 || B <= 0) {
            std::cout << "Error: a and b must be positive numbers!\n";
            a = b = 0;
            return;
        }

        a = A;
        b = B;

        Curve2ndOrder::setCoefficients(
            1/(a*a), 0,
            1/(b*b),
            0, 0, -1
        );
    }

    void printCoefficients() const override {
        std::cout << "Ellipse:\n";
        std::cout << "a = " << a << "\n";
        std::cout << "b = " << b << "\n";
        std::cout << "Equation: x^2/a^2 + y^2/b^2 = 1\n";
    }

    bool containsPoint(double x, double y) const override {
        if (a == 0 || b == 0) {
            return false;
        }
        return std::fabs((x*x)/(a*a) + (y*y)/(b*b) - 1) < 1e-9;
    }
};

int main() {

    Curve2ndOrder curve;

    double a11, a12, a22, b1, b2, c;
    std::cout << "Enter coefficients a11 a12 a22 b1 b2 c:\n";
    std::cin >> a11 >> a12 >> a22 >> b1 >> b2 >> c;

    curve.setCoefficients(a11, a12, a22, b1, b2, c);

    std::cout << "\n--- Curve coefficients ---\n";
    curve.printCoefficients();

    double x, y;
    std::cout << "\nEnter point (x y): ";
    std::cin >> x >> y;

    if (curve.containsPoint(x, y)) {
        std::cout << "Point belongs to the curve\n";
    } else {
        std::cout << "Point does NOT belong to the curve\n";
    }

    Ellipse e;
    double a, b_;
    std::cout << "\nEnter ellipse parameters a and b:\n";
    std::cin >> a >> b_;

    e.setCoefficients(a, b_);

    std::cout << "\n--- Ellipse info ---\n";
    e.printCoefficients();

    std::cout << "\nEnter point (x y) for ellipse: ";
    std::cin >> x >> y;

    if (e.containsPoint(x, y)) {
        std::cout << "Point belongs to the ellipse\n";
    } else {
        std::cout << "Point does NOT belong to the ellipse\n";
    }

    return 0;    
};
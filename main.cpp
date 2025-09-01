#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <stdexcept>

// Headers for the libraries CMake will download for us
#include "nlohmann/json.hpp"
#include "BigInt.hpp"

// Use nlohmann's json library for convenience
using json = nlohmann::json;

// GCD function for BigInt, needed for our Rational class
BigInt gcd(BigInt a, BigInt b) {
    while (b != 0) {
        a %= b;
        std::swap(a, b);
    }
    return a;
}

// A simple Rational class to handle fractions of BigInts
struct Rational {
    BigInt num, den;

    Rational(BigInt n = 0, BigInt d = 1) : num(n), den(d) {
        if (den == 0) throw std::runtime_error("Denominator cannot be zero.");
        
        BigInt common = gcd(this->num, this->den);
        this->num /= common;
        this->den /= common;

        if (this->den < 0) {
            this->num = -this->num;
            this->den = -this->den;
        }
    }

    Rational operator+(const Rational& other) const {
        return Rational(num * other.den + other.num * den, den * other.den);
    }

    Rational operator*(const Rational& other) const {
        return Rational(num * other.num, den * other.den);
    }
};

// A simple Point struct to hold coordinates
struct Point {
    BigInt x;
    BigInt y;
};

// Function to multiply two polynomials (represented as vectors of coefficients)
std::vector<Rational> multiplyPolynomials(const std::vector<Rational>& p1, const std::vector<Rational>& p2) {
    if (p1.empty() || p2.empty()) return {};
    std::vector<Rational> result(p1.size() + p2.size() - 1, Rational(0));
    for (size_t i = 0; i < p1.size(); ++i) {
        for (size_t j = 0; j < p2.size(); ++j) {
            result[i + j] = result[i + j] + p1[i] * p2[j];
        }
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: ./solver <path_to_json_file>" << std::endl;
        return 1;
    }

    // 1. Read and parse the JSON file
    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << argv[1] << std::endl;
        return 1;
    }
    json data = json::parse(file);
    
    int k = data["keys"]["k"];
    std::cout << "k = " << k << ", Polynomial Degree = " << (k - 1) << std::endl;

    // 2. Extract all points from the JSON
    std::vector<Point> allPoints;
    for (auto& el : data.items()) {
        if (el.key() == "keys") continue;
        
        BigInt x(el.key());
        int base = std::stoi(el.value()["base"].get<std::string>());
        std::string valueStr = el.value()["value"];
        BigInt y = BigInt::fromString(valueStr, base);
        
        allPoints.push_back({x, y});
    }

    // Sort points by x-coordinate to ensure we take the first k points
    std::sort(allPoints.begin(), allPoints.end(), [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    // Select the first k points for interpolation
    std::vector<Point> points(allPoints.begin(), allPoints.begin() + k);
    std::cout << "\nPoints used for interpolation:" << std::endl;
    for(const auto& p : points) {
        std::cout << "(" << p.x << ", " << p.y << ")" << std::endl;
    }
    
    // 3. Perform Lagrange Interpolation
    std::vector<Rational> totalPolynomial(k, Rational(0));

    for (int j = 0; j < k; ++j) {
        // Numerator polynomial: product of (x - x_i) for i != j
        std::vector<Rational> numeratorPoly = {Rational(1)};
        for (int i = 0; i < k; ++i) {
            if (i == j) continue;
            std::vector<Rational> factorPoly = {Rational(-points[i].x), Rational(1)};
            numeratorPoly = multiplyPolynomials(numeratorPoly, factorPoly);
        }

        // Denominator scalar: product of (x_j - x_i) for i != j
        BigInt denominator = 1;
        for (int i = 0; i < k; ++i) {
            if (i == j) continue;
            denominator *= (points[j].x - points[i].x);
        }

        // Calculate the scalar for this term: y_j / denominator
        Rational termScalar(points[j].y, denominator);

        // Add the scaled polynomial to the total
        for (int i = 0; i < k; ++i) {
            totalPolynomial[i] = totalPolynomial[i] + numeratorPoly[i] * termScalar;
        }
    }

    // 4. Print the final coefficients
    std::cout << "\nFinal Polynomial Coefficients (c0 to c_k-1):" << std::endl;
    for (int i = 0; i < k; ++i) {
        std::cout << "c_" << i << " = " << totalPolynomial[i].num << std::endl;
    }

    return 0;
}
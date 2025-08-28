#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cmath>
#include <algorithm>
#include "json.hpp" // nlohmann/json library

// Use the nlohmann namespace for JSON parsing
using json = nlohmann::json;

// Function to convert a value from a given base to decimal (base 10)
long long baseToDecimal(const std::string& value, int base) {
    long long result = 0;
    long long power = 1;

    for (int i = value.length() - 1; i >= 0; i--) {
        int digit;
        if (value[i] >= '0' && value[i] <= '9') {
            digit = value[i] - '0';
        } else if (value[i] >= 'a' && value[i] <= 'f') {
            digit = value[i] - 'a' + 10;
        } else { // Should not happen with valid input
            return -1;
        }

        if (digit >= base) { // Invalid digit for the given base
            return -1;
        }

        result += digit * power;
        power *= base;
    }
    return result;
}

int main() {
    // 1. Read the Test Case from the JSON file
    std::ifstream inputFile("input.json");
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input.json" << std::endl;
        return 1;
    }

    json data;
    inputFile >> data;

    // Get the minimum number of roots required
    int k = data["keys"]["k"];

    // Store the (x, y) points
    std::vector<std::pair<long long, long long>> points;

    // Iterate through the JSON to extract and decode the points
    for (auto& element : data.items()) {
        // Skip the "keys" object
        if (element.key() == "keys") {
            continue;
        }

        // We only need k points to solve for the polynomial
        if (points.size() >= k) {
            break;
        }

        long long x = std::stoll(element.key());
        int base = std::stoi(element.value()["base"].get<std::string>());
        std::string value_str = element.value()["value"];
        
        // 2. Decode the Y Values
        long long y = baseToDecimal(value_str, base);

        points.push_back({x, y});
    }

    // 3. Find the Secret (C) using Lagrange Interpolation
    // The constant 'c' is the value of the polynomial at x = 0, i.e., P(0).
    long double constant_c = 0.0;

    for (int j = 0; j < k; ++j) {
        // Calculate L_j(0)
        long double lj_at_0 = 1.0;
        for (int i = 0; i < k; ++i) {
            if (i != j) {
                // Formula: L_j(0) = product of (-x_i) / (x_j - x_i) for i != j
                lj_at_0 *= static_cast<long double>(-points[i].first) / (points[j].first - points[i].first);
            }
        }
        // Add y_j * L_j(0) to the sum
        constant_c += points[j].second * lj_at_0;
    }

    // Round the result to the nearest integer and print
    long long final_c = static_cast<long long>(std::round(constant_c));
    std::cout << "The constant 'C' is: " << final_c << std::endl;

    return 0;
}
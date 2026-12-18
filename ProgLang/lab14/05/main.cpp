#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <tuple>
#include <algorithm>

int main() {
    std::ifstream in("input.txt");
    std::ofstream out("output.txt");

    int n;
    in >> n;

    std::vector<std::tuple<std::string, int, int, int>> cars;
    for (int i = 0; i < n; i++) {
        std::string brand;
        int year, mileage, price;
        std::getline(in >> std::ws, brand);
        in >> year >> mileage >> price;
        cars.push_back({brand, year, mileage, price});
    }

    std::sort(cars.begin(), cars.end(), [](const auto& a, const auto& b) {
        return std::get<3>(a) < std::get<3>(b);
    });

    out << n << "\n";
    for (const auto& c : cars) {
        out << std::get<0>(c) << "\n"
            << std::get<1>(c) << " "
            << std::get<2>(c) << " "
            << std::get<3>(c) << "\n";
    }

    return 0;
}

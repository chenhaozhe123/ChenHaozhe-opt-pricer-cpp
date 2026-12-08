#include "pricing.hpp"
#include <iostream>
#include <string>
#include <iomanip>

int main(int argc, char* argv[]) {
    if (argc != 8) {
        std::cerr << "Usage: " << argv[0] << " <S> <K> <T> <r> <sigma> <call|put> <mode:price|iv>\n";
        return 1;
    }

    try {
        double S = std::stod(argv[1]);
        double K = std::stod(argv[2]);
        double T = std::stod(argv[3]);
        double r = std::stod(argv[4]);
        double val = std::stod(argv[5]);
        std::string type_str = argv[6];
        std::string mode = argv[7];

        optpricer::OptionType type = (type_str == "call") ? optpricer::OptionType::CALL : optpricer::OptionType::PUT;

        if (mode == "price") {
            double price = optpricer::black_scholes_price({S, K, T, r, val, type});
            std::cout << std::fixed << std::setprecision(6) << "{\"price\": " << price << "}\n";
        } else if (mode == "iv") {
            double iv = optpricer::implied_volatility(val, S, K, T, r, type);
            std::cout << std::fixed << std::setprecision(6) << "{\"implied_volatility\": " << iv << "}\n";
        } else {
            std::cerr << "Invalid mode. Use 'price' or 'iv'.\n";
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "{\"error\": \"" << e.what() << "\"}\n";
        return 1;
    }

    return 0;
}

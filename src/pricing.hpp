#pragma once

namespace optpricer {

enum class OptionType { CALL, PUT };

struct OptionInput {
    double S;      // Spot price
    double K;      // Strike price
    double T;      // Time to maturity in years
    double r;      // Risk-free rate
    double sigma;  // Volatility
    OptionType type;
};

// Black-Scholes pricing function
double black_scholes_price(const OptionInput& opt);

// Implied volatility solver using bisection
double implied_volatility(double market_price, double S, double K, double T, double r, OptionType type);

}

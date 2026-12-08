#include "pricing.hpp"
#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace optpricer {

static double norm_cdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double black_scholes_price(const OptionInput& opt) {
    if (opt.S <= 0 || opt.K <= 0 || opt.T <= 0 || opt.sigma <= 0) {
        throw std::invalid_argument("Invalid option parameters");
    }
    double sqrt_t = std::sqrt(opt.T);
    double d1 = (std::log(opt.S / opt.K) + (opt.r + 0.5 * opt.sigma * opt.sigma) * opt.T) / (opt.sigma * sqrt_t);
    double d2 = d1 - opt.sigma * sqrt_t;
    double discount = std::exp(-opt.r * opt.T);

    if (opt.type == OptionType::CALL) {
        return opt.S * norm_cdf(d1) - opt.K * discount * norm_cdf(d2);
    } else {
        return opt.K * discount * norm_cdf(-d2) - opt.S * norm_cdf(-d1);
    }
}

double implied_volatility(double market_price, double S, double K, double T, double r, OptionType type) {
    double lo = 1e-8, hi = 5.0;
    for (int i = 0; i < 100; ++i) {
        double mid = (lo + hi) / 2.0;
        double price = black_scholes_price({S, K, T, r, mid, type});
        if (std::abs(price - market_price) < 1e-8) {
            return mid;
        }
        if (price < market_price) lo = mid;
        else hi = mid;
    }
    return (lo + hi) / 2.0;
}

}

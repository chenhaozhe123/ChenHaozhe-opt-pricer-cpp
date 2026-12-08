#include "pricing.hpp"
#include <iostream>
#include <cmath>
#include <cassert>

int main() {
    // Test 1: Known Call Price
    optpricer::OptionInput call_opt{100.0, 100.0, 1.0, 0.05, 0.2, optpricer::OptionType::CALL};
    double expected_call = 10.450583572185565;
    double actual_call = optpricer::black_scholes_price(call_opt);
    assert(std::abs(actual_call - expected_call) < 1e-6);
    
    // Test 2: Implied Volatility Roundtrip
    double iv = optpricer::implied_volatility(expected_call, 100.0, 100.0, 1.0, 0.05, optpricer::OptionType::CALL);
    assert(std::abs(iv - 0.2) < 1e-4);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

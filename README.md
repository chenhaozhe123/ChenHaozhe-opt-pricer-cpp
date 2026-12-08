# Opt-Pricer (C++)

[![C++ CI](https://github.com/chenhaozhe123/opt-pricer-cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/chenhaozhe123/opt-pricer-cpp/actions/workflows/ci.yml)

A fast, zero-dependency C++ CLI tool for European option pricing (Black-Scholes) and implied volatility calculation.

## Build and Run

```bash
mkdir build && cd build
cmake ..
cmake --build .

# Calculate price
./optpricer 100 100 1 0.05 0.2 call price

# Calculate implied volatility
./optpricer 100 100 1 0.05 10.45 call iv

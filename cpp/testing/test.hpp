#pragma once

#include <cstdlib>
#include <iostream>
#include <string_view>

namespace coredump::testing {

inline void check(bool condition, std::string_view message = "check failed") {
    if (!condition) {
        std::cerr << "[FAIL] " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

template <typename F>
void runTest(std::string_view name, F test) {
    std::cout << "[RUN] " << name << std::endl;
    test();
    std::cout << "[PASS] " << name << '\n';
}

} // namespace coredump::testing

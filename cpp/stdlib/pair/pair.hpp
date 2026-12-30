#pragma once

namespace coredump {

template <typename First, typename Second>
struct Pair {
    First first{};
    Second second{};

    Pair() = default; 

    Pair(const First& f, const Second& s): first(f), second(s) {}
    
    Pair(const Pair&) = default;

    Pair(Pair&&) = default;

    Pair& operator=(const Pair&) = default;
    Pair& operator=(Pair&&) = default;
};

} 

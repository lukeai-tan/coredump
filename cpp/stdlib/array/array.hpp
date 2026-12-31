#pragma once

#include <stdexcept>

namespace coredump { 

template <typename T, size_t N>
struct Array{
    static_assert(N > 0, "Zero-sized arrays are not supported yet");

    using reference = T&;
    using const_reference = const T&;

    using pointer = T*;
    using const_pointer = const T*;

    using iterator = T*;
    using const_iterator = const T*;

    T elements[N];

    constexpr reference operator[](size_t index){
        return elements[index];
    }

    constexpr const_reference operator[](size_t index) const {
        return elements[index];
    }

    constexpr size_t size() const noexcept {
        return N;
    }

    constexpr size_t max_size() const noexcept {
        return N;
    }

    constexpr bool empty() const noexcept {
        return N == 0;
    }

    constexpr reference front(){
        return elements[0]; 
    }

    constexpr const_reference front() const {
        return elements[0]; 
    }

    constexpr reference back(){
        return elements[N - 1];
    }

    constexpr const_reference back() const {
        return elements[N - 1];
    }
    
    constexpr iterator data(){
        return elements;
    }

    constexpr const_iterator data() const {
        return elements;
    }

    constexpr reference at(size_t index){
        if(index >= N){
            throw std::out_of_range("Index out of bounds");
        }
        return elements[index];
    }

    constexpr const_reference at(size_t index) const {
        if(index >= N){
            throw std::out_of_range("Index out of bounds");
        }
        return elements[index];
    }

    constexpr iterator begin() noexcept {
        return elements;
    }

    constexpr iterator end() noexcept {
        return elements + N;
    }

    constexpr const_iterator begin() const noexcept {
        return elements;
    }

    constexpr const_iterator end() const noexcept {
        return elements + N;
    }
};

}

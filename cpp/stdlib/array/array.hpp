#pragma once

#include <stdexcept>

namespace coredump { 

template <typename T, size_t N>
struct Array{
    T elements[N == 0 ? 1 : N];

    constexpr T& operator[](size_t index){
        return elements[index];
    }

    constexpr const T& operator[](size_t index) const {
        return elements[index];
    }

    constexpr size_t size() const noexcept {
        return N;
    }

    constexpr bool empty() const noexcept {
        return N == 0;
    }

    constexpr T& front(){
        return elements[0]; 
    }

    constexpr const T& front() const {
        return elements[0]; 
    }

    constexpr T& back(){
        return elements[N - 1];
    }

    constexpr const T& back() const {
        return elements[N - 1];
    }
    
    constexpr T* data(){
        return elements;
    }

    constexpr const T* data() const {
        return elements;
    }

    constexpr T& at(size_t index){
        if(index >= N){
            throw std::out_of_range("Index out of bounds");
        }
        return elements[index];
    }

    constexpr const T& at(size_t index) const {
        if(index >= N){
            throw std::out_of_range("Index out of bounds");
        }
        return elements[index];
    }
};

}

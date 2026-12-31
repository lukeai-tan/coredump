
#include "array.hpp"

#include "../../testing/test.hpp"
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

using coredump::Array;
using coredump::testing::check;
using coredump::testing::runTest;

// Compile-time checks for return types
static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>()[0]), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>()[0]), const int&>);

static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().front()), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().front()), const int&>);

static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().back()), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().back()), const int&>);

static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().data()), int*>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().data()), const int*>);

static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().at(0)), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().at(0)), const int&>);

// Compile-time constexpr tests
constexpr Array<int, 3> constexprArr{{10, 20, 30}};

static_assert(constexprArr.size() == 3);
static_assert(!constexprArr.empty());
static_assert(constexprArr[1] == 20);
static_assert(constexprArr.front() == 10);
static_assert(constexprArr.back() == 30);
static_assert(*constexprArr.data() == 10);
static_assert(constexprArr.at(2) == 30);

void testSizeAndEmpty() {
    Array<int, 5> a{};
    const Array<int, 3> b{};

    check(a.size() == 5);
    check(!a.empty());
    check(b.size() == 3);
    check(!b.empty());

    Array<int, 0> empty{};
    check(empty.size() == 0);
    check(empty.empty());
}

void testIndexing() {
    Array<int, 3> a{{10, 20, 30}};

    check(a[0] == 10);
    check(a[1] == 20);
    check(a[2] == 30);

    a[1] = 99;
    check(a[1] == 99);

    const Array<int, 3>& ca = a;
    check(ca[1] == 99);
}

void testFrontAndBack() {
    Array<int, 3> a{{10, 20, 30}};

    check(a.front() == 10);
    check(a.back() == 30);

    a.front() = 100;
    a.back() = 300;

    check(a[0] == 100);
    check(a[2] == 300);

    const Array<int, 3>& ca = a;
    check(ca.front() == 100);
    check(ca.back() == 300);

    Array<int, 1> single{{42}};
    check(single.front() == 42);
    check(single.back() == 42);
}

void testData() {
    Array<int, 3> a{{10, 20, 30}};

    int* ptr = a.data();

    check(ptr == &a[0]);
    check(ptr[0] == 10);
    check(ptr[1] == 20);
    check(ptr[2] == 30);

    ptr[1] = 99;
    check(a[1] == 99);

    const Array<int, 3>& ca = a;
    const int* constPtr = ca.data();

    check(constPtr == &ca[0]);
    check(constPtr[1] == 99);
}

void testAt() {
    Array<int, 3> a{{10, 20, 30}};

    check(a.at(0) == 10);
    check(a.at(2) == 30);

    a.at(1) = 99;
    check(a[1] == 99);

    const Array<int, 3>& ca = a;
    check(ca.at(1) == 99);

    bool threw = false;

    try {
        a.at(3);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    check(threw);

    threw = false;

    try {
        ca.at(100);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    check(threw);
}

void testZeroSizeAt() {
    Array<int, 0> a{};

    bool threw = false;

    try {
        a.at(0);
    } catch (const std::out_of_range&) {
        threw = true;
    }

    check(threw);
}

void testDifferentTypes() {
    Array<double, 2> doubles{{1.5, 2.5}};
    check(doubles.front() == 1.5);
    check(doubles.back() == 2.5);

    Array<char, 3> chars{{'a', 'b', 'c'}};
    check(chars[1] == 'b');
}

int main() {
    runTest("size() and empty()", testSizeAndEmpty);
    runTest("operator[]", testIndexing);
    runTest("front() and back()", testFrontAndBack);
    runTest("data()", testData);
    runTest("at() bounds checking", testAt);
    runTest("at() on empty array", testZeroSizeAt);
    runTest("different element types", testDifferentTypes);

    std::cout << "\nAll runtime tests passed!\n";
    return 0;
}


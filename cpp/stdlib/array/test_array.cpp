#include "array.hpp"
#include "../../testing/test.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <numeric>
#include <stdexcept>
#include <type_traits>
#include <utility>

using coredump::Array;
using coredump::testing::check;
using coredump::testing::runTest;

// ============================================================
// COMPILE-TIME TYPE CHECKS
// ============================================================

// operator[]
static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>()[0]), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>()[0]), const int&>);

// front()
static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().front()), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().front()), const int&>);

// back()
static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().back()), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().back()), const int&>);

// data()
static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().data()), int*>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().data()), const int*>);

// at()
static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().at(0)), int&>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().at(0)), const int&>);

// begin() and end()
static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().begin()), int*>);

static_assert(std::is_same_v<
    decltype(std::declval<Array<int, 3>&>().end()), int*>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().begin()), const int*>);

static_assert(std::is_same_v<
    decltype(std::declval<const Array<int, 3>&>().end()), const int*>);

// Iterator properties
static_assert(std::is_same_v<
    typename std::iterator_traits<Array<int, 3>::iterator>::iterator_category,
    std::random_access_iterator_tag>);

static_assert(std::is_same_v<
    decltype(*std::declval<Array<int, 3>::const_iterator>()),
    const int&>);

// ============================================================
// COMPILE-TIME CONSTEXPR CHECKS
// ============================================================

constexpr Array<int, 3> constexprArr{{10, 20, 30}};

static_assert(constexprArr.size() == 3);
static_assert(constexprArr.max_size() == 3);
static_assert(!constexprArr.empty());

static_assert(constexprArr[0] == 10);
static_assert(constexprArr[1] == 20);
static_assert(constexprArr[2] == 30);

static_assert(constexprArr.front() == 10);
static_assert(constexprArr.back() == 30);
static_assert(*constexprArr.data() == 10);
static_assert(constexprArr.at(2) == 30);

static_assert(*constexprArr.begin() == 10);
static_assert(*(constexprArr.end() - 1) == 30);
static_assert(constexprArr.end() - constexprArr.begin() == 3);

// ============================================================
// CAPACITY TESTS
// ============================================================

void testSizeAndEmpty() {
    Array<int, 5> a{};
    const Array<int, 3> b{};

    check(a.size() == 5);
    check(a.max_size() == 5);
    check(!a.empty());

    check(b.size() == 3);
    check(b.max_size() == 3);
    check(!b.empty());

    check(a.size() == a.max_size());
    check(b.size() == b.max_size());
}

// ============================================================
// ELEMENT ACCESS TESTS
// ============================================================

void testIndexing() {
    Array<int, 3> a{{10, 20, 30}};

    check(a[0] == 10);
    check(a[1] == 20);
    check(a[2] == 30);

    a[1] = 99;
    check(a[1] == 99);

    const Array<int, 3>& ca = a;
    check(ca[0] == 10);
    check(ca[1] == 99);
    check(ca[2] == 30);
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

    single.front() = 99;
    check(single.back() == 99);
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
    check(a.at(1) == 20);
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

// ============================================================
// ITERATOR TESTS
// ============================================================

void testBeginEnd() {
    Array<int, 5> a{{10, 20, 30, 40, 50}};

    auto first = a.begin();
    auto last = a.end();

    check(first == a.data());
    check(last == a.data() + a.size());
    check(last - first == 5);

    check(*first == 10);
    check(*(last - 1) == 50);

    check(*(first + 2) == 30);
    check(first[3] == 40);

    auto it = first;

    ++it;
    check(*it == 20);

    it += 2;
    check(*it == 40);

    --it;
    check(*it == 30);

    *it = 99;
    check(a[2] == 99);
}

void testConstIterators() {
    const Array<int, 4> a{{10, 20, 30, 40}};

    auto first = a.begin();
    auto last = a.end();

    check(*first == 10);
    check(*(last - 1) == 40);

    check(last - first == 4);
    check(first + 4 == last);

    int sum = 0;

    for (auto it = a.begin(); it != a.end(); ++it) {
        sum += *it;
    }

    check(sum == 100);
}

void testIteratorTraversal() {
    Array<int, 5> a{{1, 2, 3, 4, 5}};

    int expected = 1;
    std::size_t count = 0;

    for (auto it = a.begin(); it != a.end(); ++it) {
        check(*it == expected);
        ++expected;
        ++count;
    }

    check(count == a.size());

    expected = 5;

    for (auto it = a.end(); it != a.begin();) {
        --it;
        check(*it == expected);
        --expected;
    }

    check(expected == 0);
}

void testRangeBasedFor() {
    Array<int, 5> a{{1, 2, 3, 4, 5}};

    int sum = 0;

    for (int value : a) {
        sum += value;
    }

    check(sum == 15);

    for (int& value : a) {
        value *= 2;
    }

    check(a[0] == 2);
    check(a[1] == 4);
    check(a[2] == 6);
    check(a[3] == 8);
    check(a[4] == 10);
}

void testConstRangeBasedFor() {
    const Array<int, 3> a{{10, 20, 30}};

    int sum = 0;

    for (const int& value : a) {
        sum += value;
    }

    check(sum == 60);
}

void testSingleElementIterators() {
    Array<int, 1> a{{42}};

    check(a.begin() == a.data());
    check(a.end() == a.begin() + 1);
    check(a.end() - a.begin() == 1);

    check(*a.begin() == 42);
    check(*(a.end() - 1) == 42);

    const Array<int, 1>& ca = a;

    check(*ca.begin() == 42);
    check(*(ca.end() - 1) == 42);
}

// ============================================================
// STL ALGORITHM COMPATIBILITY
// ============================================================

void testSTLAlgorithms() {
    Array<int, 5> a{{5, 3, 1, 4, 2}};

    std::sort(a.begin(), a.end());

    for (std::size_t i = 0; i < a.size(); ++i) {
        check(a[i] == static_cast<int>(i + 1));
    }

    auto it = std::find(a.begin(), a.end(), 3);

    check(it != a.end());
    check(*it == 3);
    check(it - a.begin() == 2);

    check(std::find(a.begin(), a.end(), 99) == a.end());

    int sum = std::accumulate(a.begin(), a.end(), 0);
    check(sum == 15);

    std::reverse(a.begin(), a.end());

    check(a[0] == 5);
    check(a[1] == 4);
    check(a[2] == 3);
    check(a[3] == 2);
    check(a[4] == 1);
}

// ============================================================
// DIFFERENT ELEMENT TYPES
// ============================================================

void testDifferentTypes() {
    Array<double, 2> doubles{{1.5, 2.5}};

    check(doubles.front() == 1.5);
    check(doubles.back() == 2.5);

    Array<char, 3> chars{{'a', 'b', 'c'}};

    check(chars[0] == 'a');
    check(chars[1] == 'b');
    check(chars[2] == 'c');
}


int main() {
    runTest("size(), max_size(), empty()", testSizeAndEmpty);
    runTest("operator[]", testIndexing);
    runTest("front() and back()", testFrontAndBack);
    runTest("data()", testData);
    runTest("at() bounds checking", testAt);

    runTest("begin() and end()", testBeginEnd);
    runTest("const iterators", testConstIterators);
    runTest("iterator traversal", testIteratorTraversal);
    runTest("range-based for", testRangeBasedFor);
    runTest("const range-based for", testConstRangeBasedFor);
    runTest("single-element iterators", testSingleElementIterators);

    runTest("STL algorithm compatibility", testSTLAlgorithms);
    runTest("different element types", testDifferentTypes);

    std::cout << "\nAll runtime tests passed!\n";
    return 0;
}


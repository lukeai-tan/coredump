#include "pair.hpp"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <type_traits>
#include <utility>

void check(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void test_default_construction() {
    coredump::Pair<int, double> numbers;
    check(numbers.first == 0 && numbers.second == 0.0,
          "default construction initializes numeric members");
    coredump::Pair<int*, std::string> mixed;
    check(mixed.first == nullptr && mixed.second.empty(),
          "default construction initializes pointers and strings");
}

void test_value_construction() {
    const std::string text = "hello";
    coredump::Pair<int, std::string> pair{42, text};
    check(pair.first == 42 && pair.second == "hello",
          "two-value constructor initializes both members");
    pair.second = "changed";
    check(text == "hello", "string argument is copied independently");
}

void test_copy_construction() {
    coredump::Pair<int, std::string> original{42, "hello"};
    auto copy = original;
    check(copy.first == 42 && copy.second == "hello",
          "copy constructor copies both members");
    copy.first = 7;
    copy.second = "changed";
    check(original.first == 42 && original.second == "hello",
          "changing copied values leaves original intact");
}

void test_copy_assignment() {
    const coredump::Pair<int, std::string> source{42, "hello"};
    coredump::Pair<int, std::string> target{1, "old"};
    auto& result = (target = source);
    check(&result == &target, "copy assignment returns destination reference");
    check(target.first == 42 && target.second == "hello",
          "copy assignment replaces both members");
    target.second = "changed";
    check(source.second == "hello", "assigned string is independent");
}

void test_pointer_copy() {
    int value = 10;
    coredump::Pair<int*, int> original{&value, 1};
    auto copy = original;
    check(copy.first == original.first, "raw pointer copy preserves address");
    *copy.first = 20;
    check(*original.first == 20, "raw pointer copies share the pointed-to object");
}

using OwningPair = coredump::Pair<std::unique_ptr<int>, std::unique_ptr<int>>;
static_assert(!std::is_copy_constructible_v<OwningPair>);
static_assert(!std::is_copy_assignable_v<OwningPair>);
static_assert(std::is_move_constructible_v<OwningPair>);
static_assert(std::is_move_assignable_v<OwningPair>);

void test_move_construction() {
    // Populate members directly: the two-value constructor currently copies.
    OwningPair source;
    source.first = std::make_unique<int>(10);
    source.second = std::make_unique<int>(20);
    const int* first = source.first.get();
    const int* second = source.second.get();
    OwningPair target{std::move(source)};
    check(target.first.get() == first && target.second.get() == second,
          "move constructor transfers both owned objects");
    check(*target.first == 10 && *target.second == 20,
          "move constructor preserves values");
    check(!source.first && !source.second, "moved unique_ptr members are empty");
}

void test_move_assignment() {
    OwningPair source;
    source.first = std::make_unique<int>(10);
    source.second = std::make_unique<int>(20);
    OwningPair target;
    target.first = std::make_unique<int>(99);
    target.second = std::make_unique<int>(88);
    const int* first = source.first.get();
    const int* second = source.second.get();
    auto& result = (target = std::move(source));
    check(&result == &target, "move assignment returns destination reference");
    check(target.first.get() == first && target.second.get() == second,
          "move assignment replaces both owned objects");
    check(!source.first && !source.second, "move assignment empties source owners");
}

int main() {
    test_default_construction();
    test_value_construction();
    test_copy_construction();
    test_copy_assignment();
    test_pointer_copy();
    test_move_construction();
    test_move_assignment();
    std::cout << "All Pair tests passed!\n";
}

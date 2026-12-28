# coredump

Experiments with C++ and Go: building libraries, implementing algorithms, and
learning how things work.

Code is grouped by language. Add directories as experiments need them.

- `cpp/include/mini/` — reusable C++ headers.
- `cpp/tests/` — checks for the C++ code.
- Future Go experiments belong under `go/`, with a module added when needed.

## C++

Requires CMake 3.20 or newer and a C++20 compiler.

```sh
cmake -S cpp -B build/cpp
cmake --build build/cpp
ctest --test-dir build/cpp --output-on-failure
```

`mini::Pair` is currently an unimplemented exercise. Its smoke test checks only
that the header compiles; add behavior tests as the implementation grows.

# coredump

A place for hands-on programming experiments, implementations, and learning notes.

## C++ from scratch

[`cpp-from-scratch/`](cpp-from-scratch/) explores how parts of the C++ standard
library work by building small versions of them. It starts with pairs and will
grow into containers, smart pointers, and algorithms.

This work now lives in coredump; the standalone cpp-from-scratch repository is
no longer the active home. Its original Git history is preserved here.

### Build and test

Requires CMake 3.20 or newer and a C++20 compiler.

```sh
cmake -S cpp-from-scratch -B build/cpp-from-scratch
cmake --build build/cpp-from-scratch
ctest --test-dir build/cpp-from-scratch --output-on-failure
```

The current Pair implementation is a learning skeleton. Its test checks that it
compiles; behavior tests will be added as it is implemented.

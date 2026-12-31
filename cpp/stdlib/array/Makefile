CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -Werror \
           -fsanitize=address,undefined \
           -fno-omit-frame-pointer -g

TARGET = test_array

.PHONY: all test clean

all: $(TARGET)

$(TARGET): test_array.cpp array.hpp
	$(CXX) $(CXXFLAGS) test_array.cpp -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

# Variables make it easy to change compilers or flags later
CXX = g++
CXXFLAGS = -std=c++23 -Isrc

# The final executable name
TARGET = shell

# List of all source files
SRCS = src/main.cpp src/builtins/builtins.cpp src/helpers/helpers.cpp src/executor/executor.cpp

# This rule runs when you just type 'make'
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

# A 'clean' rule to delete the executable and start fresh
clean:
	rm -f $(TARGET)
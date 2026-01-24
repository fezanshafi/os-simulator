# Makefile for Mini OS Simulator
# Requires C++20 for std::counting_semaphore

CXX = g++
CXXFLAGS = -std=c++20 -pthread -Wall -Wextra -I../include
LDFLAGS = -pthread

SRC_DIR = .
INC_DIR = ../include
BUILD_DIR = ../build
BIN_DIR = ..

# Source files
SOURCES = main.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = $(BIN_DIR)/os_simulator

# Default target
all: $(TARGET)

# Link
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Compile
%.o: %.cpp $(INC_DIR)/*.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Clean complete"

# Run
run: $(TARGET)
	$(TARGET)

# Debug build
debug: CXXFLAGS += -g -DDEBUG
debug: clean all

.PHONY: all clean run debug

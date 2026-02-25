

CXX := g++
INCLUDE_DIRS := $(shell find include -type d)
CXXFLAGS := $(foreach dir,$(INCLUDE_DIRS),-I$(dir)) -Wall -Wextra -std=c++17
SRC := $(shell find src -name '*.cpp')
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC))
TARGET := main

all: $(TARGET)

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)

.PHONY: all clean

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pthread -Iinclude
LDFLAGS  ?= -pthread

SRC := src/main.cpp
BIN := pelabuhan

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC) $(wildcard include/*.hpp)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BIN) $(LDFLAGS)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN)

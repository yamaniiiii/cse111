CXX := g++
CXXFLAGS := -std=c++17 -O2 -g -Wall -Wextra -Wpedantic
LDFLAGS := -pthread

all: treeMTTest

treeMT.o: treeMT.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

treeMTTest: treeMTTest.cpp treeMT.o
	$(CXX) $(CXXFLAGS) $< treeMT.o -o $@ $(LDFLAGS)

clean:
	rm -rf treeMTTest *.o

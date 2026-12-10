CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

map: main.cpp map.h noise.h terrain.h
	$(CXX) $(CXXFLAGS) main.cpp -o map

clean:
	rm -f map

.PHONY: clean

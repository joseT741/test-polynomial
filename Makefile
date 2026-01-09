CXXFLAGS = -std=c++17 -Ofast -Wall -Wextra -pedantic
CXX = g++ $(CXXFLAGS)

all: test-list

test-list: test-list.cpp list.hpp
	$(CXX) -I. -o test-list test-list.cpp

.PHONY:
clean:
	$(RM) test-list
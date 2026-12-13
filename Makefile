CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

lab6: lab6.cpp ; $(CXX) $(CXXFLAGS) -o lab6 lab6.cpp

clean: ; rm -f lab6

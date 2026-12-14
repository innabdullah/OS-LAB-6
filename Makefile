all: lab6

lab6: lab6.cpp
	g++ -std=c++11 -Wall lab6.cpp -o lab6

clean:
	rm -f lab6
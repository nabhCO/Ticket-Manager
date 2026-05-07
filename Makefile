CXX = g++
CXXFLAGS	= -std=c++17 -Wall -Werror -Wpedantic

all: test

clean:
	rm *.o test

test: Event.o User.o EventManager.o test.cpp
	$(CXX) $(CXXFLAGS) test.cpp Event.o User.o EventManager.o -o test

Event.o: Event.cpp
	$(CXX) $(CXXFLAGS) -c Event.cpp

User.o: User.cpp
	$(CXX) $(CXXFLAGS) -c User.cpp

EventManager.o: EventManager.cpp
	$(CXX) $(CXXFLAGS) -c EventManager.cpp


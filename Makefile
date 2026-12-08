CFLAGS=-std=c++17

all: stack-vm

stack-vm: stack.o main.o
		$(CXX) $(CFLAGS) stack.o main.o -o stack-vm

main.o: main.cpp
		$(CXX) $(CFLAGS) -c main.cpp
stack.o: stack.cpp stack.hpp
		$(CXX) $(CFLAGS) -c stack.cpp

clean:
	rm -rf *.o ./stack-vm
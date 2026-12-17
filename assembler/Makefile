CFLAGS=-std=c++17

all: assembler

assembler: assembler.o 
		$(CXX) $(CFLAGS) assembler.o -o assembler

assembler.o: assembler.cpp assembler.hpp
		$(CXX) $(CFLAGS) -c assembler.cpp

clean:
	rm -rf *.o ./assembler
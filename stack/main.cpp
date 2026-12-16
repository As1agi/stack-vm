#include "stack.hpp"

int main()
{
	STACKVM vm;
	// 0100 0000 .... 0001
	// typ = 1
	// data = 1
	std::vector<i32> prog{
		3,
		5,
		0x40000001, // add
		2,
		0x40000001, // add
		0x40000000, // halt
	};
	// 5
	// 3
	//
	// 2
	// 8
	//
	// 10
	vm.loadProgram(prog);
	vm.run();
	return 0;
}

// 01
#include "stack.hpp"
#include "main.hpp"
#include <fstream>

int main(int argc, char *argv[])
{

	if (argc < 2)
	{
		std::cout << "usage : " << argv[0] << " [binfile]" << std::endl;
		exit(0);
	}

	STACKVM vm;

	std::vector<i32> instructions = loadProgram(argv[1]);

	vm.loadProgram(instructions);
	vm.run();

	return 0;
}

std::vector<i32> loadProgram(std::string binFile)
{
	std::ifstream bin(binFile, std::ios::binary | std::ios::ate);
	if (!bin)
	{
		std::cerr << "Failed to open file.\n";
		return {};
	}

	auto byte_size = bin.tellg();

	if (byte_size < 0 ||
		byte_size % static_cast<std::streamsize>(sizeof(int32_t)) != 0)
	{
		std::cerr << "Invalid instruction file.\n";
		return {};
	}

	bin.seekg(0, std::ios::beg);

	std::vector<i32> instructions(
		static_cast<size_t>(byte_size / sizeof(int32_t)));

	bin.read(
		reinterpret_cast<char *>(instructions.data()),
		byte_size);

	if (!bin)
	{
		std::cerr << "Failed to read instruction file.\n";
		return {};
	}

	return instructions;
}
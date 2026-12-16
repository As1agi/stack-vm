#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

typedef int32_t i32;

int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		std::cout << "usage" << std::endl;
		std::cout << "assemble [file_name]" << std::endl;
		exit(0);
	}

	std::ifstream programme_file;
	programme_file.open(argv[1]);

	if (!programme_file.is_open())
	{
		std::cout << "Error opening programme file" << std::endl;
		exit(0);
	}

	std::stringstream ss;
	ss << programme_file.rdbuf();

	// std::string strings = ss.str();
	//  std::cout << strings << std::endl;

	i32 instructions = assemble(&ss);

	// lexer converts the instructions into raw hex

	// std::string line;
	// for (std::getline(strings, line))
	// {

	// }

	return 0;
}

i32 assemble(std::stringstream *progr)
{
	std::string line;
	// we loop line by line and inteprate each command then append it as an instruction
	while (std::getline(*progr, line))
	{
	}
}
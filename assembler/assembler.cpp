#include "assembler.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <string>
string outfilepath = "ass.bin";
int main(int argc, char *argv[])
{
	if (argc < 2)
	{
		std::cout << "usage" << std::endl;
		std::cout << "assemble [file_name] [outfile]" << std::endl;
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
	programme_file.close();

	// if (programme_file.is_open())
	// {
	// 	std::cout << "Error closing programme file" << std::endl;
	// 	exit(0);
	// }

	// std::string strings = ss.str();
	//  std::cout << strings << std::endl;
	instructions instructions = assemble(&ss);
	for (auto ins : instructions)
	{
		std::printf("0x%07x\n", ins);
	}

	// write to output file
	std::ofstream outfile;
	if (argv[2] != NULL)
	{
		outfile.open(argv[2]);
	}
	else
	{
		outfile.open(outfilepath);
	}

	if (!outfile.is_open())
	{
		std::cerr << "Error opening oufile" << std::endl;
	}

	return 0;
}

std::vector<i32> assemble(std::stringstream *progr)
{
	string line;
	instructions currentIns, progIns = {};
	// we loop line by line and inteprate each command then append it as an instruction
	while (std::getline(*progr, line))
	{
		// supper simple assembler , we parse line by line

		str_vec tokens = tokenize(line);
		// "PUSH" "20" "ADD"

		currentIns = parse(&tokens);
		// 20 , 0x40000001

		// append ins to the prog ins
		for (auto x : currentIns)
		{
			progIns.push_back(x);
		}
	}

	return progIns;
}
// type = 0xc0000000 //mask for the type
// data = 0x3fffffff //mask for the data

// #### Instruction types
// * 0 - Positive integer (0x0XXXXXXX)
// * 1 - Primitive instruction (0x4XXXXXXX)
// * 2-  negative integer (0x8XXXXXXX)
// * 3 - undefined (0x12XXXXXX)

// * ADD  (0x40000001) - Add the top-most items in the stack
// * HALT  (0x4000000) - Stop the VM from running

instructions parse(str_vec *tokens)
{
	instructions is = {};
	// takes the tokens and constructs a vector of instructions
	// sorry for the messy code lol
	for (auto token : *tokens)
	{
		// in the VM, intergers are automatically pushed to the stack so we can skip the PUSH keyword
		// for now its just for aesthetics
		if (token == "PUSH")
		{
			continue;
		}
		else if (isInteger(token))
		{
			is.push_back(int32_t(std::stoi(token)) & 0x3fffffff); // push the interger in 32bits I suppose
																  // max value for the data is 0x3fffffff
			continue;
		}
		else if (token == "ADD")
		{
			is.push_back(0x40000001);
			continue;
		}
		else if (token == "HALT")
		{
			is.push_back(0x40000000);
			continue;
		}
		else
		{
			std::cerr << "Uknown token : " << token << std::endl;
		}
	}

	return is;
}

bool isInteger(const std::string &val)
{
	if (val.empty())
		return false;

	size_t start = 0;
	if (val[0] == '-' || val[0] == '+')
	{
		if (val.size() == 1)
			return false;
		start = 1;
	}

	for (size_t i = start; i < val.size(); ++i)
	{
		// Cast to unsigned char to prevent undefined behavior with non-ASCII chars
		if (!std::isdigit(static_cast<unsigned char>(val[i])))
		{
			return false;
		}
	}

	return true;
}

str_vec tokenize(string line)
{
	char current;
	string token;
	str_vec tokens;
	for (auto current : line)
	{
		if (current == ' ' && !token.empty()) // white space is used as some delimiter to separate the values and instruction ids
		{
			tokens.push_back(token); // add the token to the tokens
			token.clear();
			continue;
		}
		token += current;
	}

	if (!token.empty())
	{
		tokens.push_back(token);
	}

	return tokens;
}
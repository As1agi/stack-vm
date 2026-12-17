#include "assembler.hpp"
#include <iostream>
#include <fstream>
#include <string>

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
	instructions instructions = assemble(&ss);

	// lexer converts the instructions into raw hex

	// std::string line;
	// for (std::getline(strings, line))
	// {

	// }

	return 0;
}

std::vector<i32> assemble(std::stringstream *progr)
{
	string line;
	instructions instructions = {};
	// we loop line by line and inteprate each command then append it as an instruction
	while (std::getline(*progr, line))
	{
		// supper simple assembler
		str_vec tokens = tokenize(line);
		for (auto token : tokens)
		{
			std::cout << token << std::endl;
		}
		//"PUSH" "20"
	}

	return instructions;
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
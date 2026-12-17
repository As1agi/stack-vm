#pragma once
#ifndef ASSEMBLER_H
#define ASSEMBLER_H
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

typedef int32_t i32;
typedef std::vector<std::string> str_vec;
typedef std::string string;
typedef std::vector<i32> instructions;

instructions parse(str_vec *tokens);
str_vec tokenize(string line);
std::vector<i32> assemble(std::stringstream *progr);
str_vec tokenize(string line);

bool isInteger(const std::string &val);
#endif
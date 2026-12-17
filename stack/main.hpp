#pragma once

#ifndef MAIN_H
#define MAIN_H
typedef int32_t i32;

#include <string>

// loads the programme from a compatible binary file
std::vector<i32> loadProgram(std::string path);

#endif
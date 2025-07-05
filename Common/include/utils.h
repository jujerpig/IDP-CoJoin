#pragma once
#include "Defines.h"
#include <vector>
#include <string>
#include<random>

namespace CoJoin{
    
void PrintHexBlock(const  block &val);

std::vector<std::string> split (std::string str, char delim);

void reverse_byte_stream(u8 * buf, int length);

int rand();
}

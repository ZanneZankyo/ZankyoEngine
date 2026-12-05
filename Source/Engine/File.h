#pragma once
#include <string>
#include <vector>

#include "EngineCore.h"

class File
{
public:
    static std::vector<int8> ReadFileToBuffer(const std::string& filePath);
};

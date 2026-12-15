#include <fstream>
#include <unordered_map>
#include "Config.h"

#include <iostream>
//#include "ErrorWarningAssert.hpp"

namespace
{
	std::unordered_map<std::string, std::string> sConfigs;
}

bool Config::LoadFile(const std::string& configFilePath)
{
	std::ifstream file(configFilePath);
	if (file.bad())
		return false;
	std::string line;
	while (std::getline(file, line))
	{
		

		//remove all whitespace
		for (size_t lineIndex = 0; lineIndex < line.size(); lineIndex++)
		{
			if (line[lineIndex] == ' ')
			{
				line.erase(line.begin() + lineIndex);
				lineIndex--;
			}
		}

		std::string key;
		std::string value;

		for (size_t lineIndex = 0; lineIndex < line.size(); lineIndex++)
		{
			if (line[lineIndex] == '=' && lineIndex < line.size() - 1)
			{
				key = line.substr(0, lineIndex);
				value = line.substr(lineIndex + 1, line.size() - lineIndex - 1);
				break;
			}
		}
		if (key.empty() || value.empty() || (key.size() > 0 && key[0] == '#'))
			continue;
		sConfigs[key] = value;
	}
	List();
	return true;
}

bool Config::SystemStartup(const std::string & configFilePath)
{
	return LoadFile(configFilePath);
}

void Config::SystemShutdown()
{
}

void Config::Set(const std::string & name, const std::string & value)
{
	sConfigs[name] = value;
}

void Config::Set(const std::string & name, int const value)
{
	sConfigs[name] = std::to_string(value);
}

void Config::Set(const std::string & name, float const value)
{
	sConfigs[name] = std::to_string(value);
}

void Config::Set(const std::string & name, bool const value)
{
	sConfigs[name] = std::to_string(value);
}

bool Config::IsSet(const std::string & id)
{
	return sConfigs.find(id) != sConfigs.end();
}

void Config::Unset(const std::string & id)
{
	auto found = sConfigs.find(id);
	if (found != sConfigs.end())
		sConfigs.erase(found);
}

bool Config::GetString(std::string & outValue, const std::string & id)
{
	auto found = sConfigs.find(id);
	if (found != sConfigs.end())
	{
		outValue = found->second;
		return true;
	}
	return false;
}

bool Config::GetBool(bool & outValue, const std::string & id)
{
	auto found = sConfigs.find(id);
	if (found != sConfigs.end())
	{
		outValue = !(found->second == "0" || found->second == "false");
		return true;
	}
	return false;
}

bool Config::GetInt(int & outValue, const std::string & id)
{
	auto found = sConfigs.find(id);
	if (found != sConfigs.end())
	{
		outValue = stoi(found->second);
		return true;
	}
	return false;
}

bool Config::GetFloat(float & outValue, const std::string & id)
{
	auto found = sConfigs.find(id);
	if (found != sConfigs.end())
	{
		outValue = stof(found->second);
		return true;
	}
	return false;
}

void Config::List()
{
	if(!sConfigs.empty())
	for (const auto& config : sConfigs)
	{
		std::cout << config.first << " = " << config.second << std::endl;
		//DebuggerPrintf("%s : %s\n", config.first.c_str(), config.second.c_str());
	}
}

// configer.h
#ifndef CONFIGER_H
#define CONFIGER_H

#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>
#include <filesystem>

using json = nlohmann::json;
namespace fs = std::filesystem;

void json_init(const std::string& json_path);

#endif // CONFIGER_H
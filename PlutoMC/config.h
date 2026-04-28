#pragma once

#include <string>
#include <filesystem>

namespace fs = std::filesystem;

struct Config {
    std::string username = "Player";
};

bool loadConfig(const fs::path& configPath, Config& cfg);
void saveConfig(const fs::path& configPath, const Config& cfg);
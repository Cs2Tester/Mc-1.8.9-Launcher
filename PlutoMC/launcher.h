#pragma once

#include <string>
#include <filesystem>

namespace fs = std::filesystem;

bool prepareAndLaunch(const fs::path& minecraftDir, const std::string& javaPath,
    const std::string& username);
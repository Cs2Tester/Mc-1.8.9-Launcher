#include "config.h"
#include <fstream>
#include <iostream>

bool loadConfig(const fs::path& configPath, Config& cfg) {
    if (!fs::exists(configPath)) return false;

    std::ifstream file(configPath);
    if (!file.is_open()) return false;

    std::string line;
    while (std::getline(file, line)) {
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);
        if (line.empty() || line[0] == '#') continue;

        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;

        std::string key = line.substr(0, eq);
        std::string value = line.substr(eq + 1);
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        if (key == "username") {
            cfg.username = value;
        }
    }
    file.close();
    return true;
}

void saveConfig(const fs::path& configPath, const Config& cfg) {
    std::ofstream file(configPath);
    if (!file.is_open()) return;

    file << "# Minecraft launcher configuration\n";
    file << "username=" << cfg.username << "\n";
    file.close();
}
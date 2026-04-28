#include "utils.h"
#include "config.h"
#include "java_finder.h"
#include "launcher.h"
#include <iostream>
#include <windows.h>

int main() {
    try {
        fs::path minecraftDir = fs::current_path() / "Minecraft";
        fs::create_directories(minecraftDir);

        fs::path configFile = minecraftDir / "launcher.cfg";
        Config cfg;
        bool configExists = loadConfig(configFile, cfg);

        std::cout << "Current username: " << cfg.username << "\n";
        std::cout << "Enter new username (leave empty to keep): ";
        std::string newUsername;
        std::getline(std::cin, newUsername);
        if (!newUsername.empty()) cfg.username = newUsername;

        std::string javaPath = getBestJava8Path();
        if (javaPath.empty()) {
            MessageBoxA(NULL, "Java 8 not found. Please install Java 8.", "Error", MB_OK);
            system("pause");
            return 1;
        }

        saveConfig(configFile, cfg);

        if (!prepareAndLaunch(minecraftDir, javaPath, cfg.username)) {
            system("pause");
            return 1;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        MessageBoxA(NULL, ("Error: " + std::string(e.what())).c_str(), "Error", MB_OK);
        system("pause");
        return 1;
    }
    catch (...) {
        std::cerr << "Unknown error\n";
        MessageBoxA(NULL, "Unknown error.", "Error", MB_OK);
        system("pause");
        return 1;
    }
    return 0;
}
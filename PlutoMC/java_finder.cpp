#include "java_finder.h"
#include <windows.h>
#include <winreg.h>
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

std::string getBestJava8Path() {
    HKEY hKey;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\JavaSoft\\Java Runtime Environment", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        char currentVersion[256];
        DWORD size = sizeof(currentVersion);
        if (RegQueryValueExA(hKey, "CurrentVersion", NULL, NULL, (LPBYTE)currentVersion, &size) == ERROR_SUCCESS) {
            std::string versionPath = "SOFTWARE\\JavaSoft\\Java Runtime Environment\\" + std::string(currentVersion);
            HKEY hSubKey;
            if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, versionPath.c_str(), 0, KEY_READ, &hSubKey) == ERROR_SUCCESS) {
                char javaHome[MAX_PATH];
                DWORD homeSize = sizeof(javaHome);
                if (RegQueryValueExA(hSubKey, "JavaHome", NULL, NULL, (LPBYTE)javaHome, &homeSize) == ERROR_SUCCESS) {
                    fs::path javaExe = fs::path(javaHome) / "bin" / "java.exe";
                    if (fs::exists(javaExe)) {
                        RegCloseKey(hSubKey);
                        RegCloseKey(hKey);
                        return javaExe.string();
                    }
                }
                RegCloseKey(hSubKey);
            }
        }
        RegCloseKey(hKey);
    }

    std::vector<std::string> programDirs = { getenv("ProgramFiles"), getenv("ProgramFiles(x86)") };
    for (const auto& dir : programDirs) {
        if (dir.empty()) continue;
        fs::path javaDir = fs::path(dir) / "Java";
        if (fs::exists(javaDir)) {
            for (const auto& entry : fs::directory_iterator(javaDir)) {
                if (entry.is_directory()) {
                    fs::path javaExe = entry.path() / "bin" / "java.exe";
                    if (fs::exists(javaExe)) return javaExe.string();
                }
            }
        }
    }
    return "";
}
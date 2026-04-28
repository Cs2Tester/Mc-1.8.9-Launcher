#pragma once

#include <string>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

struct Artifact {
    std::string path;
    std::string repoBase;
};

bool downloadMinecraftAssets(const fs::path& minecraftDir);

bool extractNatives(const fs::path& minecraftDir, const fs::path& nativesDir);

void collectClasspathJars(const fs::path& minecraftDir, const fs::path& modsDir,
    const fs::path& clientJar, const fs::path& modJar,
    const std::vector<Artifact>& artifacts,
    const fs::path& allLibsDir);
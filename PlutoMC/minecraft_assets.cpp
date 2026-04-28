#include "minecraft_assets.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <algorithm>

bool downloadMinecraftAssets(const fs::path& minecraftDir) {
    fs::create_directories(minecraftDir / "versions" / "1.8.9");
    fs::create_directories(minecraftDir / "libraries");
    fs::create_directories(minecraftDir / "assets" / "indexes");

    fs::path clientJar = minecraftDir / "versions" / "1.8.9" / "1.8.9.jar";
    if (!fs::exists(clientJar)) {
        if (!downloadFileWithRetry("https://piston-data.mojang.com/v1/objects/3870888a6c3d349d3771a3e9d16c9bf5e076b908/client.jar", clientJar)) {
            std::cerr << "Failed to download Minecraft client." << std::endl;
            return false;
        }
    }

    fs::path assetIndex = minecraftDir / "assets" / "indexes" / "1.8.json";
    if (!fs::exists(assetIndex)) {
        if (!downloadFileWithRetry("https://launchermeta.mojang.com/mc/game/42c67f1d38e55da24741c9e40ef5253f289177f1/1.8.9.json", assetIndex)) {
            std::cerr << "Failed to download asset index." << std::endl;
            return false;
        }
    }

    std::vector<Artifact> artifacts = {
        {"net/minecraft/launchwrapper/1.12/launchwrapper-1.12.jar", "https://libraries.minecraft.net"},
        {"org/ow2/asm/asm-all/5.0.3/asm-all-5.0.3.jar", "https://libraries.minecraft.net"},
        {"net/java/jinput/jinput/2.0.5/jinput-2.0.5.jar", "https://libraries.minecraft.net"},
        {"org/lwjgl/lwjgl/lwjgl/2.9.4-nightly-20150209/lwjgl-2.9.4-nightly-20150209.jar", "https://libraries.minecraft.net"},
        {"org/lwjgl/lwjgl/lwjgl_util/2.9.4-nightly-20150209/lwjgl_util-2.9.4-nightly-20150209.jar", "https://libraries.minecraft.net"},
        {"com/google/code/gson/gson/2.2.4/gson-2.2.4.jar", "https://libraries.minecraft.net"},
        {"com/google/guava/guava/17.0/guava-17.0.jar", "https://libraries.minecraft.net"},
        {"org/apache/commons/commons-lang3/3.3.2/commons-lang3-3.3.2.jar", "https://libraries.minecraft.net"},
        {"commons-io/commons-io/2.4/commons-io-2.4.jar", "https://libraries.minecraft.net"},
        {"commons-codec/commons-codec/1.9/commons-codec-1.9.jar", "https://libraries.minecraft.net"},
        {"net/java/jutils/jutils/1.0.0/jutils-1.0.0.jar", "https://libraries.minecraft.net"},
        {"com/mojang/authlib/1.5.21/authlib-1.5.21.jar", "https://libraries.minecraft.net"},
        {"com/mojang/realms/1.7.59/realms-1.7.59.jar", "https://libraries.minecraft.net"},
        {"org/apache/httpcomponents/httpclient/4.3.3/httpclient-4.3.3.jar", "https://libraries.minecraft.net"},
        {"org/apache/httpcomponents/httpcore/4.3.2/httpcore-4.3.2.jar", "https://libraries.minecraft.net"},
        {"org/apache/logging/log4j/log4j-api/2.0-beta9/log4j-api-2.0-beta9.jar", "https://libraries.minecraft.net"},
        {"org/apache/logging/log4j/log4j-core/2.0-beta9/log4j-core-2.0-beta9.jar", "https://libraries.minecraft.net"},
        {"tv/twitch/twitch/6.5/twitch-6.5.jar", "https://libraries.minecraft.net"},
        {"com/mojang/text2speech/1.10.3/text2speech-1.10.3.jar", "https://libraries.minecraft.net"},
        {"com/ibm/icu/icu4j-core-mojang/51.2/icu4j-core-mojang-51.2.jar", "https://libraries.minecraft.net"},
        {"net/sf/jopt-simple/jopt-simple/4.6/jopt-simple-4.6.jar", "https://libraries.minecraft.net"},
        {"com/paulscode/codecjorbis/20101023/codecjorbis-20101023.jar", "https://libraries.minecraft.net"},
        {"com/paulscode/codecwav/20101023/codecwav-20101023.jar", "https://libraries.minecraft.net"},
        {"com/paulscode/libraryjavasound/20101123/libraryjavasound-20101123.jar", "https://libraries.minecraft.net"},
        {"com/paulscode/librarylwjglopenal/20100824/librarylwjglopenal-20100824.jar", "https://libraries.minecraft.net"},
        {"com/paulscode/soundsystem/20120107/soundsystem-20120107.jar", "https://libraries.minecraft.net"},
        {"io/netty/netty-all/4.0.23.Final/netty-all-4.0.23.Final.jar", "https://libraries.minecraft.net"},
        {"com/mojang/patchy/1.1/patchy-1.1.jar", "https://libraries.minecraft.net"},
        {"oshi-project/oshi-core/1.1/oshi-core-1.1.jar", "https://libraries.minecraft.net"},
        {"net/java/dev/jna/jna/3.4.0/jna-3.4.0.jar", "https://libraries.minecraft.net"},
        {"net/java/dev/jna/platform/3.4.0/platform-3.4.0.jar", "https://libraries.minecraft.net"},
        {"com/mojang/javabridge/1.0.22/javabridge-1.0.22.jar", "https://libraries.minecraft.net"},
        {"it/unimi/dsi/fastutil/7.0.12_mojang/fastutil-7.0.12_mojang.jar", "https://libraries.minecraft.net"}
    };

    for (const auto& art : artifacts) {
        fs::path dest = minecraftDir / "libraries" / art.path;
        if (!fs::exists(dest) || fs::file_size(dest) == 0) {
            fs::create_directories(dest.parent_path());
            std::string url = art.repoBase + "/" + art.path;
            bool ok = downloadFileWithRetry(url, dest);
            if (!ok) {
                std::cerr << "WARNING: Failed to download " << art.path << std::endl;
            }
        }
    }
    return true;
}

bool extractNatives(const fs::path& minecraftDir, const fs::path& nativesDir) {
    std::vector<std::string> nativePaths = {
        "org/lwjgl/lwjgl/lwjgl-platform/2.9.4-nightly-20150209/lwjgl-platform-2.9.4-nightly-20150209-natives-windows.jar"
    };

    if (fs::exists(nativesDir)) fs::remove_all(nativesDir);
    fs::create_directories(nativesDir);

    bool extractionOk = true;
    int failCount = 0;
    for (const auto& path : nativePaths) {
        fs::path zipPath = minecraftDir / "libraries" / path;
        if (!fs::exists(zipPath) || fs::file_size(zipPath) == 0) {
            fs::create_directories(zipPath.parent_path());
            std::string url = "https://libraries.minecraft.net/" + path;
            if (!downloadFileWithRetry(url, zipPath) || fs::file_size(zipPath) == 0) {
                failCount++;
                extractionOk = false;
                continue;
            }
        }
        bool ok = extractZipPowerShell(zipPath, nativesDir);
        if (!ok) ok = extractZip7zip(zipPath, nativesDir);
        if (!ok) failCount++;
    }
    if (failCount > 0) extractionOk = false;
    return extractionOk;
}

void collectClasspathJars(const fs::path& minecraftDir, const fs::path& modsDir,
    const fs::path& clientJar, const fs::path& modJar,
    const std::vector<Artifact>& artifacts,
    const fs::path& allLibsDir) {
}
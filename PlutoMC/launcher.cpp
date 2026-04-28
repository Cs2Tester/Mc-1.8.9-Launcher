#include "launcher.h"
#include "config.h"
#include "minecraft_assets.h"
#include "utils.h"
#include <fstream>
#include <iostream>
#include <windows.h>
#include <shellapi.h>
#include <vector>

#pragma comment(lib, "shell32.lib")

static const std::vector<Artifact> getVanillaArtifacts() {
    return {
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
}

bool prepareAndLaunch(const fs::path& minecraftDir, const std::string& javaPath,
    const std::string& username) {
    try {
        if (!downloadMinecraftAssets(minecraftDir)) {
            MessageBoxA(NULL, "Failed to download required Minecraft assets.", "Error", MB_OK | MB_ICONERROR);
            return false;
        }

        std::string mainClass = "net.minecraft.client.main.Main";

        fs::path nativesDir = minecraftDir / "natives";
        if (!extractNatives(minecraftDir, nativesDir)) {
            std::cout << "\nWarning: Some native libraries could not be extracted." << std::endl;
            std::cout << "Please manually extract them to:\n  " << nativesDir.string() << std::endl;
            system("pause");
            return false;
        }

        fs::path allLibsDir = minecraftDir / "libraries" / "all";
        fs::create_directories(allLibsDir);

        std::vector<Artifact> artifacts = getVanillaArtifacts();
        fs::path clientJar = minecraftDir / "versions" / "1.8.9" / "1.8.9.jar";

        auto copyIfExists = [&](const fs::path& src) {
            if (fs::exists(src) && fs::file_size(src) > 0) {
                fs::path dest = allLibsDir / src.filename();
                if (!fs::exists(dest)) {
                    fs::copy(src, dest, fs::copy_options::overwrite_existing);
                }
            }
            };

        for (const auto& art : artifacts) {
            fs::path src = minecraftDir / "libraries" / art.path;
            copyIfExists(src);
        }
        copyIfExists(clientJar);

        std::string classpath = allLibsDir.string() + "\\*";

        fs::path batFile = minecraftDir / "launch.bat";
        std::ofstream bat(batFile, std::ios::binary);
        if (!bat.is_open()) {
            MessageBoxA(NULL, "Failed to create launch script.", "Error", MB_OK | MB_ICONERROR);
            return false;
        }

        bat << "@echo off\r\n";
        bat << "cd /d \"" << minecraftDir.string() << "\"\r\n";
        bat << "echo ========================================\r\n";
        bat << "echo Minecraft 1.8.9 - Username: " << username << "\r\n";
        bat << "echo Modloader: Vanilla\r\n";
        bat << "echo ========================================\r\n";
        bat << "echo.\r\n";

        bat << "\"" << javaPath << "\"";
        bat << " -Xmx2G -Xms512M";
        bat << " -XX:+UseConcMarkSweepGC -XX:+CMSIncrementalMode";
        bat << " -XX:-UseAdaptiveSizePolicy -XX:+DisableExplicitGC";
        bat << " -Djava.library.path=\"" << nativesDir.string() << "\"";
        bat << " -cp \"" << classpath << "\"";
        bat << " " << mainClass;
        bat << " --username \"" << username << "\"";
        bat << " --version 1.8.9";
        bat << " --gameDir \"" << minecraftDir.string() << "\"";
        bat << " --assetsDir \"" << (minecraftDir / "assets").string() << "\"";
        bat << " --assetIndex 1.8";
        bat << " --uuid " << generateUUID();
        bat << " --accessToken 0";
        bat << " --userType legacy";
        bat << "\r\n";

        bat << "echo.\r\n";
        bat << "if %errorlevel% neq 0 (\r\n";
        bat << "    echo Minecraft crashed with error code: %errorlevel%\r\n";
        bat << "    pause\r\n";
        bat << ") else (\r\n";
        bat << "    echo Minecraft exited successfully.\r\n";
        bat << "    timeout /t 3\r\n";
        bat << ")\r\n";
        bat.close();

        ShellExecuteA(NULL, "open", batFile.string().c_str(), NULL, minecraftDir.string().c_str(), SW_SHOW);
        return true;
    }
    catch (const std::exception& e) {
        std::cerr << "Exception in prepareAndLaunch: " << e.what() << std::endl;
        MessageBoxA(NULL, ("Error: " + std::string(e.what())).c_str(), "Error", MB_OK | MB_ICONERROR);
        return false;
    }
    catch (...) {
        std::cerr << "Unknown exception in prepareAndLaunch." << std::endl;
        MessageBoxA(NULL, "Unknown error occurred.", "Error", MB_OK | MB_ICONERROR);
        return false;
    }
}
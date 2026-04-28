#pragma once

#include <string>
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

std::wstring s2ws(const std::string& str);

std::string generateUUID();

bool downloadFile(const std::string& url, const fs::path& destination);

bool downloadFileWithRetry(const std::string& url, const fs::path& destination, int retries = 3);

bool extractZipPowerShell(const fs::path& zipPath, const fs::path& extractPath);

bool extractZip7zip(const fs::path& zipPath, const fs::path& extractPath);
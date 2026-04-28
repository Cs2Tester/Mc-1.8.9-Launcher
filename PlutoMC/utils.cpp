#include "utils.h"
#include <windows.h>
#include <urlmon.h>
#include <random>
#include <sstream>
#include <thread>
#include <chrono>
#include <fstream>

#pragma comment(lib, "urlmon.lib")

std::wstring s2ws(const std::string& str) {
    if (str.empty()) return L"";
    int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), NULL, 0);
    std::wstring wstr(size_needed, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &wstr[0], size_needed);
    return wstr;
}

std::string generateUUID() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    std::uniform_int_distribution<> dis2(8, 11);
    std::stringstream ss;
    ss << std::hex;
    for (int i = 0; i < 36; ++i) {
        if (i == 8 || i == 13 || i == 18 || i == 23) ss << '-';
        else if (i == 14) ss << dis2(gen);
        else ss << dis(gen);
    }
    return ss.str();
}

bool downloadFile(const std::string& url, const fs::path& destination) {
    std::wstring wurl = s2ws(url);
    std::wstring wdest = destination.wstring();
    HRESULT hr = URLDownloadToFileW(NULL, wurl.c_str(), wdest.c_str(), 0, NULL);
    return SUCCEEDED(hr);
}

bool downloadFileWithRetry(const std::string& url, const fs::path& destination, int retries) {
    for (int i = 0; i < retries; ++i) {
        if (downloadFile(url, destination) && fs::exists(destination) && fs::file_size(destination) > 0) {
            return true;
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return false;
}

bool extractZipPowerShell(const fs::path& zipPath, const fs::path& extractPath) {
    fs::create_directories(extractPath);
    std::stringstream cmd;
    cmd << "powershell -Command \"Expand-Archive -Path '" << zipPath.string() << "' -DestinationPath '" << extractPath.string() << "' -Force\"";
    STARTUPINFOA si = { sizeof(si) };
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi;
    BOOL success = CreateProcessA(NULL, (LPSTR)cmd.str().c_str(), NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    if (success) {
        WaitForSingleObject(pi.hProcess, 30000);
        DWORD exitCode;
        GetExitCodeProcess(pi.hProcess, &exitCode);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return exitCode == 0;
    }
    return false;
}

bool extractZip7zip(const fs::path& zipPath, const fs::path& extractPath) {
    std::vector<fs::path> sevenZipPaths = { "C:\\Program Files\\7-Zip\\7z.exe", "C:\\Program Files (x86)\\7-Zip\\7z.exe" };
    fs::path sevenZip;
    for (const auto& path : sevenZipPaths) {
        if (fs::exists(path)) { sevenZip = path; break; }
    }
    if (sevenZip.empty()) return false;
    std::stringstream cmd;
    cmd << "\"" << sevenZip.string() << "\" x \"" << zipPath.string() << "\" -o\"" << extractPath.string() << "\" -y";
    STARTUPINFOA si = { sizeof(si) };
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi;
    BOOL success = CreateProcessA(NULL, (LPSTR)cmd.str().c_str(), NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi);
    if (success) {
        WaitForSingleObject(pi.hProcess, 30000);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
        return true;
    }
    return false;
}
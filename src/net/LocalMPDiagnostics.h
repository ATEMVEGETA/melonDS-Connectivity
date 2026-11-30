// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef LOCALMPDIAGNOSTICS_H
#define LOCALMPDIAGNOSTICS_H

#include <array>
#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>

namespace melonDS
{
// A diagnostic session overwrites one bounded snapshot per process/first slot.
// Recording is memory-only; Flush is called outside the shared radio mutex.
class LocalMPDiagnostics
{
public:
    void Start(int slot)
    {
        std::lock_guard<std::mutex> lock(Mutex);
        if (Started) return;
        Started = true;
        try
        {
            std::filesystem::path directory;
            if (const char* env = std::getenv("MELONDS_LOCALMP_LOG_DIR")) directory = env;
#ifdef _WIN32
            if (directory.empty())
            {
                wchar_t executable[32768] {};
                if (GetModuleFileNameW(nullptr, executable, 32768))
                {
                    std::ifstream marker(std::filesystem::path(executable).parent_path() / "localmp-diagnostics.txt");
                    std::string line;
                    if (std::getline(marker, line))
                    {
                        if (!line.empty() && line.back() == '\r') line.pop_back();
                        directory = line;
                    }
                }
            }
#endif
            if (directory.empty() || !std::filesystem::is_directory(directory)) return;
            char name[64];
            std::snprintf(name, sizeof(name), "localmp-slot-%02d.log", slot + 1);
            Path = directory / name;
#ifdef _WIN32
            const wchar_t* command = GetCommandLineW();
            const int bytes = WideCharToMultiByte(CP_UTF8, 0, command, -1, nullptr, 0, nullptr, nullptr);
            if (bytes > 0)
            {
                CommandLine.resize(bytes);
                WideCharToMultiByte(CP_UTF8, 0, command, -1, CommandLine.data(), bytes, nullptr, nullptr);
                CommandLine.pop_back();
            }
#endif
        }
        catch (...) { Path.clear(); }
    }

    void Record(const char* format, va_list args)
    {
        std::lock_guard<std::mutex> lock(Mutex);
        if (Path.empty()) return;
        auto& line = Lines[Total++ % Lines.size()];
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - Began).count();
        const int prefix = std::snprintf(line.data(), line.size(), "%lldms ", (long long)ms);
        std::vsnprintf(line.data() + prefix, line.size() - prefix, format, args);
        if (std::strstr(format, "management") || std::strstr(format, "associate") ||
            std::strstr(format, "radio identity") ||
            std::strncmp(format, "begin ", 6) == 0 || std::strncmp(format, "end ", 4) == 0 ||
            std::strncmp(format, "release ", 8) == 0 || std::strstr(format, "host gone") ||
            std::strstr(format, "overflow") || std::strstr(format, "backlog") ||
            std::strstr(format, "no parent") || std::strstr(line.data(), "ok=0"))
            Transitions[TransitionTotal++ % Transitions.size()] = line;
        if (std::strstr(format, "timeout")) ++Timeouts;
        if (std::strstr(format, "foreign")) ++Foreign;
        if (std::strstr(format, "overflow")) ++Overflows;
        if (std::strstr(format, "associate")) ++Associations;
        if (std::strstr(format, "backlog")) ++BacklogDrops;
        if (std::strstr(format, "recv discovery")) ++Discovery;
        if (std::strstr(format, "send ")) ++Sent;
        if (std::strstr(format, "recv ")) ++Received;
    }

    void Flush(bool force = false)
    {
        std::lock_guard<std::mutex> lock(Mutex);
        const auto now = Clock::now();
        if (Path.empty() || (!force && now - LastFlush < std::chrono::seconds(2))) return;
        LastFlush = now;
        try
        {
            std::ofstream file(Path, std::ios::trunc);
            file << "LocalMP diagnostic v3; bounded latest 512 packets + 256 important transitions\n";
#ifdef _WIN32
            file << "pid=" << GetCurrentProcessId() << '\n';
            file << "commandLine=" << CommandLine << '\n';
#endif
            file << "start_unix_ms=" << std::chrono::duration_cast<std::chrono::milliseconds>(WallBegan.time_since_epoch()).count() << '\n';
            file << "total=" << Total << " sent=" << Sent << " received=" << Received
                 << " timeouts=" << Timeouts << " foreign_filtered=" << Foreign
                 << " overflows=" << Overflows << " associations=" << Associations
                 << " backlog_drops=" << BacklogDrops << " discovery_no_clock=" << Discovery << '\n';
            file << "--- important transitions ---\n";
            const auto transitionStart = TransitionTotal > Transitions.size() ? TransitionTotal - Transitions.size() : 0;
            for (auto i = transitionStart; i < TransitionTotal; ++i) file << Transitions[i % Transitions.size()].data();
            file << "--- latest packet records ---\n";
            const auto start = Total > Lines.size() ? Total - Lines.size() : 0;
            for (auto i = start; i < Total; ++i) file << Lines[i % Lines.size()].data();
        }
        catch (...) {}
    }

private:
    using Clock = std::chrono::steady_clock;
    std::mutex Mutex;
    bool Started = false;
    std::filesystem::path Path;
    std::string CommandLine;
    Clock::time_point Began = Clock::now(), LastFlush {};
    std::chrono::system_clock::time_point WallBegan = std::chrono::system_clock::now();
    std::array<std::array<char, 384>, 512> Lines {};
    std::array<std::array<char, 384>, 256> Transitions {};
    unsigned long long Total = 0, Sent = 0, Received = 0, Timeouts = 0;
    unsigned long long Foreign = 0, Overflows = 0, Associations = 0;
    unsigned long long TransitionTotal = 0, BacklogDrops = 0, Discovery = 0;
};
}
#endif

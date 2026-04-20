//
// Created by matthew on 20/02/2026.
//

#ifndef KKND2_LOGIC_LOGGER_H
#define KKND2_LOGIC_LOGGER_H

#include <chrono>
#include <format>
#include <mutex>
#include <fstream>

enum class LogLevel {
    Info,
    Debug,
    Warning,
    Error
};

constexpr std::string_view LogLevelToString(const LogLevel level) {
    switch (level) {
        case LogLevel::Info:    return "INFO";
        case LogLevel::Debug:   return "DEBUG";
        case LogLevel::Warning: return "WARN";
        case LogLevel::Error:   return "ERROR";
        default:                return "UNKNOWN";
    }
}

namespace Logger {
    template<typename... T>
    void Log(const LogLevel level, std::format_string<T...> fmt, T&&... args) {
        static std::ofstream logFile("game_log.txt", std::ios::app);
        static std::mutex logMutex;

        if (!logFile.is_open()) return;

        std::string userMsg = std::format(fmt, std::forward<T>(args)...);

        const auto now = std::chrono::system_clock::now();
        auto now_ms = std::chrono::time_point_cast<std::chrono::milliseconds>(now);

        std::lock_guard lock(logMutex);
        try {
            // Get local time and format as HH:MM:SS.mmm
            auto local_time = std::chrono::zoned_time{std::chrono::current_zone(), now_ms};
            logFile << std::format("[{:%T}] {}: {}", local_time, LogLevelToString(level), userMsg) << '\n';
        } catch (const std::exception&) {
            logFile << std::format("[{:%T} UTC] {}: {}", now_ms, LogLevelToString(level), userMsg) << '\n';
        }
        logFile.flush();
    }
}

#endif //KKND2_LOGIC_LOGGER_H

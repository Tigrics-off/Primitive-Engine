#pragma once
#include <cstdlib>
#include <format>
#include <chrono>
#include <print>

namespace debug
{
    inline std::string cur_time()
    {
		std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		tm ld{};

#ifdef _WIN32 
		localtime_s(&ld, &now);
#else
		localtime_r(&now, &ld);
#endif
        return std::format("{:02}:{:02}:{:02}", ld.tm_hour, ld.tm_min, ld.tm_sec);
    }
    template <typename... Args>
    void info(std::format_string<Args...> fmt, Args&&... args)
    {
        std::println
        (
            "\x1b[32m[:) {}] {}\x1b[0m",
            cur_time(),
            std::vformat(fmt.get(), std::make_format_args(args...))
        );
    }

    template <typename... Args>
    void warn(std::format_string<Args...> fmt, Args&&... args)
    {
        std::println
        (
            "\x1b[33m[:| {}] {}\x1b[0m",
            cur_time(),
            std::vformat(fmt.get(), std::make_format_args(args...))
        );
    }

    template <typename... Args>
    void error(std::format_string<Args...> fmt, Args&&... args)
    {
        std::println
        (
            "\x1b[31m[:( {}] {}\x1b[0m",
            cur_time(),
            std::vformat(fmt.get(), std::make_format_args(args...))
        );
        std::exit(1);
    }
}
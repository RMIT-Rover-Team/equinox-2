#include <logger/logger.h>

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/null_sink.h>

namespace {
std::filesystem::path log_dir() {
    const char *home = std::getenv("HOME");
    return std::filesystem::path(home ? home : "/tmp") / "logs" / "eq2";
}

std::string timestamped_name(const std::string &name) {
    const std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::tm local{};
    localtime_r(&now, &local);

    std::ostringstream file;
    file << std::put_time(&local, "%Y-%m-%d-%H-%M-%S") << '-' << name << ".log";
    return file.str();
}
}  // namespace

std::shared_ptr<spdlog::logger> make_file_logger(const std::string &name) {
    const std::filesystem::path path = log_dir() / timestamped_name(name);

    try {
        auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(path.string(), true);
        sink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] %v");

        auto logger = std::make_shared<spdlog::logger>(name, std::move(sink));
        logger->set_level(spdlog::level::trace);
        logger->flush_on(spdlog::level::trace);
        return logger;
    } catch (const spdlog::spdlog_ex &ex) {
        std::cerr << "Couldn't open log file " << path << ": " << ex.what() << '\n';
        return std::make_shared<spdlog::logger>(name, std::make_shared<spdlog::sinks::null_sink_mt>());
    }
}

std::shared_ptr<spdlog::logger> null_logger() {
    static const auto logger =
        std::make_shared<spdlog::logger>("null", std::make_shared<spdlog::sinks::null_sink_mt>());
    return logger;
}

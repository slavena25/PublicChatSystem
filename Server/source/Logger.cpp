#include <Logger.hpp>

Logger::Logger() {
    std::filesystem::create_directories("logs");
    checkRotation();
}

Logger::~Logger() {
    spdlog::drop("chat_logger");
}

void Logger::logJoin(const std::string& username, const std::string& ipAddress) {
    write("JOIN " + username + " from " + ipAddress);
}

void Logger::logLeave(const std::string& username) {
    write("LEAVE " + username);
}

void Logger::logMessage(const std::string& username, const std::string& msg) {
    write("[" + username + "]: " + msg);
}
    
void Logger::logKick(const std::string& username) {
    write("KICK " + username);
}
    
void Logger::logTimeout(const std::string& username) {
    write("TIMEOUT " + username);
}

void Logger::write(const std::string& text) {
    std::lock_guard<std::mutex> lock(_mutex);
    checkRotation();
    _logger->info("{}", text);
}

void Logger::checkRotation() {
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};

    localtime_s(&tm, &time);

    if (tm.tm_hour != _currentHour) {
        _currentHour = tm.tm_hour;
        spdlog::drop("chat_logger");
        _logger = spdlog::basic_logger_mt("chat_logger", makeFilename(tm), /*truncate=*/ false);
        _logger->set_pattern("[%Y-%m-%d %H:%M:%S] %v");
        _logger->flush_on(spdlog::level::info);
    }
}
    
std::string Logger::makeFilename(const std::tm& tm) const {
    std::ostringstream oss;
    oss << "logs/chat_" << std::put_time(&tm, "%Y-%m-%d_%H") << ".log";
    return oss.str();
}
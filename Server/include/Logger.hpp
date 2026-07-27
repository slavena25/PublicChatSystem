#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <chrono>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <memory>
#include <mutex>
#include <sstream>

#include <LoggerInterface.hpp>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/spdlog.h>


class Logger : public LoggerInterface {
public:
    /// @brief Constructor
    Logger();

    /// @brief Destructor
    ~Logger();

    /// @brief Log the joining of a client
    /// @param username username that the client chose
    /// @param ipAddress ip that the client is using
    void logJoin(const std::string& username, const std::string& ipAddress) override;

    /// @brief Log the leaving of a client
    /// @param username username of the client that left
    void logLeave(const std::string& username) override;

    /// @brief Log a message that was sent
    /// @param username username of the client that sent it
    /// @param msg message that was sent
    void logMessage(const std::string& username, const std::string& msg) override;

    /// @brief Log the kicking of a client
    /// @param username username of the client that was kicked
    void logKick(const std::string& username) override;

    /// @brief Log the timeout of a client
    /// @param username username of the client that left
    void logTimeout(const std::string& username) override;

private:

    /// @brief Write a message to the file
    /// @param text text that has to be written
    void write(const std::string& text);

    /// @brief Check the rotation of the files
    void checkRotation();

    /// @brief Create a log file
    /// @param tm time used for the logging
    /// @return string
    std::string makeFilename(const std::tm& tm) const;

    std::shared_ptr<spdlog::logger> _logger;    ///< Logger that will be writing to the file
    uint8_t _currentHour{255};                  ///< The current hour
    std::mutex _mutex;                          ///< Mutex used to protect shared resources
};

#endif // LOGGER_HPP
#ifndef LOGGERINTERFACE_HPP
#define LOGGERINTERFACE_HPP

#include <string>

class LoggerInterface {
public:
    /// @brief Constructor
    LoggerInterface() = default;

    /// @brief Destructor
    virtual ~LoggerInterface() = default;

    /// @brief Log the joining of a client
    /// @param username username that the client chose
    /// @param ipAddress ip that the client is using
    virtual void logJoin(const std::string& username, const std::string& ipAddress) = 0;

    /// @brief Log the leaving of a client
    /// @param username username of the client that left
    virtual void logLeave(const std::string& username)  = 0;

    /// @brief Log a message that was sent
    /// @param username username of the client that sent it
    /// @param msg message that was sent
    virtual void logMessage(const std::string& username, const std::string& msg) = 0;

    /// @brief Log the kicking of a client
    /// @param username username of the client that was kicked
    virtual void logKick(const std::string& username) = 0;

    /// @brief Log the timeout of a client
    /// @param username username of the client that left
    virtual void logTimeout(const std::string& username) = 0;
};

#endif // LOGGERINTERFACE_HPP
#ifndef SERVERCONSOLE_HPP
#define SERVERCONSOLE_HPP

#include <asio.hpp>
#include <string>

#include <ServerConsoleInterface.hpp>
#include <ServerInterface.hpp>

/// @brief Enum for the commands that the server console can handle
enum class Command {
    LIST,
    KICK,
    QUIT,
    UNKNOWN
};

class ServerConsole : public ServerConsoleInterface {
public:
    /// @brief Constructor
    /// @param server the server object
    /// @param io needed context for the server
    ServerConsole(ServerInterface& server, asio::io_context& io);

    /// Desctructor
    ~ServerConsole() = default;

    /// @brief Process commands until /quit is called.
    void run() override;

private:
    /// @brief Handle the command that was entered
    /// @param line the command that was entered
    void handleCommand(const std::string& line);  
    
    /// @brief Validate the command that was entered
    /// @param line the command that was entered
    /// @return the corresponding Command enum value
    Command validateCommand(const std::string& line);

    ServerInterface& _server;        ///< Reference to the server object
    asio::io_context& _io;           ///< Reference to the asio I/O context
};

#endif // SERVERCONSOLE_HPP
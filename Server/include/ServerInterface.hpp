#ifndef SERVERINTERFACE_HPP
#define SERVERINTERFACE_HPP

#include <string>

class ServerInterface {
public:
    /// @brief Constructor
    ServerInterface() = default;

    /// @brief Destructor
    virtual ~ServerInterface() = default;

    /// @brief Begin async receive loop
    virtual void start() = 0;

    /// @brief List all clients that are currently in the chat
    virtual void listClients() const = 0;

    /// @brief  Kick a client out
    /// @param username the name of the client that will be kicked out
    virtual void kickClient(const std::string& username) = 0;
};

#endif // SERVERINTERFACE_HPP
#ifndef SESSIONINTERFACE_HPP
#define SESSIONINTERFACE_HPP

#include <string>

class SessionInterface {
public:
    /// @brief Constructor
    SessionInterface() = default;

    /// @brief Destructor
    virtual ~SessionInterface() = default;

    /// @brief Start the session
    virtual void start() = 0;

    /// @brief Send a message to the client
    /// @param msg the message to send
    virtual void send(const std::string &msg) = 0;

    /// @brief Kick the client from the server
    virtual void kick() = 0;
};

#endif // SESSIONINTERFACE_HPP
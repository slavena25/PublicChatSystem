#ifndef SERVERCONSOLEINTERFACE_HPP
#define SERVERCONSOLEINTERFACE_HPP

class ServerConsoleInterface {
public:
    /// @brief Constructor
    ServerConsoleInterface() = default;

    /// @brief Destructor
    virtual ~ServerConsoleInterface() = default;

    /// @brief Process commands until /quit is called.
    virtual void run() = 0;
};

#endif // SERVERCONSOLEINTERFACE_HPP
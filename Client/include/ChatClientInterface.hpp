#ifndef CHATCLIENTINTERFACE_HPP
#define CHATCLIENTINTERFACE_HPP

class ChatClientInterface {
public:
    /// @brief Constructor
    ChatClientInterface() = default;

    /// @brief Destructor
    virtual ~ChatClientInterface() = default;

    /// @brief Check whether the server connection was successful
    /// @return true if the connection was successful, false otherwise
    virtual bool serverConnectionSuccess() = 0;

    /// @brief Begin async receive loop
    virtual void start() = 0;

    /// @brief Start async send loop
    virtual void sendLoop() = 0;
};

#endif // CHATCLIENTINTERFACE_HPP
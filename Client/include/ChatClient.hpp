#ifndef CHATCLIENT_HPP
#define CHATCLIENT_HPP


#include <asio.hpp>
#include <atomic>
#include <chrono>
#include <ctime>
#include <deque>
#include <iostream>
#include <string>

#include <ChatClientInterface.hpp>
#include <SocketUtils.hpp>
#include <Protocol.hpp>

enum class Command {
    QUIT,
    MSG,
    EMPTY,
    UNKNOWN,
};

class ChatClient : public ChatClientInterface {
public:
    /// @brief Constructor
    /// @param io object for the I/O asynchronous functionality
    /// @param host host that the client is connected to
    /// @param port port that the client is using
    /// @param username username of the client
    ChatClient(asio::io_context& io,
               const std::string& host,
               const std::string& port,
               const std::string& username);

    /// @brief Desctructor
    ~ChatClient() = default;  
    
    bool serverConnectionSuccess() override;
    void start() override;
    void sendLoop() override;

private:
    /// @brief Try to connect to the server
    /// @param io context used for i/o 
    void connectToServer(asio::io_context& io);

    /// @brief Check whether input username is valid
    void validateUsername();

    /// @brief Read if there are any message
    void doRead();

    /// @brief Callback that will be execute after a msg is received
    /// @param ec received error codes
    /// @param transferBytes not used, but needed for the callback
    void onRead(const asio::error_code& ec, std::size_t /*transferBytes*/);
    
    /// @brief Write data to the socket
    void doWrite();

    /// @brief Callback that will be executed after a msg is written
    /// @param ec received error codes
    /// @param transferBytes not used, but needed for the callback
    void onWrite(const asio::error_code& ec, std::size_t /*transferBytes*/);
    
    /// @brief Check if server is disconnected, if not print line
    /// @param line line that has to be printed
    void handleLine(const std::string& line);

    /// @brief Checks whether the server/client was disconnected
    /// @param line line, which contains the information
    /// @return true if disconnected, false otherwise
    bool isDisconnected(const std::string& line);

    /// @brief Print a line in the terminal with timestamp of the sending
    /// @param line line that has to be printed
    void printWithTimestamp(const std::string& line);

    /// @brief Schedule write command
    /// @param msg message that has to be written
    void postWrite(const std::string& msg);

    /// @brief Callback that will be executed after write is scheduled
    /// @param msg message that has to be written
    void onPostWrite(const std::string& msg);

    /// @brief Handle disconnecting of the user
    void handleDisconnect();

    std::string _host;                      ///< host that the client is connected to
    std::string _port;                      ///< port that the client is connected to
    std::string _username;                  ///< username, chosen by the client
    bool _serverConnection{false};          ///< was the connection to the server successful or not   
    bool _usernameInvalid{true};            ///< is chosen username valid
    std::atomic<bool> _running{true};       ///< is the client currently active
    
    asio::io_context& _io;                   ///< reference to the io context
    asio::ip::tcp::socket _socket;          ///< socket, used by the client
    
    asio::streambuf _readBuffer;            ///< buffer that stores all of the read data 
    std::deque<std::string> _writeQueue;    ///< buffer that stores all of the write data
    
};

#endif // CHATCLIENT_HPP
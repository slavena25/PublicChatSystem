#ifndef SESSION_HPP
#define SESSION_HPP

#include <asio.hpp>
#include <deque>
#include <functional>
#include <memory>

#include <SessionInterface.hpp>
#include <SocketUtils.hpp>
#include <Protocol.hpp>

enum class UsernameStatus
{
    EMPTY,
    VALID,
    TAKEN
};

class Session : public SessionInterface, 
                public std::enable_shared_from_this<Session>
{
public:
    using JoinHandler = std::function<bool(const std::string &username,
                                           const std::string &ipAddress,
                                           std::shared_ptr<Session> self)>;

    using MessageHandler = std::function<void(const std::string &username,
                                              const std::string &text)>;

    using LeaveHandler = std::function<void(const std::string &username,
                                            bool wasKicked)>;

    /// @brief Constructor
    Session(asio::ip::tcp::socket socket,
            JoinHandler onJoin,
            MessageHandler onMessage,
            LeaveHandler onLeave);

    /// @brief Destructor
    ~Session() = default;

    /// @brief Start the session
    void start() override;

    /// @brief Send a message to the client
    /// @param msg the message to send
    void send(const std::string &msg) override;

    /// @brief Kick the client from the server
    void kick() override;

private:
    /// @brief Parse the join request from the client
    /// @param line line that contains the join request
    void parseJoinRequest(const std::string &line);

    /// @brief Kick the client from the server
    void onKick();

    /// @brief Queue a message to be sent to the client
    /// @param message the message to queue
    void queueMessage(std::string message);

    /// @brief Start the async read operation
    void doRead();

    /// @brief Callback that will be executed after a message is read
    /// @param ec error code that indicates whether the read operation was successful
    /// @param transferBytes number of bytes that were read 
    void onRead(const asio::error_code &ec, std::size_t /*transferBytes*/);

    /// @brief Start the async write operation
    void doWrite();

    /// @brief Callback that will be executed after a message is written
    /// @param ec error code that indicates whether the write operation was successful
    /// @param transferBytes number of bytes that were written
    void onWrite(const asio::error_code &ec, std::size_t /*transferBytes*/);

    /// @brief Handle a line received from the client
    /// @param line line that was received from the client
    void handleLine(const std::string &line);

    /// @brief Check if the given username is valid
    /// @param name the username to check
    /// @return the status of the username
    UsernameStatus isUsernameValid(const std::string &name);

    /// @brief Reset the inactivity timer
    void resetTimer();

    /// @brief Callback that will be executed when the inactivity timer expires
    void onTimeout();

    /// @brief Begin the disconnection process for the client
    /// @param wasKicked indicates whether the client was kicked
    /// @return true if the disconnection process was initiated, false otherwise
    bool beginDisconnect(bool wasKicked);

    asio::ip::tcp::socket _socket;          ///< Socket used for communication with the client
    asio::steady_timer _timer;              ///< Timer used to track inactivity and trigger disconnection
    asio::streambuf _readBuffer;            ///< Buffer used to store incoming data from the client
    std::deque<std::string> _writeQueue;    /// Queue of messages to be sent to the client

    JoinHandler _onJoin;                    ///< Callback function to handle client join requests
    MessageHandler _onMessage;              ///< Callback function to handle messages received from the client
    LeaveHandler _onLeave;                  ///< Callback function to handle client leave requests

    std::string _username;              ///< Username of the client
    std::string _ipAddress;             ///< IP address of the client
    bool _isIdentified{false};          ///< Flag indicating whether the client has been identified (joined) or not
    bool _disconnecting{false};         ///< Flag indicating whether the client is in the process of disconnecting
};

#endif // SESSION_HPP
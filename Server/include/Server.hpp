#ifndef SERVER_HPP
#define SERVER_HPP

#include <asio.hpp>
#include <ClientRegistryInterface.hpp>
#include <LoggerInterface.hpp>
#include <Session.hpp>
#include <ServerInterface.hpp>

class Server : public ServerInterface {
public:
    /// @brief Constructor
    /// @param io needed context for the server
    /// @param port which we will be listening on
    Server(ClientRegistryInterface& registry, 
           LoggerInterface& logger, 
           asio::io_context& io, 
           unsigned short port);

    /// @brief Destructor
    ~Server() = default;

    /// @brief Start the scheduling
    void start() override;

    /// @brief List all clients that are currently in the chat
    void listClients() const override;

    /// @brief  Kick a client out
    /// @param username the name of the client that will be kicked out
    void kickClient(const std::string& username) override;

private:
    /// @brief Asynchronous accept of commands
    void doAccept();

    /// @brief Callback for doAccept()
    /// @param ec errors if any were found
    /// @param socket the socket on which the operation was active
    void onAccept(const asio::error_code& ec, asio::ip::tcp::socket socket);

    std::shared_ptr<Session> createSession(asio::ip::tcp::socket socket);

    /// @brief Handle the joining of a new client
    /// @param username name of the client that will be joining
    /// @param ipAddress ip of the client that will be joining
    /// @param session session that the client will be joining
    /// @return true if the connection was successful, false otherwise
    bool handleJoin(const std::string& username,
                    const std::string& ipAddress,
                    std::shared_ptr<Session> session);

    /// @brief Handle messages being sent by clients to the server
    /// @param username name of the client that sent the message
    /// @param text the message that was sent
    void handleMessage(const std::string& username, const std::string& text);
    
    /// @brief Handle the leaving of a client
    /// @param username name of the client that left
    /// @param wasKicked was the client kicked out
    void handleLeave(const std::string& username, bool wasKicked);

    ClientRegistryInterface& _registry;      ///< Client registry object
    LoggerInterface& _logger;                ///< Logger object
    asio::io_context& _io;                  ///< Object for asynchronous I/O
    asio::ip::tcp::acceptor _acceptor;      ///< acceptor
};

#endif // SERVER_HPP
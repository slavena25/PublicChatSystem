#include <Server.hpp>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>


Server::Server(ClientRegistryInterface& registry, 
              LoggerInterface& logger,
              asio::io_context& io, 
              unsigned short port)
    : _registry(registry),
      _logger(logger),
      _io(io),
      _acceptor(io, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
{
    _acceptor.set_option(asio::ip::tcp::acceptor::reuse_address(true));
    std::ostringstream oss;
    oss << "[Server] Listening on port " << port << "\n";
    socketUtils::printConsoleMsg(oss.str());
}

void Server::start() {
    doAccept();
}
    
void Server::listClients() const {
    auto clients = _registry.list();

    if (clients.empty()) {  // If vector is empty, return early.
        socketUtils::printConsoleMsg("No clients connected.\n");
        return;
    }

    auto now = std::chrono::steady_clock::now();    // get the current time

    for (const auto& cl : clients) {
        auto totalSecs = std::chrono::duration_cast<std::chrono::seconds>(now - cl.connectTime).count(); // get individual connection time
        int h = static_cast<int>(totalSecs / 3600);
        int m = static_cast<int>((totalSecs % 3600) / 60);
        int s = static_cast<int>(totalSecs % 60);

        std::ostringstream online;
        online << std::setfill('0')
               << std::setw(2) << h << ":"
               << std::setw(2) << m << ":"
               << std::setw(2) << s;

        std:: cout << "| " << std::left << std::setfill(' ') << std::setw(16) << cl.username
                   << " | " << std::setw(18) << cl.ipAddress
                   << " | " << online.str()
                   << " |\n";
    }
}
    
void Server::kickClient(const std::string& username) {
    auto session = _registry.find(username);

    if (!session) { // if the username is not found, early return
        socketUtils::printConsoleMsg("[Server] User " + username + " is not connected.\n");
        return;
    }

    _logger.logKick(username);  // Add it to the log
    session->kick();            // Handle the kicking of the user.
    socketUtils::printConsoleMsg("[Server] Kicked: " + username + "\n");
}
    
void Server::doAccept() {
    _acceptor.async_accept (
        [this](const asio::error_code& ec, asio::ip::tcp::socket socket) {
            onAccept(ec, std::move(socket));
    });
}

void Server::onAccept(const asio::error_code& ec, asio::ip::tcp::socket socket) {
    if (!ec) {
        auto session = createSession(std::move(socket));
        session->start();
    }
    doAccept(); // Always queue the next accept
}

std::shared_ptr<Session> Server::createSession(asio::ip::tcp::socket socket) {
    auto session = std::make_shared<Session>(
        std::move(socket),
        [this](auto&&... args) { return handleJoin(std::forward<decltype(args)>(args)...); },
        [this](auto&&... args) { handleMessage(std::forward<decltype(args)>(args)...); },
        [this](auto&&... args) { handleLeave(std::forward<decltype(args)>(args)...); });
    return session;
}

bool Server::handleJoin(const std::string& username, const std::string& ipAddress,
                        std::shared_ptr<Session> session) {
    bool valid = _registry.add(username, ipAddress, session);   // has the username been added successfully
    if (valid) {
        _registry.broadcast(protocol::joinServer(username), username);
        _logger.logJoin(username, ipAddress);
    }
    return valid;
}

void Server::handleMessage(const std::string& username, const std::string& text) {
    _logger.logMessage(username, text);
    _registry.broadcast(protocol::broadcastMessage(username, text), username);
}
    
void Server::handleLeave(const std::string& username, bool wasKicked) {
    _registry.remove(username);
    _logger.logLeave(username);
    if (wasKicked == false) { 
        _registry.broadcast(protocol::leaveServer(username));
    }
}
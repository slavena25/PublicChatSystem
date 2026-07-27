#include <ChatClient.hpp>

ChatClient::ChatClient(asio::io_context& io,
                             const std::string& host,
                             const std::string& port,
                             const std::string& username)
    : _io(io),
      _socket(io),
      _host(host),
      _port(port),
      _username(username)
{
    connectToServer(io);
}

void ChatClient::connectToServer(asio::io_context& io) {
    // Try and connect to the server
    asio::ip::tcp::resolver resolver(io);
    auto endpoints = resolver.resolve(_host, _port);

    asio::error_code ec;
    asio::connect(_socket, endpoints, ec);

    if (ec) {
        socketUtils::printConsoleMsg("[ERROR] Failed to connect: " + ec.message() + "\n");
        _serverConnection = false;
        return;
    }
    _serverConnection = true;
}

bool ChatClient::serverConnectionSuccess() {
    return _serverConnection;
}

void ChatClient::start() {
    while (_usernameInvalid) { 
        validateUsername(); 
    }

    socketUtils::printConsoleMsg("[" + _username + "] Successfully connected to " + _host + " : " + _port + "]\n");
    doRead(); // Begin async receive loop only after successful join
}

void ChatClient::validateUsername() {
    asio::error_code ec;
    socketUtils::write(_socket,protocol::joinRequest(_username), ec);
    socketUtils::read(_socket, _readBuffer, ec);

    const std::string response = socketUtils::extractLine(_readBuffer);

    switch(protocol::parseLoginResponse(response)) {
        case protocol::LoginResponse::Empty:
            socketUtils::printConsoleMsg("[ERROR] Username can't be empty! Type a new username: ");
            std::getline(std::cin, _username);
            break;
        case protocol::LoginResponse::Accepted:
            _usernameInvalid = false;
            socketUtils::printConsoleMsg("Welcome: " + _username + "\n");
            break;
        case protocol::LoginResponse::Taken:
            socketUtils::printConsoleMsg("Username already taken. Enter a different one: ");
            std::getline(std::cin, _username);
            break;
        case protocol::LoginResponse::Server:
            // Broadcast from another session joining at the same time — ignore and re-read
            socketUtils::read(_socket, _readBuffer, ec);
            if (ec) throw std::runtime_error("Connection lost during login: " + ec.message());
            break;
        default:
            break;
    }
}
    
void ChatClient::sendLoop() {
    socketUtils::printConsoleMsg("Type a message and press Enter. Type /quit to exit.\n");
    std::string line;

    while (_running && std::getline(std::cin, line)) {
        switch(protocol::parseUserCommand(line)) {
            case protocol::UserCommand::Quit:
                _running = false;
                socketUtils::closeSocket(_socket);
                _io.stop();
                break;
            case protocol::UserCommand::Empty:
                socketUtils::printConsoleMsg("Can't send an empty message\n");
                break;
            case protocol::UserCommand::Message:
                postWrite(line);
                break;
            default:
                break;
        }
    }
}

    
void ChatClient::doRead() {
    asio::async_read_until(_socket, _readBuffer, '\n',
        [this](const asio::error_code& ec, std::size_t bytes) {
            this->onRead(ec, bytes);
        });
}

void ChatClient::onRead(const asio::error_code& ec, std::size_t /*transferBytes*/) {
    if (ec) { 
        handleDisconnect(); 
        return; 
    }
    handleLine(socketUtils::extractLine(_readBuffer));
    if (_running) doRead();
}

void ChatClient::handleDisconnect() {
    if (_running == false) return;
    socketUtils::printConsoleMsg("\n[Disconnected from server]\n");
    _running = false;
    _io.stop();
}

void ChatClient::doWrite() {
    asio::async_write(_socket, asio::buffer(_writeQueue.front()),
            [this](const asio::error_code& ec, std::size_t bytes) { 
                this->onWrite(ec, bytes);  
        });
}

void ChatClient::onWrite(const asio::error_code& ec, std::size_t /*transferBytes*/) {
    _writeQueue.pop_front();
    if (ec) { 
        handleDisconnect(); 
        return; 
    }
    if (_writeQueue.empty() == false) doWrite();
}

void ChatClient::handleLine(const std::string& line) {
    if (isDisconnected(line)) {
        socketUtils::printConsoleMsg("\n[Server] " + line.substr(line.find(' ') + 1) + "\n");
        _running = false;
        socketUtils::closeSocket(_socket);
        return;
    }
    printWithTimestamp(line);
}

void ChatClient::printWithTimestamp(const std::string& line) {
    auto now = std::chrono::system_clock::now();
    std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm tm{};

    localtime_s(&tm, &time);

    char ts[10];
    std::strftime(ts, sizeof(ts), "%H:%M:%S", &tm);
    std::cout << "[" << ts << "] " << line << "\n";
}
    
bool ChatClient::isDisconnected(const std::string& line) {
    return protocol::isKick(line) || protocol::isTimeout(line);
}
    
void ChatClient::postWrite(const std::string& msg) {
    // Always post writes through the socket's executor to stay thread-safe
    asio::post(_socket.get_executor(),
        [this, message = msg + "\n"]() mutable {
            this->onPostWrite(message);
        });
}

void ChatClient::onPostWrite(const std::string& msg) {
    bool idle = _writeQueue.empty();
    _writeQueue.push_back(std::move(msg));
    if (idle) doWrite();
}
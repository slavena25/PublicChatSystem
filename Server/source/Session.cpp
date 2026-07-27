#include <Session.hpp>

static constexpr uint8_t INACTIVITY_MINUTES = 10;

Session::Session(asio::ip::tcp::socket socket, 
                 JoinHandler onJoin,
                 MessageHandler onMessage,
                 LeaveHandler onLeave) 
    : _socket(std::move(socket)),
      _onJoin(std::move(onJoin)),
      _onMessage(std::move(onMessage)),
      _onLeave(std::move(onLeave)),
      _timer(_socket.get_executor()) {
    
    _ipAddress = _socket.remote_endpoint().address().to_string();
}

void Session::start() {
    resetTimer();
    doRead();
}
    
void Session::send(const std::string& msg) {
    asio::post(_socket.get_executor(), 
               [self = shared_from_this(), message = msg + "\n"]() {
                self->queueMessage(std::move(message));
    });
}

void Session::queueMessage(std::string message) {
    bool idle = _writeQueue.empty();
    _writeQueue.push_back(std::move(message));
    if (idle) doWrite();
}
    
void Session::kick() {
    asio::post(_socket.get_executor(),
            [self = shared_from_this()]() {
                self->onKick();   
    });
}

void Session::onKick() {
    if (beginDisconnect(true) == false) return;
    queueMessage("KICKED: You have been removed by the server.\n");
}

void Session::doRead() {
    asio::async_read_until(_socket, _readBuffer, '\n',
                [self = shared_from_this()](const asio::error_code& ec, std::size_t bytes) {
                     self->onRead(ec, bytes);
    });
}

void Session::onRead(const asio::error_code& ec, std::size_t /*transferBytes*/) {
    // If an error is discovered, handle it and return early
    if (ec) { beginDisconnect(false); return; }   
    handleLine(socketUtils::extractLine(_readBuffer));
    if (_disconnecting == false) doRead();
}

bool Session::beginDisconnect(bool wasKicked) {
    if (_disconnecting) return false;
    _disconnecting = true;
    _timer.cancel();
    if (_isIdentified) {
        _onLeave(_username, wasKicked);
        _isIdentified = false;
    }
    return true;
}

void Session::doWrite() {
    asio::async_write(_socket, asio::buffer(_writeQueue.front()),
                      [self = shared_from_this()](const asio::error_code& ec, std::size_t bytes) {
                        self->onWrite(ec, bytes);
    });
}

void Session::onWrite(const asio::error_code& ec, std::size_t /*transferBytes*/) {
    _writeQueue.pop_front();
    if (ec) { beginDisconnect(false); return; }
    if (_writeQueue.empty() == false) {
        doWrite();
    } else if (_disconnecting) {
        socketUtils::closeSocket(_socket);
    } 
}
    
void Session::handleLine(const std::string& line) {
    if (line.empty()) return; // return early

    if (_isIdentified == false) {
        parseJoinRequest(line);
        return;
    }
    resetTimer();
    _onMessage(_username, line);
}

void Session::parseJoinRequest(const std::string& line) {
    if (protocol::isJoinRequested(line) == false) {
        send("ERROR Please identify first with: JOIN <username>");
        return;
    }

    const std::string name = line.substr(5);
    auto nameStatus = isUsernameValid(name);

    switch (nameStatus)
    {
        case UsernameStatus::EMPTY:
            send(protocol::usernameEmpty());
            return;
        case UsernameStatus::VALID:
            _username = name;
            _isIdentified = true;
            send(protocol::joinAccepted(name));
            break;
        case UsernameStatus::TAKEN:
            send(protocol::usernameTaken());
            break;
        default:
            break;
    }
}

UsernameStatus Session::isUsernameValid(const std::string& name) {
    auto status = UsernameStatus::TAKEN;
    if (name.empty()) {
        status = UsernameStatus::EMPTY;
    } else if (_onJoin(name, _ipAddress, shared_from_this())) {
        status = UsernameStatus::VALID;
    }
    return status;
}
    
void Session::resetTimer() {
    _timer.expires_after(std::chrono::minutes(INACTIVITY_MINUTES));
    _timer.async_wait([self = shared_from_this()](const asio::error_code& ec) {
        if (!ec) self->onTimeout();
    });
}
    
void Session::onTimeout() {
    if (beginDisconnect(false) == false) return;
    queueMessage("TIMEOUT You were disconnected for inactivity.\n");
}
#include <ServerConsole.hpp>
#include <Server.hpp>
#include <iostream>

ServerConsole::ServerConsole(ServerInterface& server, asio::io_context& io)
               : _io(io),
                _server(server)
{}

void ServerConsole::run() {
    socketUtils::printConsoleMsg("Commands: /list ; /kick <username> ; /quit\n");
    std::string line;
    while (std::getline(std::cin, line)) {
        handleCommand(line);
        if (_io.stopped() == false) continue;
        break;
    }
}

void ServerConsole::handleCommand(const std::string& line) {
     switch (protocol::parseServerCommand(line)) {
        case protocol::ServerCommand::List:
            _server.listClients();
            break;
        case protocol::ServerCommand::Kick:
            _server.kickClient(line.substr(6));
            break;
        case protocol::ServerCommand::Quit:
            socketUtils::printConsoleMsg("[Server] Shutting down.\n");
            _io.stop();
            break;
        default:
            socketUtils::printConsoleMsg("Unknown command. Available commands: /list ; /kick <username> ; /quit\n");
            break;
     }
}

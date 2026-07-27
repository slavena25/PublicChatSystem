#include <asio.hpp>
#include <iostream>
#include <thread>

#include <ChatClient.hpp>

int main()
{
    std::string host, port, username;
    socketUtils::printConsoleMsg("Server address default (127.0.0.1): ");
    std::getline(std::cin, host);
    if (host.empty())
        host = "127.0.0.1";

    socketUtils::printConsoleMsg("Server port (default 54321): ");
    std::getline(std::cin, port);
    auto isPortValid = all_of(port.begin(), port.end(), ::isdigit);
    if (port.empty() || isPortValid == false) {
        port = "54321";
    }

    socketUtils::printConsoleMsg("Username: ");
    std::getline(std::cin, username);

    asio::io_context io;
    ChatClient client(io, host, port, username);
    if (client.serverConnectionSuccess() == false) {    // return early
        socketUtils::printConsoleMsg("[Client] Goodbye \n");
        return 0;
    }
    client.start();

    // Start a separate thread for sending messages
    // This allows the client to send messages while still receiving messages asynchronously
    std::thread sendThread([&client]() {client.sendLoop();});
    sendThread.detach();

    // Run the I/O context to start the asynchronous operations
    io.run();

    socketUtils::printConsoleMsg("[Client] Goodbye \n");
    return 0;
}